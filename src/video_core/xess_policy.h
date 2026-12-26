// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

// XeSS decisions that need neither Intel's headers nor a GPU, so every platform can test them.

#pragma once

#include <algorithm>
#include <array>
#include <cmath>

#include "common/common_types.h"
#include "common/settings_enums.h"

namespace VideoCommon::XeSS {

struct Extent {
    u32 width{};
    u32 height{};

    bool operator==(const Extent&) const = default;
};

/// The input sizes one quality preset takes for one output size.
struct InputRange {
    Extent minimum;
    Extent maximum;

    [[nodiscard]] constexpr bool Contains(Extent input) const {
        return input.width >= minimum.width && input.height >= minimum.height &&
               input.width <= maximum.width && input.height <= maximum.height;
    }
};

struct Preset {
    f64 ratio;
    Settings::XessQuality quality;
};

/// Intel's fixed output / render scales since XeSS 1.3 (SR developer guide, "Fixed Input
/// Resolution"). They only order the candidates: the runtime's own range decides what fits.
inline constexpr std::array PRESETS{
    Preset{1.3, Settings::XessQuality::UltraQualityPlus},
    Preset{1.5, Settings::XessQuality::UltraQuality},
    Preset{1.7, Settings::XessQuality::Quality},
    Preset{2.0, Settings::XessQuality::Balanced},
    Preset{2.3, Settings::XessQuality::Performance},
    Preset{3.0, Settings::XessQuality::UltraPerformance},
};

/// Every preset, the closest to the real upscale ratio first.
[[nodiscard]] inline std::array<Settings::XessQuality, PRESETS.size()> PresetsByRatio(
    Extent input, Extent output) {
    const f64 ratio = input.width == 0 || input.height == 0
                          ? 1.0
                          : (static_cast<f64>(output.width) / input.width +
                             static_cast<f64>(output.height) / input.height) *
                                0.5;
    auto presets = PRESETS;
    std::ranges::stable_sort(presets, {}, [ratio](const Preset& preset) {
        return std::abs(ratio - preset.ratio);
    });
    std::array<Settings::XessQuality, PRESETS.size()> result{};
    std::ranges::transform(presets, result.begin(), &Preset::quality);
    return result;
}

/// Whether a context running a substitute preset must be rebuilt for a new input size: once the
/// chosen preset takes that size, or the substitute doesn't. A rebuild waits for the GPU and
/// compiles the network again, so the game's dynamic resolution must not cause one on each change.
[[nodiscard]] constexpr bool ShouldRebuildSubstitute(Extent configured_input, Extent input,
                                                     const InputRange& chosen,
                                                     const InputRange& substitute) {
    return configured_input != input && (chosen.Contains(input) || !substitute.Contains(input));
}

/// The shortest jitter sequence Intel allows: at least 8 * ratio^2 samples.
[[nodiscard]] inline u32 JitterPhases(f32 ratio) {
    // The epsilon keeps a ratio such as 3840 / 1280 from rounding up to one more sample.
    return std::max(8U, static_cast<u32>(std::ceil(8.0f * ratio * ratio - 1e-3f)));
}

/// Texture LOD bias Intel asks for: log2(render / output), never a blur.
[[nodiscard]] inline f32 TextureLodBias(u32 render_height, u32 output_height) {
    if (render_height == 0 || output_height <= render_height) {
        return 0.0f;
    }
    return std::log2(static_cast<f32>(render_height) / static_cast<f32>(output_height));
}

} // namespace VideoCommon::XeSS
