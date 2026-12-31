/*
 * iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
 *
 * Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file iamath.hpp
 * @brief iamath for C++17 programs of any compiler, header-only on top of iamath.h.
 *
 * It has the names of the module `iamath`, with std::optional for au::Option. Everything short is computed right here,
 * and only the rest calls the shared library. One file must use either this header or the module.
 */

#pragma once

#include <iamath/iamath.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
#include <type_traits>

namespace iamath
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

    constexpr auto operator==(const Vector2 &other) const -> bool
    {
      return x == other.x && y == other.y;
    }

    constexpr auto operator!=(const Vector2 &other) const -> bool
    {
      return !(*this == other);
    }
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

    constexpr auto operator==(const Vector3 &other) const -> bool
    {
      return x == other.x && y == other.y && z == other.z;
    }

    constexpr auto operator!=(const Vector3 &other) const -> bool
    {
      return !(*this == other);
    }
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

    constexpr auto operator==(const Vector4 &other) const -> bool
    {
      return x == other.x && y == other.y && z == other.z && w == other.w;
    }

    constexpr auto operator!=(const Vector4 &other) const -> bool
    {
      return !(*this == other);
    }
  };

  using vec2 = Vector2<float>;
  using vec3 = Vector3<float>;
  using vec4 = Vector4<float>;
  using dvec2 = Vector2<double>;
  using dvec3 = Vector3<double>;
  using dvec4 = Vector4<double>;
  using ivec2 = Vector2<std::int32_t>;
  using ivec3 = Vector3<std::int32_t>;
  using ivec4 = Vector4<std::int32_t>;
  using uvec2 = Vector2<std::uint32_t>;
  using uvec3 = Vector3<std::uint32_t>;
  using uvec4 = Vector4<std::uint32_t>;
  using u16vec4 = Vector4<std::uint16_t>;
  using u8vec4 = Vector4<std::uint8_t>;

  /** @brief A rotation, if its length is 1. Without values, it does not rotate. */
  struct quat
  {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
    float w{1.0f};

    constexpr quat() = default;

    constexpr quat(float x_value, float y_value, float z_value, float w_value)
        : x(x_value), y(y_value), z(z_value), w(w_value)
    {
    }

    constexpr auto operator==(const quat &other) const -> bool
    {
      return x == other.x && y == other.y && z == other.z && w == other.w;
    }

    constexpr auto operator!=(const quat &other) const -> bool
    {
      return !(*this == other);
    }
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

    constexpr auto operator==(const mat3 &other) const -> bool
    {
      return x == other.x && y == other.y && z == other.z;
    }

    constexpr auto operator!=(const mat3 &other) const -> bool
    {
      return !(*this == other);
    }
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

    constexpr auto operator==(const mat4 &other) const -> bool
    {
      return x == other.x && y == other.y && z == other.z && w == other.w;
    }

    constexpr auto operator!=(const mat4 &other) const -> bool
    {
      return !(*this == other);
    }
  };

  static_assert(sizeof(vec2) == 8 && sizeof(vec3) == 12 && sizeof(vec4) == 16 && sizeof(quat) == 16);
  static_assert(sizeof(mat3) == 36 && sizeof(mat4) == 64 && sizeof(u16vec4) == 8 && alignof(mat4) == 4);
  static_assert(std::is_trivially_copyable_v<mat4> && std::is_standard_layout_v<mat4>);

  namespace detail
  {
    // Between a type of this header and its twin in iamath.h, in both directions.
    template<typename To, typename From> [[nodiscard]] auto convert(const From &value) -> To
    {
      static_assert(sizeof(To) == sizeof(From) && std::is_trivially_copyable_v<To> &&
                    std::is_trivially_copyable_v<From>);
      To out;
      std::memcpy(static_cast<void *>(&out), &value, sizeof(To));
      return out;
    }
  } // namespace detail

  /** @brief An angle that knows its unit, so that degrees are never taken for radians. */
  class Angle
  {
public:
    [[nodiscard]] static constexpr auto from_degrees(float degrees) -> Angle
    {
      return Angle(degrees * (PI / 180.0f));
    }

    [[nodiscard]] static constexpr auto from_radians(float radians) -> Angle
    {
      return Angle(radians);
    }

    [[nodiscard]] constexpr auto in_degrees() const -> float
    {
      return m_radians * (180.0f / PI);
    }

    [[nodiscard]] constexpr auto in_radians() const -> float
    {
      return m_radians;
    }

    static constexpr float PI = 3.14159265358979323846f;

private:
    explicit constexpr Angle(float radians) : m_radians(radians)
    {
    }

    float m_radians;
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
  [[nodiscard]] constexpr auto filled(float number) -> vec3
  {
    return {number, number, number};
  }

  /** @brief Each number times the one in the same place. */
  [[nodiscard]] constexpr auto multiply_each(const vec3 &a, const vec3 &b) -> vec3
  {
    return {a.x * b.x, a.y * b.y, a.z * b.z};
  }

  [[nodiscard]] constexpr auto dot(const vec2 &a, const vec2 &b) -> float
  {
    return a.x * b.x + a.y * b.y;
  }

  [[nodiscard]] constexpr auto dot(const vec3 &a, const vec3 &b) -> float
  {
    return a.x * b.x + a.y * b.y + a.z * b.z;
  }

  [[nodiscard]] constexpr auto dot(const vec4 &a, const vec4 &b) -> float
  {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
  }

  /** @brief A vector with a right angle to both, by the rule of the right hand. */
  [[nodiscard]] constexpr auto cross(const vec3 &a, const vec3 &b) -> vec3
  {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
  }

  /** @brief The length. Also right for vectors so long or so short that their square does not fit an float. */
  [[nodiscard]] inline auto length(const vec2 &v) -> float
  {
    return iamath_vec2_length(detail::convert<IamathVec2>(v));
  }

  [[nodiscard]] inline auto length(const vec3 &v) -> float
  {
    return iamath_vec3_length(detail::convert<IamathVec3>(v));
  }

  [[nodiscard]] inline auto length(const vec4 &v) -> float
  {
    return iamath_vec4_length(detail::convert<IamathVec4>(v));
  }

  [[nodiscard]] inline auto distance(const vec3 &from, const vec3 &to) -> float
  {
    return iamath_vec3_distance(detail::convert<IamathVec3>(from), detail::convert<IamathVec3>(to));
  }

  /** @brief The vector of length 1 in the same direction, or nothing if it has no direction. */
  [[nodiscard]] inline auto normalize(const vec2 &v) -> std::optional<vec2>
  {
    IamathVec2 out;
    if (!iamath_vec2_normalize(detail::convert<IamathVec2>(v), &out))
      return std::nullopt;
    return detail::convert<vec2>(out);
  }

  [[nodiscard]] inline auto normalize(const vec3 &v) -> std::optional<vec3>
  {
    IamathVec3 out;
    if (!iamath_vec3_normalize(detail::convert<IamathVec3>(v), &out))
      return std::nullopt;
    return detail::convert<vec3>(out);
  }

  /** @brief What is at @p at on the way from @p from (0) to @p to (1). It is exactly @p to at 1. */
  [[nodiscard]] constexpr auto lerp(const vec3 &from, const vec3 &to, float at) -> vec3
  {
    return from * (1.0f - at) + to * at;
  }

  // ---------------------------------------------------------------------------------------------------------------
  // Quaternions

  /** @brief The rotation around @p axis, counter-clockwise if it points at you. Nothing if the axis has no direction.
   */
  [[nodiscard]] inline auto rotation_around(const vec3 &axis, Angle angle) -> std::optional<quat>
  {
    IamathQuat out;
    if (!iamath_quat_rotation_around(detail::convert<IamathVec3>(axis), angle.in_radians(), &out))
      return std::nullopt;
    return detail::convert<quat>(out);
  }

  /** @brief The same rotation with length 1, or nothing if all numbers are zero or one is not finite. */
  [[nodiscard]] inline auto normalize(const quat &q) -> std::optional<quat>
  {
    IamathQuat out;
    if (!iamath_quat_normalize(detail::convert<IamathQuat>(q), &out))
      return std::nullopt;
    return detail::convert<quat>(out);
  }

  /** @brief @p first, and then @p second. */
  [[nodiscard]] constexpr auto rotate_then(const quat &first, const quat &second) -> quat
  {
    const quat &a = second;
    const quat &b = first;
    return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z,
            a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
  }

  /** @brief The rotation back. @p q has length 1. */
  [[nodiscard]] constexpr auto inverse_rotation(const quat &q) -> quat
  {
    return {-q.x, -q.y, -q.z, q.w};
  }

  /** @brief @p v after the rotation @p q, which has length 1. */
  [[nodiscard]] constexpr auto rotate(const quat &q, const vec3 &v) -> vec3
  {
    const vec3 axis{q.x, q.y, q.z};
    const vec3 twice = cross(axis, v) * 2.0f;
    return v + twice * q.w + cross(axis, twice);
  }

  /** @brief The rotation at @p at between two of length 1, at an even speed and the short way around. */
  [[nodiscard]] inline auto slerp(const quat &from, const quat &to, float at) -> quat
  {
    return detail::convert<quat>(
        iamath_quat_slerp(detail::convert<IamathQuat>(from), detail::convert<IamathQuat>(to), at));
  }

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
  [[nodiscard]] inline auto inverse(const mat3 &m) -> std::optional<mat3>
  {
    IamathMat3 out;
    if (!iamath_mat3_inverse(detail::convert<IamathMat3>(m), &out))
      return std::nullopt;
    return detail::convert<mat3>(out);
  }

  [[nodiscard]] inline auto inverse(const mat4 &m) -> std::optional<mat4>
  {
    IamathMat4 out;
    if (!iamath_mat4_inverse(detail::convert<IamathMat4>(m), &out))
      return std::nullopt;
    return detail::convert<mat4>(out);
  }

  [[nodiscard]] constexpr auto translation(const vec3 &by) -> mat4
  {
    return {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {by.x, by.y, by.z, 1.0f}};
  }

  /** @brief The 16 numbers of a matrix, column by column. */
  [[nodiscard]] constexpr auto to_numbers(const mat4 &m) -> std::array<float, 16>
  {
    return {m.x.x, m.x.y, m.x.z, m.x.w, m.y.x, m.y.y, m.y.z, m.y.w,
            m.z.x, m.z.y, m.z.z, m.z.w, m.w.x, m.w.y, m.w.z, m.w.w};
  }

  /** @brief The matrix with these 16 numbers, column by column. */
  [[nodiscard]] constexpr auto from_numbers(const std::array<float, 16> &n) -> mat4
  {
    return {
        {n[0], n[1], n[2], n[3]}, {n[4], n[5], n[6], n[7]}, {n[8], n[9], n[10], n[11]}, {n[12], n[13], n[14], n[15]}};
  }

  /** @brief The part of @p m that rotates and scales. */
  [[nodiscard]] constexpr auto without_translation(const mat4 &m) -> mat3
  {
    return {{m.x.x, m.x.y, m.x.z}, {m.y.x, m.y.y, m.y.z}, {m.z.x, m.z.y, m.z.z}};
  }

  /** @brief The matrix for normals: with it, they keep their right angle to a surface that @p m scales unevenly. */
  [[nodiscard]] inline auto normal_matrix(const mat4 &m) -> std::optional<mat3>
  {
    IamathMat3 out;
    if (!iamath_mat4_normal_matrix(detail::convert<IamathMat4>(m), &out))
      return std::nullopt;
    return detail::convert<mat3>(out);
  }

  [[nodiscard]] constexpr auto scaling(const vec3 &by) -> mat4
  {
    return {{by.x, 0.0f, 0.0f, 0.0f}, {0.0f, by.y, 0.0f, 0.0f}, {0.0f, 0.0f, by.z, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
  }

  /** @brief The rotation @p q as a matrix. @p q has length 1. */
  [[nodiscard]] constexpr auto to_mat3(const quat &q) -> mat3
  {
    const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    const float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    const float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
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
    const auto [x, y, z] = to_mat3(rotation);
    return {{x.x * scale.x, x.y * scale.x, x.z * scale.x, 0.0f},
            {y.x * scale.y, y.y * scale.y, y.z * scale.y, 0.0f},
            {z.x * scale.z, z.y * scale.z, z.z * scale.z, 0.0f},
            {move.x, move.y, move.z, 1.0f}};
  }

  /** @brief The rotation of @p m, whose columns have length 1 and right angles, without a mirror. */
  [[nodiscard]] inline auto rotation_of(const mat3 &m) -> std::optional<quat>
  {
    IamathQuat out;
    if (!iamath_mat3_rotation_of(detail::convert<IamathMat3>(m), &out))
      return std::nullopt;
    return detail::convert<quat>(out);
  }

  /** @brief Where @p m puts a point. For a matrix without perspective. */
  [[nodiscard]] constexpr auto transform_point(const mat4 &m, const vec3 &point) -> vec3
  {
    const vec4 out = m * vec4{point.x, point.y, point.z, 1.0f};
    return {out.x, out.y, out.z};
  }

  /** @brief How @p m turns and scales a direction. Moving does not change it. */
  [[nodiscard]] constexpr auto transform_direction(const mat4 &m, const vec3 &direction) -> vec3
  {
    const vec4 out = m * vec4{direction.x, direction.y, direction.z, 0.0f};
    return {out.x, out.y, out.z};
  }

  /** @brief Where @p m puts a point, after the division by w. Nothing if the point is at or behind the camera. */
  [[nodiscard]] inline auto project_point(const mat4 &m, const vec3 &point) -> std::optional<vec3>
  {
    IamathVec3 out;
    if (!iamath_mat4_project_point(detail::convert<IamathMat4>(m), detail::convert<IamathVec3>(point), &out))
      return std::nullopt;
    return detail::convert<vec3>(out);
  }

  // ---------------------------------------------------------------------------------------------------------------
  // Cameras

  /** @brief Which depth the near and the far end of what a camera sees get. The graphics API decides that. */
  enum class DepthRange : std::uint8_t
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
  [[nodiscard]] inline auto perspective(Angle field_of_view, float aspect, float near_plane, float far_plane,
                                        DepthRange depth) -> std::optional<mat4>
  {
    IamathMat4 out;
    if (!iamath_mat4_perspective(field_of_view.in_radians(), aspect, near_plane, far_plane,
                                 static_cast<IamathDepthRange>(depth), &out))
      return std::nullopt;
    return detail::convert<mat4>(out);
  }

  /** @brief The matrix that moves the world in front of a camera at @p eye. Nothing if @p up points along the view. */
  [[nodiscard]] inline auto look_at(const vec3 &eye, const vec3 &target, const vec3 &up) -> std::optional<mat4>
  {
    IamathMat4 out;
    if (!iamath_mat4_look_at(detail::convert<IamathVec3>(eye), detail::convert<IamathVec3>(target),
                             detail::convert<IamathVec3>(up), &out))
      return std::nullopt;
    return detail::convert<mat4>(out);
  }
} // namespace iamath
