#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace cEnemyThinkName { class cEnemyThink; }
class cFSMUnit;
class cPlActWpnBow;
class cpItemThrow;
class cpJob02;
class cpOmBath;
class cpOmElfSW;
class cpOmHeal;
class cpOmOldSw;
class sBakingJointOrder;
class sControlManager;
class sEnemyManager;
class sNpcManager;
class sPlayerManager;
class sSetManager;
class sShlManager;
class sTalkManager;
class sUnitManager;
class uArmor;
class uBaseModel;
class uWeapon;

// Declarations
class estUnitTypeBase;
template <typename BaseType, typename T> class estUnitType;

class estUnitTypeBase
{
    friend class cEnemyThinkName::cEnemyThink;
    friend class cFSMUnit;
    friend class cPlActWpnBow;
    friend class cpItemThrow;
    friend class cpJob02;
    friend class cpOmBath;
    friend class cpOmElfSW;
    friend class cpOmHeal;
    friend class cpOmOldSw;
    friend class sBakingJointOrder;
    friend class sControlManager;
    friend class sEnemyManager;
    friend class sNpcManager;
    friend class sPlayerManager;
    friend class sSetManager;
    friend class sShlManager;
    friend class sTalkManager;
    friend class sUnitManager;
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
