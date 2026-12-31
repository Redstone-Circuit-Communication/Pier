/** Standalone checks for the client image contract. No engine or game required.
 */
#include "../../packages/pier-client/src/surface_core.h"

#include <cassert>
#include <limits>

using namespace pier::surface;

void pixels() {
  uint8_t data[]{32, 64, 128, 128, 99, 99, 99, 99, 1, 2, 3, 0};
  PierSurfaceImage image{data, sizeof data, 8, 1, 2, PIER_SURFACE_BGRA8, 47};
  Frame frame;
  assert(frame.copy(image));
  assert(frame.width == 1 && frame.height == 2 && frame.id == 47);
  assert(frame.rgba == std::vector<uint8_t>({128, 64, 32, 128, 3, 2, 1, 0}));
  image.format = PIER_SURFACE_BGRA8_PREMULTIPLIED;
  assert(frame.copy(image));
  assert(frame.rgba == std::vector<uint8_t>({255, 128, 64, 128, 0, 0, 0, 0}));
  image.format = PIER_SURFACE_RGBA8;
  assert(frame.copy(image));
  assert(frame.rgba == std::vector<uint8_t>({32, 64, 128, 128, 1, 2, 3, 0}));
  image.stride = 4;
  assert(frame.copy(image));
  data[0] = 0;
  assert(frame.rgba.front() == 32 && frame.rgba.back() == 99);

  image.length = 7;
  assert(!frame.copy(image));
  image.length = sizeof data;
  image.stride = SIZE_MAX;
  assert(!frame.copy(image));
  image.stride = 3;
  assert(!frame.copy(image));
  image.stride = 4;
  image.format = 100;
  assert(!frame.copy(image));
  image.format = PIER_SURFACE_RGBA8;
  image.height = 0;
  assert(!frame.copy(image));
  image.height = 4097;
  image.length = SIZE_MAX;
  assert(!frame.copy(image));
  image.height = 1;
  image.pixels = nullptr;
  assert(!frame.copy(image));
}

void geometry() {
  Display d{{12, 12, 128, 60, -1, PIER_SURFACE_VISIBLE}, 2, 256, 120, 47};
  assert(valid(d.rect));
  auto click = d.map(204, 110);
  assert(click.x == 180 && click.y == 86 && click.frame_id == 47);
  assert(d.contains(d.map(24, 24)));
  assert(!d.contains(d.map(23, 24)));
  assert(!d.contains(d.map(280, 110)));
  assert(!d.contains(d.map(204, 144)));
  d.scale = 3;
  d.width = 512;
  click = d.map(306, 165);
  assert(click.x == 360 && click.y == 86);
  d.rect.width = 0;
  assert(!valid(d.rect));
  d.rect.width = 128;
  d.rect.flags = 128;
  assert(!valid(d.rect));
  d.rect.flags = 0;
  d.rect.x = std::numeric_limits<float>::quiet_NaN();
  assert(!valid(d.rect));
  d.rect.x = 12;
  d.rect.height = std::numeric_limits<float>::infinity();
  assert(!valid(d.rect));
}

void input() {
  Events q;
  PierSurfaceEvent e{};
  assert(!q.pop(e));
  assert(q.push({1, 4, 4, PIER_SURFACE_MOVE, 0, 0}));
  assert(q.push({2, 7, 3, PIER_SURFACE_MOVE, 0, 0}));
  assert(q.push({2, 7, 3, PIER_SURFACE_DOWN, 1, 0}));
  assert(q.push({2, 7, 3, PIER_SURFACE_UP, 1, 0}));
  assert(q.pop(e) && e.kind == PIER_SURFACE_MOVE && e.frame_id == 2 &&
         e.x == 7);
  assert(q.pop(e) && e.kind == PIER_SURFACE_DOWN);
  assert(q.pop(e) && e.kind == PIER_SURFACE_UP);
  assert(!q.pop(e));
  for (int i = 0; i < 256; ++i)
    assert(q.push({3, 0, 0, PIER_SURFACE_WHEEL, 0, -1}));
  assert(!q.push({3, 0, 0, PIER_SURFACE_UP, 1, 0}));
  assert(q.pop(e) && e.kind == PIER_SURFACE_CANCEL);
  assert(!q.pop(e));
}

void pointer() {
  Pointer p;
  p.guess(960, 540);
  assert(p.x == 960 && p.y == 540);
  p.move(60, 30);
  // What the game says from then on is what it was told to believe.
  p.guess(-1, -1);
  assert(p.x == 60 && p.y == 30);
  p.moved = false;
  p.guess(400, 300);
  assert(p.x == 400 && p.y == 300);
}

int main() {
  pixels();
  geometry();
  input();
  pointer();
}
