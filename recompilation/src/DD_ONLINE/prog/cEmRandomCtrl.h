#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace nObjCollision { struct stDmageVecInfo; }
class uCharacter;

// Declarations
class cEmRandomCtrl;

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

class cEmRandomCtrl
{
public:
    cEmRandomCtrl();
    void randomDamageVec(nObjCollision::stDmageVecInfo& vecInfo, uCharacter* pEnemy);
    f32 makeRandomDownTime(uCharacter* pEnemy);
    f32 makeRandomErosionTime(f32 time, uCharacter* pEnemy);
    f32 makeRandomErosionScale(f32 scaleMax, f32 scaleMin, uCharacter* pEnemy);
private:
    void init(u32 seed);
    u32 randomU32();
    f32 randomF32();
    u32 nrand();
private:
    u32 mRandomX;  // offset: 0x0
    u32 mRandomY;  // offset: 0x4
    u32 mRandomZ;  // offset: 0x8
    u32 mRandomW;  // offset: 0xc
};

inline void cEmRandomCtrl::init(u32 seed) {
    mRandomX = 123456789;
    mRandomY = 362436069;
    mRandomZ = 521288629;
    mRandomW = 88675123;
    u32 tmp = seed ^ 0xac9365;
    for (int i = 0; i < 100; i++) {
        tmp ^= 0x65ac9365 >> (tmp & 3);
        tmp ^= (tmp >> 4) ^ (tmp >> 3) ^ (tmp << 3) ^ (tmp << 4);
        mRandomX = tmp;
        nrand();
    }
}

inline u32 cEmRandomCtrl::nrand() {
    u32 t = mRandomX ^ (mRandomX << 15);
    mRandomX = mRandomY;
    mRandomY = mRandomZ;
    mRandomZ = mRandomW;
    mRandomW = (mRandomW ^ (mRandomW >> 21)) ^ (t ^ (t >> 4));
    return mRandomW;
}

inline f32 cEmRandomCtrl::randomF32() {
    return static_cast<f32>(randomU32()) * 2.3283064e-10f;
}

inline u32 cEmRandomCtrl::randomU32() {
    return nrand();
}
