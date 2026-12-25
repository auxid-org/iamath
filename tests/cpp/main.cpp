// iamath: Vectors, quaternions and matrices for 3D graphics, with the memory layout of GLM
//
// Copyright (C) 2026 IASoft (PVT) LTD (contact@iasoft.dev)
//
// SPDX-License-Identifier: Apache-2.0

import auxid;
import auxid.test;

using namespace au;

auto main() -> int
{
  auxid::MainThreadGuard guard;
  return test::TestRegistry::run_all();
}
