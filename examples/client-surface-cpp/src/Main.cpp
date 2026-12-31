/** A client mod with no game headers. The host draws a single image; this
 * mod alone knows which parts of that image are buttons. */
#include "sdk/abi.h"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <thread>

namespace {
PierApi const *api;
PierModHandle self;
uint64_t surface, frame;
std::jthread worker;
constexpr PierSurfaceLayout layout{
    12, 12, 128, 60, 0, PIER_SURFACE_VISIBLE | PIER_SURFACE_INTERACTIVE};
int count, pressed;
bool reported;
constexpr int width = 256, height = 120;
uint8_t pixels[height][width][4];

void log(char const *message) {
  api->log(self, 3, {message, std::strlen(message)});
}

void box(int x, int y, int w, int h, uint32_t rgb) {
  for (int i = y; i < y + h; ++i)
    for (int j = x; j < x + w; ++j) {
      auto &p = pixels[i][j];
      p[0] = uint8_t(rgb >> 16);
      p[1] = uint8_t(rgb >> 8);
      p[2] = uint8_t(rgb);
      p[3] = 255;
    }
}

// Three columns by five rows, most significant pixel first.
void text(int x, int y, int size, char const *word, uint32_t color) {
  constexpr char letters[] = "0123456789PIERTAX ";
  constexpr unsigned glyphs[] = {075557, 026227, 071747, 071717, 055711, 074717,
                                 074757, 071111, 075757, 075717, 075744, 072227,
                                 074647, 075765, 072222, 025755, 055255, 0};
  for (; *word; ++word, x += 4 * size) {
    auto bits = glyphs[std::strchr(letters, *word) - letters];
    for (int i = 0; i < 15; ++i)
      if (bits & (1 << (14 - i)))
        box(x + i % 3 * size, y + i / 3 * size, size, size, color);
  }
}

bool paint() {
  constexpr uint32_t ink = 0x102036;
  uint32_t accent = count % 2 ? 0xffb464 : 0x67ebd3;
  box(0, 0, width, height, ink);
  box(0, 0, 4, height, accent);
  box(12, 12, 92, 96, count % 2 ? 0x974869 : 0x235381);
  for (int y = -16; y < 16; y += 2)
    for (int x = -16; x < 16; x += 2)
      if (x * x + y * y < 256)
        box(72 + x, 42 + y, 2, 2, accent);
  for (int x = 0; x < 92; x += 4) {
    int hill = 66 - (x < 32 ? x : 64 - x);
    box(12 + x, hill, 4, 96 - hill, 0x18324f);
    box(12 + x, 76, 4, 32, count % 2 ? 0xd77168 : 0x278fa0);
  }
  box(52, 80, 36, 4, accent);
  box(60, 90, 20, 3, accent);
  box(12, 74, 48, 6, ink);
  for (int x : {16, 32, 48})
    box(x, 80, 4, 20, ink);
  text(120, 20, 6, "PIER", 0xf5f6ee);
  text(232, 10, 3, "X", 0xa9bace);
  box(116, 64, 128, 44, accent);
  char label[] = "TAP 00";
  label[4] += count / 10;
  label[5] += count % 10;
  text(134, 76, 4, label, ink);
  PierSurfaceImage image{
      &pixels[0][0][0], sizeof pixels,      sizeof pixels[0], width,
      height,           PIER_SURFACE_RGBA8, ++frame};
  return api->client_surface_present(self, surface, &image);
}

int hit(float x, float y) {
  if (x >= 116 && x < 244 && y >= 64 && y < 108)
    return 1;
  if (x >= 220 && x < width && y >= 0 && y < 36)
    return 2;
  return 0;
}

void closeImage() {
  if (surface)
    api->client_surface_destroy(self, surface);
  surface = 0;
  pressed = 0;
}

bool poll() {
  char message[160];
  float w, h, scale;
  if (!reported &&
      api->client_surface_get_metrics(self, surface, &w, &h, &scale)) {
    std::snprintf(message, sizeof message,
                  "Surface view %.1f x %.1f, scale %.2f", w, h, scale);
    log(message);
    reported = true;
  }
  PierSurfaceEvent event{};
  while (api->client_surface_poll_event(self, surface, &event)) {
    if (event.kind == PIER_SURFACE_CANCEL)
      pressed = 0;
    if (event.button != 1)
      continue;
    int button = hit(event.x, event.y);
    std::snprintf(message, sizeof message,
                  "Surface frame %llu %s (%.1f, %.1f) hit %d", event.frame_id,
                  event.kind == PIER_SURFACE_DOWN ? "down" : "up", event.x,
                  event.y, button);
    log(message);
    if (event.kind == PIER_SURFACE_DOWN) {
      pressed = button;
      continue;
    }
    if (pressed == button && button == 2) {
      auto hidden = layout;
      hidden.flags = 0;
      if (api->client_surface_set_layout(self, surface, &hidden))
        log("Surface hidden");
      return false;
    }
    if (pressed == button && button == 1) {
      count = (count + 1) % 100;
      if (!paint())
        log("Surface present failed");
    }
    pressed = 0;
  }
  return true;
}

bool enable(void *) {
  count = 0;
  reported = false;
  surface = api->client_surface_create(self, {"start_screen", 12}, &layout);
  if (surface && paint()) {
    // Client tick tasks require a world. This image works before joining one.
    try {
      worker = std::jthread([](std::stop_token stop) {
        while (!stop.stop_requested() && poll())
          std::this_thread::sleep_for(std::chrono::milliseconds(16));
      });
      log("Surface submitted");
      return true;
    } catch (...) {
      log("Surface worker failed to start");
    }
  }
  closeImage();
  return false;
}

bool disable(void *) {
  if (worker.joinable()) {
    worker.request_stop();
    worker.join();
  }
  closeImage();
  return true;
}
} // namespace

PIER_MAIN_EXPORT bool pier_main_v3(PierApi const *host, PierModHandle mod,
                                   PierModVTable *out) {
  if (!host || !out || host->struct_size < sizeof(PierApi) ||
      host->abi_version != PIER_ABI_VERSION ||
      !(host->host_flags & PIER_FLAG_CLIENT) ||
      host->layout != PIER_ABI_LAYOUT || !host->table_layout ||
      host->table_layout(sizeof(PierApi)) != PIER_ABI_TABLE_LAYOUT)
    return false;
  api = host;
  self = mod;
  out->struct_size = sizeof(PierModVTable);
  out->abi_version = PIER_ABI_VERSION;
  out->mod_flags = PIER_FLAG_CLIENT;
  out->layout = PIER_ABI_TABLE_LAYOUT;
  out->instance = nullptr;
  out->on_enable = enable;
  out->on_disable = disable;
  out->on_unload = disable;
  return true;
}
