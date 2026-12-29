# Your first C++ mod

From an empty directory to a DLL the server loads. Everything here is in
`examples/hello-pier-cpp` if you would rather copy it.

## What you need

- A compiler that produces **MSVC-ABI x64**: `cl` from Visual Studio Build Tools, or
  `clang-cl` from LLVM. MinGW and GNU-driver `clang++` do not, and the failure only shows
  up when the server refuses to load the DLL.
- A server with Pier installed and enabled.
- A copy of the repository, for `packages/pier-abi/include/sdk/abi.h`. That one header is
  the entire dependency.

## The layout

```
my-mod/
  manifest.json
  src/Main.cpp
```

## manifest.json

```json
{
    "name": "my-mod",
    "entry": "my_mod.dll",
    "type": "pier",
    "version": "1.0.0",
    "dependencies": [
        { "name": "Pier" }
    ]
}
```

`entry` has to match the DLL your build produces, exactly. `type` is `pier`, which is what
tells LeviLamina to hand the file to Pier rather than load it itself. The dependency on
`pier` is what makes the loader start Pier first; without it your mod may load before the
host exists.

## src/Main.cpp

```cpp
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "sdk/abi.h"

namespace {
    PierApi const* gApi = nullptr;
    PierModHandle gSelf = nullptr;

    // PIER_FLAG_CLIENT if this DLL is meant for the client host.
    constexpr std::uint32_t kModFlags = 0;

    PierStr str(char const* s) { return PierStr{s, std::strlen(s)}; }

    void log(int level, char const* msg) {
        if (gApi != nullptr && gApi->log != nullptr) gApi->log(gSelf, level, str(msg));
    }

    void onHello(void*, PierStr args, PierStr originName, void* ctx,
                 PierStrSink outSuccess, PierStrSink outError) {
        if (outSuccess == nullptr) return;
        (void)args;
        try {
            std::string reply = "hello, ";
            reply.append(originName.ptr, originName.len);
            outSuccess(ctx, PierStr{reply.data(), reply.size()});
        } catch (...) {
            // Nothing may unwind back into the host. Log it and report it to the player.
            log(1, "/hello failed with an exception");
            if (outError != nullptr) outError(ctx, str("/hello failed"));
        }
    }

    bool onEnable(void*) {
        log(3, "my-mod enabled");
        if (!gApi->register_command(gSelf, str("hello"), str("Says hello."),
                                    0, &onHello, nullptr)) {
            log(1, "registering /hello failed; another mod may already own that name");
        }
        return true;
    }

    bool onDisable(void*) { log(3, "my-mod disabled"); return true; }
    bool onUnload(void*)  { log(3, "my-mod unloaded");  return true; }
}

PIER_MAIN_EXPORT bool pier_main_v3(PierApi const* api, PierModHandle self,
                                PierModVTable* out) {
    if (api == nullptr || out == nullptr) return false;
    out->struct_size = sizeof(PierModVTable);
    out->abi_version = PIER_ABI_VERSION;
    out->mod_flags = kModFlags;
    out->layout = PIER_ABI_TABLE_LAYOUT;
    if (api->struct_size < sizeof(PierApi) || api->abi_version != PIER_ABI_VERSION ||
        api->layout != PIER_ABI_LAYOUT || ((api->host_flags ^ out->mod_flags) & PIER_FLAG_CLIENT) != 0 ||
        !api->log || !api->register_command ||
        api->table_layout(sizeof(PierApi)) != PIER_ABI_TABLE_LAYOUT) return false;
    gApi = api;
    gSelf = self;

    out->instance = nullptr;
    out->on_enable = &onEnable;
    out->on_disable = &onDisable;
    out->on_unload = &onUnload;

    log(3, "my-mod loaded");
    return true;
}
```

If command registration fails, the mod logs the failure and still enables without `/hello`.

Note also the `try` in `onHello`. Appending to a `std::string` can throw, and the host calls
`onHello` through a C function pointer, where an exception has no defined way out.
[Exceptions](index.md#exceptions) describes what happens then, and gives the shape to copy into
every callback.

## Build it

Any of these produces the same DLL. Pick the one your project already uses.

**MSVC**, from a Visual Studio Developer Command Prompt:

```
cl /nologo /std:c++20 /EHsc /utf-8 /O2 /LD ^
   /I <pier>\packages\pier-abi\include ^
   src\Main.cpp /Fe:my_mod.dll
```

**clang-cl**, from the same prompt with LLVM's `bin` on `PATH`:

```
clang-cl /std:c++20 /EHsc /utf-8 /O2 /LD ^
   /I <pier>\packages\pier-abi\include ^
   src\Main.cpp /Fe:my_mod.dll
```

**CMake**:

```cmake
cmake_minimum_required(VERSION 3.20)
project(my_mod CXX)
set(CMAKE_CXX_STANDARD 20)
add_library(my_mod SHARED src/Main.cpp)
target_include_directories(my_mod PRIVATE <pier>/packages/pier-abi/include)
set_target_properties(my_mod PROPERTIES OUTPUT_NAME "my_mod" PREFIX "")
```

```
cmake -B build -A x64
cmake --build build --config Release
```

Add `-T ClangCL` to the configure step for clang.

**xmake**:

```lua
target("my-mod")
    set_kind("shared")
    set_languages("c++20")
    add_files("src/*.cpp")
    add_includedirs("<pier>/packages/pier-abi/include")
    set_basename("my_mod")
```

## Install it

```
mods/my-mod/
  manifest.json
  my_mod.dll
```

Start the server. The log should carry these two lines, and `my-mod disabled` and `my-mod unloaded` at
shutdown:

```
[my-mod] my-mod loaded
[my-mod] my-mod enabled
```

Then in game, `/hello`.

## When it does not load

**"does not export pier_main_v3"** — the symbol is named but not exported. Use
`PIER_MAIN_EXPORT` in front of the definition. This is the most common first failure.

**Nothing in the log at all** — check `entry` in manifest.json against the DLL name, and
check that the file is in `mods/<name>/` rather than loose in `mods/`.

**Loads, but an operation has no effect** — check the target, capability package and return value.

## Next

- [The ABI](../guide/abi.md) — the whole contract, which is what you are calling directly.
- [The C++ binding](index.md) — capability checks, strings and error conventions in one page.
