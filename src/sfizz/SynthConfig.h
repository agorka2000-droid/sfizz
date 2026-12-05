// SPDX-License-Identifier: BSD-2-Clause

// This code is part of the sfizz library and is licensed under a BSD 2-clause
// license. You should have receive a LICENSE.md file along with the code.
// If not, contact the sfizz maintainers at https://github.com/sfztools/sfizz

#pragma once
#include "Defaults.h"

namespace sfz
{
struct SynthConfig
{
    bool freeWheeling { false };

    int liveSampleQuality { Default::sampleQuality };
    int freeWheelingSampleQuality { Default::freewheelingSampleQuality };

    int liveOscillatorQuality { Default::oscillatorQuality };
    int freeWheelingOscillatorQuality { Default::freewheelingOscillatorQuality };

    int currentSampleQuality() const noexcept
    {
        return freeWheeling ? freeWheelingSampleQuality : liveSampleQuality;
    }

    int currentOscillatorQuality() const noexcept
    {
        return freeWheeling ? freeWheelingOscillatorQuality : liveOscillatorQuality;
    }

    bool sustainCancelsRelease { Default::sustainCancelsRelease };

    /**
     * SampleCloud fork: one amplitude envelope for every region, in place of the regions' own
     * ampeg_attack/decay/sustain/release (their ampeg_delay and ampeg_start are kept). Applies to
     * voices started while it is enabled.
     */
    struct AmpEnvelopeOverride {
        bool enabled { false };
        float attack { 0.002f }; // seconds
        float decay { 0.6f };    // seconds
        float sustain { 1.0f };  // 0..1
        float release { 0.4f };  // seconds
    };
    AmpEnvelopeOverride ampEnvelopeOverride;
};
}
