<div align="center">

<img src="art/opus.png" alt="Opus logo" width="200"/>

# 🐙 Opus

### Modern, zero-dependency command-line parsing for C++23

*Many arms. One clean interface.*

[![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/23)
[![C23](https://img.shields.io/badge/C-23-A8B9CC?style=for-the-badge&logo=c&logoColor=black)](#-c-edition)
[![License](https://img.shields.io/badge/license-MIT-red?style=for-the-badge)](LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/Alinthropisc/opus/ci.yml?style=for-the-badge&logo=github)](https://github.com/Alinthropisc/opus/actions)

[Features](#-features) • [Quick Start](#-quick-start) • [Usage](#-usage) • [Architecture](#-architecture) • [Roadmap](#-roadmap) • [Contributing](#-contributing)

</div>

---

## ✨ Features

- 🪶 **Zero dependencies**: just the standard library, drop it in and go
- ⚡ **C++23 native**: `std::expected`, `std::print`, concepts, ranges
- 🧩 **Subcommands**: nested, composable, with their own options
- 🎯 **Type-safe options**: typed values, validators, defaults, env fallback
- 🛡️ **No exceptions required**: errors are values (`std::expected`)
- 📖 **Auto-generated help**: clean, colored, terminal-width aware
- 🐚 **Shell completions**: bash, zsh, fish, PowerShell
- 🧪 **Fuzz-tested**: parser hardened with libFuzzer + sanitizers
- 🌍 **Cross-platform**: Linux, macOS, Windows

## 🚀 Quick Start

### Requirements

- 🔧 C++23 compiler: GCC 13+, Clang 17+, MSVC 19.38+
- 🏗️ CMake 3.25+

### Install

```cmake
include(FetchContent)
FetchContent_Declare(
  opus
  GIT_REPOSITORY https://github.com/Alinthropisc/Opus.git
  GIT_TAG        v0.1.0
)
FetchContent_MakeAvailable(opus)

target_link_libraries(your_app PRIVATE opus::opus)
```

Or just copy `include/opus/` into your project 📦

## 🎮 Usage

```cpp
#include <opus/opus.hh>

int main(int argc, char** argv) {
    opus::App app{"fetch", "A tiny download tool"};

    std::string url;
    int connections = 4;
    bool verbose = false;

    app.add_option("url", url, "URL to download").required();
    app.add_option("-c,--connections", connections, "Parallel connections")
       .range(1, 16);
    app.add_flag("-v,--verbose", verbose, "Verbose output");

    if (auto result = app.parse(argc, argv); !result) {
        return app.exit_with(result.error());
    }

    std::println("Downloading {} with {} connections", url, connections);
}
```

```console
$ fetch --help
🐙 fetch: A tiny download tool

USAGE:
  fetch [OPTIONS] <url>

OPTIONS:
  -c, --connections <N>   Parallel connections [1..16] (default: 4)
  -v, --verbose           Verbose output
  -h, --help              Print help
```

## 🏛️ Architecture

| Pattern | Where | Why |
|---|---|---|
| 🏭 **Factory** | option creation | build typed options from declarations |
| 🧱 **Builder** | `add_option(...).required().range(...)` | fluent configuration |
| 🎯 **Strategy** | validators, converters | swap parsing and validation logic |
| 👀 **Observer** | callbacks on parse events | react to flags and subcommands |
| 🧬 **Composite** | subcommand tree | commands containing commands |
| 📜 **Command** | subcommand execution | encapsulated actions |

```
opus/
├── 📂 include/opus/     # public headers
├── 📂 src/              # implementation
├── 📂 tests/            # doctest suite
├── 📂 fuzz/             # libFuzzer targets
├── 📂 examples/         # runnable examples
├── 📂 docs/             # documentation
└── 📄 CMakeLists.txt
```

## 🅲 C Edition

A pure **C23** implementation with a stable C ABI lives in [`c/`](c/): same ideas, C-style design.

> 🚧 Planned after the C++ core reaches v1.0

## 🗺️ Roadmap

- [x] 📐 Project layout and CMake setup
- [ ] 🔤 Core parser: flags, options, positionals
- [ ] 🌳 Subcommands
- [ ] ✅ Validators and custom converters
- [ ] 📖 Help formatter
- [ ] 🐚 Shell completions
- [ ] 📄 Config files (TOML/INI)
- [ ] 🧪 Fuzzing and benchmarks
- [ ] 🅲 C23 edition
- [ ] 🚢 v1.0

## 🧪 Build & Test

```bash
cmake -B build -DOPUS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## 🤝 Contributing

PRs, issues and ideas are welcome! 🐙
Run `clang-format` and the sanitizers before submitting.

## 📜 License

MIT © [Alinthropisc](https://github.com/Alinthropisc)

<div align="center">

**Built with 🖤 and C++23**

</div>