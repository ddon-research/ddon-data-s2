#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cPlActWpnBow;
class cpItemThrow;
class cpJob02;
class sBakingJointOrder;
class sNpcManager;
class sPlayerManager;
class sSetManager;
class sTalkManager;
class uArmor;
class uBaseModel;
class uWeapon;

// Declarations
class estUnitTypeBase;
template <typename BaseType, typename T> class estUnitType;

class estUnitTypeBase
{
    friend class cPlActWpnBow;
    friend class cpItemThrow;
    friend class cpJob02;
    friend class sBakingJointOrder;
    friend class sNpcManager;
    friend class sPlayerManager;
    friend class sSetManager;
    friend class sTalkManager;
    friend class uArmor;
    friend class uWeapon;
public:
    estUnitTypeBase(uBaseModel* pUnit);
    operator bool();
private:
    estUnitTypeBase();
protected:
    uBaseModel* mpUnit;  // offset: 0x0
};

template <typename BaseType, typename T>
class estUnitType : public estUnitTypeBase
{
public:
    estUnitType(BaseType* pUnit);
};

inline estUnitTypeBase::estUnitTypeBase() {
}

template <typename BaseType, typename T>
inline estUnitType<BaseType, T>::estUnitType(BaseType* pUnit) : estUnitTypeBase(pUnit) {
}

inline estUnitTypeBase::estUnitTypeBase(uBaseModel* pUnit) : mpUnit(pUnit) {
    // unproven
}
