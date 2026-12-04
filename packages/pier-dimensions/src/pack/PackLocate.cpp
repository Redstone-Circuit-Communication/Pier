/** PackLocate.cpp: resolves and validates terrain pack paths and metadata. */
#include "pier/dimensions/pack/pack_locate.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <map>
#include <system_error>

#include "nlohmann/json.hpp"

#include "pier/support/config.h"

namespace pier::dimensions::pack {
namespace {
namespace fs = std::filesystem;

/** Read the config keys while leaving unrelated values to the JSON parser. */
bool readTopLevel(std::string const &text,
                  std::map<std::string, std::string> &out) {
  auto const root = nlohmann::json::parse(text, nullptr, false);
  if (root.is_discarded() || !root.is_object())
    return false;
  for (auto const &[key, value] : root.items()) {
    if (value.is_string() || value.is_number_integer())
      out[key] = value.is_string() ? value.get<std::string>() : value.dump();
  }
  return true;
}
/** UTF-8 text to a path without the deprecated u8path. */
fs::path toPath(std::string const &s) {
  return fs::path(std::u8string(s.begin(), s.end()));
}

bool hasDotDot(fs::path const &p) {
  for (auto const &part : p)
    if (part == "..")
      return true;
  return false;
}

std::optional<std::string>
resolveCandidateUnderRoot(fs::path const &candidate, std::string const &root,
                          std::vector<std::string> &problems) {
  std::error_code ec;
  fs::path base = root.empty() ? fs::current_path(ec) : toPath(root);
  if (ec) {
    problems.push_back("the server root cannot be determined");
    return std::nullopt;
  }
  fs::path canonBase = fs::weakly_canonical(base, ec);
  if (ec) {
    problems.push_back("the server root cannot be resolved");
    return std::nullopt;
  }
  fs::path full = fs::weakly_canonical(candidate, ec);
  if (ec) {
    problems.push_back("the pack path cannot be resolved");
    return std::nullopt;
  }

  auto basePart = canonBase.begin();
  auto fullPart = full.begin();
  for (; basePart != canonBase.end(); ++basePart, ++fullPart) {
    if (fullPart == full.end() || *basePart != *fullPart) {
      problems.push_back("the pack path leaves the server root");
      return std::nullopt;
    }
  }
  auto fullStr = full.generic_u8string();
  return std::string(fullStr.begin(), fullStr.end());
}
} // namespace

std::optional<std::string>
resolveUnderRoot(std::string const &relative, std::string const &root,
                 std::vector<std::string> &problems) {
  if (relative.empty()) {
    problems.push_back("the pack path is empty");
    return std::nullopt;
  }
  fs::path rel = toPath(relative);
  if (rel.has_root_name() || rel.has_root_directory() || hasDotDot(rel) ||
      relative.find(':') != std::string::npos) {
    problems.push_back("the pack path must be relative to the server root and "
                       "contain no '..'");
    return std::nullopt;
  }
  std::error_code ec;
  fs::path base = root.empty() ? fs::current_path(ec) : toPath(root);
  if (ec) {
    problems.push_back("the server root cannot be determined");
    return std::nullopt;
  }
  return resolveCandidateUnderRoot(base / rel, root, problems);
}

std::optional<PackLocation> locatePack(std::string const &configRelative,
                                       std::string const &root,
                                       PackStatus &status,
                                       std::vector<std::string> &problems) {
  auto configPath = resolveUnderRoot(configRelative, root, problems);
  if (!configPath) {
    status = PackStatus::BadPath;
    return std::nullopt;
  }
  constexpr std::size_t kMaxConfigBytes = 1u << 20;
  auto configFile = toPath(*configPath);
  std::error_code ec;
  auto fileStatus = fs::status(configFile, ec);
  if (ec || !fs::is_regular_file(fileStatus)) {
    status = PackStatus::ConfigUnreadable;
    problems.push_back("the pack config is not a readable regular file");
    return std::nullopt;
  }
  auto configSize = fs::file_size(configFile, ec);
  if (ec) {
    status = PackStatus::ConfigUnreadable;
    problems.push_back("the pack config size cannot be read");
    return std::nullopt;
  }
  if (configSize > kMaxConfigBytes) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config is larger than 1 MiB");
    return std::nullopt;
  }
  std::ifstream in(configFile, std::ios::binary);
  if (!in) {
    status = PackStatus::ConfigUnreadable;
    problems.push_back("the pack config cannot be opened");
    return std::nullopt;
  }
  std::string text;
  text.reserve(static_cast<std::size_t>(configSize));
  char buffer[8192];
  while (text.size() <= kMaxConfigBytes) {
    auto remaining = kMaxConfigBytes + 1 - text.size();
    auto chunk = remaining < sizeof buffer ? remaining : sizeof buffer;
    in.read(buffer, static_cast<std::streamsize>(chunk));
    auto count = in.gcount();
    if (count > 0)
      text.append(buffer, static_cast<std::size_t>(count));
    if (text.size() > kMaxConfigBytes) {
      status = PackStatus::ConfigInvalid;
      problems.push_back("the pack config is larger than 1 MiB");
      return std::nullopt;
    }
    if (in.bad() || (in.fail() && !in.eof())) {
      status = PackStatus::ConfigUnreadable;
      problems.push_back("the pack config cannot be read to the end");
      return std::nullopt;
    }
    if (in.eof())
      break;
  }
  std::map<std::string, std::string> kv;
  if (!readTopLevel(text, kv)) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config is not a JSON object");
    return std::nullopt;
  }
  auto get = [&](char const *key) -> std::optional<std::string> {
    auto it = kv.find(key);
    if (it == kv.end())
      return std::nullopt;
    return it->second;
  };
  auto version = get("pier_terrain");
  if (!version || *version != "1") {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config has no pier_terrain: 1 key");
    return std::nullopt;
  }
  auto type = get("type");
  if (!type || (*type != "template" && *type != "volume")) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config type must be template or volume");
    return std::nullopt;
  }
  auto binary = get("binary");
  if (!binary || binary->empty()) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config names no binary");
    return std::nullopt;
  }
  auto sha = get("sha256");
  if (!sha || sha->size() != 64) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config sha256 is not 64 hex digits");
    return std::nullopt;
  }
  Sha256 parsed{};
  if (!parseHex(*sha, parsed)) {
    status = PackStatus::ConfigInvalid;
    problems.push_back("the pack config sha256 is not hex");
    return std::nullopt;
  }
  // The binary is relative to the config directory and must resolve under root.
  fs::path bin = toPath(*binary);
  if (bin.has_root_name() || bin.has_root_directory() || hasDotDot(bin) ||
      binary->find(':') != std::string::npos) {
    status = PackStatus::BadPath;
    problems.push_back("the binary path in the pack config must be relative "
                       "and contain no '..'");
    return std::nullopt;
  }
  PackLocation loc;
  loc.configPath = *configPath;
  auto binPath = resolveCandidateUnderRoot(
      toPath(*configPath).parent_path() / bin, root, problems);
  if (!binPath) {
    status = PackStatus::BadPath;
    return std::nullopt;
  }
  loc.binaryPath = std::move(*binPath);
  loc.kind = *type;
  loc.sha256 = *sha;
  for (auto &c : loc.sha256)
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  status = PackStatus::Ok;
  return loc;
}

std::optional<PackFile> loadLocated(PackLocation const &loc, PackStatus &status,
                                    std::vector<std::string> &problems) {
  std::vector<std::string> local;
  auto const maxBytes =
      static_cast<std::size_t>(pier::config().maxPackSizeBytes);
  auto file = PackFile::load(loc.binaryPath, maxBytes, local);
  if (!file) {
    bool unreadable =
        !local.empty() && local.front().find("cannot be") != std::string::npos;
    status = unreadable ? PackStatus::BinaryUnreadable : PackStatus::Corrupt;
    for (auto &p : local)
      problems.push_back(std::move(p));
    if (unreadable) {
      // The path and where it came from. `binary` is joined onto the config's
      // own directory, and a config written with a path relative to the server
      // root instead produces exactly this: a doubled prefix that names
      // nothing. Saying only that a file cannot be opened leaves the reader
      // checking a path the host never tried.
      problems.push_back("the path tried was '" + loc.binaryPath +
                         "', which is the pack config's own directory joined "
                         "with its 'binary' key");
    }
    return std::nullopt;
  }
  if (hex(file->fileHash()) != loc.sha256) {
    status = PackStatus::HashMismatch;
    problems.push_back(
        "the binary does not hash to the sha256 in the pack config");
    return std::nullopt;
  }
  bool isTemplate = file->kind() == PackKind::Template;
  if ((loc.kind == "template") != isTemplate) {
    status = PackStatus::KindMismatch;
    problems.push_back("the pack config says " + loc.kind +
                       " but the binary is a " +
                       (isTemplate ? "template" : "volume") + " pack");
    return std::nullopt;
  }
  status = PackStatus::Ok;
  return file;
}

PackCache &PackCache::instance() {
  static PackCache cache;
  return cache;
}

std::shared_ptr<TemplatePack const>
PackCache::templateAt(std::string const &configRelative,
                      std::string const &expectedSha256,
                      std::string const &root, PackStatus &status,
                      std::vector<std::string> &problems) {
  std::lock_guard lock(mMutex);
  for (auto const &e : mTemplates)
    if (e.path == configRelative && e.sha256 == expectedSha256) {
      status = PackStatus::Ok;
      return e.pack;
    }
  auto loc = locatePack(configRelative, root, status, problems);
  if (!loc)
    return nullptr;
  if (loc->sha256 != expectedSha256) {
    status = PackStatus::StoredMismatch;
    problems.push_back("the pack config now names a different binary hash than "
                       "the one this dimension was created with");
    return nullptr;
  }
  if (loc->kind != "template") {
    status = PackStatus::KindMismatch;
    problems.push_back("the pack config is not a template pack");
    return nullptr;
  }
  auto file = loadLocated(*loc, status, problems);
  if (!file)
    return nullptr;
  auto decoded = decodeTemplate(*file, problems);
  if (!decoded) {
    status = PackStatus::Corrupt;
    return nullptr;
  }
  auto pack = std::make_shared<TemplatePack const>(std::move(*decoded));
  mTemplates.push_back({configRelative, expectedSha256, pack});
  status = PackStatus::Ok;
  return pack;
}

std::shared_ptr<VolumePack const>
PackCache::volumeAt(std::string const &configRelative,
                    std::string const &expectedSha256, std::string const &root,
                    PackStatus &status, std::vector<std::string> &problems) {
  std::lock_guard lock(mMutex);
  for (auto const &e : mVolumes)
    if (e.path == configRelative && e.sha256 == expectedSha256) {
      status = PackStatus::Ok;
      return e.pack;
    }
  auto loc = locatePack(configRelative, root, status, problems);
  if (!loc)
    return nullptr;
  if (loc->sha256 != expectedSha256) {
    status = PackStatus::StoredMismatch;
    problems.push_back("the pack config now names a different binary hash than "
                       "the one this dimension was created with");
    return nullptr;
  }
  if (loc->kind != "volume") {
    status = PackStatus::KindMismatch;
    problems.push_back("the pack config is not a volume pack");
    return nullptr;
  }
  auto file = loadLocated(*loc, status, problems);
  if (!file)
    return nullptr;
  auto decoded = decodeVolume(*file, problems);
  if (!decoded) {
    status = PackStatus::Corrupt;
    return nullptr;
  }
  auto pack = std::make_shared<VolumePack const>(std::move(*decoded));
  mVolumes.push_back({configRelative, expectedSha256, pack});
  status = PackStatus::Ok;
  return pack;
}
} // namespace pier::dimensions::pack
