<div align="center">
  <img src="https://img.shields.io/badge/license-Apache_2.0-darkblue.svg" alt="License"/>
  <img src="https://img.shields.io/badge/standard-C%2B%2B20-darkred.svg" alt="C++ Standard"/>
  <img src="https://img.shields.io/badge/compiler-Clang_21+-darkgreen.svg" alt="Compiler"/>
  <img src="https://img.shields.io/badge/platforms-Linux | Windows | macOS | WASM-darkslateblue.svg" alt="Platforms"/>

  <p style="padding-top: 0.2rem;">
    <b>iamath: 3D Math Library for C++</b>
  </p>
</div>

Vectors, quaternions, matrices and cameras for 3D graphics, in C++20 and with the memory layout of GLM. It is built on [Auxid](https://github.com/auxid-org/libauxid), and all of it passes the Strict profile of [Auxid's validator](https://github.com/auxid-org/auxid-cli).

## Use of AI in iamath

iamath is built on [Auxid](https://github.com/auxid-org/libauxid), IASoft's effort to build a platform that lets AI agents write safer and more stable code. **Human engineers make the design and architectural decisions and direct the agents that write the actual code.** As our [AI-Human Map](AI-Human-Map.md) shows, **all of iamath was written this way: by agents, led by IASoft engineers.**

We're watching with curiosity how AI is shaping our industry. It's already a core part of software engineering, and we seem to be heading towards a future where agents write most production code.

## Status

This is the first version, without a stable API, so pin a commit. Its results are compared with GLM's on random values.

## Quick start

### Linking

iamath has three interfaces. Which one you use depends on your compiler:

| Your compiler | Interface | Link with |
| --- | --- | --- |
| Clang 21 or newer (22 on Windows), with C++20 or newer | C++ modules: `import iamath;` | `iamath` |
| Any other C++ compiler, with C++17 or newer | [iamath.hpp](include/iamath/iamath.hpp), a header-only wrapper in standard C++ | `iamath::iamath` |
| Any C compiler, with C99 or newer | [iamath.h](include/iamath/iamath.h), a plain C header | `iamath::iamath` |

The modules are the first choice, because [Auxid's validator](https://github.com/auxid-org/auxid-cli) can check the code that uses them. Clang builds them together with your program, so both need the same C++ standard.

The two headers use iamath as a shared library with a C API, so your compiler and C++ standard don't have to match the ones it was built with. Building that library still takes Clang. The C++ wrapper has the names and classes of the modules, and CI tests it with GCC and Microsoft's `cl`. Use either the modules or the wrapper in one file, not both. [C and other compilers](#c-and-other-compilers) shows how to install and use it.

### A first program

```cpp
import iamath;
using namespace iamath;

const auto camera = perspective(Angle::from_degrees(60.0f), width / height, 0.1f, 100.0f, DepthRange::ZeroToOne);
const auto view = look_at(vec3{0.0f, 2.0f, 5.0f}, vec3{}, vec3{0.0f, 1.0f, 0.0f});
if (!camera || !view)
  return; // The window is minimized, or the camera looks straight up.
const mat4 all = *camera * *view;
```

## What's in it

What is different from GLM:

- **No NaN in silence.** `normalize`, `inverse`, `perspective`, `look_at` and `project_point` return an `Option`, which is empty where there is no answer.
- **An angle knows its unit**, so degrees are never taken for radians.
- **You choose the range of the depth.** Vulkan, WebGPU, Direct3D and Metal need `ZeroToOne`, OpenGL needs `MinusOneToOne`.
- **Names say the order:** `rotate_then(first, second)`, and `quat` is x, y, z, w everywhere.
- **Without values, a matrix or quaternion changes nothing**, instead of being all zeros.
- **All numbers or none.** `vec3{2.0f}` does not compile, because it would mean something else than in GLM. `filled(2.0f)` is 2, 2, 2.

Everything is right-handed, and a camera looks along -Z. Matrices are stored column by column, and `a * b` does `b` first.

## C and other compilers

[iamath.h](include/iamath/iamath.h) is the same API for C99, in a shared library that works with every C and C++ compiler. [iamath.hpp](include/iamath/iamath.hpp) wraps it for C++17, header-only, with the names and classes of the modules.

```bash
cmake --install out/build/iamath-x64-linux --config Release --component iamath --prefix <somewhere>
```

```cmake
find_package(iamath 0.1 REQUIRED)
target_link_libraries(my_app PRIVATE iamath::iamath)
```

```cpp
#include <iamath/iamath.hpp>

#include <cstdio>

int main()
{
  using namespace iamath;
  const auto camera = perspective(Angle::from_degrees(60.0f), 16.0f / 9.0f, 0.1f, 100.0f, DepthRange::ZeroToOne);
  const auto view = look_at(vec3{0.0f, 2.0f, 5.0f}, vec3{}, vec3{0.0f, 1.0f, 0.0f});
  if (!camera || !view)
    return 1;
  const auto middle = project_point(*camera * *view, vec3{});
  if (middle)
    std::printf("%.2f %.2f\n", middle->x, middle->y); // what the camera looks at is in the middle, at 0, 0
}
```

Every function of the C API is a call into the shared library, which the compiler can't inline. For millions of small sums, the modules are faster.

## Building and testing

You need Clang 21 or newer (22 on Windows), CMake 3.28 or newer, Ninja and the [`auxid` command](https://github.com/auxid-org/auxid-cli).

```bash
auxid build
auxid test
auxid validate
```

`-Diamath_COMPARE=ON` also builds a program that compares the results with GLM on random values.

After changing code, commit it and run `python3 tools/authorship_map.py` to update the [AI-Human Map](AI-Human-Map.md). CI checks that it is up to date.

## Dependencies

- [Auxid](https://github.com/auxid-org/libauxid), as a git submodule
- [GLM](https://github.com/g-truc/glm), only for the comparison

## License

Copyright © 2026 IASoft (PVT) LTD. Licensed under the [Apache License, Version 2.0](LICENSE).
