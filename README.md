# battery-pilot
Battery Manager Firmware Validation Platform

# work to be done -> my 2027 all year project 
# to learn more about embedded systems, firmware validation, low level programming, hardware-software testing

## Toolchain

Installed on macOS (Apple Silicon) via Homebrew, plus the Xcode Command Line Tools compiler:

| Tool | Version | Purpose |
| --- | --- | --- |
| Apple Clang (`/usr/bin/c++`) | 21.0.0 | C/C++ compiler (Xcode Command Line Tools) |
| CMake | 4.5.1 | Build system generator |
| Ninja | 1.13.2 | Fast build backend used by CMake |
| LLVM (provides `clangd`) | 23.1.7 | Language server for editor autocomplete and diagnostics |

To install them:

```sh
xcode-select --install
brew install cmake ninja llvm
```

## `hello/`: toolchain sanity check

A minimal C++20 project that checks the compiler, CMake, Ninja and clangd all work together.

```
hello/
├── CMakeLists.txt         # C++20, warnings on, exports compile_commands.json
├── src/main.cpp           # deliberately reads a vector out of bounds
├── build/                 # generated build output (not source)
└── compile_commands.json  # symlink to build/compile_commands.json, for clangd
```

`src/main.cpp` reads `v[5]` from a 3-element vector on purpose. That is undefined behaviour, so the printed value (often `Value: 0`) is garbage. It is there to practise catching bugs with sanitizers and debuggers.

### Build and run

From the repo root:

```sh
cd hello
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/hello
ln -sf build/compile_commands.json .
```

The last command only needs to be run once. It lets clangd find the compile flags.

> Don't paste commands with trailing `# comments` into zsh. By default zsh passes them to the command as arguments. Either remove the comments or add `setopt interactive_comments` to `~/.zshrc`.

### Catch the out-of-bounds bug with AddressSanitizer

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address"
cmake --build build
./build/hello
```

ASan stops the program and reports a `container-overflow` / `heap-buffer-overflow` error instead of printing a garbage value.
