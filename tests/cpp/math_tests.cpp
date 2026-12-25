// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

#include <auxid/macros.hpp>

#include <cmath>
#include <type_traits>

import auxid;
import auxid.test;
import iamath;

using namespace au;
using namespace iamath;

namespace
{
  // One number would mean something else than in GLM.
  static_assert(!std::is_constructible_v<vec2, f32> && !std::is_constructible_v<vec3, f32>);
  static_assert(!std::is_constructible_v<vec4, f32> && !std::is_constructible_v<quat, f32>);
  static_assert(!std::is_constructible_v<vec3, f32, f32> && !std::is_constructible_v<mat4, vec4>);

  constexpr vec3 X{1.0f, 0.0f, 0.0f};
  constexpr vec3 Y{0.0f, 1.0f, 0.0f};
  constexpr vec3 Z{0.0f, 0.0f, 1.0f};

  auto near(const vec3 &a, const vec3 &b) -> bool
  {
    return distance(a, b) < 1e-5f;
  }

  struct MathBlock final : test::Block
  {
    [[nodiscard]] auto get_name() const -> const char * override
    {
      return "iamath";
    }

    auto declare_tests() -> void override
    {
      add_test("no answer", [this]() -> bool { return test_no_answer(); });
      add_test("lengths", [this]() -> bool { return test_lengths(); });
      add_test("operators", [this]() -> bool { return test_operators(); });
      add_test("angles", [this]() -> bool { return test_angles(); });
      add_test("rotations", [this]() -> bool { return test_rotations(); });
      add_test("slerp", [this]() -> bool { return test_slerp(); });
      add_test("matrices", [this]() -> bool { return test_matrices(); });
      add_test("inverse", [this]() -> bool { return test_inverse(); });
      add_test("normals", [this]() -> bool { return test_normals(); });
      add_test("depth", [this]() -> bool { return test_depth(); });
      add_test("look_at", [this]() -> bool { return test_look_at(); });
    }

    // Where GLM gives NaN or infinity.
    auto test_no_answer() -> bool
    {
      const Angle angle = Angle::from_degrees(60.0f);
      const f32 endless = Angle::from_degrees(3e38f).in_radians() * 1e30f;
      return check(!normalize(vec3{}).has_value() && !normalize(vec2{}).has_value(), "zero has no direction") &&
             check(!normalize(vec3{endless, 0.0f, 0.0f}).has_value(), "infinity has none") &&
             check(!normalize(quat{0.0f, 0.0f, 0.0f, 0.0f}).has_value(), "zero is not a rotation") &&
             check(!rotation_around(vec3{}, angle).has_value(), "an axis without a direction") &&
             check(!look_at(vec3{}, Y, Y).has_value(), "looking straight up") &&
             check(!look_at(X, X, Y).has_value(), "looking at itself") &&
             check(!perspective(angle, 0.0f, 0.1f, 10.0f, DepthRange::ZeroToOne).has_value(),
                   "a window without a size") &&
             check(!perspective(angle, 1.0f, 10.0f, 0.1f, DepthRange::ZeroToOne).has_value(), "near behind far") &&
             check(!perspective(Angle::from_degrees(180.0f), 1.0f, 0.1f, 10.0f, DepthRange::ZeroToOne).has_value(),
                   "too wide");
    }

    // Their squares do not fit an f32.
    auto test_lengths() -> bool
    {
      return check_eq(length(vec3{3e30f, 4e30f, 0.0f}), 5e30f, "very long") &&
             check_eq(normalize(vec3{0.0f, 0.0f, 1e-40f}).value_or(vec3{}).z, 1.0f, "very short") &&
             check_eq(length(vec4{1.0f, 1.0f, 1.0f, 1.0f}), 2.0f, "four numbers") &&
             check_eq(length(vec2{3.0f, 4.0f}), 5.0f, "two numbers");
    }

    auto test_operators() -> bool
    {
      const vec2 a{1.0f, 2.0f};
      const vec4 b{1.0f, 2.0f, 3.0f, 4.0f};
      return check((a + a) * 2.0f - a == vec2{3.0f, 6.0f}, "vec2") &&
             check((b + b) * 2.0f - b == vec4{3.0f, 6.0f, 9.0f, 12.0f}, "vec4") &&
             check((X + Y) * 2.0f - X == vec3{1.0f, 2.0f, 0.0f}, "vec3");
    }

    auto test_angles() -> bool
    {
      return check(std::fabs(Angle::from_degrees(180.0f).in_radians() - Angle::PI) < 1e-6f, "180 degrees are pi") &&
             check(std::fabs(Angle::from_radians(Angle::PI / 2.0f).in_degrees() - 90.0f) < 1e-4f,
                   "pi / 2 is 90 degrees");
    }

    auto test_rotations() -> bool
    {
      const quat around_z = rotation_around(Z, Angle::from_degrees(90.0f)).value_or(quat{});
      const quat around_x = rotation_around(X, Angle::from_degrees(90.0f)).value_or(quat{});
      return check(near(rotate(around_z, X), Y), "a quarter around Z turns X into Y") &&
             check(near(to_mat3(around_z) * X, Y), "the same as a matrix") &&
             check(near(transform_point(to_mat4(around_z), X), Y), "the same as a matrix for points") &&
             check(near(rotate(rotate_then(around_z, around_x), X), Z), "first around Z, then around X") &&
             check(near(rotate(inverse_rotation(around_z), Y), X), "and back");
    }

    auto test_slerp() -> bool
    {
      const quat end = rotation_around(Z, Angle::from_degrees(90.0f)).value_or(quat{});
      const quat third = rotation_around(Z, Angle::from_degrees(30.0f)).value_or(quat{});
      const quat same_end{-end.x, -end.y, -end.z, -end.w};
      return check(near(rotate(slerp(quat{}, end, 1.0f / 3.0f), X), rotate(third, X)), "a third of the way") &&
             check(near(rotate(slerp(quat{}, same_end, 1.0f / 3.0f), X), rotate(third, X)), "the short way around");
    }

    auto test_matrices() -> bool
    {
      const quat turn = rotation_around(Z, Angle::from_degrees(90.0f)).value_or(quat{});
      const mat4 all = compose(vec3{10.0f, 0.0f, 0.0f}, turn, vec3{2.0f, 1.0f, 1.0f});
      return check(near(transform_point(all, X), vec3{10.0f, 2.0f, 0.0f}), "scale, rotate, move") &&
             check(near(transform_direction(all, X), vec3{0.0f, 2.0f, 0.0f}), "a direction does not move") &&
             check(near(transform_point(translation(X) * scaling(vec3{3.0f, 3.0f, 3.0f}), X), vec3{4.0f, 0.0f, 0.0f}),
                   "the right matrix comes first") &&
             check(transpose(transpose(all)) == all, "transposed twice") &&
             check(from_numbers(to_numbers(all)) == all, "as 16 numbers and back");
    }

    auto test_inverse() -> bool
    {
      const quat turn = rotation_around(vec3{1.0f, 2.0f, 3.0f}, Angle::from_degrees(50.0f)).value_or(quat{});
      const mat4 all = compose(vec3{1.0f, -2.0f, 3.0f}, turn, vec3{2.0f, 0.5f, 4.0f});
      const auto back = inverse(all);
      if (!check(back.has_value(), "there is an inverse"))
        return false;
      const vec3 point{0.3f, -0.7f, 1.1f};
      const mat4 tiny = scaling(vec3{1e-12f, 1e-12f, 1e-12f});
      return check(near(transform_point(*back, transform_point(all, point)), point), "there and back") &&
             check(inverse(tiny).has_value(), "tiny is not flat") &&
             check(!inverse(compose(X, turn, vec3{1.0f, 1.0f, 0.0f})).has_value(), "flat has none");
    }

    auto test_normals() -> bool
    {
      // A slope of 45 degrees, stretched along X.
      const mat4 stretch = scaling(vec3{3.0f, 1.0f, 1.0f});
      const vec3 slope = transform_direction(stretch, vec3{1.0f, -1.0f, 0.0f});
      const auto normals = normal_matrix(stretch);
      if (!check(normals.has_value(), "there is a matrix for normals"))
        return false;
      return check(std::fabs(dot(*normals * vec3{1.0f, 1.0f, 0.0f}, slope)) < 1e-5f, "still a right angle");
    }

    auto test_depth() -> bool
    {
      const Angle angle = Angle::from_degrees(90.0f);
      const mat4 zero = perspective(angle, 2.0f, 0.5f, 50.0f, DepthRange::ZeroToOne).value_or(mat4{});
      const mat4 minus = perspective(angle, 2.0f, 0.5f, 50.0f, DepthRange::MinusOneToOne).value_or(mat4{});
      const vec3 front{0.0f, 0.0f, -0.5f};
      const vec3 back{0.0f, 0.0f, -50.0f};
      return check(near(project_point(zero, front).value_or(X), vec3{}), "0 at the near end") &&
             check(near(project_point(zero, back).value_or(X), Z), "1 at the far end") &&
             check(near(project_point(minus, front).value_or(X), -Z), "-1 at the near end") &&
             check(near(project_point(minus, back).value_or(X), Z), "1 at the far end of OpenGL") &&
             check(near(project_point(zero, vec3{4.0f, 2.0f, -2.0f}).value_or(X), vec3{1.0f, 1.0f, 0.757576f}),
                   "the corner of the window") &&
             check(!project_point(zero, vec3{0.0f, 0.0f, 1.0f}).has_value(), "nothing behind the camera");
    }

    auto test_look_at() -> bool
    {
      const mat4 view = look_at(vec3{0.0f, 0.0f, 5.0f}, vec3{}, Y).value_or(mat4{});
      const mat4 side = look_at(vec3{5.0f, 0.0f, 0.0f}, vec3{}, Y).value_or(mat4{});
      return check(near(transform_point(view, vec3{}), vec3{0.0f, 0.0f, -5.0f}), "the target is in front") &&
             check(near(transform_point(side, vec3{0.0f, 0.0f, -1.0f}), vec3{1.0f, 0.0f, -5.0f}), "right is right");
    }
  };

  // SAFETY: only adds to a list that is made when it is first used, so the order of globals does not matter.
  AU_UNSAFE const test::AutoRegister<MathBlock> _registered;
} // namespace
