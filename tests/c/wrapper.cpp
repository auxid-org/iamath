// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

// The C++17 wrapper. What it computes by itself must be exactly what the library computes.

#include <iamath/iamath.hpp>

#include <cmath>
#include <cstdio>
#include <cstring>

using namespace iamath;

namespace
{
  int failures = 0;

  auto expect(bool ok, const char *what) -> void
  {
    if (ok)
      return;
    std::printf("FAILED: %s\n", what);
    ++failures;
  }

  // Compilers may join a product and a sum into one step, which rounds once less.
  template<typename Cpp, typename C> auto is_same(const Cpp &ours, const C &of_the_library) -> bool
  {
    static_assert(sizeof(Cpp) == sizeof(C) && alignof(Cpp) == alignof(C), "the types have twins in C");
    float a[sizeof(Cpp) / sizeof(float)];
    float b[sizeof(Cpp) / sizeof(float)];
    std::memcpy(a, &ours, sizeof(a));
    std::memcpy(b, &of_the_library, sizeof(b));
    for (std::size_t i = 0; i < sizeof(a) / sizeof(float); ++i)
      if (!(std::fabs(a[i] - b[i]) <= 1e-5f * (1.0f + std::fabs(a[i]))))
        return false;
    return true;
  }

  template<typename C, typename Cpp> auto c(const Cpp &value) -> C
  {
    return detail::convert<C>(value);
  }

  // The short functions also work at compile time.
  static_assert(cross(vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f}) == vec3{0.0f, 0.0f, 1.0f});
  static_assert(vec3{1.0f, 2.0f, 3.0f} != vec3{} && mat4{} * mat4{} == mat4{} && transpose(mat3{}) == mat3{});
  static_assert(to_numbers(translation(vec3{5.0f, 6.0f, 7.0f}))[13] == 6.0f);
  static_assert(uvec4{1, 2, 3, 4} + uvec4{1, 1, 1, 1} == uvec4{2, 3, 4, 5});

  auto test_against_the_library() -> void
  {
    const vec3 a{0.3f, -1.7f, 2.9f}, b{4.1f, 0.6f, -0.8f};
    const vec4 a4{0.3f, -1.7f, 2.9f, 0.7f}, b4{4.1f, 0.6f, -0.8f, 1.9f};
    const auto ca = c<IamathVec3>(a), cb = c<IamathVec3>(b);
    expect(is_same(a + b, iamath_vec3_add(ca, cb)), "add");
    expect(is_same(a - b, iamath_vec3_sub(ca, cb)), "sub");
    expect(is_same(-a, iamath_vec3_negate(ca)), "negate");
    expect(is_same(a * 3.0f, iamath_vec3_scale(ca, 3.0f)), "scale");
    expect(is_same(dot(a, b), iamath_vec3_dot(ca, cb)), "dot");
    expect(is_same(dot(a4, b4), iamath_vec4_dot(c<IamathVec4>(a4), c<IamathVec4>(b4))), "dot of vec4");
    expect(is_same(cross(a, b), iamath_vec3_cross(ca, cb)), "cross");
    expect(is_same(multiply_each(a, b), iamath_vec3_multiply_each(ca, cb)), "multiply_each");
    expect(is_same(lerp(a, b, 0.3f), iamath_vec3_lerp(ca, cb, 0.3f)), "lerp");
    expect(is_same(filled(2.0f), iamath_vec3_filled(2.0f)), "filled");

    const auto q = rotation_around(a, Angle::from_degrees(37.0f));
    const auto r = rotation_around(b, Angle::from_degrees(-71.0f));
    expect(q && r, "rotation_around");
    if (!q || !r)
      return;
    const auto cq = c<IamathQuat>(*q), cr = c<IamathQuat>(*r);
    expect(is_same(rotate_then(*q, *r), iamath_quat_rotate_then(cq, cr)), "rotate_then");
    expect(is_same(inverse_rotation(*q), iamath_quat_inverse_rotation(cq)), "inverse_rotation");
    expect(is_same(rotate(*q, b), iamath_quat_rotate(cq, cb)), "rotate");
    expect(is_same(to_mat3(*q), iamath_quat_to_mat3(cq)), "to_mat3");
    expect(is_same(to_mat4(*q), iamath_quat_to_mat4(cq)), "to_mat4");
    expect(is_same(slerp(*q, *r, 0.4f), iamath_quat_slerp(cq, cr, 0.4f)), "slerp");

    const mat4 m = compose(a, *q, b), n = compose(b, *r, a);
    const auto cm = c<IamathMat4>(m), cn = c<IamathMat4>(n);
    expect(is_same(m, iamath_mat4_compose(ca, cq, cb)), "compose");
    expect(is_same(m * n, iamath_mat4_multiply(cm, cn)), "mat4 times mat4");
    expect(is_same(m * a4, iamath_mat4_multiply_vec4(cm, c<IamathVec4>(a4))), "mat4 times vec4");
    expect(is_same(transpose(m), iamath_mat4_transpose(cm)), "transpose");
    expect(is_same(translation(a), iamath_mat4_translation(ca)), "translation");
    expect(is_same(scaling(a), iamath_mat4_scaling(ca)), "scaling");
    expect(is_same(transform_point(m, b), iamath_mat4_transform_point(cm, cb)), "transform_point");
    expect(is_same(transform_direction(m, b), iamath_mat4_transform_direction(cm, cb)), "transform_direction");
    const mat3 m3 = without_translation(m), n3 = without_translation(n);
    const auto cm3 = c<IamathMat3>(m3), cn3 = c<IamathMat3>(n3);
    expect(is_same(m3, iamath_mat4_without_translation(cm)), "without_translation");
    expect(is_same(m3 * n3, iamath_mat3_multiply(cm3, cn3)), "mat3 times mat3");
    expect(is_same(m3 * a, iamath_mat3_multiply_vec3(cm3, ca)), "mat3 times vec3");
    expect(is_same(transpose(m3), iamath_mat3_transpose(cm3)), "transpose of mat3");
    expect(is_same(mat4{}, iamath_mat4_identity()) && is_same(mat3{}, iamath_mat3_identity()), "identity");
    expect(is_same(quat{}, iamath_quat_identity()), "identity of quat");
  }

  auto test_answers() -> void
  {
    expect(length(vec2{3.0f, 4.0f}) == 5.0f && length(vec4{0.0f, 0.0f, 3.0f, 4.0f}) == 5.0f, "length");
    expect(distance(vec3{1.0f, 1.0f, 1.0f}, vec3{1.0f, 4.0f, 5.0f}) == 5.0f, "distance");
    expect(normalize(vec2{0.0f, 2.0f}) == vec2{0.0f, 1.0f}, "normalize vec2");
    expect(!normalize(vec3{}) && !normalize(quat{0.0f, 0.0f, 0.0f, 0.0f}), "nothing to normalize");
    expect(!rotation_around(vec3{}, Angle::from_degrees(9.0f)), "no axis");
    expect(!inverse(scaling(vec3{})) && !inverse(without_translation(scaling(vec3{}))), "flat");
    expect(!normal_matrix(scaling(vec3{})), "no normals on a flat thing");

    const auto undo = inverse(translation(vec3{1.0f, 2.0f, 3.0f}));
    expect(undo && *undo == translation(vec3{-1.0f, -2.0f, -3.0f}), "inverse");
    expect(rotation_of(mat3{}) == quat{}, "rotation_of");

    const auto camera = perspective(Angle::from_degrees(60.0f), 1.5f, 5.0f, 100.0f, DepthRange::MinusOneToOne);
    const auto view = look_at(vec3{0.0f, 0.0f, 5.0f}, vec3{}, vec3{0.0f, 1.0f, 0.0f});
    expect(camera && view, "camera");
    if (!camera || !view)
      return;
    const auto point = project_point(*camera * *view, vec3{});
    expect(point && std::fabs(point->z + 1.0f) < 1e-5f, "the near plane of OpenGL");
    expect(!project_point(*camera * *view, vec3{0.0f, 0.0f, 9.0f}), "behind the camera");
    expect(!perspective(Angle::from_degrees(60.0f), 0.0f, 5.0f, 100.0f, DepthRange::ZeroToOne), "no width");
  }
} // namespace

auto main() -> int
{
  test_against_the_library();
  test_answers();
  if (failures == 0)
    std::printf("All tests of the C++ wrapper passed\n");
  return failures == 0 ? 0 : 1;
}
