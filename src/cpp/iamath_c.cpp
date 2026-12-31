// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

#include <iamath/iamath.h>

#include <auxid/macros.hpp>

import auxid;
import auxid.capi;
import iamath;

AU_PROFILE(trusted, "the border to C: it checks every pointer for null, and believes that one that is not null points "
                    "to a value of its type");

namespace capi = au::capi;
using iamath::Angle;

namespace
{
  [[nodiscard]] auto cpp(const IamathVec2 &value) -> iamath::vec2
  {
    return capi::to_c<iamath::vec2>(value);
  }

  [[nodiscard]] auto cpp(const IamathVec3 &value) -> iamath::vec3
  {
    return capi::to_c<iamath::vec3>(value);
  }

  [[nodiscard]] auto cpp(const IamathVec4 &value) -> iamath::vec4
  {
    return capi::to_c<iamath::vec4>(value);
  }

  [[nodiscard]] auto cpp(const IamathQuat &value) -> iamath::quat
  {
    return capi::to_c<iamath::quat>(value);
  }

  [[nodiscard]] auto cpp(const IamathMat3 &value) -> iamath::mat3
  {
    return capi::to_c<iamath::mat3>(value);
  }

  [[nodiscard]] auto cpp(const IamathMat4 &value) -> iamath::mat4
  {
    return capi::to_c<iamath::mat4>(value);
  }

  // Gives the answer to the caller, or zeros if there is none.
  template<typename C, typename Cpp> [[nodiscard]] auto answer(const au::Option<Cpp> &value, C *out) -> bool
  {
    if (out == nullptr)
      return false;
    *out = value.has_value() ? capi::to_c<C>(*value) : C{};
    return value.has_value();
  }
} // namespace

uint32_t iamath_version(void)
{
  return IAMATH_HEADER_VERSION;
}

bool iamath_check_version(uint32_t header_version)
{
  return capi::is_compatible(header_version, IAMATH_HEADER_VERSION);
}

float iamath_radians_from_degrees(float degrees)
{
  return Angle::from_degrees(degrees).in_radians();
}

float iamath_degrees_from_radians(float radians)
{
  return Angle::from_radians(radians).in_degrees();
}

// ---- Vectors

IamathVec2 iamath_vec2_add(IamathVec2 a, IamathVec2 b)
{
  return capi::to_c<IamathVec2>(cpp(a) + cpp(b));
}

IamathVec2 iamath_vec2_sub(IamathVec2 a, IamathVec2 b)
{
  return capi::to_c<IamathVec2>(cpp(a) - cpp(b));
}

IamathVec2 iamath_vec2_scale(IamathVec2 v, float by)
{
  return capi::to_c<IamathVec2>(cpp(v) * by);
}

float iamath_vec2_dot(IamathVec2 a, IamathVec2 b)
{
  return iamath::dot(cpp(a), cpp(b));
}

float iamath_vec2_length(IamathVec2 v)
{
  return iamath::length(cpp(v));
}

IamathVec3 iamath_vec3_add(IamathVec3 a, IamathVec3 b)
{
  return capi::to_c<IamathVec3>(cpp(a) + cpp(b));
}

IamathVec3 iamath_vec3_sub(IamathVec3 a, IamathVec3 b)
{
  return capi::to_c<IamathVec3>(cpp(a) - cpp(b));
}

IamathVec3 iamath_vec3_scale(IamathVec3 v, float by)
{
  return capi::to_c<IamathVec3>(cpp(v) * by);
}

float iamath_vec3_dot(IamathVec3 a, IamathVec3 b)
{
  return iamath::dot(cpp(a), cpp(b));
}

float iamath_vec3_length(IamathVec3 v)
{
  return iamath::length(cpp(v));
}

IamathVec4 iamath_vec4_add(IamathVec4 a, IamathVec4 b)
{
  return capi::to_c<IamathVec4>(cpp(a) + cpp(b));
}

IamathVec4 iamath_vec4_sub(IamathVec4 a, IamathVec4 b)
{
  return capi::to_c<IamathVec4>(cpp(a) - cpp(b));
}

IamathVec4 iamath_vec4_scale(IamathVec4 v, float by)
{
  return capi::to_c<IamathVec4>(cpp(v) * by);
}

float iamath_vec4_dot(IamathVec4 a, IamathVec4 b)
{
  return iamath::dot(cpp(a), cpp(b));
}

float iamath_vec4_length(IamathVec4 v)
{
  return iamath::length(cpp(v));
}

IamathVec3 iamath_vec3_negate(IamathVec3 v)
{
  return capi::to_c<IamathVec3>(-cpp(v));
}

IamathVec3 iamath_vec3_filled(float number)
{
  return capi::to_c<IamathVec3>(iamath::filled(number));
}

IamathVec3 iamath_vec3_multiply_each(IamathVec3 a, IamathVec3 b)
{
  return capi::to_c<IamathVec3>(iamath::multiply_each(cpp(a), cpp(b)));
}

IamathVec3 iamath_vec3_cross(IamathVec3 a, IamathVec3 b)
{
  return capi::to_c<IamathVec3>(iamath::cross(cpp(a), cpp(b)));
}

float iamath_vec3_distance(IamathVec3 from, IamathVec3 to)
{
  return iamath::distance(cpp(from), cpp(to));
}

IamathVec3 iamath_vec3_lerp(IamathVec3 from, IamathVec3 to, float at)
{
  return capi::to_c<IamathVec3>(iamath::lerp(cpp(from), cpp(to), at));
}

bool iamath_vec2_normalize(IamathVec2 v, IamathVec2 *out)
{
  return answer(iamath::normalize(cpp(v)), out);
}

bool iamath_vec3_normalize(IamathVec3 v, IamathVec3 *out)
{
  return answer(iamath::normalize(cpp(v)), out);
}

// ---- Quaternions

IamathQuat iamath_quat_identity(void)
{
  return capi::to_c<IamathQuat>(iamath::quat{});
}

bool iamath_quat_rotation_around(IamathVec3 axis, float radians, IamathQuat *out)
{
  return answer(iamath::rotation_around(cpp(axis), Angle::from_radians(radians)), out);
}

bool iamath_quat_normalize(IamathQuat q, IamathQuat *out)
{
  return answer(iamath::normalize(cpp(q)), out);
}

IamathQuat iamath_quat_rotate_then(IamathQuat first, IamathQuat second)
{
  return capi::to_c<IamathQuat>(iamath::rotate_then(cpp(first), cpp(second)));
}

IamathQuat iamath_quat_inverse_rotation(IamathQuat q)
{
  return capi::to_c<IamathQuat>(iamath::inverse_rotation(cpp(q)));
}

IamathVec3 iamath_quat_rotate(IamathQuat q, IamathVec3 v)
{
  return capi::to_c<IamathVec3>(iamath::rotate(cpp(q), cpp(v)));
}

IamathQuat iamath_quat_slerp(IamathQuat from, IamathQuat to, float at)
{
  return capi::to_c<IamathQuat>(iamath::slerp(cpp(from), cpp(to), at));
}

IamathMat3 iamath_quat_to_mat3(IamathQuat q)
{
  return capi::to_c<IamathMat3>(iamath::to_mat3(cpp(q)));
}

IamathMat4 iamath_quat_to_mat4(IamathQuat q)
{
  return capi::to_c<IamathMat4>(iamath::to_mat4(cpp(q)));
}

// ---- Matrices

IamathMat3 iamath_mat3_identity(void)
{
  return capi::to_c<IamathMat3>(iamath::mat3{});
}

IamathVec3 iamath_mat3_multiply_vec3(IamathMat3 m, IamathVec3 v)
{
  return capi::to_c<IamathVec3>(cpp(m) * cpp(v));
}

IamathMat3 iamath_mat3_multiply(IamathMat3 a, IamathMat3 b)
{
  return capi::to_c<IamathMat3>(cpp(a) * cpp(b));
}

IamathMat3 iamath_mat3_transpose(IamathMat3 m)
{
  return capi::to_c<IamathMat3>(iamath::transpose(cpp(m)));
}

bool iamath_mat3_inverse(IamathMat3 m, IamathMat3 *out)
{
  return answer(iamath::inverse(cpp(m)), out);
}

IamathMat4 iamath_mat4_identity(void)
{
  return capi::to_c<IamathMat4>(iamath::mat4{});
}

IamathVec4 iamath_mat4_multiply_vec4(IamathMat4 m, IamathVec4 v)
{
  return capi::to_c<IamathVec4>(cpp(m) * cpp(v));
}

IamathMat4 iamath_mat4_multiply(IamathMat4 a, IamathMat4 b)
{
  return capi::to_c<IamathMat4>(cpp(a) * cpp(b));
}

IamathMat4 iamath_mat4_transpose(IamathMat4 m)
{
  return capi::to_c<IamathMat4>(iamath::transpose(cpp(m)));
}

bool iamath_mat4_inverse(IamathMat4 m, IamathMat4 *out)
{
  return answer(iamath::inverse(cpp(m)), out);
}

IamathMat4 iamath_mat4_translation(IamathVec3 by)
{
  return capi::to_c<IamathMat4>(iamath::translation(cpp(by)));
}

IamathMat4 iamath_mat4_scaling(IamathVec3 by)
{
  return capi::to_c<IamathMat4>(iamath::scaling(cpp(by)));
}

IamathMat4 iamath_mat4_compose(IamathVec3 move, IamathQuat rotation, IamathVec3 scale)
{
  return capi::to_c<IamathMat4>(iamath::compose(cpp(move), cpp(rotation), cpp(scale)));
}

IamathMat3 iamath_mat4_without_translation(IamathMat4 m)
{
  return capi::to_c<IamathMat3>(iamath::without_translation(cpp(m)));
}

bool iamath_mat4_normal_matrix(IamathMat4 m, IamathMat3 *out)
{
  return answer(iamath::normal_matrix(cpp(m)), out);
}

bool iamath_mat3_rotation_of(IamathMat3 m, IamathQuat *out)
{
  return answer(iamath::rotation_of(cpp(m)), out);
}

IamathVec3 iamath_mat4_transform_point(IamathMat4 m, IamathVec3 point)
{
  return capi::to_c<IamathVec3>(iamath::transform_point(cpp(m), cpp(point)));
}

IamathVec3 iamath_mat4_transform_direction(IamathMat4 m, IamathVec3 direction)
{
  return capi::to_c<IamathVec3>(iamath::transform_direction(cpp(m), cpp(direction)));
}

bool iamath_mat4_project_point(IamathMat4 m, IamathVec3 point, IamathVec3 *out)
{
  return answer(iamath::project_point(cpp(m), cpp(point)), out);
}

// ---- Cameras

bool iamath_mat4_perspective(float field_of_view, float aspect, float near_plane, float far_plane,
                             IamathDepthRange depth, IamathMat4 *out)
{
  if (depth != IAMATH_DEPTH_RANGE_ZERO_TO_ONE && depth != IAMATH_DEPTH_RANGE_MINUS_ONE_TO_ONE)
    return answer(au::Option<iamath::mat4>(), out);
  const auto range =
      depth == IAMATH_DEPTH_RANGE_ZERO_TO_ONE ? iamath::DepthRange::ZeroToOne : iamath::DepthRange::MinusOneToOne;
  return answer(iamath::perspective(Angle::from_radians(field_of_view), aspect, near_plane, far_plane, range), out);
}

bool iamath_mat4_look_at(IamathVec3 eye, IamathVec3 target, IamathVec3 up, IamathMat4 *out)
{
  return answer(iamath::look_at(cpp(eye), cpp(target), cpp(up)), out);
}
