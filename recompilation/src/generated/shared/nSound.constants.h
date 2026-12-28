#pragma once

#include <math.h>
// Type aliases from DWARF
using f32 = float;

namespace nSound {
static f32 ZeroDecibelInAmplitude_value() {
    return pow(10.0f, 0.0f / 20.0f);
}
static const f32 ZeroDecibelInAmplitude = ZeroDecibelInAmplitude_value();
}
