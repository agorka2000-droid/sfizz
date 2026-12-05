// SPDX-License-Identifier: BSD-2-Clause
//
// SampleCloud fork: replaces external/filesystem/include/ghc/fs_std_impl.hpp on Windows only, so the
// ghc::filesystem implementation is compiled even with C++17 (see ghc/fs_std.hpp next to this file).
#define GHC_FILESYSTEM_IMPLEMENTATION
#include <ghc/filesystem.hpp>
