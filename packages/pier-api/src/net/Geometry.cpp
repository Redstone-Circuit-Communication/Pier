/** Geometry.cpp: persistent, mod-owned groups of server drawing primitives. */
#include <array>
#include <cmath>
#include <memory>
#include <unordered_map>
#include <vector>
#include <windows.h>

#include "bsci/GeometryGroup.h"
#include "ll/api/mod/Mod.h"
#include "ll/api/mod/ModManagerRegistry.h"
#include "nlohmann/json.hpp"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/api/bridge.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
using Backend = bsci::GeometryGroup;
using Json = nlohmann::json;

struct Library {
  HMODULE module = nullptr;
  ~Library() {
    if (module)
      FreeLibrary(module);
  }
};
struct Drawings {
  Library library;
  std::unique_ptr<Backend> backend;
  std::unordered_map<uint64_t, std::vector<Backend::GeoId>> groups;
  bool clear(std::vector<Backend::GeoId> &group) {
    std::erase_if(group, [&](auto shape) { return backend->remove(shape); });
    return group.empty();
  }
  ~Drawings() {
    for (auto &[id, group] : groups)
      clear(group);
  }
};
std::unordered_map<HostedMod *, std::unique_ptr<Drawings>> owners;
uint64_t nextGroup = 0;

Drawings *openBackend(HostedMod *owner) {
  auto mod = ll::mod::ModManagerRegistry::getInstance().getMod(
      "BedrockServerClientInterface");
  if (!mod || !mod->isEnabled())
    return nullptr;
  if (auto it = owners.find(owner); it != owners.end())
    return it->second.get();
  auto drawings = std::make_unique<Drawings>();
  if (!GetModuleHandleExW(0, L"BedrockServerClientInterface.dll",
                          &drawings->library.module))
    return nullptr;
  // BSCI exports this C++ factory. Keep the supplying library alive through the
  // virtual destructor.
  auto create =
      reinterpret_cast<decltype(&Backend::createDefault)>(GetProcAddress(
          drawings->library.module,
          "?createDefault@GeometryGroup@bsci@@SA?AV?$unique_ptr@VGeometryGroup@"
          "bsci@@U?$default_delete@VGeometryGroup@bsci@@@std@@@std@@XZ"));
  if (!create || !(drawings->backend = create()))
    return nullptr;
  return owners.emplace(owner, std::move(drawings)).first->second.get();
}

Vec3 point(Json const &j) {
  auto p = j.get<std::array<float, 3>>();
  if (!std::isfinite(p[0]) || !std::isfinite(p[1]) || !std::isfinite(p[2]))
    throw std::invalid_argument("invalid geometry position");
  return {p[0], p[1], p[2]};
}
std::optional<float> sizeOf(Json const &j, char const *key) {
  auto it = j.find(key);
  if (it == j.end() || it->is_null())
    return {};
  auto size = it->get<float>();
  if (!std::isfinite(size) || size <= 0)
    throw std::invalid_argument("invalid geometry size");
  return size;
}
Backend::GeoId draw(Backend &b, int dim, Json const &shape) {
  auto rgba = shape.at("color").get<std::array<unsigned, 4>>();
  for (auto channel : rgba)
    if (channel > 255)
      return {};
  mce::Color color(rgba[0], rgba[1], rgba[2], rgba[3]);
  auto &kind = shape.at("kind");
  auto start = point(shape.at("start"));
  if (kind == "text")
    return b.text(dim, start, shape.at("text").get<std::string>(), color,
                  sizeOf(shape, "scale"));
  auto end = point(shape.at("end"));
  if (kind == "line")
    return b.line(dim, start, end, color, sizeOf(shape, "thickness"));
  if (kind == "box")
    return b.box(dim, AABB(start, end), color, sizeOf(shape, "thickness"));
  if (kind == "arrow")
    return b.arrow(dim, start, end, color, sizeOf(shape, "head_length"),
                   sizeOf(shape, "head_radius"));
  if (kind == "cylinder") {
    auto radius = sizeOf(shape, "radius");
    if (radius && start != end)
      return b.cylinder(dim, start, end, *radius, color,
                        sizeOf(shape, "thickness"));
  }
  return {};
}

uint64_t api_draw_geometry(PierModHandle mod, int32_t dim, PierStr shapes) {
  PIER_API_GUARD_BEGIN
  if (!mod || !shapes.ptr || !shapes.len || !bridge::serverLevelReady())
    return 0;
  auto values = Json::parse(sv(shapes), nullptr, false);
  if (!values.is_array() || values.empty())
    return 0;
  auto *owner = openBackend(asMod(mod));
  if (!owner)
    return 0;
  auto id = ++nextGroup;
  auto &group = owner->groups[id];
  try {
    group.reserve(values.size());
    for (auto const &value : values) {
      auto handle = draw(*owner->backend, dim, value);
      if (!handle.value)
        break;
      group.push_back(handle);
    }
    if (group.size() == values.size())
      return id;
  } catch (...) {
    if (owner->clear(group))
      owner->groups.erase(id);
    throw;
  }
  if (owner->clear(group))
    owner->groups.erase(id);
  return 0;
  PIER_API_GUARD_END_VAL(0)
}

bool api_remove_geometry(PierModHandle mod, uint64_t id) {
  PIER_API_GUARD_BEGIN
  auto it = owners.find(asMod(mod));
  if (it == owners.end())
    return false;
  auto &owner = *it->second;
  auto group = owner.groups.find(id);
  if (group == owner.groups.end())
    return false;
  if (!owner.clear(group->second))
    return false;
  owner.groups.erase(group);
  return true;
  PIER_API_GUARD_END
}
void fill(PierApi &api) {
  api.draw_geometry = &api_draw_geometry;
  api.remove_geometry = &api_remove_geometry;
}
void teardown(HostedMod *owner) { owners.erase(owner); }
[[maybe_unused]] spi::SlotPackReg slots{{"geometry", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{35, "geometry", &teardown}};
} // namespace
} // namespace pier::api_impl
