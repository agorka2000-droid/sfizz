# sfizz — SampleCloud fork

This is a fork of [sfztools/sfizz](https://github.com/sfztools/sfizz), which its owner archived on
2026-06-21. It is the SFZ engine of [SampleCloud Player](https://github.com/agorka2000-droid/samplecloud-player),
the instrument plugin of [sample.cloud](https://sample.cloud). Many thanks to the sfizz contributors
(see `AUTHORS.md`).

- Branch `develop` is upstream as archived (last commit `f5c6e29`, 2025-03-17).
- Branch `samplecloud` is what the player uses; every change to upstream sources is listed below.
- License: unchanged, BSD 2-Clause (`LICENSE`). Bundled libraries keep their own licenses (Abseil:
  Apache-2.0; WavPack, cpuid, spline, kiss_fft: BSD; ghc::filesystem, SIMDe, pugixml, Tunings,
  atomic_queue, libaiff, dr_libs, stb_vorbis: MIT or public domain; jsl, fmidi: Boost; ThreadPool:
  zlib; hiir: WTFPL). `src/sfizz/dsp/filters/rbj_filters.dsp` is Faust library code under the LGPL
  with the FAUST exception: the generated C++ that gets compiled may be used under any license.
- Only `libsfizz` is used (CMake target `sfizz::sfizz`, built with `SFIZZ_SHARED=OFF`,
  `SFIZZ_JACK=OFF`, `SFIZZ_RENDER=OFF`). Clone with `--recurse-submodules`.

## Changes to upstream sources

- **UTF-8 paths on Windows.** sfizz passes UTF-8 `std::string`s to `fs::path` everywhere, but with
  C++17 on MSVC `fs` was `std::filesystem`, which reads narrow strings in the ANSI code page: an
  `.sfz` or sample with non-ASCII characters in its path (for example a Cyrillic user folder) could
  not be opened. On Windows the build now always uses ghc::filesystem (UTF-8 narrow strings, wide
  Windows APIs): `src/external/ghc_utf8/ghc/fs_std*.hpp` take the place of the ghc headers there,
  set up in `cmake/SfizzDeps.cmake`. macOS and Linux are unchanged.
- **Builds with current Clang.** `external/atomic_queue/.../atomic_queue.h` called
  `Base::template do_pop_any(...)` without a template argument list, which Clang 19+ (Xcode 16.3+)
  rejects. The stray `template` keyword is removed, as in upstream atomic_queue.

- **Key map and envelope for the player** (additions, nothing upstream behaves differently):
  `Sfizz::getRegionSummaries()` lists what each region answers to (keys, velocities, round
  robins, keyswitches, sample), so the player can draw which keys sound;
  `Sfizz::setAmpEnvelopeOverride()` gives every region one amplitude envelope in place of its own
  attack, decay, sustain and release (`SynthConfig::ampEnvelopeOverride`, read by
  `ADSREnvelopeSource::init` into a description each `ADSREnvelope` owns).
- **Where things come from, for the player's Mapping page** (additions): `Synth::Impl` also
  listens to `onParseHeader` and `onParseOpcode` and keeps every block of the file with its file
  and line; `Sfizz::getSourceBlocks()` returns them, each `RegionSummary` names the global,
  master, group and region block it was built from, and `Sfizz::getParseMessages()` returns the
  parser's errors and warnings with their lines (they were only printed before). Blocks and
  opcodes carry their columns too (where a header ends, where a name and its value start and
  end), so the player can change one value in the file without touching the rest.

Bug reports about the engine are welcome in the player's repository.
