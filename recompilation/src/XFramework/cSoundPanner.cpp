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
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundPanner::cSoundPanner() {
    mSpeakerRadius = 100.0f;
    mSpeakerAngle[0] = 0.52359885f;
    mSpeakerAngle[1] = -0.52359885f;
    mSpeakerAngle[2] = 0.0f;
    mSpeakerAngle[3] = 1.9198624f;
    mSpeakerAngle[4] = -1.9198624f;
    mSpeakerAngle[5] = 2.617994f;
    mSpeakerAngle[6] = -2.617994f;
    setSpeakerLocalPosition();
}

cSoundPanner::~cSoundPanner() {
}

bool cSoundPanner::getGains(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset) {
    if (gain_ptr == nullptr || index >= 4) {
        return false;
    }
    MtAutoCriticalSection acs(&mCriticalSection);
    MtVector3 local_position;
    localize(position, mListenerMatrixInverse[index], local_position, angle, angle_offset);
    pan(channels, local_position, angle, mSpeakerAngle, mSpeakerLocalPosition, gain_ptr);
    return true;
}

__attribute__((weak)) void cSoundPanner::localize(const MtVector3& position, const MtMatrix& matrix, MtVector3& local_position, f32& angle, const f32 angle_offset) const {
    const MtVector3 local_position_law = position.transform(matrix);
    local_position = (local_position_law.x != 0.0f || local_position_law.z != 0.0f) ? local_position_law : MtVector3(0.0f, 0.0f, 100.0f);
    const f32 positive_angle_offset = angle_offset < 0.0f ? -angle_offset : angle_offset;
    if (positive_angle_offset > 0.0f) {
        MtMatrix rotate_angle_offset;
        rotate_angle_offset.setRotateY(angle_offset);
        local_position = local_position.transform(rotate_angle_offset);
    }
    angle = atanf(local_position.x / local_position.z);
    if (local_position.x >= 0.0f && local_position.z < 0.0f) {
        angle += 3.14159265f;
    } else if (local_position.x < 0.0f && local_position.z < 0.0f) {
        angle = -(3.14159265f - angle);
    }
}

bool cSoundPanner::getGainsWithoutRotation(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset) {
    if (gain_ptr == nullptr || index >= 4) {
        return false;
    }
    MtAutoCriticalSection acs(&mCriticalSection);
    MtVector3 local_position;
    localizeWithoutRotation(position, mListenerMatrix[index].m[3], local_position, angle, angle_offset);
    pan(channels, local_position, angle, mSpeakerAngle, mSpeakerLocalPosition, gain_ptr);
    return true;
}

bool cSoundPanner::getGains(const size_t channels, const f32 angle, f32* gain_ptr) {
    if (gain_ptr == nullptr) {
        return false;
    }
    MtAutoCriticalSection acs(&mCriticalSection);
    const MtVector3 local_position(100.0f * sinf(angle), 0.0f, 100.0f * cosf(angle));
    pan(channels, local_position, angle, mSpeakerAngle, mSpeakerLocalPosition, gain_ptr);
    return true;
}

void cSoundPanner::setSpeakerAngleL(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[0] != angle) {
        mSpeakerAngle[0] = angle;
        setSpeakerLocalPosition();
    }
}

void cSoundPanner::setSpeakerAngleR(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[1] != angle) {
        mSpeakerAngle[1] = angle;
        setSpeakerLocalPosition();
    }
}

void cSoundPanner::setSpeakerAngleLs(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[3] != angle) {
        mSpeakerAngle[3] = angle;
        setSpeakerLocalPosition();
    }
}

void cSoundPanner::setSpeakerAngleRs(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[4] != angle) {
        mSpeakerAngle[4] = angle;
        setSpeakerLocalPosition();
    }
}

void cSoundPanner::setSpeakerAngleLe(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[5] != angle) {
        mSpeakerAngle[5] = angle;
        setSpeakerLocalPosition();
    }
}

void cSoundPanner::setSpeakerAngleRe(const f32 angle) {
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mSpeakerAngle[6] != angle) {
        mSpeakerAngle[6] = angle;
        setSpeakerLocalPosition();
    }
}

bool cSoundPanner::updateListenerMatrix(const size_t index, const MtMatrix& matrix) {
    if (index >= 4) {
        return false;
    }
    MtAutoCriticalSection acs(&mCriticalSection);
    if (mListenerMatrix[index].m[0].x != matrix.m[0].x ||
        mListenerMatrix[index].m[0].y != matrix.m[0].y ||
        mListenerMatrix[index].m[0].z != matrix.m[0].z ||
        mListenerMatrix[index].m[0].w != matrix.m[0].w ||
        mListenerMatrix[index].m[1].x != matrix.m[1].x ||
        mListenerMatrix[index].m[1].y != matrix.m[1].y ||
        mListenerMatrix[index].m[1].z != matrix.m[1].z ||
        mListenerMatrix[index].m[1].w != matrix.m[1].w ||
        mListenerMatrix[index].m[2].x != matrix.m[2].x ||
        mListenerMatrix[index].m[2].y != matrix.m[2].y ||
        mListenerMatrix[index].m[2].z != matrix.m[2].z ||
        mListenerMatrix[index].m[2].w != matrix.m[2].w ||
        mListenerMatrix[index].m[3].x != matrix.m[3].x ||
        mListenerMatrix[index].m[3].y != matrix.m[3].y ||
        mListenerMatrix[index].m[3].z != matrix.m[3].z ||
        mListenerMatrix[index].m[3].w != matrix.m[3].w) {
        mListenerMatrix[index] = matrix;
        mListenerMatrixInverse[index] = matrix.inverse();
    }
    return true;
}

void cSoundPanner::pan4ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    if (angle > speaker_angle[1]) {
        if (angle < speaker_angle[0]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[0], speaker_local_position[1], local_position.normalize(), gain_ptr[0], gain_ptr[1])) {
                gain_ptr[0] *= gain_ptr[0];
                gain_ptr[1] *= gain_ptr[1];
            }
        } else if (angle < speaker_angle[3]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[3], speaker_local_position[0], local_position.normalize(), gain_ptr[2], gain_ptr[0])) {
                gain_ptr[2] *= gain_ptr[2];
                gain_ptr[0] *= gain_ptr[0];
            }
        } else {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[4], speaker_local_position[3], local_position.normalize(), gain_ptr[3], gain_ptr[2])) {
                gain_ptr[3] *= gain_ptr[3];
                gain_ptr[2] *= gain_ptr[2];
            }
        }
    } else {
        if (angle > speaker_angle[4]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[1], speaker_local_position[4], local_position.normalize(), gain_ptr[1], gain_ptr[3])) {
                gain_ptr[1] *= gain_ptr[1];
                gain_ptr[3] *= gain_ptr[3];
            }
        } else {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[4], speaker_local_position[3], local_position.normalize(), gain_ptr[3], gain_ptr[2])) {
                gain_ptr[3] *= gain_ptr[3];
                gain_ptr[2] *= gain_ptr[2];
            }
        }
    }
}

void cSoundPanner::pan51ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    if (angle > speaker_angle[2]) {
        if (angle < speaker_angle[0]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[0], speaker_local_position[2], local_position.normalize(), gain_ptr[0], gain_ptr[2])) {
                gain_ptr[0] *= gain_ptr[0];
                gain_ptr[2] *= gain_ptr[2];
            }
        } else if (angle < speaker_angle[3]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[3], speaker_local_position[0], local_position.normalize(), gain_ptr[4], gain_ptr[0])) {
                gain_ptr[4] *= gain_ptr[4];
                gain_ptr[0] *= gain_ptr[0];
            }
        } else {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[4], speaker_local_position[3], local_position.normalize(), gain_ptr[5], gain_ptr[4])) {
                gain_ptr[5] *= gain_ptr[5];
                gain_ptr[4] *= gain_ptr[4];
            }
        }
    } else {
        if (angle > speaker_angle[1]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[2], speaker_local_position[1], local_position.normalize(), gain_ptr[2], gain_ptr[1])) {
                gain_ptr[2] *= gain_ptr[2];
                gain_ptr[1] *= gain_ptr[1];
            }
        } else if (angle > speaker_angle[4]) {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[1], speaker_local_position[4], local_position.normalize(), gain_ptr[1], gain_ptr[5])) {
                gain_ptr[1] *= gain_ptr[1];
                gain_ptr[5] *= gain_ptr[5];
            }
        } else {
            if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[4], speaker_local_position[3], local_position.normalize(), gain_ptr[5], gain_ptr[4])) {
                gain_ptr[5] *= gain_ptr[5];
                gain_ptr[4] *= gain_ptr[4];
            }
        }
    }
}

__attribute__((weak)) void cSoundPanner::pan71ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    DDON_STUB("cSoundPanner::pan71ch")
    /* stub */
}

