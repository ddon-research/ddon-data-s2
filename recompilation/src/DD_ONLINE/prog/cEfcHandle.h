#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class cEffectCycleCtrl;
class cOmComponent;
class cPlActWpnBow;
class cTalkStateOrbPlPowerUp;
class cTalkStateOrbPlPowerUp2;
class cUnit;
class cWeatherScriptIO;
class cpChantCommand;
class cpCorePointCtrl;
class cpJob03;
class cpJob06;
class cpJob08;
class cpJob09;
class cpJob10;
class cpOmDoor;
class cpOmPRT;
class sEffectExt;
class sEventManager;
class uCharacterEditBase;
class uEm015720;
class uHuman;
class uHumanEnemy;
class uLantern;
class uPlayer;
class uShlAlchemy;
class uShlAlchemyObj;
class uShlArrow;
class uShlBakuensen;
class uShlBreath;
class uShlElementCover;
class uShlFriendSupport;
class uShlJob04CS14;
class uShlJob06CS12;
class uShlJob06CS13;
class uShlJob06CS14;
class uShlLaser;
class uShlMeteo;
class uShlRenmadanCtrl;
class uStageRevivalPawn;

// Declarations
class cEfcHandle;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cEfcHandle : public MtObject
{
    friend class cEffectCycleCtrl;
    friend class cOmComponent;
    friend class cPlActWpnBow;
    friend class cTalkStateOrbPlPowerUp;
    friend class cTalkStateOrbPlPowerUp2;
    friend class cWeatherScriptIO;
    friend class cpChantCommand;
    friend class cpCorePointCtrl;
    friend class cpJob03;
    friend class cpJob06;
    friend class cpJob08;
    friend class cpJob09;
    friend class cpJob10;
    friend class cpOmDoor;
    friend class cpOmPRT;
    friend class sEffectExt;
    friend class sEventManager;
    friend class uCharacterEditBase;
    friend class uEm015720;
    friend class uHuman;
    friend class uHumanEnemy;
    friend class uLantern;
    friend class uPlayer;
    friend class uShlAlchemy;
    friend class uShlAlchemyObj;
    friend class uShlArrow;
    friend class uShlBakuensen;
    friend class uShlBreath;
    friend class uShlElementCover;
    friend class uShlFriendSupport;
    friend class uShlJob04CS14;
    friend class uShlJob06CS12;
    friend class uShlJob06CS13;
    friend class uShlJob06CS14;
    friend class uShlLaser;
    friend class uShlMeteo;
    friend class uShlRenmadanCtrl;
    friend class uStageRevivalPawn;
public:
    enum EFC_UNIT_TYPE
    {
        EFC_UNIT_TYPE_EFFECT = 0,
        EFC_UNIT_TYPE_EFFECT2D = 1,
        EFC_UNIT_TYPE_SIMPLE = 2,
        EFC_UNIT_TYPE_CAMERA = 3,
        EFC_UNIT_TYPE_PRJTEX = 4,
        EFC_UNIT_TYPE_INVALID = 5,
        EFC_UNIT_TYPE_MAX = 6,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEfcHandle();
    virtual ~cEfcHandle() {}
    void setUnitType(u32 type);
    u32 getUnitType() const;
    void setUniqueID(u64 id);
    u64 getUniqueID() const;
    void setGroupID(u64 id, u32 no);
    u64 getGroupID(u32 no) const;
    void setOwner(cUnit* pOwner);
    cUnit* getOwner();
    void setE2DParam(u32 e2dType, s32 index, s32 element);
    bool isExistE2D(u32 e2dType, s32 index, s32 element);
    void addRef();
    void setEventNo(u32 no);
    u32 getEventNo();
    void setEventOwner(cUnit* pOwner);
    cUnit* getEventOwner();
    void setArrowJointNo(s32);
    s32 getArrowJointNo() const;
public:
    cEfcHandle* mpNext;  // offset: 0x8
    u32 mRefCount;  // offset: 0x10
private:
    u32 UnitType;  // offset: 0x14
    u64 UniqueID;  // offset: 0x18
    u64 GroupID[8];  // offset: 0x20
    cUnit* mpOwner;  // offset: 0x60
    u32 mE2DType;  // offset: 0x68
    s32 mIndex;  // offset: 0x6c
    s32 mElement;  // offset: 0x70
    u32 mEventNo;  // offset: 0x74
    cUnit* mpEventOwner;  // offset: 0x78
    s32 mArrowJointNo;  // offset: 0x80
public:
    static MyDTI DTI;
    static const u64 InvalidID = 18446744073709551615u;
    static const u32 EFC_LIST_MAX = 8;
};

inline void* cEfcHandle::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEfcHandle::cEfcHandle() {
    this->UnitType = 5;
    this->GroupID[7] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[6] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[5] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[4] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[3] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[2] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[1] = 0xFFFFFFFFFFFFFFFFul;
    this->GroupID[0] = 0xFFFFFFFFFFFFFFFFul;
    this->UniqueID = 0xFFFFFFFFFFFFFFFFul;
    this->mpNext = nullptr;
    this->mRefCount = 0;
    this->mpEventOwner = nullptr;
    this->mElement = 0;
    this->mEventNo = 0;
    this->mE2DType = 0;
    this->mIndex = 0;
    this->mpOwner = nullptr;
    this->mArrowJointNo = -1;
}

inline u32 cEfcHandle::getUnitType() const {
    return this->UnitType;
}

inline u64 cEfcHandle::getUniqueID() const {
    return this->UniqueID;
}

inline void cEfcHandle::setOwner(cUnit* pOwner) {
    this->mpOwner = pOwner;
}

inline cUnit* cEfcHandle::getOwner() {
    return this->mpOwner;
}

inline void cEfcHandle::addRef() {
    this->mRefCount = this->mRefCount + 1u;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u64 cEfcHandle::getGroupID(u32 no) const {
    return GroupID[no];
}

inline bool cEfcHandle::isExistE2D(u32 e2dType, s32 index, s32 element) {
    return (mE2DType == e2dType && mIndex == index && mElement == element);
}

inline void cEfcHandle::setE2DParam(u32 e2dType, s32 index, s32 element) {
    mE2DType = e2dType;
    mIndex = index;
    mElement = element;
}

inline void cEfcHandle::setGroupID(u64 id, u32 no) {
    GroupID[no] = id;
}

inline void cEfcHandle::setUniqueID(u64 id) {
    UniqueID = id;
}

inline void cEfcHandle::setUnitType(u32 type) {
    UnitType = type;
}

inline MtAllocator* cEfcHandle::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cEfcHandle::DTI);
}

inline void cEfcHandle::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEfcHandle::DTI)->memFree(p_addr);
}
