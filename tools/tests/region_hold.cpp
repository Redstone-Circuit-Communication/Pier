/** Standalone region hold tests. No SDK or game needed. */
#include "../../packages/pier-api/src/world/RegionHold.h"

#include <cassert>
#include <iostream>
#include <thread>
using namespace pier::updates;

int main() {
  int server, client, mod, other, circuit, elsewhere;
  WorldKey world{&server, 0};
  Holds holds;
  assert(!holds.active() && !holds.covers(world, 0, 0, 0));

  // Across the chunk border at zero, where a rounding slip would show.
  Box box{{-3, 60, 14}, {2, 64, 17}};
  auto const freeze =
      holds.add({&mod, world, &circuit, box, HoldKind::Freeze});
  assert(freeze && holds.active());
  assert(holds.at(world, -3, 60, 14) == HoldKind::Freeze);
  assert(holds.at(world, 2, 64, 17) == HoldKind::Freeze);
  for (auto [x, y, z] : {std::array{-4, 60, 14}, {3, 60, 14}, {0, 59, 14},
                         {0, 65, 14}, {0, 60, 13}, {0, 60, 18}})
    assert(!holds.covers(world, x, y, z));
  assert(!holds.covers({&client, 0}, 0, 62, 15));
  assert(!holds.covers({&server, 1}, 0, 62, 15));

  assert(holds.inChunk(world, {-1, 0}) && holds.inChunk(world, {0, 1}));
  assert(!holds.inChunk(world, {1, 0}) && !holds.inChunk(world, {0, -1}));
  assert(holds.circuitChunks(&circuit).size() == 4);
  assert(holds.circuitChunks(&elsewhere).empty());
  assert(!holds.circuit(nullptr, 0, 62, 15));
  assert(holds.circuit(&circuit, 0, 62, 15) == HoldKind::Freeze);

  assert(holds.meets(world, {{2, 64, 17}, {9, 99, 99}}));
  assert(!holds.meets(world, {{3, 60, 14}, {9, 99, 99}}));
  assert(!holds.meets({&client, 0}, box));

  // Where both reach, the placement's rule counts. It ends on its own.
  Box inner{{0, 60, 15}, {0, 60, 15}};
  auto const placed =
      holds.add({&other, world, &circuit, inner, HoldKind::Placement});
  assert(placed != freeze);
  assert(holds.at(world, 0, 60, 15) == HoldKind::Placement);
  assert(holds.at(world, 1, 60, 15) == HoldKind::Freeze);
  assert(holds.circuitChunks(&circuit).size() == 4);
  assert(holds.has(placed) && holds.has(freeze));
  assert(!holds.remove(&mod, placed) && holds.remove(&other, placed));
  assert(!holds.has(placed));
  assert(!holds.remove(&other, placed));
  assert(holds.at(world, 0, 60, 15) == HoldKind::Freeze);

  // One asked to end goes with the tick that is on its beat, or the one after.
  auto const calm = holds.add({&other, world, &circuit, inner,
                               HoldKind::Freeze, 1});
  auto beat = [](int now) {
    return [=](Hold const &h) { return h.phase == now; };
  };
  holds.letGo(beat(1));
  assert(holds.has(calm));
  assert(!holds.end(&mod, calm) && holds.end(&other, calm));
  assert(!holds.end(&other, calm) && holds.has(calm));
  holds.letGo(beat(2));
  assert(holds.has(calm));
  holds.letGo(beat(1));
  assert(!holds.has(calm) && holds.has(freeze));

  // A mod takes only its own holds along.
  holds.release(&other);
  assert(holds.active());
  holds.release(&mod);
  assert(!holds.active() && !holds.covers(world, 0, 62, 15));

  // Both levels of a client host ask while the server changes the list.
  std::atomic<bool> done{};
  std::thread reader([&] {
    while (!done)
      holds.covers(world, 0, 62, 15);
  });
  for (int i = 0; i < 20000; ++i)
    holds.remove(&mod, holds.add({&mod, world, &circuit, box,
                                  i % 2 ? HoldKind::Freeze
                                        : HoldKind::Placement}));
  done = true;
  reader.join();
  holds.add({&mod, world, &circuit, box, HoldKind::Freeze});
  holds.clear();
  assert(!holds.active());
  std::cout << "PASS: corners, chunk borders, levels, circuits, strictest "
               "rule, beats, owners, concurrent reads\n";
}
