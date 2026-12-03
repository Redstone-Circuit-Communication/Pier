/** Uses LeviLamina's unified allocation operators for this process.
 * BDS, LeviLamina and mods link separate CRT heaps, so allocating in one and
 * freeing in another corrupts memory. Event payloads, command output and
 * service replies cross those boundaries. Keep this unreferenced translation
 * unit in an object package so its global operators are linked.
 */

// Must come before the include. This macro is the switch in that header between
// defining the operators and only declaring them.
#define LL_MEMORY_OPERATORS

#include "ll/api/memory/MemoryOperators.h" // IWYU pragma: keep
