/** world_lines_core.h: where the lines of WorldLines.cpp go, independent of the
 * game. Everything is relative to the camera. */
#pragma once

#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>
#include <vector>

namespace pier::lines {
struct Point {
  float x, y, z;
};
inline Point operator+(Point a, Point b) {
  return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline Point operator-(Point a, Point b) {
  return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline Point operator*(Point a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float dot(Point a, Point b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline Point cross(Point a, Point b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float length(Point a) { return std::sqrt(dot(a, a)); }

/** The camera of one frame. The picture is `high` pixels high and reaches
 * `half_w` and `half_h` from its middle at depth 1. */
struct View {
  Point right, up, forward;
  float half_w, half_h, high;

  /** How many pixels a thickness of 1 is. */
  float scale() const { return std::max(1.f, high / 1080); }
  /** How large a pixel is at depth 1. */
  float pixel() const { return 2 * half_h / high; }
};

/** The part of a line inside the picture, or a little outside of it. Points
 * behind the camera would turn a thick line inside out. */
inline std::optional<std::pair<Point, Point>> cut(View const &view, Point a,
                                                  Point b) {
  constexpr float margin = 1.2f, nearest = .05f;
  float from = 0, to = 1;
  auto keep = [&](float p, float q) { // the side where the value is positive
    if (p < 0 && q < 0)
      return false;
    if (p < 0)
      from = std::max(from, p / (p - q));
    else if (q < 0)
      to = std::min(to, p / (p - q));
    return from <= to;
  };
  float const za = dot(a, view.forward), zb = dot(b, view.forward);
  if (!keep(za - nearest, zb - nearest))
    return std::nullopt;
  for (auto [axis, half] : {std::pair{view.right, view.half_w * margin},
                            std::pair{view.up, view.half_h * margin}}) {
    float const pa = dot(a, axis), pb = dot(b, axis);
    if (!keep(za * half - pa, zb * half - pb) ||
        !keep(za * half + pa, zb * half + pb))
      return std::nullopt;
  }
  return std::pair{a + (b - a) * from, a + (b - a) * to};
}

/** A line on the face of a block has the depth of that face and breaks up
 * against it. Moved towards the eye along its own ray, a point keeps its place
 * in the picture and wins. */
inline float inSight(Point) { return .994f; }
/** No material of the game's draws without asking for the depth, so what blocks
 * hide goes right in front of the eye instead, still in order of distance. */
inline float throughBlocks(Point p) {
  float const d = std::max(length(p), 1e-3f);
  return (.3f + d * .003f) / d;
}

/** Vertices for one frame: pairs for the thinnest lines, which the game draws
 * one pixel wide, and fours, wound both ways, for the wider ones, which are
 * strips turned to the camera. */
struct Vertices {
  std::vector<Point> thin, wide;

  void add(View const &view, Point a, Point b, float width,
           float (*place)(Point)) {
    // Across the line in the picture: what the plane through the line and the
    // eye faces, without the part along the view
    Point const plane = cross(a, b);
    Point const side = view.right * dot(plane, view.right) +
                       view.up * dot(plane, view.up);
    float const size = length(side);
    float const pixels = width * view.scale();
    // Between one and two pixels a strip would flicker as it moves. Seen from
    // its end a line is a dot, and has no sides.
    if (pixels < 1.5f || !(size > 1e-4f)) {
      thin.insert(thin.end(), {a * place(a), b * place(b)});
      return;
    }
    Point const along = (b - a) * (1 / std::max(length(b - a), 1e-6f));
    float const half = pixels / 2 * view.pixel();
    float const ha = half * dot(a, view.forward),
                hb = half * dot(b, view.forward);
    // Longer by half its width, so the corners of a box close
    a = a - along * ha;
    b = b + along * hb;
    Point const sa = side * (ha / size), sb = side * (hb / size);
    float const ka = place(a), kb = place(b);
    Point const strip[]{(a + sa) * ka, (b + sb) * kb, (b - sb) * kb,
                        (a - sa) * ka};
    wide.insert(wide.end(), std::begin(strip), std::end(strip));
    wide.insert(wide.end(), std::rbegin(strip), std::rend(strip));
  }
};
} // namespace pier::lines
