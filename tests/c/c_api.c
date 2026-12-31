/*
 * iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
 *
 * Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* Uses every function of iamath.h, also where there is no answer. */

#include <iamath/iamath.h>

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int failures = 0;

static void expect(bool ok, const char *what)
{
  if (!ok)
  {
    printf("FAILED: %s\n", what);
    ++failures;
  }
}

/* All types here are nothing but floats. */
static bool is_near(const void *a, const void *b, size_t size)
{
  float x[16];
  float y[16];
  size_t i;
  memcpy(x, a, size);
  memcpy(y, b, size);
  for (i = 0; i < size / sizeof(float); ++i)
    if (!(fabsf(x[i] - y[i]) < 1e-5f))
      return false;
  return true;
}

#define EXPECT_NEAR(got, wanted, what) expect(is_near(&(got), &(wanted), sizeof(wanted)), what)

static void test_version(void)
{
  expect(iamath_version() == IAMATH_HEADER_VERSION, "version");
  expect(iamath_check_version(IAMATH_HEADER_VERSION), "the same version fits");
  expect(!iamath_check_version(IAMATH_MAKE_VERSION(1023, 0, 0)), "another major version does not fit");
}

static void test_vectors(void)
{
  const IamathVec2 a2 = {1, 2}, b2 = {3, 4}, sum2 = {4, 6}, less2 = {-2, -2}, twice2 = {2, 4};
  const IamathVec3 a3 = {1, 2, 3}, b3 = {4, 5, 6}, sum3 = {5, 7, 9}, less3 = {-3, -3, -3}, twice3 = {2, 4, 6};
  const IamathVec4 a4 = {1, 2, 3, 4}, b4 = {5, 6, 7, 8}, sum4 = {6, 8, 10, 12}, less4 = {-4, -4, -4, -4};
  const IamathVec4 twice4 = {2, 4, 6, 8};
  const IamathVec3 zero = {0, 0, 0}, x = {1, 0, 0}, y = {0, 1, 0}, z = {0, 0, 1};
  const IamathVec3 minus3 = {-1, -2, -3}, each = {4, 10, 18}, middle = {2.5f, 3.5f, 4.5f}, same = {7, 7, 7};
  const IamathVec2 long2 = {3, 4}, unit2 = {0.6f, 0.8f}, zero2 = {0, 0};
  const IamathVec3 long3 = {0, 3, 4}, unit3 = {0, 0.6f, 0.8f};
  const IamathVec4 long4 = {0, 0, 3, 4};
  IamathVec2 got2;
  IamathVec3 got3;
  IamathVec4 got4;

  got2 = iamath_vec2_add(a2, b2);
  EXPECT_NEAR(got2, sum2, "vec2 add");
  got2 = iamath_vec2_sub(a2, b2);
  EXPECT_NEAR(got2, less2, "vec2 sub");
  got2 = iamath_vec2_scale(a2, 2);
  EXPECT_NEAR(got2, twice2, "vec2 scale");
  got3 = iamath_vec3_add(a3, b3);
  EXPECT_NEAR(got3, sum3, "vec3 add");
  got3 = iamath_vec3_sub(a3, b3);
  EXPECT_NEAR(got3, less3, "vec3 sub");
  got3 = iamath_vec3_scale(a3, 2);
  EXPECT_NEAR(got3, twice3, "vec3 scale");
  got4 = iamath_vec4_add(a4, b4);
  EXPECT_NEAR(got4, sum4, "vec4 add");
  got4 = iamath_vec4_sub(a4, b4);
  EXPECT_NEAR(got4, less4, "vec4 sub");
  got4 = iamath_vec4_scale(a4, 2);
  EXPECT_NEAR(got4, twice4, "vec4 scale");
  got3 = iamath_vec3_negate(a3);
  EXPECT_NEAR(got3, minus3, "negate");
  got3 = iamath_vec3_filled(7);
  EXPECT_NEAR(got3, same, "filled");
  got3 = iamath_vec3_multiply_each(a3, b3);
  EXPECT_NEAR(got3, each, "multiply_each");
  got3 = iamath_vec3_cross(x, y);
  EXPECT_NEAR(got3, z, "cross");
  got3 = iamath_vec3_lerp(a3, b3, 0.5f);
  EXPECT_NEAR(got3, middle, "lerp");

  expect(iamath_vec2_dot(a2, b2) == 11, "vec2 dot");
  expect(iamath_vec3_dot(a3, b3) == 32, "vec3 dot");
  expect(iamath_vec4_dot(a4, b4) == 70, "vec4 dot");
  expect(iamath_vec2_length(long2) == 5, "vec2 length");
  expect(iamath_vec3_length(long3) == 5, "vec3 length");
  expect(iamath_vec4_length(long4) == 5, "vec4 length");
  expect(iamath_vec3_distance(a3, a3) == 0, "distance");

  expect(iamath_vec2_normalize(long2, &got2), "vec2 normalize");
  EXPECT_NEAR(got2, unit2, "vec2 normalize");
  expect(iamath_vec3_normalize(long3, &got3), "vec3 normalize");
  EXPECT_NEAR(got3, unit3, "vec3 normalize");
  expect(!iamath_vec2_normalize(zero2, &got2), "no direction in 2D");
  EXPECT_NEAR(got2, zero2, "zeros without an answer in 2D");
  expect(!iamath_vec3_normalize(zero, &got3), "no direction");
  EXPECT_NEAR(got3, zero, "zeros without an answer");
  expect(!iamath_vec3_normalize(long3, NULL), "no place for the answer");
}

static void test_quaternions(void)
{
  const IamathVec3 x = {1, 0, 0}, y = {0, 1, 0}, z = {0, 0, 1}, zero = {0, 0, 0};
  const float quarter = iamath_radians_from_degrees(90);
  const IamathQuat none = iamath_quat_identity();
  const IamathQuat zeros = {0, 0, 0, 0}, double_none = {0, 0, 0, 2};
  IamathQuat turn, half, got;
  IamathVec3 moved;
  IamathMat3 m3, unit3;
  IamathMat4 m4;

  expect(fabsf(iamath_degrees_from_radians(quarter) - 90) < 1e-4f, "degrees and back");
  expect(iamath_quat_rotation_around(z, quarter, &turn), "rotation_around");
  expect(!iamath_quat_rotation_around(zero, quarter, &got), "an axis without a direction");
  moved = iamath_quat_rotate(turn, x);
  EXPECT_NEAR(moved, y, "rotate");
  got = iamath_quat_rotate_then(turn, iamath_quat_inverse_rotation(turn));
  EXPECT_NEAR(got, none, "there and back");
  expect(iamath_quat_normalize(double_none, &got), "quat normalize");
  EXPECT_NEAR(got, none, "quat normalize");
  expect(!iamath_quat_normalize(zeros, &got), "zeros are not a rotation");
  half = iamath_quat_slerp(none, turn, 0.5f);
  got = iamath_quat_rotate_then(half, half);
  EXPECT_NEAR(got, turn, "slerp");

  m3 = iamath_quat_to_mat3(turn);
  moved = iamath_mat3_multiply_vec3(m3, x);
  EXPECT_NEAR(moved, y, "to_mat3");
  expect(iamath_mat3_rotation_of(m3, &got), "rotation_of");
  EXPECT_NEAR(got, turn, "rotation_of");
  m4 = iamath_quat_to_mat4(turn);
  moved = iamath_mat4_transform_direction(m4, x);
  EXPECT_NEAR(moved, y, "to_mat4");
  unit3 = iamath_mat3_identity();
  m3 = iamath_mat3_multiply(m3, iamath_mat3_transpose(m3));
  EXPECT_NEAR(m3, unit3, "the transpose of a rotation undoes it");
}

static void test_matrices(void)
{
  const IamathVec3 move = {1, 2, 3}, scale = {2, 3, 4}, one = {1, 1, 1}, zero = {0, 0, 0};
  const IamathVec3 placed = {3, 5, 7};
  const IamathVec4 one4 = {1, 1, 1, 1}, placed4 = {3, 5, 7, 1};
  const IamathMat4 unit = iamath_mat4_identity();
  const IamathMat3 unit3 = iamath_mat3_identity();
  const IamathMat4 all = iamath_mat4_multiply(iamath_mat4_translation(move), iamath_mat4_scaling(scale));
  const IamathMat4 composed = iamath_mat4_compose(move, iamath_quat_identity(), scale);
  const IamathMat4 flat = iamath_mat4_scaling(zero);
  IamathMat4 got, back;
  IamathMat3 got3, back3;
  IamathVec3 point;
  IamathVec4 point4;

  EXPECT_NEAR(all, composed, "compose");
  expect(all.w.x == 1 && all.w.y == 2 && all.w.z == 3, "the last column moves");
  point = iamath_mat4_transform_point(all, one);
  EXPECT_NEAR(point, placed, "transform_point");
  point4 = iamath_mat4_multiply_vec4(all, one4);
  EXPECT_NEAR(point4, placed4, "matrix times vector");
  expect(iamath_mat4_inverse(all, &back), "inverse");
  got = iamath_mat4_multiply(all, back);
  EXPECT_NEAR(got, unit, "inverse");
  expect(!iamath_mat4_inverse(flat, &back), "a flat matrix has no inverse");
  got = iamath_mat4_transpose(iamath_mat4_transpose(all));
  EXPECT_NEAR(got, all, "transpose twice");
  got3 = iamath_mat4_without_translation(all);
  expect(iamath_mat3_inverse(got3, &back3), "mat3 inverse");
  got3 = iamath_mat3_multiply(got3, back3);
  EXPECT_NEAR(got3, unit3, "mat3 inverse");
  expect(iamath_mat4_normal_matrix(all, &got3), "normal_matrix");
  EXPECT_NEAR(got3, back3, "the normal matrix of a scale is its inverse");
  expect(!iamath_mat3_inverse(iamath_mat4_without_translation(flat), &back3), "a flat mat3 has no inverse");
}

static void test_cameras(void)
{
  const IamathVec3 eye = {0, 0, 5}, origin = {0, 0, 0}, up = {0, 1, 0}, ahead = {0, 0, -5}, behind = {0, 0, 9};
  const float angle = iamath_radians_from_degrees(60);
  IamathMat4 view, projection, both;
  IamathVec3 point;

  expect(iamath_mat4_look_at(eye, origin, up, &view), "look_at");
  point = iamath_mat4_transform_point(view, origin);
  EXPECT_NEAR(point, ahead, "look_at");
  expect(!iamath_mat4_look_at(eye, eye, up, &view), "looking at itself");
  expect(iamath_mat4_look_at(eye, origin, up, &view), "look_at again");

  expect(iamath_mat4_perspective(angle, 1.5f, 5, 100, IAMATH_DEPTH_RANGE_ZERO_TO_ONE, &projection), "perspective");
  both = iamath_mat4_multiply(projection, view);
  expect(iamath_mat4_project_point(both, origin, &point), "project_point");
  expect(fabsf(point.z) < 1e-5f, "the near plane is at 0");
  expect(!iamath_mat4_project_point(both, behind, &point), "behind the camera");
  expect(iamath_mat4_perspective(angle, 1.5f, 5, 100, IAMATH_DEPTH_RANGE_MINUS_ONE_TO_ONE, &projection), "OpenGL");
  both = iamath_mat4_multiply(projection, view);
  expect(iamath_mat4_project_point(both, origin, &point), "project_point for OpenGL");
  expect(fabsf(point.z + 1) < 1e-5f, "the near plane is at -1");
  expect(!iamath_mat4_perspective(angle, 0, 5, 100, IAMATH_DEPTH_RANGE_ZERO_TO_ONE, &projection), "no width");
  expect(!iamath_mat4_perspective(angle, 1, 5, 100, 7, &projection), "an unknown depth range");
}

int main(void)
{
  test_version();
  test_vectors();
  test_quaternions();
  test_matrices();
  test_cameras();
  if (failures == 0)
    printf("All tests of the C API passed\n");
  return failures == 0 ? 0 : 1;
}
