// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundMeterRms.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundMeterRms::cSoundMeterRms() {
    DDON_STUB("cSoundMeterRms::cSoundMeterRms")
    /* stub */
}

cSoundMeterRms::~cSoundMeterRms() {
    DDON_STUB("cSoundMeterRms::~cSoundMeterRms")
    /* stub */
}

__attribute__((weak)) void cSoundMeterRms::initialize(const u8 channels) {
    DDON_STUB("cSoundMeterRms::initialize")
    /* stub */
}

__attribute__((weak)) void cSoundMeterRms::measure() {
    DDON_STUB("cSoundMeterRms::measure")
    /* stub */
}

__attribute__((weak)) void cSoundMeterRms::update(f32* data_ptr, const size_t frames, const u8 channels) {
    DDON_STUB("cSoundMeterRms::update")
    /* stub */
}

const cSoundMeterRms::Volume& cSoundMeterRms::getRmsMono() const {
    return mRmsMono;
}

const cSoundMeterRms::VolumeStereo& cSoundMeterRms::getRmsStereo() const {
    return mRmsStereo;
}

const cSoundMeterRms::VolumeSurround51& cSoundMeterRms::getRmsSurround51() const {
    return mRmsSurround51;
}

__attribute__((weak)) void cSoundMeterRms::VolumeSurround51::floattodB() {
    DDON_STUB("cSoundMeterRms::VolumeSurround51::floattodB")
    /* stub */
}

