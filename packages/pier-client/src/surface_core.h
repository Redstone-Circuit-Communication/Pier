/** surface_core.h: pixel ownership and pointer coordinates, independent of the
 * game. */
#pragma once

#include "sdk/abi.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <vector>

namespace pier::surface {
inline bool valid(PierSurfaceLayout const &r) {
  return std::isfinite(r.x) && std::isfinite(r.y) && r.width > 0 &&
         r.height > 0 && std::isfinite(r.x + r.width) &&
         std::isfinite(r.y + r.height) &&
         !(r.flags & ~(PIER_SURFACE_VISIBLE | PIER_SURFACE_INTERACTIVE));
}

struct Frame {
  uint32_t width{}, height{};
  uint64_t id{};
  std::vector<uint8_t> rgba;

  bool copy(PierSurfaceImage const &src) {
    if (!src.pixels || !src.width || !src.height || src.width > 4096 ||
        src.height > 4096 || src.format > PIER_SURFACE_BGRA8_PREMULTIPLIED)
      return false;
    size_t row = src.width * 4;
    if (src.stride < row || src.length < row ||
        src.height - 1 > (src.length - row) / src.stride)
      return false;
    width = src.width;
    height = src.height;
    id = src.frame_id;
    if (src.stride == row && src.format == PIER_SURFACE_RGBA8) {
      rgba.assign(src.pixels, src.pixels + height * row);
      return true;
    }
    rgba.resize(height * row);
    for (size_t y = 0; y < height; ++y) {
      auto *dst = rgba.data() + y * row;
      std::memcpy(dst, src.pixels + y * src.stride, row);
      if (src.format == PIER_SURFACE_RGBA8)
        continue;
      for (size_t x = 0; x < row; x += 4) {
        std::swap(dst[x], dst[x + 2]);
        if (src.format == PIER_SURFACE_BGRA8_PREMULTIPLIED) {
          int a = dst[x + 3];
          for (size_t c = x; c < x + 3; ++c)
            dst[c] = a ? static_cast<uint8_t>(
                             std::min(255, (dst[c] * 255 + a / 2) / a))
                       : 0;
        }
      }
    }
    return true;
  }
};

/** Input follows the last draw, never a frame still waiting to be uploaded. */
struct Display {
  PierSurfaceLayout rect{};
  float scale{};
  uint32_t width{}, height{};
  uint64_t frame{};

  PierSurfaceEvent map(float x, float y) const {
    return {frame,
            (x / scale - rect.x) * width / rect.width,
            (y / scale - rect.y) * height / rect.height,
            0,
            0,
            0};
  }
  bool contains(PierSurfaceEvent const &e) const {
    return e.x >= 0 && e.x < width && e.y >= 0 && e.y < height;
  }
};

/** Where the pointer is, in pixels. Only motion tells. The game gives a button
 * the position it was last told and the wheel none, and over a surface it is
 * told a wrong one on purpose. */
struct Pointer {
  float x = 0, y = 0;
  bool moved = false; // Since the cursor became free

  void move(float toX, float toY) {
    x = toX;
    y = toY;
    moved = true;
  }
  /** The best there is until the first motion. */
  void guess(float atX, float atY) {
    if (moved)
      return;
    x = atX;
    y = atY;
  }
};

class Events {
  std::deque<PierSurfaceEvent> queue;

public:
  // On overflow, invalidate all button state instead of silently losing an UP.
  bool push(PierSurfaceEvent e) {
    if (!queue.empty() && e.kind == PIER_SURFACE_MOVE &&
        queue.back().kind == PIER_SURFACE_MOVE) {
      queue.back() = e;
      return true;
    }
    if (queue.size() >= 256) {
      queue.clear();
      queue.push_back({e.frame_id, e.x, e.y, PIER_SURFACE_CANCEL, 0, 0});
      return false;
    }
    queue.push_back(e);
    return true;
  }
  bool pop(PierSurfaceEvent &out) {
    if (queue.empty())
      return false;
    out = queue.front();
    queue.pop_front();
    return true;
  }
};
} // namespace pier::surface
