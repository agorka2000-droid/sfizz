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

None yet.

Bug reports about the engine are welcome in the player's repository.
