// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "cSoundMultiBandEQ.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cSoundMultiBandEQ::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundMultiBandEQ::MyDTI cSoundMultiBandEQ::DTI("cSoundMultiBandEQ", &::MtObject::DTI, 688ul, 0u, 0u);

s32 cSoundMultiBandEQ::mEnableUnitTable[16] = {-1, 0, 1, -1, 2, -1, -1, -1, 3, -1, -1, -1, -1, -1, -1, -1};

MtObject* cSoundMultiBandEQ::MyDTI::newInstance() const {
    return new (16u) cSoundMultiBandEQ;
}

cSoundMultiBandEQ::cSoundMultiBandEQ() {
    mBypass = false;
    mEnable = false;
    memset(mPastData, 0, sizeof(mPastData));
    mUnitEnable = 0;
    mLowType = EQFT_PEQ;
    mHighType = EQFT_PEQ;
    mFreq = MtVector4(100.0f, 400.0f, 1000.0f, 4000.0f);
    mGain = MtVector4::Zero;
    mQ = MtVector4(0.707106769f, 0.707106769f, 0.707106769f, 0.707106769f);
    setBypassCoefficient(LOW);
    setBypassCoefficient(MIDLOW);
    setBypassCoefficient(MIDHIGH);
    setBypassCoefficient(HIGH);
}

void cSoundMultiBandEQ::setEnable(bool b) {
    mEnable = b;
    if (b) {
        if (mUnitEnable == 0) {
            memset(mPastData, 0, 512ul);
        }
    } else {
        memset(mPastData, 0, 512ul);
    }
}

cSoundMultiBandEQ::~cSoundMultiBandEQ() {
}

void cSoundMultiBandEQ::setBypass(bool b) {
    mBypass = b;
    if (b) {
        return;
    }
    memset(mPastData, 0, 512ul);
}

bool cSoundMultiBandEQ::getBypass() const {
    return mBypass;
}

void cSoundMultiBandEQ::setEQParam(u32 unit) {
    if (getUnitEnable(unit)) {
        switch (unit) {
            case LOW:
                switch (mLowType) {
                    case EQFT_PEQ:
                        setPeakingEQ(unit);
                        break;
                    case EQFT_LSF:
                        setLSF();
                        break;
                    case EQFT_HPF:
                        setHPF();
                        break;
                }
                break;
            case HIGH:
                switch (mHighType) {
                    case EQFT_PEQ:
                        setPeakingEQ(unit);
                        break;
                    case EQFT_LPF:
                        setLPF();
                        break;
                    case EQFT_HSF:
                        setHSF();
                        break;
                }
                break;
            default:
                setPeakingEQ(unit);
                break;
        }
    }
}

bool cSoundMultiBandEQ::getEnable() const {
    return mEnable;
}

bool cSoundMultiBandEQ::isAnyEnable() const {
    if (!mBypass) {
        if (mEnable) {
            return mUnitEnable != 0;
        }
    }
    return false;
}

void cSoundMultiBandEQ::setLowEnable(bool b) {
    setUnitEnable(LOW, b);
}

void cSoundMultiBandEQ::setLowFreq(f32 freq) {
    mFreq.x = freq;
    setEQParam(0u);
}

void cSoundMultiBandEQ::setLowGain(f32 gain) {
    mGain.x = gain;
    setEQParam(0u);
}

void cSoundMultiBandEQ::setLowQ(f32 q) {
    mQ.x = q;
    setEQParam(0u);
}

bool cSoundMultiBandEQ::getLowEnable() const {
    return static_cast<bool>(mUnitEnable & 1u);
}

f32 cSoundMultiBandEQ::getLowFreq() const {
    return mFreq.x;
}

f32 cSoundMultiBandEQ::getLowGain() const {
    return mGain.x;
}

f32 cSoundMultiBandEQ::getLowQ() const {
    return mQ.x;
}

void cSoundMultiBandEQ::setLowType(cSoundMultiBandEQ::EQ_FILTER_TYPE type) {
    mLowType = type;
    setEQParam(0u);
}

cSoundMultiBandEQ::EQ_FILTER_TYPE cSoundMultiBandEQ::getLowType() const {
    return mLowType;
}

void cSoundMultiBandEQ::setMidLowEnable(bool b) {
    setUnitEnable(MIDLOW, b);
}

void cSoundMultiBandEQ::setMidLowFreq(f32 freq) {
    setUnitFreq(MIDLOW, freq);
}

void cSoundMultiBandEQ::setMidLowGain(f32 gain) {
    setUnitGain(MIDLOW, gain);
}

void cSoundMultiBandEQ::setMidLowQ(f32 q) {
    setUnitQ(MIDLOW, q);
}

bool cSoundMultiBandEQ::getMidLowEnable() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 664)) & 2) >> 1);
}

f32 cSoundMultiBandEQ::getMidLowFreq() const {
    return mFreq.y;
}

f32 cSoundMultiBandEQ::getMidLowGain() const {
    return mGain.y;
}

f32 cSoundMultiBandEQ::getMidLowQ() const {
    return mQ.y;
}

void cSoundMultiBandEQ::setMidHighEnable(bool b) {
    setUnitEnable(MIDHIGH, b);
}

void cSoundMultiBandEQ::setMidHighFreq(f32 freq) {
    setUnitFreq(MIDHIGH, freq);
}

void cSoundMultiBandEQ::setMidHighGain(f32 gain) {
    setUnitGain(MIDHIGH, gain);
}

void cSoundMultiBandEQ::setMidHighQ(f32 q) {
    setUnitQ(MIDHIGH, q);
}

bool cSoundMultiBandEQ::getMidHighEnable() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 664)) & 4) >> 2);
}

f32 cSoundMultiBandEQ::getMidHighFreq() const {
    return mFreq.z;
}

f32 cSoundMultiBandEQ::getMidHighGain() const {
    return mGain.z;
}

f32 cSoundMultiBandEQ::getMidHighQ() const {
    return mQ.z;
}

void cSoundMultiBandEQ::setHighEnable(bool b) {
    setUnitEnable(HIGH, b);
}

void cSoundMultiBandEQ::setHighFreq(f32 freq) {
    mFreq.w = freq;
    setEQParam(3u);
}

void cSoundMultiBandEQ::setHighGain(f32 gain) {
    mGain.w = gain;
    setEQParam(3u);
}

void cSoundMultiBandEQ::setHighQ(f32 q) {
    mQ.w = q;
    setEQParam(3u);
}

bool cSoundMultiBandEQ::getHighEnable() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 664)) & 8) >> 3);
}

f32 cSoundMultiBandEQ::getHighFreq() const {
    return mFreq.w;
}

f32 cSoundMultiBandEQ::getHighGain() const {
    return mGain.w;
}

f32 cSoundMultiBandEQ::getHighQ() const {
    return mQ.w;
}

void cSoundMultiBandEQ::setHighType(cSoundMultiBandEQ::EQ_FILTER_TYPE type) {
    mHighType = type;
    setEQParam(3u);
}

cSoundMultiBandEQ::EQ_FILTER_TYPE cSoundMultiBandEQ::getHighType() const {
    return mHighType;
}

void cSoundMultiBandEQ::setLowUnit(bool enable, cSoundMultiBandEQ::EQ_FILTER_TYPE type, f32 freq, f32 gain, f32 q) {
    setUnitEnable(LOW, enable);
    mLowType = type;
    mFreq.x = freq;
    mGain.x = gain;
    mQ.x = q;
    setEQParam(LOW);
}

void cSoundMultiBandEQ::setMidLowUnit(bool enable, f32 freq, f32 gain, f32 q) {
    setUnitEnable(MIDLOW, enable);
    mFreq.y = freq;
    mGain.y = gain;
    mQ.y = q;
    setEQParam(MIDLOW);
}

void cSoundMultiBandEQ::setMidHighUnit(bool enable, f32 freq, f32 gain, f32 q) {
    setUnitEnable(MIDHIGH, enable);
    mFreq.z = freq;
    mGain.z = gain;
    mQ.z = q;
    setEQParam(MIDHIGH);
}

void cSoundMultiBandEQ::setHighUnit(bool enable, cSoundMultiBandEQ::EQ_FILTER_TYPE type, f32 freq, f32 gain, f32 q) {
    setUnitEnable(HIGH, enable);
    mHighType = type;
    mFreq.w = freq;
    mGain.w = gain;
    mQ.w = q;
    setEQParam(HIGH);
}

void cSoundMultiBandEQ::setChannelNum(u32 num) {
    mChannelNum = num;
}

void cSoundMultiBandEQ::computeAllUnit(f32* * ppSampleBuffer, u32 sampleNum) {
    for (u32 ch = 0; ch < mChannelNum; ch++) {
        f32* pSampleBuffer = ppSampleBuffer[ch];
        for (u32 i = 0; i < sampleNum; i++) {
            MtVector4 r = mCoefficient[1] * mPastData[ch][0];
            r += mCoefficient[2] * mPastData[ch][1];
            r += mCoefficient[3] * mPastData[ch][2];
            r += mCoefficient[4] * mPastData[ch][3];
            mPastData[ch][1] = mPastData[ch][0];
            mPastData[ch][3] = mPastData[ch][2];
            f32 dst = *pSampleBuffer;
            for (u32 j = 0; j < 4; j++) {
                mPastData[ch][0][j] = dst;
                dst *= mCoefficient[0][j];
                dst += r[j];
                if (fabsf(dst) < 0.000001f) {
                    dst = 0.0f;
                }
                mPastData[ch][2][j] = dst;
            }
            *pSampleBuffer = dst;
            pSampleBuffer++;
        }
    }
}

void cSoundMultiBandEQ::computeSingleUnit(f32* * ppSampleBuffer, u32 sampleNum, u32 unit_num) {
    const MtVector4 coef1((&mCoefficient[1].x)[unit_num], (&mCoefficient[2].x)[unit_num], (&mCoefficient[3].x)[unit_num], (&mCoefficient[4].x)[unit_num]);
    for (u32 ch = 0; ch < mChannelNum; ch++) {
        f32* pSampleBuffer = ppSampleBuffer[ch];
        for (u32 i = 0; i < sampleNum; i++) {
            const MtVector4& past = mPastData[ch][unit_num];
            f32* pPast = &mPastData[ch][unit_num].x;
            f32 r = coef1.x * past.x + coef1.y * past.y + coef1.z * past.z + coef1.w * past.w;
            pPast[1] = pPast[0];
            pPast[3] = pPast[2];
            f32 dst = *pSampleBuffer;
            pPast[0] = dst;
            dst *= (&mCoefficient[0].x)[unit_num];
            dst += r;
            if (fabsf(dst) < 0.000001f) {
                dst = 0.0f;
            }
            pPast[2] = dst;
            *pSampleBuffer = dst;
            pSampleBuffer++;
        }
    }
}

void cSoundMultiBandEQ::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Bypass", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getBypass), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setBypass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Enable", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getEnable), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LowEnable", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getLowEnable), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setLowEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "LowType", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getLowType), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setLowType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LowFreq", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getLowFreq), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setLowFreq), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LowQ", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getLowQ), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setLowQ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LowGain", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getLowGain), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setLowGain), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "MidLowEnable", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidLowEnable), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidLowEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidLowFreq", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidLowFreq), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidLowFreq), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidLowQ", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidLowQ), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidLowQ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidLowGain", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidLowGain), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidLowGain), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "MidHighEnable", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidHighEnable), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidHighEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidHighFreq", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidHighFreq), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidHighFreq), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidHighQ", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidHighQ), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidHighQ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MidHighGain", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getMidHighGain), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setMidHighGain), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "HighEnable", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getHighEnable), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setHighEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "HighType", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getHighType), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setHighType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "HighFreq", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getHighFreq), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setHighFreq), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "HighQ", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getHighQ), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setHighQ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "HighGain", reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::getHighGain), reinterpret_cast<MT_MFUNC>(&::cSoundMultiBandEQ::setHighGain), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* cSoundMultiBandEQ::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& cSoundMultiBandEQ::getDTI() const {
    return cSoundMultiBandEQ::DTI;
}

inline bool cSoundMultiBandEQ::getUnitEnable(u32 unit) const {
    return (mUnitEnable & (1 << unit)) != 0;
}

inline f32 cSoundMultiBandEQ::getUnitFreq(u32 unit) const {
    // unproven
    return (&mFreq.x)[unit];
}

inline f32 cSoundMultiBandEQ::getUnitGain(u32 unit) const {
    // unproven
    return (&mGain.x)[unit];
}

inline f32 cSoundMultiBandEQ::getUnitQ(u32 unit) const {
    // unproven
    return (&mQ.x)[unit];
}

inline void* cSoundMultiBandEQ::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cSoundMultiBandEQ::DTI)->memAlloc(sz, align, ::cSoundMultiBandEQ::DTI.::MtDTI::mID);
}

inline void cSoundMultiBandEQ::setBypassCoefficient(u32 unit) {
    (&mCoefficient[0].x)[unit] = 1.0f;
    (&mCoefficient[1].x)[unit] = 0.0f;
    (&mCoefficient[2].x)[unit] = 0.0f;
    (&mCoefficient[3].x)[unit] = 0.0f;
    (&mCoefficient[4].x)[unit] = 0.0f;
}

inline void cSoundMultiBandEQ::setCoefficient(u32 unit, f32 a0, f32 a1, f32 a2, f32 b0, f32 b1, f32 b2) {
    // unproven
    f32 inv = 1.0f / b0;
    (&mCoefficient[0].x)[unit] = a0 * inv;
    (&mCoefficient[1].x)[unit] = a1 * inv;
    (&mCoefficient[2].x)[unit] = a2 * inv;
    (&mCoefficient[3].x)[unit] = -(b1 * inv);
    (&mCoefficient[4].x)[unit] = -(b2 * inv);
}

inline void cSoundMultiBandEQ::setHPF() {
    f32 freq = getUnitFreq(LOW);
    if (freq > 23900.0f) {
        freq = 23900.0f;
    }
    f32 w = freq * (2.0f * 3.14159265f) / 48000.0f;
    f32 sn = sinf(w);
    f32 cs = cosf(w);
    f32 alpha = sn / (2.0f * 0.707106769f);
    setCoefficient(LOW, (1.0f + cs) / 2.0f, -(1.0f + cs), (1.0f + cs) / 2.0f, 1.0f + alpha, -2.0f * cs, 1.0f - alpha);
}

inline void cSoundMultiBandEQ::setHSF() {
    f32 freq = getUnitFreq(HIGH);
    if (freq > 23900.0f) {
        freq = 23900.0f;
    }
    f32 w = freq * (2.0f * 3.14159265f) / 48000.0f;
    f32 sn = sinf(w);
    f32 cs = cosf(w);
    f32 alpha = sn / (2.0f * 0.707106769f);
    f32 a = powf(10.0f, getUnitGain(HIGH) / 40.0f);
    f32 beta = 2.0f * sqrtf(a) * alpha;
    setCoefficient(HIGH,
        a * ((a + 1.0f) + (a - 1.0f) * cs + beta),
        -2.0f * a * ((a - 1.0f) + (a + 1.0f) * cs),
        a * ((a + 1.0f) + (a - 1.0f) * cs - beta),
        (a + 1.0f) - (a - 1.0f) * cs + beta,
        2.0f * ((a - 1.0f) - (a + 1.0f) * cs),
        (a + 1.0f) - (a - 1.0f) * cs - beta);
}

inline void cSoundMultiBandEQ::setLPF() {
    f32 freq = getUnitFreq(HIGH);
    if (freq > 23900.0f) {
        freq = 23900.0f;
    }
    f32 w = freq * (2.0f * 3.14159265f) / 48000.0f;
    f32 sn = sinf(w);
    f32 cs = cosf(w);
    f32 alpha = sn / (2.0f * 0.707106769f);
    setCoefficient(HIGH, (1.0f - cs) / 2.0f, 1.0f - cs, (1.0f - cs) / 2.0f, 1.0f + alpha, -2.0f * cs, 1.0f - alpha);
}

inline void cSoundMultiBandEQ::setLSF() {
    f32 freq = getUnitFreq(LOW);
    if (freq > 23900.0f) {
        freq = 23900.0f;
    }
    f32 w = freq * (2.0f * 3.14159265f) / 48000.0f;
    f32 sn = sinf(w);
    f32 cs = cosf(w);
    f32 alpha = sn / (2.0f * 0.707106769f);
    f32 a = powf(10.0f, getUnitGain(LOW) / 40.0f);
    f32 beta = 2.0f * sqrtf(a) * alpha;
    setCoefficient(LOW,
        a * ((a + 1.0f) - (a - 1.0f) * cs + beta),
        2.0f * a * ((a - 1.0f) - (a + 1.0f) * cs),
        a * ((a + 1.0f) - (a - 1.0f) * cs - beta),
        (a + 1.0f) + (a - 1.0f) * cs + beta,
        -2.0f * ((a - 1.0f) + (a + 1.0f) * cs),
        (a + 1.0f) + (a - 1.0f) * cs - beta);
}

inline void cSoundMultiBandEQ::setPeakingEQ(u32 unit) {
    f32 freq = getUnitFreq(unit);
    if (freq > 23900.0f) {
        freq = 23900.0f;
    }
    f32 w = freq * (2.0f * 3.14159265f) / 48000.0f;
    f32 sn = sinf(w);
    f32 cs = cosf(w);
    f32 alpha = sn / (2.0f * getUnitQ(unit));
    f32 a = powf(10.0f, getUnitGain(unit) / 40.0f);
    setCoefficient(unit, 1.0f + alpha * a, -2.0f * cs, 1.0f - alpha * a, 1.0f + alpha / a, -2.0f * cs, 1.0f - alpha / a);
}

inline void cSoundMultiBandEQ::setUnitEnable(u32 unit, bool b) {
    // unproven
    bool old_order = mEnableUnitTable[mUnitEnable] < 0;
    bool clear_past = false;
    if (b) {
        if (!getUnitEnable(unit)) {
            mUnitEnable |= 1 << unit;
            setEQParam(unit);
            clear_past = true;
        }
    } else {
        mUnitEnable &= ~(1 << unit);
        setBypassCoefficient(unit);
    }
    if (!mEnable || mUnitEnable == 0) {
        memset(mPastData, 0, sizeof(mPastData));
    }
    bool new_order = mEnableUnitTable[mUnitEnable] < 0;
    if (old_order != new_order) {
        memset(mPastData, 0, sizeof(mPastData));
    }
    if (clear_past) {
        memset(mPastData, 0, sizeof(mPastData));
    }
}

inline void cSoundMultiBandEQ::setUnitFreq(u32 unit, f32 freq) {
    (&mFreq.x)[unit] = freq;
    setEQParam(unit);
}

inline void cSoundMultiBandEQ::setUnitGain(u32 unit, f32 gain) {
    (&mGain.x)[unit] = gain;
    setEQParam(unit);
}

inline void cSoundMultiBandEQ::setUnitQ(u32 unit, f32 q) {
    (&mQ.x)[unit] = q;
    setEQParam(unit);
}

