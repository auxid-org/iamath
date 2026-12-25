// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

// Compares iamath with GLM on random values. Not a part of the normal tests, because it needs GLM:
//   cmake ... -Diamath_COMPARE=ON

#define GLM_FORCE_XYZW_ONLY
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>

import iamath;

namespace
{
  std::mt19937 random_bits(7);
  int wrong = 0;
  int compared = 0;

  auto number(float most) -> float
  {
    return std::uniform_real_distribution<float>(-most, most)(random_bits);
  }

  // Both types have to be the same bytes, which is a part of what is tested.
  template<typename A, typename B> auto same(const char *what, const A &ours, const B &theirs, float allowed) -> void
  {
    static_assert(sizeof(A) == sizeof(B));
    float a[sizeof(A) / 4], b[sizeof(B) / 4];
    std::memcpy(a, &ours, sizeof(A));
    std::memcpy(b, &theirs, sizeof(B));
    float largest = 1.0f;
    for (float x : b)
      largest = std::fmax(largest, std::fabs(x));
    ++compared;
    for (unsigned i = 0; i < sizeof(A) / 4; ++i)
      if (!(std::fabs(a[i] - b[i]) <= allowed * largest))
      {
        if (wrong++ < 10)
          std::printf("%s: number %u is %g, GLM says %g\n", what, i, a[i], b[i]);
        return;
      }
  }

  auto to_glm(const iamath::vec3 &v) -> glm::vec3
  {
    return {v.x, v.y, v.z};
  }
} // namespace

auto main() -> int
{
  using namespace iamath;
  for (int i = 0; i < 200000; ++i)
  {
    const vec3 a{number(10), number(10), number(10)}, b{number(10), number(10), number(10)};
    const glm::vec3 ga = to_glm(a), gb = to_glm(b);
    same("cross", cross(a, b), glm::cross(ga, gb), 1e-5f);
    same("dot", dot(a, b), glm::dot(ga, gb), 1e-4f);
    same("length", length(a), glm::length(ga), 1e-5f);
    same("normalize", normalize(a).value_or(vec3{}), glm::normalize(ga), 1e-5f);

    const float turn = number(3.0f), turn2 = number(3.0f), at = std::fabs(number(1.0f));
    const quat q = rotation_around(a, Angle::from_radians(turn)).value_or(quat{});
    const quat p = rotation_around(b, Angle::from_radians(turn2)).value_or(quat{});
    const glm::quat gq = glm::angleAxis(turn, glm::normalize(ga)), gp = glm::angleAxis(turn2, glm::normalize(gb));
    same("rotation_around", q, gq, 1e-5f);
    same("rotate", rotate(q, b), gq * gb, 1e-5f);
    same("rotate_then", rotate_then(p, q), gq * gp, 1e-5f);
    same("to_mat3", to_mat3(q), glm::mat3_cast(gq), 1e-5f);
    same("to_mat4", to_mat4(q), glm::mat4_cast(gq), 1e-5f);
    const glm::quat mixed = glm::slerp(gq, gp, at);
    same("slerp", rotate(slerp(q, p, at), vec3{1.0f, 2.0f, 3.0f}), mixed * glm::vec3(1.0f, 2.0f, 3.0f), 1e-3f);
    const auto again = rotation_of(to_mat3(q));
    same("rotation_of", rotate(again.value_or(quat{}), b), gq * gb, 1e-5f);

    const vec3 scale{0.5f + at, 1.0f + at, 2.0f - at};
    const mat4 m = compose(a, q, scale);
    const glm::mat4 gm =
        glm::translate(glm::mat4(1.0f), ga) * glm::mat4_cast(gq) * glm::scale(glm::mat4(1.0f), to_glm(scale));
    same("compose", m, gm, 1e-5f);
    same("inverse", inverse(m).value_or(mat4{}), glm::inverse(gm), 1e-4f);
    same("transpose", transpose(m), glm::transpose(gm), 1e-5f);
    same("inverse of 3 by 3", inverse(without_translation(m)).value_or(mat3{}), glm::inverse(glm::mat3(gm)), 1e-4f);

    const float angle = 0.2f + 2.5f * at, aspect = 0.3f + 2.0f * at;
    const auto gpz = glm::perspectiveRH_ZO(angle, aspect, 0.1f, 100.0f);
    const auto gpn = glm::perspectiveRH_NO(angle, aspect, 0.1f, 100.0f);
    const mat4 pz =
        perspective(Angle::from_radians(angle), aspect, 0.1f, 100.0f, DepthRange::ZeroToOne).value_or(mat4{});
    same("perspective 0 to 1", pz, gpz, 1e-5f);
    same("perspective -1 to 1",
         perspective(Angle::from_radians(angle), aspect, 0.1f, 100.0f, DepthRange::MinusOneToOne).value_or(mat4{}), gpn,
         1e-5f);
    same("multiply", pz * m, gpz * gm, 1e-5f);
    same("inverse with perspective", (pz * m) * inverse(pz * m).value_or(mat4{}), glm::mat4(1.0f), 2e-2f);
    const vec3 up{0.0f, 1.0f, 0.0f};
    if (length(cross(normalize(b - a).value_or(up), up)) > 0.05f)
      same("look_at", look_at(a, b, up).value_or(mat4{}), glm::lookAt(ga, gb, to_glm(up)), 1e-4f);
  }
  std::printf("%d compared, %d different\n", compared, wrong);
  return wrong == 0 ? 0 : 1;
}
