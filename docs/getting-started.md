# Getting started with C++ and WebAssembly

For a small mod you can edit while playing, follow the [Lua tutorial](luau.md). The [language comparison](languages.md) explains the tradeoffs.

This guide builds a C++23 class into a WebAssembly module that runs in Perlin.

## 1. Get the headers

The **perlin-sdk** Actions artifact includes ready-to-use headers under `sdk/`. For a source checkout, CMake and the build scripts run the generator automatically with Python 3. If you use a raw include path, first run `python3 codegen/generate.py`.

CMake, pulling the repository in at a tag or commit:

```cmake
include(FetchContent)
FetchContent_Declare(perlin_api GIT_REPOSITORY https://github.com/theperlinproject/perlin-api.git GIT_TAG <commit or tag>)
FetchContent_MakeAvailable(perlin_api)
target_link_libraries(my_plugin PRIVATE perlin::api)
```

`perlin::api` adds `sdk/` to the include path and asks for C++23. Without CMake add `-I<path to this repo>/sdk` and `#include <perlin/perlin.hpp>` (C++) or `#include "perlin.h"` (C). A git submodule works the same way. `./build.sh my_plugin.cpp` (or `build.cmd` on Windows, or `perlin_api_add_plugin` in your own CMake project) turns a plugin into a `.wasm` (see below).

## 2. Write and build a plugin

A plugin is one class. Override what you need; every `onXxx` method named after an event is subscribed for you.

```cpp
#include <perlin/perlin.hpp>

using namespace perlin;

class Hello : public Plugin {
public:
    void registerCommands(Context& ctx) override {

        ctx.command<"here">("prints your block position", [] {
            if (auto p = game::player())
                (void)act::message("you are at {}", BlockPos(game::position(*p)));
        });
    }

    void onEnable(Context& ctx) override {
        ctx.hud<"clock">(this, &Hello::drawClock);
    }

    void onChatReceived(const abi::EventChat& e) {
        if (e.message.contains("creeper"))
            (void)act::toast("someone said creeper");
    }

private:
    void drawClock(ui::Canvas& g) { g.text(4, 4, "hello from a plugin", {.color = Rgba::gold}); }
};
PERLIN_REGISTER(Hello)
```

`build.sh` makes 64-bit WebAssembly (memory64) by default. Build one with Emscripten (<https://emscripten.org>, activate emsdk first):

```
source /path/to/emsdk/emsdk_env.sh
./build.sh my_plugin.cpp
```

`build.sh` compiles with `-std=c++23 -fno-exceptions -fno-rtti -sMEMORY64` as a standalone WASI reactor (no JavaScript) and writes `build/my_plugin.wasm` (the second argument picks another output directory).

32-bit plugins (wasi-sdk) and plain C are covered in [Building plugins](building.md).

64-bit modules run on Windows, Linux, macOS and 64-bit Android. iOS, Xbox, BSD, the web, 32-bit Android and the dedicated server take 32-bit modules only, so pass `--wasm32` for a plugin that should run everywhere. [Speed and platforms](performance.md) has the details. The log says what was loaded: `my_plugin: wasm64 on Wasmtime 48.0.12, api revision 28`.

Next: [Building](building.md) for toolchains and build options, [Plugins and the C++ API](cpp-api.md) for how a plugin is structured, [Manifest and permissions](manifest.md) for the JSON next to the `.wasm`.
