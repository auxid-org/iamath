# iamath

Vectors, quaternions, matrices and cameras for 3D graphics, in C++20 and with the memory layout of GLM. It is built on [Auxid](https://github.com/auxid-org/libauxid), and all of it passes the Strict profile of [Auxid's validator](https://github.com/auxid-org/auxid-cli).

```cpp
import iamath;
using namespace iamath;

const auto camera = perspective(Angle::from_degrees(60.0f), width / height, 0.1f, 100.0f, DepthRange::ZeroToOne);
const auto view = look_at(vec3{0.0f, 2.0f, 5.0f}, vec3{}, vec3{0.0f, 1.0f, 0.0f});
if (!camera || !view)
  return; // The window is minimized, or the camera looks straight up.
const mat4 all = *camera * *view;
```

What is different from GLM:

- **No NaN in silence.** `normalize`, `inverse`, `perspective`, `look_at` and `project_point` return an `Option`, which is empty where there is no answer.
- **An angle knows its unit**, so degrees are never taken for radians.
- **You choose the range of the depth.** Vulkan, WebGPU, Direct3D and Metal need `ZeroToOne`, OpenGL needs `MinusOneToOne`.
- **Names say the order:** `rotate_then(first, second)`, and `quat` is x, y, z, w everywhere.
- **Without values, a matrix or quaternion changes nothing**, instead of being all zeros.
- **All numbers or none.** `vec3{2.0f}` does not compile, because it would mean something else than in GLM. `filled(2.0f)` is 2, 2, 2.

Everything is right-handed, and a camera looks along -Z. Matrices are stored column by column, and `a * b` does `b` first.

## Building and testing

You need Clang 21 or newer (22 on Windows), CMake 3.28 or newer, Ninja and the [`auxid` command](https://github.com/auxid-org/auxid-cli).

```bash
auxid build
auxid test
auxid validate
```

`-Diamath_COMPARE=ON` also builds a program that compares the results with GLM on random values.
