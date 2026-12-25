// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

module;

#include <auxid/macros.hpp>

#include <array>
#include <type_traits>

/**
 * @file iamath.cppm
 * @brief Vectors, quaternions and matrices of numbers for 3D graphics (namespace iamath).
 *
 * The types are laid out in memory like the ones of GLM: tightly packed, matrices column by column, and a quaternion
 * as x, y, z, w. Everything is right-handed, and a camera looks along -Z.
 *
 * What GLM answers with NaN or infinity has no value here: the direction of a vector without a length, the inverse of
 * a flat matrix, or the perspective of a window without a height.
 */
export module iamath;

export import auxid;

using namespace au;

export namespace iamath
{
  // ---------------------------------------------------------------------------------------------------------------
  // Types. Each takes all of its numbers or none: vec3{2.0f} would be 2, 0, 0 here and 2, 2, 2 in GLM, so it does not
  // compile. filled(2.0f) is 2, 2, 2.

  template<typename T> struct Vector2
  {
    T x{};
    T y{};

    constexpr Vector2() = default;

    constexpr Vector2(T x_value, T y_value) : x(x_value), y(y_value)
    {
    }

    constexpr auto operator==(const Vector2 &) const -> bool = default;
  };

  template<typename T> struct Vector3
  {
    T x{};
    T y{};
    T z{};

    constexpr Vector3() = default;

    constexpr Vector3(T x_value, T y_value, T z_value) : x(x_value), y(y_value), z(z_value)
    {
    }

    constexpr auto operator==(const Vector3 &) const -> bool = default;
  };

  template<typename T> struct Vector4
  {
    T x{};
    T y{};
    T z{};
    T w{};

    constexpr Vector4() = default;

    constexpr Vector4(T x_value, T y_value, T z_value, T w_value) : x(x_value), y(y_value), z(z_value), w(w_value)
    {
    }

    constexpr auto operator==(const Vector4 &) const -> bool = default;
  };

  using vec2 = Vector2<f32>;
  using vec3 = Vector3<f32>;
  using vec4 = Vector4<f32>;
  using dvec2 = Vector2<f64>;
  using dvec3 = Vector3<f64>;
  using dvec4 = Vector4<f64>;
  using ivec2 = Vector2<i32>;
  using ivec3 = Vector3<i32>;
  using ivec4 = Vector4<i32>;
  using uvec2 = Vector2<u32>;
  using uvec3 = Vector3<u32>;
  using uvec4 = Vector4<u32>;
  using u16vec4 = Vector4<u16>;
  using u8vec4 = Vector4<u8>;

  /** @brief A rotation, if its length is 1. Without values, it does not rotate. */
  struct quat
  {
    f32 x{0.0f};
    f32 y{0.0f};
    f32 z{0.0f};
    f32 w{1.0f};

    constexpr quat() = default;

    constexpr quat(f32 x_value, f32 y_value, f32 z_value, f32 w_value) : x(x_value), y(y_value), z(z_value), w(w_value)
    {
    }

    constexpr auto operator==(const quat &) const -> bool = default;
  };

  /** @brief 3 columns of 3 numbers: x is where the X axis goes. Without values, it changes nothing. */
  struct mat3
  {
    vec3 x{1.0f, 0.0f, 0.0f};
    vec3 y{0.0f, 1.0f, 0.0f};
    vec3 z{0.0f, 0.0f, 1.0f};

    constexpr mat3() = default;

    constexpr mat3(const vec3 &x_value, const vec3 &y_value, const vec3 &z_value) : x(x_value), y(y_value), z(z_value)
    {
    }

    constexpr auto operator==(const mat3 &) const -> bool = default;
  };

  /** @brief 4 columns of 4 numbers. The last one, w, is where the origin goes. Without values, it changes nothing. */
  struct mat4
  {
    vec4 x{1.0f, 0.0f, 0.0f, 0.0f};
    vec4 y{0.0f, 1.0f, 0.0f, 0.0f};
    vec4 z{0.0f, 0.0f, 1.0f, 0.0f};
    vec4 w{0.0f, 0.0f, 0.0f, 1.0f};

    constexpr mat4() = default;

    constexpr mat4(const vec4 &x_value, const vec4 &y_value, const vec4 &z_value, const vec4 &w_value)
        : x(x_value), y(y_value), z(z_value), w(w_value)
    {
    }

    constexpr auto operator==(const mat4 &) const -> bool = default;
  };

  static_assert(sizeof(vec2) == 8 && sizeof(vec3) == 12 && sizeof(vec4) == 16 && sizeof(quat) == 16);
  static_assert(sizeof(mat3) == 36 && sizeof(mat4) == 64 && sizeof(u16vec4) == 8 && alignof(mat4) == 4);
  static_assert(std::is_trivially_copyable_v<mat4> && std::is_standard_layout_v<mat4>);

  /** @brief An angle that knows its unit, so that degrees are never taken for radians. */
  class Angle
  {
public:
    [[nodiscard]] static constexpr auto from_degrees(f32 degrees) -> Angle
    {
      return Angle(degrees * (PI / 180.0f));
    }

    [[nodiscard]] static constexpr auto from_radians(f32 radians) -> Angle
    {
      return Angle(radians);
    }

    [[nodiscard]] constexpr auto in_degrees() const -> f32
    {
      return m_radians * (180.0f / PI);
    }

    [[nodiscard]] constexpr auto in_radians() const -> f32
    {
      return m_radians;
    }

    static constexpr f32 PI = 3.14159265358979323846f;

private:
    explicit constexpr Angle(f32 radians) : m_radians(radians)
    {
    }

    f32 m_radians;
  };

  // ---------------------------------------------------------------------------------------------------------------
  // Vectors

  template<typename T> [[nodiscard]] constexpr auto operator+(const Vector2<T> &a, const Vector2<T> &b) -> Vector2<T>
  {
    return {a.x + b.x, a.y + b.y};
  }

  template<typename T> [[nodiscard]] constexpr auto operator-(const Vector2<T> &a, const Vector2<T> &b) -> Vector2<T>
  {
    return {a.x - b.x, a.y - b.y};
  }

  template<typename T> [[nodiscard]] constexpr auto operator*(const Vector2<T> &v, T by) -> Vector2<T>
  {
    return {v.x * by, v.y * by};
  }

  template<typename T> [[nodiscard]] constexpr auto operator+(const Vector3<T> &a, const Vector3<T> &b) -> Vector3<T>
  {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
  }

  template<typename T> [[nodiscard]] constexpr auto operator-(const Vector3<T> &a, const Vector3<T> &b) -> Vector3<T>
  {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
  }

  template<typename T> [[nodiscard]] constexpr auto operator-(const Vector3<T> &v) -> Vector3<T>
  {
    return {-v.x, -v.y, -v.z};
  }

  template<typename T> [[nodiscard]] constexpr auto operator*(const Vector3<T> &v, T by) -> Vector3<T>
  {
    return {v.x * by, v.y * by, v.z * by};
  }

  template<typename T> [[nodiscard]] constexpr auto operator+(const Vector4<T> &a, const Vector4<T> &b) -> Vector4<T>
  {
    return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
  }

  template<typename T> [[nodiscard]] constexpr auto operator-(const Vector4<T> &a, const Vector4<T> &b) -> Vector4<T>
  {
    return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
  }

  template<typename T> [[nodiscard]] constexpr auto operator*(const Vector4<T> &v, T by) -> Vector4<T>
  {
    return {v.x * by, v.y * by, v.z * by, v.w * by};
  }

  /** @brief The vector with the same number three times, such as the scale for one size on all axes. */
  [[nodiscard]] constexpr auto filled(f32 number) -> vec3
  {
    AU_EXAMPLE(filled(2.0f) == vec3{2.0f, 2.0f, 2.0f});
    return {number, number, number};
  }

  /** @brief Each number times the one in the same place. */
  [[nodiscard]] constexpr auto multiply_each(const vec3 &a, const vec3 &b) -> vec3
  {
    AU_EXAMPLE(multiply_each(vec3{1.0f, 2.0f, 3.0f}, vec3{4.0f, 5.0f, 6.0f}) == vec3{4.0f, 10.0f, 18.0f});
    return {a.x * b.x, a.y * b.y, a.z * b.z};
  }

  [[nodiscard]] constexpr auto dot(const vec2 &a, const vec2 &b) -> f32
  {
    AU_EXAMPLE(dot(vec2{1.0f, 2.0f}, vec2{3.0f, 4.0f}) == 11.0f);
    return a.x * b.x + a.y * b.y;
  }

  [[nodiscard]] constexpr auto dot(const vec3 &a, const vec3 &b) -> f32
  {
    AU_EXAMPLE(dot(vec3{1.0f, 2.0f, 3.0f}, vec3{4.0f, 5.0f, 6.0f}) == 32.0f);
    return a.x * b.x + a.y * b.y + a.z * b.z;
  }

  [[nodiscard]] constexpr auto dot(const vec4 &a, const vec4 &b) -> f32
  {
    AU_EXAMPLE(dot(vec4{1.0f, 2.0f, 3.0f, 4.0f}, vec4{1.0f, 1.0f, 1.0f, 1.0f}) == 10.0f);
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
  }

  /** @brief A vector with a right angle to both, by the rule of the right hand. */
  [[nodiscard]] constexpr auto cross(const vec3 &a, const vec3 &b) -> vec3
  {
    AU_EXAMPLE(cross(vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f}) == vec3{0.0f, 0.0f, 1.0f});
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
  }

  /** @brief The length. Also right for vectors so long or so short that their square does not fit an f32. */
  [[nodiscard]] auto length(const vec2 &v) -> f32;
  [[nodiscard]] auto length(const vec3 &v) -> f32;
  [[nodiscard]] auto length(const vec4 &v) -> f32;

  [[nodiscard]] auto distance(const vec3 &from, const vec3 &to) -> f32;

  /** @brief The vector of length 1 in the same direction, or nothing if it has no direction. */
  [[nodiscard]] auto normalize(const vec2 &v) -> Option<vec2>;
  [[nodiscard]] auto normalize(const vec3 &v) -> Option<vec3>;

  /** @brief What is at @p at on the way from @p from (0) to @p to (1). It is exactly @p to at 1. */
  [[nodiscard]] constexpr auto lerp(const vec3 &from, const vec3 &to, f32 at) -> vec3
  {
    AU_EXAMPLE(lerp(vec3{0.0f, 2.0f, 4.0f}, vec3{2.0f, 2.0f, 0.0f}, 0.5f) == vec3{1.0f, 2.0f, 2.0f});
    AU_EXAMPLE(lerp(vec3{0.1f, 0.2f, 0.3f}, vec3{0.7f, 0.8f, 0.9f}, 1.0f) == vec3{0.7f, 0.8f, 0.9f});
    return from * (1.0f - at) + to * at;
  }

  // ---------------------------------------------------------------------------------------------------------------
  // Quaternions

  /** @brief The rotation around @p axis, counter-clockwise if it points at you. Nothing if the axis has no direction.
   */
  [[nodiscard]] auto rotation_around(const vec3 &axis, Angle angle) -> Option<quat>;

  /** @brief The same rotation with length 1, or nothing if all numbers are zero or one is not finite. */
  [[nodiscard]] auto normalize(const quat &q) -> Option<quat>;

  /** @brief @p first, and then @p second. */
  [[nodiscard]] constexpr auto rotate_then(const quat &first, const quat &second) -> quat
  {
    AU_EXAMPLE(rotate_then(quat{}, quat{0.0f, 1.0f, 0.0f, 0.0f}) == quat{0.0f, 1.0f, 0.0f, 0.0f});
    const quat &a = second;
    const quat &b = first;
    return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z,
            a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
  }

  /** @brief The rotation back. @p q has length 1. */
  [[nodiscard]] constexpr auto inverse_rotation(const quat &q) -> quat
  {
    AU_EXAMPLE(inverse_rotation(quat{0.6f, 0.0f, 0.0f, 0.8f}) == quat{-0.6f, 0.0f, 0.0f, 0.8f});
    return {-q.x, -q.y, -q.z, q.w};
  }

  /** @brief @p v after the rotation @p q, which has length 1. */
  [[nodiscard]] constexpr auto rotate(const quat &q, const vec3 &v) -> vec3
  {
    AU_EXAMPLE(rotate(quat{0.0f, 0.0f, 1.0f, 0.0f}, vec3{1.0f, 2.0f, 3.0f}) == vec3{-1.0f, -2.0f, 3.0f});
    const vec3 axis{q.x, q.y, q.z};
    const vec3 twice = cross(axis, v) * 2.0f;
    return v + twice * q.w + cross(axis, twice);
  }

  /** @brief The rotation at @p at between two of length 1, at an even speed and the short way around. */
  [[nodiscard]] auto slerp(const quat &from, const quat &to, f32 at) -> quat;

  // ---------------------------------------------------------------------------------------------------------------
  // Matrices

  [[nodiscard]] constexpr auto operator*(const mat3 &m, const vec3 &v) -> vec3
  {
    const auto &[x, y, z] = m;
    return x * v.x + y * v.y + z * v.z;
  }

  [[nodiscard]] constexpr auto operator*(const mat4 &m, const vec4 &v) -> vec4
  {
    const auto &[x, y, z, w] = m;
    return x * v.x + y * v.y + z * v.z + w * v.w;
  }

  /** @brief What does @p b first, and then @p a. */
  [[nodiscard]] constexpr auto operator*(const mat3 &a, const mat3 &b) -> mat3
  {
    const auto &[x, y, z] = b;
    return {a * x, a * y, a * z};
  }

  /** @brief What does @p b first, and then @p a. */
  [[nodiscard]] constexpr auto operator*(const mat4 &a, const mat4 &b) -> mat4
  {
    const auto &[x, y, z, w] = b;
    return {a * x, a * y, a * z, a * w};
  }

  [[nodiscard]] constexpr auto transpose(const mat3 &m) -> mat3
  {
    const auto &[x, y, z] = m;
    return {{x.x, y.x, z.x}, {x.y, y.y, z.y}, {x.z, y.z, z.z}};
  }

  [[nodiscard]] constexpr auto transpose(const mat4 &m) -> mat4
  {
    const auto &[x, y, z, w] = m;
    return {{x.x, y.x, z.x, w.x}, {x.y, y.y, z.y, w.y}, {x.z, y.z, z.z, w.z}, {x.w, y.w, z.w, w.w}};
  }

  /** @brief The matrix that undoes @p m, or nothing if @p m makes space flat, so that nothing can undo it. */
  [[nodiscard]] auto inverse(const mat3 &m) -> Option<mat3>;
  [[nodiscard]] auto inverse(const mat4 &m) -> Option<mat4>;

  [[nodiscard]] constexpr auto translation(const vec3 &by) -> mat4
  {
    AU_EXAMPLE(translation(vec3{1.0f, 2.0f, 3.0f}) * vec4{1.0f, 1.0f, 1.0f, 1.0f} == vec4{2.0f, 3.0f, 4.0f, 1.0f});
    return {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {by.x, by.y, by.z, 1.0f}};
  }

  /** @brief The 16 numbers of a matrix, column by column. */
  [[nodiscard]] constexpr auto to_numbers(const mat4 &m) -> std::array<f32, 16>
  {
    AU_EXAMPLE(to_numbers(translation(vec3{5.0f, 6.0f, 7.0f}))[13] == 6.0f);
    return {m.x.x, m.x.y, m.x.z, m.x.w, m.y.x, m.y.y, m.y.z, m.y.w,
            m.z.x, m.z.y, m.z.z, m.z.w, m.w.x, m.w.y, m.w.z, m.w.w};
  }

  /** @brief The matrix with these 16 numbers, column by column. */
  [[nodiscard]] constexpr auto from_numbers(const std::array<f32, 16> &n) -> mat4
  {
    AU_EXAMPLE(from_numbers(to_numbers(mat4{})) == mat4{});
    return {
        {n[0], n[1], n[2], n[3]}, {n[4], n[5], n[6], n[7]}, {n[8], n[9], n[10], n[11]}, {n[12], n[13], n[14], n[15]}};
  }

  /** @brief The part of @p m that rotates and scales. */
  [[nodiscard]] constexpr auto without_translation(const mat4 &m) -> mat3
  {
    const auto &[x, y, z, w] = m;
    return {{x.x, x.y, x.z}, {y.x, y.y, y.z}, {z.x, z.y, z.z}};
  }

  /** @brief The matrix for normals: with it, they keep their right angle to a surface that @p m scales unevenly. */
  [[nodiscard]] auto normal_matrix(const mat4 &m) -> Option<mat3>;

  [[nodiscard]] constexpr auto scaling(const vec3 &by) -> mat4
  {
    AU_EXAMPLE(scaling(vec3{2.0f, 3.0f, 4.0f}) * vec4{1.0f, 1.0f, 1.0f, 1.0f} == vec4{2.0f, 3.0f, 4.0f, 1.0f});
    return {{by.x, 0.0f, 0.0f, 0.0f}, {0.0f, by.y, 0.0f, 0.0f}, {0.0f, 0.0f, by.z, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
  }

  /** @brief The rotation @p q as a matrix. @p q has length 1. */
  [[nodiscard]] constexpr auto to_mat3(const quat &q) -> mat3
  {
    AU_EXAMPLE(to_mat3(quat{}) == mat3{});
    const f32 xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    const f32 xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    const f32 wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
    return {{1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy)},
            {2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx)},
            {2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy)}};
  }

  /** @brief The rotation as a matrix for points, without a move or a scale. */
  [[nodiscard]] constexpr auto to_mat4(const quat &q) -> mat4
  {
    const mat3 r = to_mat3(q);
    return {{r.x.x, r.x.y, r.x.z, 0.0f},
            {r.y.x, r.y.y, r.y.z, 0.0f},
            {r.z.x, r.z.y, r.z.z, 0.0f},
            {0.0f, 0.0f, 0.0f, 1.0f}};
  }

  /** @brief Scales first, then rotates, and then moves. @p rotation has length 1. */
  [[nodiscard]] constexpr auto compose(const vec3 &move, const quat &rotation, const vec3 &scale) -> mat4
  {
    AU_EXAMPLE(compose(vec3{1.0f, 0.0f, 0.0f}, quat{}, vec3{2.0f, 2.0f, 2.0f}) * vec4{1.0f, 1.0f, 1.0f, 1.0f} ==
               vec4{3.0f, 2.0f, 2.0f, 1.0f});
    const auto [x, y, z] = to_mat3(rotation);
    return {{x.x * scale.x, x.y * scale.x, x.z * scale.x, 0.0f},
            {y.x * scale.y, y.y * scale.y, y.z * scale.y, 0.0f},
            {z.x * scale.z, z.y * scale.z, z.z * scale.z, 0.0f},
            {move.x, move.y, move.z, 1.0f}};
  }

  /** @brief The rotation of @p m, whose columns have length 1 and right angles, without a mirror. */
  [[nodiscard]] auto rotation_of(const mat3 &m) -> Option<quat>;

  /** @brief Where @p m puts a point. For a matrix without perspective. */
  [[nodiscard]] constexpr auto transform_point(const mat4 &m, const vec3 &point) -> vec3
  {
    AU_EXAMPLE(transform_point(translation(vec3{1.0f, 2.0f, 3.0f}), vec3{}) == vec3{1.0f, 2.0f, 3.0f});
    const vec4 out = m * vec4{point.x, point.y, point.z, 1.0f};
    return {out.x, out.y, out.z};
  }

  /** @brief How @p m turns and scales a direction. Moving does not change it. */
  [[nodiscard]] constexpr auto transform_direction(const mat4 &m, const vec3 &direction) -> vec3
  {
    AU_EXAMPLE(transform_direction(translation(vec3{1.0f, 2.0f, 3.0f}), vec3{0.0f, 0.0f, 1.0f}) ==
               vec3{0.0f, 0.0f, 1.0f});
    const vec4 out = m * vec4{direction.x, direction.y, direction.z, 0.0f};
    return {out.x, out.y, out.z};
  }

  /** @brief Where @p m puts a point, after the division by w. Nothing if the point is at or behind the camera. */
  [[nodiscard]] auto project_point(const mat4 &m, const vec3 &point) -> Option<vec3>;

  // ---------------------------------------------------------------------------------------------------------------
  // Cameras

  /** @brief Which depth the near and the far end of what a camera sees get. The graphics API decides that. */
  enum class DepthRange : u8
  {
    ZeroToOne,     ///< WebGPU, Vulkan, Direct3D and Metal
    MinusOneToOne, ///< OpenGL and WebGL
  };

  /**
   * @brief The matrix of a camera with perspective.
   *
   * @param field_of_view from the bottom to the top, more than 0 and less than 180 degrees
   * @param aspect        width / height
   * @return nothing if it can't be: a window without a size, or not 0 < near_plane < far_plane
   */
  [[nodiscard]] auto perspective(Angle field_of_view, f32 aspect, f32 near_plane, f32 far_plane, DepthRange depth)
      -> Option<mat4>;

  /** @brief The matrix that moves the world in front of a camera at @p eye. Nothing if @p up points along the view. */
  [[nodiscard]] auto look_at(const vec3 &eye, const vec3 &target, const vec3 &up) -> Option<mat4>;
} // namespace iamath
