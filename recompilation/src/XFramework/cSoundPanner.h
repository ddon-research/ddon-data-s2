#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"
#include "../MT/MtSynchronize.h"

// Forward declarations
class MtCriticalSection;
class MtMatrix;
class MtVector3;

// Declarations
class cSoundPanner;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;

class cSoundPanner
{
public:
    cSoundPanner();
    virtual ~cSoundPanner();
    bool getGains(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset);
    bool getGainsWithoutRotation(const size_t index, const MtVector3& position, const size_t channels, f32& angle, f32* gain_ptr, const f32 angle_offset);
    bool getGains(const size_t channels, const f32 angle, f32* gain_ptr);
    void setSpeakerRadius(const f32 radius);
    f32 getSpeakerRadius();
    void setSpeakerAngleL(const f32 angle);
    f32 getSpeakerAngleL();
    void setSpeakerAngleR(const f32 angle);
    f32 getSpeakerAngleR();
    void setSpeakerAngleC(const f32 angle);
    f32 getSpeakerAngleC();
    void setSpeakerAngleLs(const f32 angle);
    f32 getSpeakerAngleLs();
    void setSpeakerAngleRs(const f32 angle);
    f32 getSpeakerAngleRs();
    void setSpeakerAngleLe(const f32 angle);
    f32 getSpeakerAngleLe();
    void setSpeakerAngleRe(const f32 angle);
    f32 getSpeakerAngleRe();
    bool updateListenerMatrix(const size_t index, const MtMatrix& matrix);
private:
    void setSpeakerLocalPosition();
    void localize(const MtVector3& position, const MtMatrix& matrix, MtVector3& local_position, f32& angle, const f32 angle_offset) const;
    void localizeWithoutRotation(const MtVector3& position, const MtVector3& listener, MtVector3& local_position, f32& angle, const f32 angle_offset) const;
    void pan(const size_t channels, const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const;
    void pan2ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const;
    void pan4ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const;
    void pan51ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const;
    void pan71ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const;
    bool getGainsUsingTwoDimensionalVBAP(const MtVector3& ch1, const MtVector3& ch2, const MtVector3& virtual_source, f32& g1, f32& g2) const;
private:
    MtMatrix mListenerMatrix[4];  // offset: 0x10
    MtMatrix mListenerMatrixInverse[4];  // offset: 0x110
    MtVector3 mSpeakerLocalPosition[7];  // offset: 0x210
    MtCriticalSection mCriticalSection;  // offset: 0x280
    f32 mSpeakerRadius;  // offset: 0x288
    f32 mSpeakerAngle[7];  // offset: 0x28c
public:
    static const f32 DefaultSpeakerRadius;
    static const f32 DefaultSpeakerAngleL;
    static const f32 DefaultSpeakerAngleR;
    static const f32 DefaultSpeakerAngleC;
    static const f32 DefaultSpeakerAngleLs;
    static const f32 DefaultSpeakerAngleRs;
    static const f32 DefaultSpeakerAngleLe;
    static const f32 DefaultSpeakerAngleRe;
};

#include <math.h>
inline bool cSoundPanner::getGainsUsingTwoDimensionalVBAP(const MtVector3& ch1, const MtVector3& ch2, const MtVector3& virtual_source, f32& g1, f32& g2) const {
    // unproven
    const f32& p1 = virtual_source.x;
    const f32& p2 = virtual_source.z;
    const f32& l11 = ch1.x;
    const f32& l12 = ch1.z;
    const f32& l21 = ch2.x;
    const f32& l22 = ch2.z;
    const f32 gamma_denominator = l11 * l22 - l21 * l12;
    if (gamma_denominator == 0.0f) {
        return false;
    }
    const f32 gamma = 1.0f / gamma_denominator;
    const f32 prescaling_g1 = (p1 * l22 - p2 * l21) * gamma;
    const f32 prescaling_g2 = (p1 * -l12 + p2 * l11) * gamma;
    if (prescaling_g1 == 0.0f && prescaling_g2 == 0.0f) {
        return false;
    }
    const f32 scaling_factor = 1.0f / sqrtf(prescaling_g1 * prescaling_g1 + prescaling_g2 * prescaling_g2);
    g1 = prescaling_g1 > 0.0f ? prescaling_g1 * scaling_factor : -(prescaling_g1 * scaling_factor);
    g2 = prescaling_g2 > 0.0f ? prescaling_g2 * scaling_factor : -(prescaling_g2 * scaling_factor);
    return true;
}

inline void cSoundPanner::localizeWithoutRotation(const MtVector3& position, const MtVector3& listener, MtVector3& local_position, f32& angle, const f32 angle_offset) const {
    const MtVector3 relative = position - listener;
    local_position = (relative.x != 0.0f || relative.z != 0.0f) ? relative : MtVector3(0.0f, 0.0f, 100.0f);
    if ((angle_offset < 0.0f ? -angle_offset : angle_offset) > 0.0f) {
        MtMatrix rotation;
        rotation.setRotateY(angle_offset);
        local_position = local_position.transform(rotation);
    }
    angle = atanf(local_position.x / local_position.z);
    if (local_position.x >= 0.0f && local_position.z < 0.0f) {
        angle += 3.14159274f;
    } else if (local_position.x < 0.0f && local_position.z < 0.0f) {
        angle = -(3.14159274f - angle);
    }
}

inline void cSoundPanner::pan(const size_t channels, const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    for (size_t i = 0; i < channels; i++) {
        gain_ptr[i] = 0.0f;
    }
    switch (channels) {
    case 2:
        pan2ch(local_position, angle, speaker_angle, speaker_local_position, gain_ptr);
        break;
    case 4:
        pan4ch(local_position, angle, speaker_angle, speaker_local_position, gain_ptr);
        break;
    case 6:
        pan51ch(local_position, angle, speaker_angle, speaker_local_position, gain_ptr);
        break;
    case 8:
        pan71ch(local_position, angle, speaker_angle, speaker_local_position, gain_ptr);
        break;
    }
}

inline void cSoundPanner::pan2ch(const MtVector3& local_position, const f32 angle, const f32(&speaker_angle)[7], const MtVector3(&speaker_local_position)[7], f32* gain_ptr) const {
    // unproven
    MtVector3 source = local_position;
    f32 source_angle = angle;
    if (fabsf(source_angle) > 1.57079637f) {
        source.z = -source.z;
        source_angle = (source_angle > 0.0f) ? 3.14159274f - source_angle : -(source_angle + 3.14159274f);
    }
    if (source_angle > speaker_angle[0]) {
        gain_ptr[0] = 1.0f;
        gain_ptr[1] = 0.0f;
    } else if (source_angle < speaker_angle[1]) {
        gain_ptr[0] = 0.0f;
        gain_ptr[1] = 1.0f;
    } else {
        source = source.normalize();
        if (getGainsUsingTwoDimensionalVBAP(speaker_local_position[0], speaker_local_position[1], source, gain_ptr[0], gain_ptr[1])) {
            gain_ptr[0] *= gain_ptr[0];
            gain_ptr[1] *= gain_ptr[1];
        }
    }
}

inline void cSoundPanner::setSpeakerLocalPosition() {
    for (u32 i = 0; i < 7; ++i) {
        mSpeakerLocalPosition[i] = MtVector3(mSpeakerRadius * sinf(mSpeakerAngle[i]), 0.0f, mSpeakerRadius * cosf(mSpeakerAngle[i]));
    }
}
