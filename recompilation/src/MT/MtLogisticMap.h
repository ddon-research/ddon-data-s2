#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cEffectClothPolygon;
class cWind;

// Declarations
class MtLogisticMap;
class MtLogisticMapCycle;

// Type aliases from DWARF
using f32 = float;

class MtLogisticMap
{
    friend class cEffectClothPolygon;
    friend class cWind;
public:
    MtLogisticMap();
    void init();
    f32 updateAmpValue();
    f32 getAmpValue() const;
    void setAmpValue(f32 AmpValue);
    f32 getAmpRate() const;
    void setAmpRate(f32 AmpRate);
private:
    f32 mAmpValue;  // offset: 0x0
    f32 mAmpRate;  // offset: 0x4
};

class MtLogisticMapCycle : public MtLogisticMap
{
    friend class cWind;
public:
    MtLogisticMapCycle();
    f32 update(f32 DeltaTime);
    f32 getCycle() const;
    void setCycle(f32 Cycle);
    f32 getCycleAdd() const;
    void setCycleAdd(f32 CycleAdd);
private:
    f32 mCycle;  // offset: 0x8
    f32 mCycleAdd;  // offset: 0xc
};

inline MtLogisticMapCycle::MtLogisticMapCycle() {
}

inline MtLogisticMap::MtLogisticMap() : mAmpValue(0.01f), mAmpRate(3.96f) {
}

inline f32 MtLogisticMap::getAmpValue() const {
    return mAmpValue;
}

inline void MtLogisticMap::setAmpRate(f32 AmpRate) {
    mAmpRate = AmpRate;
}

inline void MtLogisticMap::setAmpValue(f32 AmpValue) {
    // unproven
    mAmpValue = AmpValue;
}

inline f32 MtLogisticMap::updateAmpValue() {
    mAmpValue = mAmpRate * mAmpValue * (1.0f - mAmpValue);
    return mAmpValue;
}

inline void MtLogisticMapCycle::setCycle(f32 Cycle) {
    mCycle = Cycle;
}

inline void MtLogisticMapCycle::setCycleAdd(f32 CycleAdd) {
    mCycleAdd = CycleAdd;
}
