// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundPanner.h"
#include "../MT/MtMath.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundPanner::cSoundPanner() {
    DDON_STUB("cSoundPanner::cSoundPanner")
    /* stub */
}

cSoundPanner::~cSoundPanner() {
    DDON_STUB("cSoundPanner::~cSoundPanner")
    /* stub */
}

__attribute__((weak)) bool cSoundPanner::getGains(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset) {
    DDON_STUB("cSoundPanner::getGains")
    return {};
}

__attribute__((weak)) bool cSoundPanner::getGainsWithoutRotation(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset) {
    DDON_STUB("cSoundPanner::getGainsWithoutRotation")
    return {};
}

__attribute__((weak)) bool cSoundPanner::getGains(const size_t channels, const f32 angle, f32* gain_ptr) {
    DDON_STUB("cSoundPanner::getGains")
    return {};
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleL(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleL")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleR(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleR")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleLs(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleLs")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleRs(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleRs")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleLe(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleLe")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::setSpeakerAngleRe(const f32 angle) {
    DDON_STUB("cSoundPanner::setSpeakerAngleRe")
    /* stub */
}

__attribute__((weak)) bool cSoundPanner::updateListenerMatrix(const size_t index, const MtMatrix& matrix) {
    DDON_STUB("cSoundPanner::updateListenerMatrix")
    return {};
}

__attribute__((weak)) void cSoundPanner::localize(const MtVector3& position, const MtMatrix& matrix, MtVector3& local_position, f32& angle, const f32 angle_offset) const {
    DDON_STUB("cSoundPanner::localize")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::pan4ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    DDON_STUB("cSoundPanner::pan4ch")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::pan51ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    DDON_STUB("cSoundPanner::pan51ch")
    /* stub */
}

__attribute__((weak)) void cSoundPanner::pan71ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    DDON_STUB("cSoundPanner::pan71ch")
    /* stub */
}

