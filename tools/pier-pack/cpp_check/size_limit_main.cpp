#include "pier/dimensions/pack/pack_reader.h"
#include "pier/support/config.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;
using namespace pier::dimensions::pack;

namespace {
constexpr std::uint64_t kBytesPerMiB = 1024ull * 1024;
constexpr std::uint64_t kDefaultLimit = 512 * kBytesPerMiB;

void require(bool condition, char const *message) {
  if (!condition)
    throw std::runtime_error(message);
}

bool hasProblem(std::vector<std::string> const &problems,
                std::string_view fragment) {
  return std::any_of(problems.begin(), problems.end(), [&](auto const &p) {
    return p.find(fragment) != std::string::npos;
  });
}

bool hasProblemKey(std::vector<pier::ConfigProblem> const &problems,
                   std::string_view key) {
  return std::any_of(problems.begin(), problems.end(),
                     [&](auto const &p) { return p.key == key; });
}

void writeConfig(fs::path const &dir, std::string_view body) {
  fs::create_directories(dir);
  std::ofstream file(dir / "config.json", std::ios::binary | std::ios::trunc);
  require(static_cast<bool>(file), "could not create test config.json");
  file.write(body.data(), static_cast<std::streamsize>(body.size()));
  require(static_cast<bool>(file), "could not write test config.json");
}

void writeBytes(fs::path const &path, std::size_t size) {
  std::ofstream file(path, std::ios::binary | std::ios::trunc);
  require(static_cast<bool>(file), "could not create test pack");
  std::vector<char> zeros(8192, 0);
  while (size) {
    auto const count = std::min(size, zeros.size());
    file.write(zeros.data(), static_cast<std::streamsize>(count));
    require(static_cast<bool>(file), "could not write test pack");
    size -= count;
  }
}

struct TempDir {
  fs::path path;
  ~TempDir() {
    std::error_code ec;
    fs::remove_all(path, ec);
  }
};
} // namespace

int main() {
  try {
    auto const nonce =
        std::chrono::steady_clock::now().time_since_epoch().count();
    TempDir temp{fs::temp_directory_path() /
                 ("pier-pack-size-test-" + std::to_string(nonce))};
    fs::create_directories(temp.path);

    require(pier::Config{}.maxPackSizeBytes == kDefaultLimit,
            "Config default is not 512 MiB");

    auto const defaultDir = temp.path / "default";
    auto problems = pier::loadConfig(defaultDir.string());
    require(pier::config().maxPackSizeBytes == kDefaultLimit,
            "missing config did not install the 512 MiB default");
    std::ifstream seeded(defaultDir / "config.json", std::ios::binary);
    auto const seededJson = nlohmann::json::parse(seeded);
    require(seededJson.at("dimensions").at("max_pack_size_mb") == 512,
            "seeded config does not declare the 512 MiB default");

    auto const customDir = temp.path / "custom";
    writeConfig(customDir, R"({"dimensions":{"max_pack_size_mb":1}})");
    problems = pier::loadConfig(customDir.string());
    require(problems.empty(),
            "valid custom pack limit produced config problems");
    auto const limit =
        static_cast<std::size_t>(pier::config().maxPackSizeBytes);
    require(limit == kBytesPerMiB, "custom pack limit was not applied");

    // A value equal to the configured limit passes the size guard and reaches
    // normal format validation; one extra byte is refused by both entry points.
    std::vector<std::uint8_t> exact(limit, 0);
    std::vector<std::string> packProblems;
    auto parsedExact = PackFile::parse(exact, limit, packProblems);
    require(!parsedExact && !hasProblem(packProblems, "size limit"),
            "parse rejected an exact-limit input as oversized");

    packProblems.clear();
    std::vector<std::uint8_t> over(limit + 1, 0);
    auto parsedOver = PackFile::parse(std::move(over), limit, packProblems);
    require(!parsedOver && hasProblem(packProblems, "size limit"),
            "parse accepted an input one byte over the limit");

    auto const exactPath = temp.path / "exact.pack";
    writeBytes(exactPath, limit);
    packProblems.clear();
    auto loadedExact = PackFile::load(exactPath.string(), limit, packProblems);
    require(!loadedExact && !hasProblem(packProblems, "size limit"),
            "load rejected an exact-limit input as oversized");

    auto const overPath = temp.path / "over.pack";
    writeBytes(overPath, limit + 1);
    packProblems.clear();
    auto loadedOver = PackFile::load(overPath.string(), limit, packProblems);
    require(!loadedOver && hasProblem(packProblems, "size limit"),
            "load accepted an input one byte over the limit");

    auto const lowerDir = temp.path / "lower-bound";
    writeConfig(lowerDir, R"({"dimensions":{"max_pack_size_mb":0}})");
    problems = pier::loadConfig(lowerDir.string());
    require(pier::config().maxPackSizeBytes == kBytesPerMiB &&
                hasProblemKey(problems, "conf.clamped"),
            "zero pack limit was not clamped to the one-MiB minimum");

    auto const upperDir = temp.path / "upper-bound";
    writeConfig(upperDir,
                R"({"dimensions":{"max_pack_size_mb":18446744073709551615}})");
    problems = pier::loadConfig(upperDir.string());
    auto const maxMiB = std::min<std::uint64_t>(
        (std::numeric_limits<std::size_t>::max() - 1) / kBytesPerMiB,
        static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()));
    require(pier::config().maxPackSizeBytes == maxMiB * kBytesPerMiB &&
                pier::config().maxPackSizeBytes <
                    std::numeric_limits<std::size_t>::max() &&
                hasProblemKey(problems, "conf.clamped"),
            "oversized pack limit was not safely clamped");

    std::cout << "pack size configuration and boundary checks passed\n";
    return 0;
  } catch (std::exception const &e) {
    std::cerr << "pack size check failed: " << e.what() << '\n';
    return 1;
  }
}
