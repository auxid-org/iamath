// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

module;

#include <auxid/macros.hpp>

#include <algorithm>
#include <cmath>

module iamath;

namespace iamath
{
  namespace
  {
    // All of this is f64 inside: the square of every f32 fits, also of the largest and the smallest ones.
    auto length_of(f64 x, f64 y, f64 z, f64 w) -> f64
    {
      return std::sqrt(x * x + y * y + z * z + w * w);
    }

    auto has_direction(f64 length) -> bool
    {
      return length > 0.0 && std::isfinite(length);
    }

    auto narrow(f64 x, f64 y, f64 z) -> vec3
    {
      return {static_cast<f32>(x), static_cast<f32>(y), static_cast<f32>(z)};
    }

    auto wide(const vec3 &v) -> dvec3
    {
      return {v.x, v.y, v.z};
    }

    auto cross_wide(const dvec3 &a, const dvec3 &b) -> dvec3
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    auto dot_wide(const dvec3 &a, const dvec3 &b) -> f64
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    auto is_finite(const vec3 &v) -> bool
    {
      return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    }

    auto is_finite(const vec4 &v) -> bool
    {
      return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) && std::isfinite(v.w);
    }
  } // namespace

  auto length(const vec2 &v) -> f32
  {
    AU_EXAMPLE(length(vec2{3.0f, 4.0f}) == 5.0f);
    return static_cast<f32>(length_of(v.x, v.y, 0.0, 0.0));
  }

  auto length(const vec3 &v) -> f32
  {
    AU_EXAMPLE(length(vec3{2.0f, 3.0f, 6.0f}) == 7.0f);
    AU_EXAMPLE(length(vec3{3e30f, 4e30f, 0.0f}) == 5e30f);
    return static_cast<f32>(length_of(v.x, v.y, v.z, 0.0));
  }

  auto length(const vec4 &v) -> f32
  {
    AU_EXAMPLE(length(vec4{1.0f, 1.0f, 1.0f, 1.0f}) == 2.0f);
    return static_cast<f32>(length_of(v.x, v.y, v.z, v.w));
  }

  auto distance(const vec3 &from, const vec3 &to) -> f32
  {
    AU_EXAMPLE(distance(vec3{1.0f, 1.0f, 1.0f}, vec3{1.0f, 4.0f, 5.0f}) == 5.0f);
    return static_cast<f32>(length_of(f64{to.x} - from.x, f64{to.y} - from.y, f64{to.z} - from.z, 0.0));
  }

  auto normalize(const vec2 &v) -> Option<vec2>
  {
    AU_EXAMPLE(normalize(vec2{0.0f, -2.0f}).value_or(vec2{}) == vec2{0.0f, -1.0f});
    AU_EXAMPLE(!normalize(vec2{}).has_value());
    const f64 length = length_of(v.x, v.y, 0.0, 0.0);
    if (!has_direction(length))
      return nullopt;
    return vec2{static_cast<f32>(v.x / length), static_cast<f32>(v.y / length)};
  }

  auto normalize(const vec3 &v) -> Option<vec3>
  {
    AU_EXAMPLE(normalize(vec3{0.0f, 0.0f, 1e-40f}).value_or(vec3{}) == vec3{0.0f, 0.0f, 1.0f});
    AU_EXAMPLE(!normalize(vec3{}).has_value());
    const f64 length = length_of(v.x, v.y, v.z, 0.0);
    if (!has_direction(length))
      return nullopt;
    return narrow(v.x / length, v.y / length, v.z / length);
  }

  auto normalize(const quat &q) -> Option<quat>
  {
    AU_EXAMPLE(normalize(quat{0.0f, 0.0f, 0.0f, 3.0f}).value_or(quat{1.0f, 0.0f, 0.0f, 0.0f}) == quat{});
    AU_EXAMPLE(!normalize(quat{0.0f, 0.0f, 0.0f, 0.0f}).has_value());
    const f64 length = length_of(q.x, q.y, q.z, q.w);
    if (!has_direction(length))
      return nullopt;
    return quat{static_cast<f32>(q.x / length), static_cast<f32>(q.y / length), static_cast<f32>(q.z / length),
                static_cast<f32>(q.w / length)};
  }

  auto rotation_around(const vec3 &axis, Angle angle) -> Option<quat>
  {
    AU_EXAMPLE(
        rotation_around(vec3{0.0f, 5.0f, 0.0f}, Angle::from_degrees(0.0f)).value_or(quat{1.0f, 0.0f, 0.0f, 0.0f}) ==
        quat{});
    AU_EXAMPLE(!rotation_around(vec3{}, Angle::from_degrees(90.0f)).has_value());
    const f64 length = length_of(axis.x, axis.y, axis.z, 0.0);
    const f64 half = f64{angle.in_radians()} / 2.0;
    if (!has_direction(length) || !std::isfinite(half))
      return nullopt;
    const f64 sine = std::sin(half) / length;
    return quat{static_cast<f32>(axis.x * sine), static_cast<f32>(axis.y * sine), static_cast<f32>(axis.z * sine),
                static_cast<f32>(std::cos(half))};
  }

  auto slerp(const quat &from, const quat &to, f32 at) -> quat
  {
    AU_EXAMPLE(slerp(quat{}, quat{0.0f, 1.0f, 0.0f, 0.0f}, 0.0f) == quat{});
    AU_EXAMPLE(slerp(quat{}, quat{0.0f, 0.0f, 0.0f, -1.0f}, 0.5f) == quat{}); // The same rotation.
    f64 cosine = f64{from.x} * to.x + f64{from.y} * to.y + f64{from.z} * to.z + f64{from.w} * to.w;
    // q and -q are the same rotation, and one of them is less than half a turn away.
    const f64 sign = cosine < 0.0 ? -1.0 : 1.0;
    cosine = std::min(cosine * sign, 1.0);
    f64 a = 1.0 - at;
    f64 b = at;
    const f64 angle = std::acos(cosine);
    const f64 sine = std::sin(angle);
    if (sine > 1e-6) // Else they are so close that a straight line is as good.
    {
      a = std::sin(a * angle) / sine;
      b = std::sin(b * angle) / sine;
    }
    b *= sign;
    const quat mixed{static_cast<f32>(from.x * a + to.x * b), static_cast<f32>(from.y * a + to.y * b),
                     static_cast<f32>(from.z * a + to.z * b), static_cast<f32>(from.w * a + to.w * b)};
    return normalize(mixed).value_or(from);
  }

  auto inverse(const mat3 &m) -> Option<mat3>
  {
    AU_EXAMPLE(inverse(mat3{}).value_or(mat3{{}, {}, {}}) == mat3{});
    AU_EXAMPLE(!inverse(mat3{{}, {}, {}}).has_value());
    const dvec3 x = wide(m.x), y = wide(m.y), z = wide(m.z);
    const dvec3 yz = cross_wide(y, z), zx = cross_wide(z, x), xy = cross_wide(x, y);
    const f64 volume = dot_wide(x, yz);
    if (volume == 0.0 || !std::isfinite(volume))
      return nullopt;
    const mat3 out{narrow(yz.x / volume, zx.x / volume, xy.x / volume),
                   narrow(yz.y / volume, zx.y / volume, xy.y / volume),
                   narrow(yz.z / volume, zx.z / volume, xy.z / volume)};
    if (!is_finite(out.x) || !is_finite(out.y) || !is_finite(out.z))
      return nullopt;
    return out;
  }

  auto inverse(const mat4 &m) -> Option<mat4>
  {
    AU_EXAMPLE(inverse(translation(vec3{1.0f, 2.0f, 3.0f})).value_or(mat4{}) == translation(vec3{-1.0f, -2.0f, -3.0f}));
    AU_EXAMPLE(!inverse(scaling(vec3{1.0f, 0.0f, 1.0f})).has_value());
    const dvec4 a{m.x.x, m.x.y, m.x.z, m.x.w};
    const dvec4 b{m.y.x, m.y.y, m.y.z, m.y.w};
    const dvec4 c{m.z.x, m.z.y, m.z.z, m.z.w};
    const dvec4 d{m.w.x, m.w.y, m.w.z, m.w.w};
    // The 2 by 2 determinants of the first two columns, and of the last two.
    const f64 s0 = a.x * b.y - b.x * a.y, s1 = a.x * b.z - b.x * a.z, s2 = a.x * b.w - b.x * a.w;
    const f64 s3 = a.y * b.z - b.y * a.z, s4 = a.y * b.w - b.y * a.w, s5 = a.z * b.w - b.z * a.w;
    const f64 c5 = c.z * d.w - d.z * c.w, c4 = c.y * d.w - d.y * c.w, c3 = c.y * d.z - d.y * c.z;
    const f64 c2 = c.x * d.w - d.x * c.w, c1 = c.x * d.z - d.x * c.z, c0 = c.x * d.y - d.x * c.y;
    const f64 volume = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
    if (volume == 0.0 || !std::isfinite(volume))
      return nullopt;
    const auto column = [volume](f64 x, f64 y, f64 z, f64 w) -> vec4 {
      return {static_cast<f32>(x / volume), static_cast<f32>(y / volume), static_cast<f32>(z / volume),
              static_cast<f32>(w / volume)};
    };
    const mat4 out{column(b.y * c5 - b.z * c4 + b.w * c3, -a.y * c5 + a.z * c4 - a.w * c3,
                          d.y * s5 - d.z * s4 + d.w * s3, -c.y * s5 + c.z * s4 - c.w * s3),
                   column(-b.x * c5 + b.z * c2 - b.w * c1, a.x * c5 - a.z * c2 + a.w * c1,
                          -d.x * s5 + d.z * s2 - d.w * s1, c.x * s5 - c.z * s2 + c.w * s1),
                   column(b.x * c4 - b.y * c2 + b.w * c0, -a.x * c4 + a.y * c2 - a.w * c0,
                          d.x * s4 - d.y * s2 + d.w * s0, -c.x * s4 + c.y * s2 - c.w * s0),
                   column(-b.x * c3 + b.y * c1 - b.z * c0, a.x * c3 - a.y * c1 + a.z * c0,
                          -d.x * s3 + d.y * s1 - d.z * s0, c.x * s3 - c.y * s1 + c.z * s0)};
    if (!is_finite(out.x) || !is_finite(out.y) || !is_finite(out.z) || !is_finite(out.w))
      return nullopt;
    return out;
  }

  auto normal_matrix(const mat4 &m) -> Option<mat3>
  {
    AU_EXAMPLE(normal_matrix(scaling(vec3{2.0f, 1.0f, 1.0f})).value_or(mat3{}).x == vec3{0.5f, 0.0f, 0.0f});
    const auto back = inverse(without_translation(m));
    if (!back)
      return nullopt;
    return transpose(*back);
  }

  auto rotation_of(const mat3 &m) -> Option<quat>
  {
    AU_EXAMPLE(rotation_of(mat3{}).value_or(quat{1.0f, 0.0f, 0.0f, 0.0f}) == quat{});
    const dvec3 x = wide(m.x), y = wide(m.y), z = wide(m.z);
    // The largest of the four numbers first, because the others are divided by it.
    const f64 w4 = x.x + y.y + z.z, x4 = x.x - y.y - z.z, y4 = y.y - x.x - z.z, z4 = z.z - x.x - y.y;
    dvec4 q;
    if (w4 >= x4 && w4 >= y4 && w4 >= z4)
      q = {y.z - z.y, z.x - x.z, x.y - y.x, w4 + 1.0};
    else if (x4 >= y4 && x4 >= z4)
      q = {x4 + 1.0, x.y + y.x, z.x + x.z, y.z - z.y};
    else if (y4 >= z4)
      q = {x.y + y.x, y4 + 1.0, y.z + z.y, z.x - x.z};
    else
      q = {z.x + x.z, y.z + z.y, z4 + 1.0, x.y - y.x};
    return normalize(quat{static_cast<f32>(q.x), static_cast<f32>(q.y), static_cast<f32>(q.z), static_cast<f32>(q.w)});
  }

  auto project_point(const mat4 &m, const vec3 &point) -> Option<vec3>
  {
    AU_EXAMPLE(project_point(mat4{}, vec3{1.0f, 2.0f, 3.0f}).value_or(vec3{}) == vec3{1.0f, 2.0f, 3.0f});
    const vec4 out = m * vec4{point.x, point.y, point.z, 1.0f};
    if (!(out.w > 0.0f))
      return nullopt;
    const vec3 at{out.x / out.w, out.y / out.w, out.z / out.w};
    if (!is_finite(at))
      return nullopt;
    return at;
  }

  auto perspective(Angle field_of_view, f32 aspect, f32 near_plane, f32 far_plane, DepthRange depth) -> Option<mat4>
  {
    AU_EXAMPLE(!perspective(Angle::from_degrees(60.0f), 0.0f, 0.1f, 100.0f, DepthRange::ZeroToOne).has_value());
    AU_EXAMPLE(!perspective(Angle::from_degrees(180.0f), 1.0f, 0.1f, 100.0f, DepthRange::ZeroToOne).has_value());
    AU_EXAMPLE(!perspective(Angle::from_degrees(60.0f), 1.0f, 0.0f, 100.0f, DepthRange::ZeroToOne).has_value());
    const f32 angle = field_of_view.in_radians();
    if (!(angle > 0.0f && angle < Angle::PI && aspect > 0.0f && std::isfinite(aspect) && near_plane > 0.0f &&
          near_plane < far_plane && std::isfinite(far_plane)))
      return nullopt;
    const f64 up = 1.0 / std::tan(f64{angle} / 2.0);
    const f64 near_end = near_plane;
    const f64 far_end = far_plane;
    const f64 deep = far_end - near_end;
    const bool from_zero = depth == DepthRange::ZeroToOne;
    const f64 scale = from_zero ? -far_end / deep : -(far_end + near_end) / deep;
    const f64 move = (from_zero ? -1.0 : -2.0) * far_end * near_end / deep;
    const mat4 out{{static_cast<f32>(up / aspect), 0.0f, 0.0f, 0.0f},
                   {0.0f, static_cast<f32>(up), 0.0f, 0.0f},
                   {0.0f, 0.0f, static_cast<f32>(scale), -1.0f},
                   {0.0f, 0.0f, static_cast<f32>(move), 0.0f}};
    if (!is_finite(out.x) || !is_finite(out.y) || !is_finite(out.z) || !is_finite(out.w))
      return nullopt;
    return out;
  }

  auto look_at(const vec3 &eye, const vec3 &target, const vec3 &up) -> Option<mat4>
  {
    AU_EXAMPLE(look_at(vec3{}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f}).value_or(scaling(vec3{})) == mat4{});
    AU_EXAMPLE(!look_at(vec3{}, vec3{0.0f, 1.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f}).has_value());
    AU_EXAMPLE(!look_at(vec3{}, vec3{}, vec3{0.0f, 1.0f, 0.0f}).has_value());
    const auto forward = normalize(target - eye);
    const auto above = normalize(up);
    if (!forward || !above)
      return nullopt;
    const dvec3 f = wide(*forward);
    const dvec3 s = cross_wide(f, wide(*above));
    const f64 width = std::sqrt(dot_wide(s, s));
    if (!(width > 1e-6)) // So close to the view that only rounding would decide which way is up.
      return nullopt;
    const dvec3 right{s.x / width, s.y / width, s.z / width};
    const dvec3 top = cross_wide(right, f);
    const dvec3 at = wide(eye);
    const vec3 move = narrow(-dot_wide(right, at), -dot_wide(top, at), dot_wide(f, at));
    const vec3 r = narrow(right.x, right.y, right.z), t = narrow(top.x, top.y, top.z);
    return mat4{{r.x, t.x, -forward->x, 0.0f},
                {r.y, t.y, -forward->y, 0.0f},
                {r.z, t.z, -forward->z, 0.0f},
                {move.x, move.y, move.z, 1.0f}};
  }
} // namespace iamath
