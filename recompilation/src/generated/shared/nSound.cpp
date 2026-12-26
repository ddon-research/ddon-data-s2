// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nSound.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool nSound::upDownMix(const u8 channels_process, const u8 channels_output, f32* up_down_mix_levels_ptr, f32* data_ptr) {
    if (up_down_mix_levels_ptr == nullptr || data_ptr == nullptr) {
        return false;
    }
    if (channels_process == 6 && channels_output == 2) {
        data_ptr[0] = data_ptr[0] + data_ptr[2] * up_down_mix_levels_ptr[0] + data_ptr[3] * up_down_mix_levels_ptr[1] + data_ptr[4] * up_down_mix_levels_ptr[2];
        data_ptr[1] = data_ptr[1] + data_ptr[2] * up_down_mix_levels_ptr[0] + data_ptr[3] * up_down_mix_levels_ptr[1] + data_ptr[5] * up_down_mix_levels_ptr[3];
        data_ptr[2] = data_ptr[3] = data_ptr[4] = data_ptr[5] = 0.0f;
        return true;
    }
    if (channels_process == 6 && channels_output == 6) {
        return true;
    }
    if (channels_process == 6 && channels_output == 8) {
        data_ptr[6] = data_ptr[4] * up_down_mix_levels_ptr[4];
        data_ptr[7] = data_ptr[5] * up_down_mix_levels_ptr[5];
        data_ptr[4] = data_ptr[4] * up_down_mix_levels_ptr[2];
        data_ptr[5] = data_ptr[5] * up_down_mix_levels_ptr[3];
        return true;
    }
    if (channels_process == 8 && channels_output == 2) {
        data_ptr[0] = data_ptr[0] + data_ptr[2] * up_down_mix_levels_ptr[0] + data_ptr[3] * up_down_mix_levels_ptr[1] + data_ptr[4] * up_down_mix_levels_ptr[2] + data_ptr[6] * up_down_mix_levels_ptr[4];
        data_ptr[1] = data_ptr[1] + data_ptr[2] * up_down_mix_levels_ptr[0] + data_ptr[3] * up_down_mix_levels_ptr[1] + data_ptr[5] * up_down_mix_levels_ptr[3] + data_ptr[7] * up_down_mix_levels_ptr[5];
        data_ptr[2] = data_ptr[3] = data_ptr[4] = data_ptr[5] = data_ptr[6] = data_ptr[7] = 0.0f;
        return true;
    }
    if (channels_process == 8 && channels_output == 6) {
        data_ptr[4] = data_ptr[4] * up_down_mix_levels_ptr[2] + data_ptr[6] * up_down_mix_levels_ptr[4];
        data_ptr[5] = data_ptr[5] * up_down_mix_levels_ptr[3] + data_ptr[7] * up_down_mix_levels_ptr[5];
        data_ptr[6] = data_ptr[7] = 0.0f;
        return true;
    }
    if (channels_process == 8 && channels_output == 8) {
        return true;
    }
    return false;
}

