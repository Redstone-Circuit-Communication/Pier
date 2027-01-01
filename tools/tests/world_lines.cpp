/** Standalone checks for the lines mods put into the world. No engine or game
 * required. */
#include "../../packages/pier-client/src/world_lines_core.h"

#include <array>
#include <cassert>
#include <cstdio>
#include <random>

using namespace pier::lines;

constexpr float kWide = 1920, kHigh = 1080;

View look(float yaw, float pitch) {
  float const sy = std::sin(yaw), cy = std::cos(yaw), sp = std::sin(pitch),
              cp = std::cos(pitch);
  float const half = std::tan(35 * 3.14159265f / 180);
  return {{cy, 0, -sy},         {sy * sp, cp, cy * sp}, {sy * cp, -sp, cy * cp},
          half * kWide / kHigh, half,                   kHigh};
}
/** Where a point is in the picture, in pixels, and how deep. */
std::array<double, 3> picture(View const &v, Point p) {
  double const z = dot(p, v.forward);
  return {(1 + dot(p, v.right) / (z * v.half_w)) * kWide / 2,
          (1 - dot(p, v.up) / (z * v.half_h)) * kHigh / 2, z};
}
double apart(std::array<double, 3> a, std::array<double, 3> b) {
  return std::hypot(a[0] - b[0], a[1] - b[1]);
}
/** How far p is from the line through a and b, in the picture. */
double off(std::array<double, 3> p, std::array<double, 3> a,
           std::array<double, 3> b) {
  double const dx = b[0] - a[0], dy = b[1] - a[1];
  return std::abs(dx * (a[1] - p[1]) - dy * (a[0] - p[0])) / std::hypot(dx, dy);
}

void cutting() {
  View const v = look(0, 0);
  assert(!cut(v, {0, 0, -1}, {1, 1, -9}));   // behind
  assert(!cut(v, {50, 0, 1}, {50, 9, 1}));   // beside
  auto const through = cut(v, {0, -1, -5}, {0, -1, 40}); // under the feet
  assert(through && through->first.z >= .049f && through->second.z == 40);
  auto const all = cut(v, {-1, 0, 5}, {1, 0, 5});
  assert(all && all->first.x == -1 && all->second.x == 1);
}

/** Moving a point towards the eye must not move it in the picture. */
void places() {
  std::mt19937 random(7);
  std::uniform_real_distribution<float> at(-60, 60), turn(-3.1f, 3.1f),
      tilt(-1.5f, 1.5f);
  double worst = 0, thinnest = 99, widest = 0;
  int lines = 0;
  for (int i = 0; i < 20000; ++i) {
    View const v = look(turn(random), tilt(random));
    auto const seen = cut(v, {at(random), at(random), at(random)},
                          {at(random), at(random), at(random)});
    if (!seen)
      continue;
    auto const [a, b] = *seen;
    auto const pa = picture(v, a), pb = picture(v, b);
    for (auto place : {&inSight, &throughBlocks}) {
      Vertices thin;
      thin.add(v, a, b, 1, place);
      assert(thin.thin.size() == 2 && thin.wide.empty());
      worst = std::max({worst, apart(picture(v, thin.thin[0]), pa),
                        apart(picture(v, thin.thin[1]), pb)});
      if (apart(pa, pb) < 20)
        continue;
      ++lines;
      Vertices wide;
      wide.add(v, a, b, 4, place);
      assert(wide.wide.size() == 8 && wide.thin.empty());
      // Two edges, each half the width from the line, at both ends
      for (int k = 0; k < 4; ++k) {
        double const d = off(picture(v, wide.wide[k]), pa, pb);
        thinnest = std::min(thinnest, d);
        widest = std::max(widest, d);
      }
    }
  }
  std::printf("%d lines: moved by at most %.4f px, half of 4 px is %.2f to "
              "%.2f\n",
              lines, worst, thinnest, widest);
  assert(lines > 5000 && worst < .01 && thinnest > 1.95 && widest < 2.05);
}

/** On a wall the line wins, by little; behind one only the hidden part shows. */
void depths() {
  View const v = look(0, 0);
  for (float far : {1.f, 8.f, 64.f, 300.f}) {
    Point const p{far * .3f, 0, far};
    float const wall = dot(p, v.forward);
    float const line = dot(p * inSight(p), v.forward);
    assert(line < wall && line > wall * .99f);
    assert(dot(p * throughBlocks(p), v.forward) < 1.3f);
    assert(dot(p * throughBlocks(p), v.forward) > .1f);
  }
  // Of two hidden lines the nearer one stays in front
  Point const near{0, 0, 5}, far{0, 0, 50};
  assert(length(near * throughBlocks(near)) < length(far * throughBlocks(far)));
}

void ends() {
  View const v = look(0, 0);
  Vertices out;
  out.add(v, {0, 0, 2}, {0, 0, 9}, 4, &inSight); // straight away from the eye
  assert(out.wide.empty() && out.thin.size() == 2);
  for (Point p : out.thin)
    assert(std::isfinite(p.x + p.y + p.z));
}

/** A thickness looks alike on every screen. */
void screens() {
  View v = look(0, 0);
  auto share = [&](float width) { // of the height of the picture
    Vertices out;
    out.add(v, {-1, 0, 5}, {1, 0, 5}, width, &inSight);
    if (out.wide.empty())
      return 0.f;
    float const across = (out.wide[0] - out.wide[3]).y / out.wide[0].z;
    return std::abs(across) / (2 * v.half_h);
  };
  assert(share(1) == 0 && std::abs(share(3) * 1080 - 3) < .01f);
  v.high = 2160;
  assert(std::abs(share(1) * 1080 - 1) < .01f);
  assert(std::abs(share(3) * 1080 - 3) < .01f);
  v.high = 720; // never thinner than asked for on a small one
  assert(share(1) == 0 && std::abs(share(3) * 720 - 3) < .01f);
}

int main() {
  cutting();
  screens();
  places();
  depths();
  ends();
  std::puts("world lines: ok");
}
