#pragma once

// Type aliases from DWARF
using f32 = float;

namespace nSound {
static f32 ZeroDecibelInAmplitude_value() {
    return 0x1p+0f;
}
static const f32 ZeroDecibelInAmplitude = ZeroDecibelInAmplitude_value();
}
