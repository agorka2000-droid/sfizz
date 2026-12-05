// SPDX-License-Identifier: BSD-2-Clause
//
// SampleCloud fork: replaces external/filesystem/include/ghc/fs_std_fwd.hpp on Windows only (see
// cmake/SfizzDeps.cmake). sfizz passes UTF-8 std::strings to fs::path everywhere; std::filesystem on
// Windows reads narrow strings in the ANSI code page, so files with non-ASCII names could not be
// opened. ghc::filesystem treats narrow strings as UTF-8 and uses the wide Windows APIs.
#ifndef GHC_FILESYSTEM_STD_FWD_H
#define GHC_FILESYSTEM_STD_FWD_H
#define GHC_FILESYSTEM_FWD
#include <ghc/filesystem.hpp>
namespace fs {
using namespace ghc::filesystem;
using ifstream = ghc::filesystem::ifstream;
using ofstream = ghc::filesystem::ofstream;
using fstream = ghc::filesystem::fstream;
}
#endif // GHC_FILESYSTEM_STD_FWD_H
