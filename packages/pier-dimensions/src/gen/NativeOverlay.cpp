/** Native decoration completes first. The overlay never runs for a vanilla
 * dimension. */
#include "ll/api/memory/Hook.h"
#include "mc/world/level/chunk/ChunkViewSource.h"
#include "mc/world/level/levelgen/v1/NetherGenerator.h"
#include "mc/world/level/levelgen/v1/OverworldGenerator.h"
#include "mc/world/level/levelgen/v1/TheEndGenerator.h"
#include "pier/dimensions/gen/supplied_generator.h"
#include "pier/dimensions/spec/spec_dimension.h"

namespace pier::dimensions {
namespace {
bool afterDecoration(ChunkViewSource &view) {
  auto *dim = view.mDimension;
  if (!dim || dim->getDimensionId().mValue <= 2)
    return true;
  // No RTTI downcast across a DLL boundary: only ids explicitly registered for
  // this stage apply.
  return !needsNativeOverlay(dim->getDimensionId().mValue) ||
         applyNativeOverlay(view);
}
LL_TYPE_INSTANCE_HOOK(OverworldPass, ll::memory::HookPriority::Normal,
                      OverworldGenerator,
                      &OverworldGenerator::$decorationPostProcessChunk, bool,
                      ChunkViewSource &view) {
  return origin(view) && afterDecoration(view);
}
LL_TYPE_INSTANCE_HOOK(NetherPass, ll::memory::HookPriority::Normal,
                      NetherGenerator,
                      &NetherGenerator::$decorationPostProcessChunk, bool,
                      ChunkViewSource &view) {
  return origin(view) && afterDecoration(view);
}
LL_TYPE_INSTANCE_HOOK(EndPass, ll::memory::HookPriority::Normal,
                      TheEndGenerator,
                      &TheEndGenerator::$decorationPostProcessChunk, bool,
                      ChunkViewSource &view) {
  return origin(view) && afterDecoration(view);
}
bool overworld, nether, end;
} // namespace
bool enableOverlayHook(GeneratorType generator) {
  switch (generator) {
  case GeneratorType::Overworld:
    return overworld || (overworld = OverworldPass::hook() == 0);
  case GeneratorType::Nether:
    return nether || (nether = NetherPass::hook() == 0);
  case GeneratorType::TheEnd:
    return end || (end = EndPass::hook() == 0);
  default:
    return false;
  }
}
void removeOverlayHooks() {
  if (overworld)
    OverworldPass::unhook();
  if (nether)
    NetherPass::unhook();
  if (end)
    EndPass::unhook();
  overworld = nether = end = false;
}
} // namespace pier::dimensions
