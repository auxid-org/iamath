/*
 * iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
 *
 * Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file iamath.h
 * @brief The iamath C API (C99).
 *
 * - The types are laid out in memory like the ones of GLM: tightly packed, matrices column by column (an IamathMat4 is
 *   16 floats), and a quaternion as x, y, z, w. Everything is right-handed, and a camera looks along -Z.
 * - Angles are in radians. iamath_radians_from_degrees() converts.
 * - Where there may be no answer, the function returns whether there is one, and *out has it. Without one, *out is all
 *   zeros. There is also none if out is NULL.
 * - Nothing here keeps a state, so every thread can call everything.
 */

#ifndef IAMATH_IAMATH_H
#define IAMATH_IAMATH_H

#include <stdbool.h>
#include <stdint.h>

#if defined(IAMATH_SHARED_BUILD)
#  if defined(_WIN32) || defined(__CYGWIN__)
#    if defined(IAMATH_BUILDING_LIBRARY)
#      define IAMATH_API __declspec(dllexport)
#    else
#      define IAMATH_API __declspec(dllimport)
#    endif
#  elif defined(IAMATH_BUILDING_LIBRARY)
#    define IAMATH_API __attribute__((visibility("default")))
#  else
#    define IAMATH_API
#  endif
#else
#  define IAMATH_API
#endif

#ifdef __cplusplus
extern "C"
{
#endif

  /* ---- Version ---- */

#define IAMATH_VERSION_MAJOR 0
#define IAMATH_VERSION_MINOR 1
#define IAMATH_VERSION_PATCH 0

/** @brief Packs a version as (major << 22) | (minor << 12) | patch. */
#define IAMATH_MAKE_VERSION(major, minor, patch)                                                                       \
  ((((uint32_t) (major)) << 22) | (((uint32_t) (minor)) << 12) | ((uint32_t) (patch)))

/** @brief The version of this header. */
#define IAMATH_HEADER_VERSION IAMATH_MAKE_VERSION(IAMATH_VERSION_MAJOR, IAMATH_VERSION_MINOR, IAMATH_VERSION_PATCH)

  /** @brief The version of the linked library, packed like IAMATH_MAKE_VERSION. */
  IAMATH_API uint32_t iamath_version(void);

  /** @brief Whether the linked library fits this header: pass IAMATH_HEADER_VERSION. */
  IAMATH_API bool iamath_check_version(uint32_t header_version);

  /* ---- Types ---- */

  typedef struct IamathVec2
  {
    float x, y;
  } IamathVec2;

  typedef struct IamathVec3
  {
    float x, y, z;
  } IamathVec3;

  typedef struct IamathVec4
  {
    float x, y, z, w;
  } IamathVec4;

  /** @brief A rotation, if its length is 1. iamath_quat_identity() does not rotate. */
  typedef struct IamathQuat
  {
    float x, y, z, w;
  } IamathQuat;

  /** @brief 3 columns of 3 numbers: x is where the X axis goes. */
  typedef struct IamathMat3
  {
    IamathVec3 x, y, z;
  } IamathMat3;

  /** @brief 4 columns of 4 numbers. The last one, w, is where the origin goes. */
  typedef struct IamathMat4
  {
    IamathVec4 x, y, z, w;
  } IamathMat4;

  /** @brief Which depth the near and the far end of what a camera sees get. The graphics API decides that. */
  typedef int32_t IamathDepthRange;
#define IAMATH_DEPTH_RANGE_ZERO_TO_ONE 0      /**< WebGPU, Vulkan, Direct3D and Metal */
#define IAMATH_DEPTH_RANGE_MINUS_ONE_TO_ONE 1 /**< OpenGL and WebGL */

  IAMATH_API float iamath_radians_from_degrees(float degrees);
  IAMATH_API float iamath_degrees_from_radians(float radians);

  /* ---- Vectors ---- */

  IAMATH_API IamathVec2 iamath_vec2_add(IamathVec2 a, IamathVec2 b);
  IAMATH_API IamathVec2 iamath_vec2_sub(IamathVec2 a, IamathVec2 b);
  IAMATH_API IamathVec2 iamath_vec2_scale(IamathVec2 v, float by);
  IAMATH_API float iamath_vec2_dot(IamathVec2 a, IamathVec2 b);
  /** @brief The length. Also right for vectors so long or so short that their square does not fit a float. */
  IAMATH_API float iamath_vec2_length(IamathVec2 v);
  IAMATH_API IamathVec3 iamath_vec3_add(IamathVec3 a, IamathVec3 b);
  IAMATH_API IamathVec3 iamath_vec3_sub(IamathVec3 a, IamathVec3 b);
  IAMATH_API IamathVec3 iamath_vec3_scale(IamathVec3 v, float by);
  IAMATH_API float iamath_vec3_dot(IamathVec3 a, IamathVec3 b);
  IAMATH_API float iamath_vec3_length(IamathVec3 v);
  IAMATH_API IamathVec4 iamath_vec4_add(IamathVec4 a, IamathVec4 b);
  IAMATH_API IamathVec4 iamath_vec4_sub(IamathVec4 a, IamathVec4 b);
  IAMATH_API IamathVec4 iamath_vec4_scale(IamathVec4 v, float by);
  IAMATH_API float iamath_vec4_dot(IamathVec4 a, IamathVec4 b);
  IAMATH_API float iamath_vec4_length(IamathVec4 v);
  IAMATH_API IamathVec3 iamath_vec3_negate(IamathVec3 v);
  /** @brief The same number three times, such as the scale for one size on all axes. */
  IAMATH_API IamathVec3 iamath_vec3_filled(float number);
  /** @brief Each number times the one in the same place. */
  IAMATH_API IamathVec3 iamath_vec3_multiply_each(IamathVec3 a, IamathVec3 b);
  /** @brief A vector with a right angle to both, by the rule of the right hand. */
  IAMATH_API IamathVec3 iamath_vec3_cross(IamathVec3 a, IamathVec3 b);
  IAMATH_API float iamath_vec3_distance(IamathVec3 from, IamathVec3 to);
  /** @brief What is at `at` on the way from `from` (0) to `to` (1). It is exactly `to` at 1. */
  IAMATH_API IamathVec3 iamath_vec3_lerp(IamathVec3 from, IamathVec3 to, float at);
  /** @brief The vector of length 1 in the same direction. false if it has no direction. */
  IAMATH_API bool iamath_vec2_normalize(IamathVec2 v, IamathVec2 *out);
  IAMATH_API bool iamath_vec3_normalize(IamathVec3 v, IamathVec3 *out);

  /* ---- Quaternions ---- */

  /** @brief Does not rotate. A quaternion of zeros is not a rotation. */
  IAMATH_API IamathQuat iamath_quat_identity(void);
  /** @brief The rotation around `axis`, counter-clockwise if it points at you. false if the axis has no direction. */
  IAMATH_API bool iamath_quat_rotation_around(IamathVec3 axis, float radians, IamathQuat *out);
  /** @brief The same rotation with length 1. false if all numbers are zero or one is not finite. */
  IAMATH_API bool iamath_quat_normalize(IamathQuat q, IamathQuat *out);
  /** @brief `first`, and then `second`. */
  IAMATH_API IamathQuat iamath_quat_rotate_then(IamathQuat first, IamathQuat second);
  /** @brief The rotation back. `q` has length 1. */
  IAMATH_API IamathQuat iamath_quat_inverse_rotation(IamathQuat q);
  /** @brief `v` after the rotation `q`, which has length 1. */
  IAMATH_API IamathVec3 iamath_quat_rotate(IamathQuat q, IamathVec3 v);
  /** @brief The rotation at `at` between two of length 1, at an even speed and the short way around. */
  IAMATH_API IamathQuat iamath_quat_slerp(IamathQuat from, IamathQuat to, float at);
  /** @brief The rotation as a matrix. `q` has length 1. */
  IAMATH_API IamathMat3 iamath_quat_to_mat3(IamathQuat q);
  /** @brief The rotation as a matrix for points, without a move or a scale. */
  IAMATH_API IamathMat4 iamath_quat_to_mat4(IamathQuat q);

  /* ---- Matrices ---- */

  /** @brief Changes nothing. */
  IAMATH_API IamathMat3 iamath_mat3_identity(void);
  IAMATH_API IamathVec3 iamath_mat3_multiply_vec3(IamathMat3 m, IamathVec3 v);
  /** @brief What does `b` first, and then `a`. */
  IAMATH_API IamathMat3 iamath_mat3_multiply(IamathMat3 a, IamathMat3 b);
  IAMATH_API IamathMat3 iamath_mat3_transpose(IamathMat3 m);
  /** @brief The matrix that undoes `m`. false if `m` makes space flat, so that nothing can undo it. */
  IAMATH_API bool iamath_mat3_inverse(IamathMat3 m, IamathMat3 *out);
  IAMATH_API IamathMat4 iamath_mat4_identity(void);
  IAMATH_API IamathVec4 iamath_mat4_multiply_vec4(IamathMat4 m, IamathVec4 v);
  IAMATH_API IamathMat4 iamath_mat4_multiply(IamathMat4 a, IamathMat4 b);
  IAMATH_API IamathMat4 iamath_mat4_transpose(IamathMat4 m);
  IAMATH_API bool iamath_mat4_inverse(IamathMat4 m, IamathMat4 *out);
  IAMATH_API IamathMat4 iamath_mat4_translation(IamathVec3 by);
  IAMATH_API IamathMat4 iamath_mat4_scaling(IamathVec3 by);
  /** @brief Scales first, then rotates, and then moves. `rotation` has length 1. */
  IAMATH_API IamathMat4 iamath_mat4_compose(IamathVec3 move, IamathQuat rotation, IamathVec3 scale);
  /** @brief The part of `m` that rotates and scales. */
  IAMATH_API IamathMat3 iamath_mat4_without_translation(IamathMat4 m);
  /** @brief The matrix for normals: with it, they keep their right angle to a surface that `m` scales unevenly. */
  IAMATH_API bool iamath_mat4_normal_matrix(IamathMat4 m, IamathMat3 *out);
  /** @brief The rotation of `m`, whose columns have length 1 and right angles, without a mirror. */
  IAMATH_API bool iamath_mat3_rotation_of(IamathMat3 m, IamathQuat *out);
  /** @brief Where `m` puts a point. For a matrix without perspective. */
  IAMATH_API IamathVec3 iamath_mat4_transform_point(IamathMat4 m, IamathVec3 point);
  /** @brief How `m` turns and scales a direction. Moving does not change it. */
  IAMATH_API IamathVec3 iamath_mat4_transform_direction(IamathMat4 m, IamathVec3 direction);
  /** @brief Where `m` puts a point, after the division by w. false if the point is at or behind the camera. */
  IAMATH_API bool iamath_mat4_project_point(IamathMat4 m, IamathVec3 point, IamathVec3 *out);

  /* ---- Cameras ---- */

  /**
   * @brief The matrix of a camera with perspective.
   *
   * field_of_view is from the bottom to the top in radians, and aspect is width / height. false if it can't be: a
   * window without a size, an angle that is not between 0 and 180 degrees, or not 0 < near_plane < far_plane.
   */
  IAMATH_API bool iamath_mat4_perspective(float field_of_view, float aspect, float near_plane, float far_plane,
                                          IamathDepthRange depth, IamathMat4 *out);
  /** @brief The matrix that moves the world in front of a camera at `eye`. false if `up` points along the view. */
  IAMATH_API bool iamath_mat4_look_at(IamathVec3 eye, IamathVec3 target, IamathVec3 up, IamathMat4 *out);

#ifdef __cplusplus
}
#endif

#endif /* IAMATH_IAMATH_H */
