/** I18n.cpp: locale selection around LeviLamina's catalog. */
#include "pier/support/i18n.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
#include <system_error>
#include <utility>

#include "ll/api/i18n/I18n.h"
#include "nlohmann/json.hpp"

#include "pier/support/lang_files.h"

namespace pier {
namespace {
using Json = nlohmann::json;
namespace fs = std::filesystem;

struct Table {
  std::mutex lock;
  ll::i18n::I18n catalog;
  std::string locale = "en_US";
  std::string lookupLocale = "en_US";
  bool fromConfig = false;
  std::size_t activeKeys = 0;
};

Table &table() {
  static Table t;
  return t;
}

std::string localeKey(std::string_view code) {
  std::string out;
  out.reserve(code.size());
  for (char c : code) {
    out.push_back(c == '-' ? '_'
                           : static_cast<char>(
                                 std::tolower(static_cast<unsigned char>(c))));
  }
  return out;
}

Json const &builtinEnglish() {
  static Json const catalog = [] {
    auto parsed = Json::parse(builtinEnglishJson(), nullptr, false);
    return parsed.is_object() ? std::move(parsed) : Json::object();
  }();
  return catalog;
}

Json readCatalog(fs::path const &path) {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    return Json::object();
  auto parsed = Json::parse(in, nullptr, false);
  return parsed.is_object() ? std::move(parsed) : Json::object();
}

void addKeys(Json const &catalog, std::set<std::string> &keys) {
  for (auto const &[key, value] : catalog.items())
    if (value.is_string())
      keys.insert(key);
}

void addBuiltinEnglish(ll::i18n::I18n &catalog,
                       std::set<std::string> &keys) {
  auto const &english = builtinEnglish();
  addKeys(english, keys);
  for (auto const &[key, value] : english.items())
    if (value.is_string())
      catalog.set("en_US", key, value.get_ref<std::string const &>());
}
} // namespace

std::size_t loadLanguages(std::string const &langDir,
                          std::string const &language) {
  auto &t = table();
  std::lock_guard<std::mutex> g(t.lock);
  t.fromConfig = !language.empty() && language != "auto";
  t.locale = t.fromConfig ? language
                          : std::string{ll::i18n::getDefaultLocaleCode()};
  t.lookupLocale = t.locale;
  std::replace(t.lookupLocale.begin(), t.lookupLocale.end(), '-', '_');
  t.catalog.clear();

  std::set<std::string> keys;
  addBuiltinEnglish(t.catalog, keys);

  std::error_code ec;
  fs::path const dir{langDir};
  if (!fs::is_directory(dir, ec)) {
    t.activeKeys = keys.size();
    return 0;
  }
  auto loaded = t.catalog.load(dir);
  if (!loaded) {
    // LL may have added earlier files before a later catalog fails to parse.
    // Discard that partial state and keep the complete embedded fallback only.
    t.catalog.clear();
    addBuiltinEnglish(t.catalog, keys);
    t.activeKeys = keys.size();
    return 0;
  }

  auto const wanted = localeKey(t.locale);
  fs::directory_iterator it{dir, ec};
  fs::directory_iterator const end;
  for (; !ec && it != end; it.increment(ec)) {
    auto const &path = it->path();
    if (path.extension() != ".json" || localeKey(path.stem().string()) != wanted)
      continue;
    t.lookupLocale = path.stem().string();
    auto const active = readCatalog(path);
    addKeys(active, keys);
    t.activeKeys = keys.size();
    return static_cast<std::size_t>(std::count_if(
        active.begin(), active.end(),
        [](auto const &value) { return value.is_string(); }));
  }
  t.activeKeys = keys.size();
  return 0;
}

std::size_t activeKeyCount() {
  auto &t = table();
  std::lock_guard<std::mutex> g(t.lock);
  return t.activeKeys;
}

std::string localeCode() {
  auto &t = table();
  std::lock_guard<std::mutex> g(t.lock);
  return t.locale;
}

bool localeFromConfig() {
  auto &t = table();
  std::lock_guard<std::mutex> g(t.lock);
  return t.fromConfig;
}

std::string_view tr(std::string_view key) {
  auto &t = table();
  std::lock_guard<std::mutex> g(t.lock);
  return t.catalog.get(key, t.lookupLocale);
}

std::string trv(std::string_view key, std::vector<std::string> const &args) {
  auto const pattern = tr(key);
  try {
    fmt::dynamic_format_arg_store<fmt::format_context> store;
    store.reserve(args.size(), 0);
    for (auto const &arg : args)
      store.push_back(arg);
    return fmt::vformat(pattern, store);
  } catch (std::exception const &) {
    return std::string{key} + " [bad translation]";
  }
}
} // namespace pier
