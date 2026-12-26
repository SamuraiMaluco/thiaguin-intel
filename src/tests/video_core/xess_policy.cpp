// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <algorithm>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "video_core/xess_policy.h"

using Settings::XessQuality;
using namespace VideoCommon::XeSS;

TEST_CASE("XeSS presets are tried from the closest Intel scale", "[video_core][xess]") {
    CHECK(PresetsByRatio({2560, 1440}, {3328, 1872})[0] == XessQuality::UltraQualityPlus);
    CHECK(PresetsByRatio({2560, 1440}, {3840, 2160})[0] == XessQuality::UltraQuality);
    CHECK(PresetsByRatio({1920, 1080}, {3264, 1836})[0] == XessQuality::Quality);
    CHECK(PresetsByRatio({1920, 1080}, {3840, 2160})[0] == XessQuality::Balanced);
    CHECK(PresetsByRatio({1600, 900}, {3680, 2070})[0] == XessQuality::Performance);
    CHECK(PresetsByRatio({1280, 720}, {3840, 2160})[0] == XessQuality::UltraPerformance);
}

TEST_CASE("XeSS tries every preset exactly once", "[video_core][xess]") {
    for (const Extent input : {Extent{0, 0}, Extent{1280, 720}, Extent{2560, 1440}}) {
        auto presets = PresetsByRatio(input, {3840, 2160});
        std::ranges::sort(presets);
        CHECK(std::ranges::adjacent_find(presets) == presets.end());
    }
}

TEST_CASE("XeSS keeps its context through the game's dynamic resolution", "[video_core][xess]") {
    // Chosen: Quality for a 1080p output (1.0x - 1.7x). Substitute: Ultra Performance (- 3.0x).
    const InputRange chosen{{1130, 636}, {1920, 1080}};
    const InputRange substitute{{640, 360}, {1920, 1080}};
    const Extent configured{854, 480};
    CHECK_FALSE(ShouldRebuildSubstitute(configured, configured, chosen, substitute));
    CHECK_FALSE(ShouldRebuildSubstitute(configured, {960, 540}, chosen, substitute));
    CHECK_FALSE(ShouldRebuildSubstitute(configured, {1066, 600}, chosen, substitute));
    // The chosen preset takes the scene again, or the substitute no longer does.
    CHECK(ShouldRebuildSubstitute(configured, {1280, 720}, chosen, substitute));
    CHECK(ShouldRebuildSubstitute(configured, {512, 288}, chosen, substitute));
}

TEST_CASE("XeSS jitter is at least as long as Intel asks", "[video_core][xess]") {
    CHECK(JitterPhases(1.0f) == 8);
    CHECK(JitterPhases(4.0f / 3.0f) == 15); // 14.2: FSR's truncation would leave 14
    CHECK(JitterPhases(1.5f) == 18);
    CHECK(JitterPhases(2.0f) == 32);
    CHECK(JitterPhases(3.0f) == 72);
    CHECK(JitterPhases(0.5f) == 8);
}

TEST_CASE("XeSS texture LOD bias follows Intel's formula", "[video_core][xess]") {
    using Catch::Approx;
    CHECK(TextureLodBias(1080, 2160) == Approx(-1.0f));
    CHECK(TextureLodBias(720, 2160) == Approx(-1.585f).margin(0.001));
    CHECK(TextureLodBias(1440, 2160) == Approx(-0.585f).margin(0.001));
    CHECK(TextureLodBias(1440, 1440) == 0.0f);
    CHECK(TextureLodBias(1440, 1080) == 0.0f);
    // Unknown sizes leave the game's sampling alone.
    CHECK(TextureLodBias(0, 2160) == 0.0f);
    CHECK(TextureLodBias(1440, 0) == 0.0f);
}
