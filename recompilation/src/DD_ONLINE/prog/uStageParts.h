#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtSynchronize.h"
#include "cPartsGroupList.h"
#include "cSplitBase.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../generated/shared/nZoneUnitCtrl.h"
#include "rStageCustomParts.h"
#include "rStageCustomPartsEx.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uCoord.h"

// Forward declarations
class MtAllocator;
class MtCriticalSection;
class MtDTI;
class MtObject;
class MtVector3;
class cAISvNavPathFinding;
class cArcLoaderBase;
class cDraw;
class cPartsGroupList;
class cSplitArc;
class cSplitBgm;
class cSplitLot;
class cStageEpvCtrl;
class cZoneIndoorHandle;
class rNavigationMesh;
class rOccluderEx;
class rScheduler;
class rSoundAreaInfo;
class rStageCustom;
class rZone;
class uGrassReceiver;
class uScheduler;
class uScrollCollisionGeometry;
class uSoundGenerator;
class uSoundOcclusion;
class uSoundTrigger;

// Declarations
class uStagePartsCtrl;
class uStagePartsMdl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using u32 = unsigned int;
namespace nCollision { using SBC_HANDLE = u32; }
using s32 = int;
using size_t = _Sizet;
using u64 = __uint64_t;

class uStagePartsMdl : public uCoord
{
    friend class uStagePartsCtrl;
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
    uStagePartsMdl(uStagePartsCtrl* parent, s32 index, s32 areaNo, bool isBlocking);
    virtual ~uStagePartsMdl();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    s32 getAreaIdx() const;
    s32 getAreaNo() const;
    void loadResource();
    void setResource();
    bool isSetResource();
    uScheduler* getLightSdl() const;
    rSoundAreaInfo* getSoundAreaInfo();
    rNavigationMesh* getNaviMesh();
    s32 getNaviMeshHandle() const;
    void setSoundTrigger(rZone* pZone, const MtVector3& pos);
    void setSoundGenerator(rZone* pZone, const MtVector3& pos);
    void setSoundOcclusion(rZone* pZone, const MtVector3& pos);
    uSoundOcclusion* getSoundOcclusion();
    void updateGrassReceiver();
protected:
    bool isResourceUsage();
    bool isCollisionUsage();
    void setCollisionType();
private:
    void setNavigationMesh();
    void releaseNavigationMesh();
private:
    rScheduler* mpSdlRsrc;  // offset: 0x110
    uScheduler* mpScrSchdl;  // offset: 0x118
    rScheduler* mpLightSdlRsrc;  // offset: 0x120
    uScheduler* mpLightSchdl;  // offset: 0x128
    sCollision::SBC_HANDLE mScrSbcHandle[3];  // offset: 0x130
    sCollision::SBC_HANDLE mEffSbcHandle[3];  // offset: 0x13c
    cStageEpvCtrl mStageEpvCtrl;  // offset: 0x150
    s32 mAreaIdx;  // offset: 0x200
    s32 mAreaNo;  // offset: 0x204
    TICKET mArcTicket;  // offset: 0x208
    bool mIsBlocking;  // offset: 0x210
    bool mIsSetResource;  // offset: 0x211
    uStagePartsCtrl* mpParent;  // offset: 0x218
    rNavigationMesh* mpNaviMesh;  // offset: 0x220
    s32 mNavMeshSetHandle;  // offset: 0x228
    rZone* mpEfcColorZone;  // offset: 0x230
    rZone* mpEfcCtrlZone;  // offset: 0x238
    u32 mEfcColorHandle;  // offset: 0x240
    u32 mEfcCtrlHandle;  // offset: 0x244
    cZoneIndoorHandle mIndoorZoneHandle;  // offset: 0x248
    u32 mLightAndFogZoneHandle;  // offset: 0x25c
    u32 mZoneUnitCtrlHandle[3];  // offset: 0x260
    u32 mZoneStatusHandle;  // offset: 0x26c
    rSoundAreaInfo* mpSoundAreaInfo;  // offset: 0x270
    uSoundTrigger* mpSoundTrigger;  // offset: 0x278
    uSoundGenerator* mpSoundGenerator;  // offset: 0x280
    uSoundOcclusion* mpSoundOcclusion;  // offset: 0x288
    u32 mGrassReceiverTime;  // offset: 0x290
    uGrassReceiver* mpGrassReceiver;  // offset: 0x298
    uScrollCollisionGeometry* mpSbcGeometry;  // offset: 0x2a0
public:
    static MyDTI DTI;
};

class uStagePartsCtrl : public cUnit
{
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
    uStagePartsCtrl();
    virtual ~uStagePartsCtrl();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setResource(s32 stageNo);
    u32 getArcTag(s32 areaNo);
    void setBlockArcLoad(s32 stageNo, const MtVector3& plPos);
    bool isBlockArcLoadOk();
    void addAndLoadSplitArc(const s32 stageNo, const s32 splitX, const s32 splitZ);
    bool isSetup();
    MtVector3 getMyPlayerPos() const;
    s32 getAreaNo(u32 idx) const;
    f32 getAreaDelta() const;
    f32 getAreaOffsetY() const;
    s32 getDepth(u32 idx) const;
    bool isSbc(const s32 x, const s32 z) const;
    bool isEmptyArea(const u32 areaIdx) const;
    bool isAreaWithinSomePartsDistance(const s32 areaIdx, const s32 originAreaIdx, const s32 partDistance) const;
    rStageCustomParts::Info* getInfo(s32 areaNo) const;
    u32 getAreaSize(u32 areaNo) const;
    u32 getAreaType(u32 areaNo) const;
    f32 getAreaOffsetZ(u32 areaNo) const;
    bool calcPartsAreaLazy(const MtVector3& pos, s32& outx, s32& outz);
    bool calcPartsArea(const MtVector3& pos, s32& outX, s32& outZ) const;
    bool getPartsEdgePos(u32 partsIdx, MtVector3& start_pos, MtVector3& end_pos) const;
    s32 getPartsIndexNo(const MtVector3& pos) const;
    s32 getPartsGroupNo(const MtVector3& pos) const;
    s32 getPartsGroupNo(s32 partsIndex) const;
    MtVector3 getStartPos(u32 areaIdx) const;
    u32 getPartsNum() const;
    MT_CTSTR getMdlSdlPath(s32 areaNo) const;
    MT_CTSTR getScrSbcPath(s32 areaNo, u32 idx) const;
    MT_CTSTR getEffSbcPath(s32 areaNo, u32 idx) const;
    MT_CTSTR getLightSdlPath(s32 areaNo) const;
    MT_CTSTR getEpvPath(s32 areaNo) const;
    MT_CTSTR getNavPath(s32 areaNo) const;
    MT_CTSTR getOccluderPath(s32 areaNo) const;
    u64 getEfcColorZone(s32 areaNo) const;
    u64 getEfcCtrlZone(s32 areaNo) const;
    u64 getIndoorZoneScr(s32 areaNo) const;
    u64 getIndoorZoneEfc(s32 areaNo) const;
    u64 getLightAndFogZone(s32 areaNo) const;
    u64 getZoneUnitCtrl(s32 areaNo, ZONE_UNIT_CTRL_TYPE type) const;
    u64 getZoneStatus(s32 areaNo) const;
    u64 getSoundAreaInfo(s32 areaNo) const;
    cSplitBgm* getSplitBgmInfo() const;
    cSplitBgm* getSplitBgmInfo(const MtVector3& targetPos) const;
    uSoundOcclusion* getSoundOcclusion() const;
    s32 getPartsIndexNo(cAISvNavPathFinding* pNavPath);
    void stopMoveUnitLight(bool sleep);
    s32 getNowX() const;
    s32 getNowZ() const;
    bool isLightFogZone() const;
    rStageCustomPartsEx::ColorFog* getColorFog() const;
    rStageCustomPartsEx::HemiSphLight* getHemiSphLight() const;
    rStageCustomPartsEx::InfiLight* getInfiLight() const;
protected:
    void updateXZ();
    void updateStageMdl(bool isBlocking, bool update);
    bool updateLot(bool isBlocking, bool update);
    void updateArc(bool isBlocking, bool update);
    void updateLightFog(bool isBlocking, bool update);
    void updateOccluder(bool isBlocking, bool update);
private:
    void uStageCustomCtrlSetup();
    void uStageCustomCtrlMove();
    void uStageCustomCtrlDraw(cDraw* pDraw);
    void uStageCustomCtrlKill();
    void uStageCustomCtrlSetResource(s32 stageNo);
    void uStageCustomCtrlSetBlockArcLoad(s32 stageNo, const MtVector3& plPos);
    void uStageCustomCtrlUpdateStageMdl(bool isBlocking, bool update);
    void uStageCustomCtrlUpdateArc(bool isBlocking, bool update);
    bool uStageCustomCtrlUpdateLot(bool isBlocking, bool update);
    void uStageCustomCtrlUpdateLightFog(bool isBlocking, bool update);
    void uStageCustomCtrlUpdateOccluder(bool isBlocking, bool update);
    u32 uStageCustomCtrlGetCustomAreaList(const s32 areaZ, s32* list, const u32 list_max);
    bool uStageCustomCtrlIsSplitBlockArcLoadOk(s32 x, s32 z);
    cSplitLot* uStageCustomCtrlGetSplitLot(s32 x, s32 z);
    bool uStageCustomCtrlIsSplitLot(s32 x, s32 z);
    void uStageCustomCtrlSetLotResource();
protected:
    s32 mNowX;  // offset: 0x48
    s32 mNowZ;  // offset: 0x4c
    s32 mCurrentPartZStart;  // offset: 0x50
    s32 mCurrentPartZEnd;  // offset: 0x54
    s32 mOldX;  // offset: 0x58
    s32 mOldZ;  // offset: 0x5c
    s32 mStartX;  // offset: 0x60
    s32 mStartZ;  // offset: 0x64
    f32 mOffsetY;  // offset: 0x68
    MtVector3 mOffset;  // offset: 0x70
    MtTypedArray<uStagePartsMdl> mPartsDataAry;  // offset: 0x80
    bool mIsSetup;  // offset: 0xa0
    bool mIsReqJump;  // offset: 0xa1
    bool mIsLightFogZone;  // offset: 0xa2
    rStageCustomPartsEx::ColorFog* mpColorFog;  // offset: 0xa8
    rStageCustomPartsEx::HemiSphLight* mpHemiSphereLight;  // offset: 0xb0
    rStageCustomPartsEx::InfiLight* mpInfinityLight;  // offset: 0xb8
    rScheduler* mpFltrRsrc;  // offset: 0xc0
    uScheduler* mpFltrSchdl;  // offset: 0xc8
    MtTypedArray<cSplitLot> mSplitLotAry;  // offset: 0xd0
    MtTypedArray<cSplitArc> mSplitArcAry;  // offset: 0xf0
    MtCriticalSection mCS;  // offset: 0x110
    MtTypedArray<cPartsGroupList> mPartsGroupSm;  // offset: 0x118
    MtTypedArray<cPartsGroupList> mPartsGroupOm;  // offset: 0x138
    rOccluderEx* mpOccluder;  // offset: 0x158
    rStageCustom* mpStageResource;  // offset: 0x160
public:
    static MyDTI DTI;
};

inline void* uStagePartsCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 uStagePartsCtrl::getNowZ() const {
    return this->mNowZ;
}

inline bool uStagePartsCtrl::isLightFogZone() const {
    return this->mIsLightFogZone;
}

inline rStageCustomPartsEx::ColorFog* uStagePartsCtrl::getColorFog() const {
    return this->mpColorFog;
}

inline rStageCustomPartsEx::HemiSphLight* uStagePartsCtrl::getHemiSphLight() const {
    return this->mpHemiSphereLight;
}

inline rStageCustomPartsEx::InfiLight* uStagePartsCtrl::getInfiLight() const {
    return this->mpInfinityLight;
}

inline void* uStagePartsMdl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uStagePartsMdl::~uStagePartsMdl() {
}

inline s32 uStagePartsMdl::getAreaIdx() const {
    return this->mAreaIdx;
}

inline bool uStagePartsMdl::isSetResource() {
    return this->mIsSetResource;
}

inline uScheduler* uStagePartsMdl::getLightSdl() const {
    return this->mpLightSchdl;
}

inline s32 uStagePartsMdl::getNaviMeshHandle() const {
    return this->mNavMeshSetHandle;
}

inline uSoundOcclusion* uStagePartsMdl::getSoundOcclusion() {
    return this->mpSoundOcclusion;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../XFramework/cResource.h"
#include "cStageCtrl.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/rNavigationMesh.h"
#include "rOccluderExt.h"
#include "rStageCustom.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "sArchiveManager.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sOccluder.h"
#include "sOccluderExt.h"
#include "sPlayerManager.h"
#include "uHuman.h"
#include "uPlayer.h"

#include <stdio.h>
inline u32 uStagePartsCtrl::getArcTag(s32 areaNo) {
    if (mpStageResource != nullptr && mpStageResource->getParts() != nullptr) {
        MT_CHAR path[256];
        MtFilePath filepath(mpStageResource->getParts()->getPath());
        MT_CTSTR title = filepath.getFileTitle();
        snprintf(path, sizeof(path), "%s_%02d", title, areaNo);
        return rArchiveListArray::convTagId(path);
    }
    return 0;
}

inline f32 uStagePartsCtrl::getAreaDelta() const {
    if (mpStageResource != nullptr && mpStageResource->getParts() != nullptr) {
        return mpStageResource->getParts()->getDelta();
    }
    return 0.0f;
}

inline f32 uStagePartsCtrl::getAreaOffsetZ(u32 areaNo) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo != nullptr) {
        return pinfo->mOffsetZ;
    }
    return 0.0f;
}

inline u32 uStagePartsCtrl::getAreaType(u32 areaNo) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return 0;
    }
    return pinfo->mType;
}

inline s32 uStagePartsCtrl::getDepth(u32 idx) const {
    cStageCtrl::Area* area = sGame::getInstance()->getStageCtrl().getArea(idx);
    if (area) { return area->mDepth; }
    return 0;
}

inline MT_CTSTR uStagePartsCtrl::getEffSbcPath(s32 areaNo, u32 idx) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return nullptr;
    }
    return pinfo->mEffSbc[idx];
}

inline MT_CTSTR uStagePartsCtrl::getEpvPath(s32 areaNo) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return nullptr;
    }
    return pinfo->getEpvName();
}

inline rStageCustomParts::Info* uStagePartsCtrl::getInfo(s32 areaNo) const {
    if (mpStageResource == nullptr) {
        return nullptr;
    }
    return mpStageResource->getAreaInfo(areaNo);
}

inline MT_CTSTR uStagePartsCtrl::getLightSdlPath(s32 areaNo) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return nullptr;
    }
    return pinfo->getLightName();
}

inline MtVector3 uStagePartsCtrl::getMyPlayerPos() const {
    MtVector3 pos(MtVector3::Zero);
    uHuman* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        pos = pPl->getWorldPos();
    } else {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            pos = cContextInterface::getNetPos(pContext, nullptr);
        }
    }
    return pos;
}

inline MT_CTSTR uStagePartsCtrl::getScrSbcPath(s32 areaNo, u32 idx) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return nullptr;
    }
    return pinfo->mScrSbc[idx];
}

inline u64 uStagePartsCtrl::getSoundAreaInfo(s32 areaNo) const {
    rStageCustomParts::Info* pinfo = getInfo(areaNo);
    if (pinfo == nullptr) {
        return 0;
    }
    return pinfo->getSoundAreaInfo();
}

inline bool uStagePartsCtrl::isEmptyArea(const u32 areaIdx) const {
    const u32 areaType = getAreaType(areaIdx);
    return (areaType & 0x40) != 0;
}

inline u32 uStagePartsCtrl::uStageCustomCtrlGetCustomAreaList(const s32 areaZ, s32* list, const u32 list_max) {
    if (mpStageResource == nullptr || mpStageResource->getAreaNum() <= static_cast<u32>(areaZ)) {
        return 0;
    }
    u32 partsInList = 0;
    s32 maxFrontBackPartsToLoad = 1;
    list[partsInList] = areaZ;
    partsInList++;
    for (s32 partsSeparated = 1; partsSeparated <= maxFrontBackPartsToLoad; partsSeparated++) {
        if (areaZ - partsSeparated >= 0 && areaZ - partsSeparated >= mStartZ) {
            list[partsInList] = areaZ - partsSeparated;
            partsInList++;
        }
        if (areaZ + partsSeparated < static_cast<s32>(mpStageResource->getAreaNum())) {
            list[partsInList] = areaZ + partsSeparated;
            partsInList++;
        }
    }
    return partsInList;
}

inline MtAllocator* uStagePartsMdl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uStagePartsMdl::DTI);
}

inline void* uStagePartsMdl::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uStagePartsMdl::DTI.getID());
}

inline uStagePartsMdl::uStagePartsMdl(uStagePartsCtrl* parent, s32 index, s32 areaNo, bool isBlocking) {
    mAreaIdx = index;
    mAreaNo = areaNo;
    mIsBlocking = isBlocking;
    mIsSetResource = false;
    mpSdlRsrc = nullptr;
    mpScrSchdl = nullptr;
    mpLightSdlRsrc = nullptr;
    mpLightSchdl = nullptr;
    mpParent = parent;
    mArcTicket = sArchiveManager::INVALID_TICKET;
    for (u32 i = 0; i < 3; i++) {
        mScrSbcHandle[i] = 0xffffffffu;
        mEffSbcHandle[i] = 0xffffffffu;
    }
    mpNaviMesh = nullptr;
    mNavMeshSetHandle = -1;
    mpEfcColorZone = nullptr;
    mpEfcCtrlZone = nullptr;
    mEfcColorHandle = cZoneLayout::INVALID_HANDLE;
    mEfcCtrlHandle = cZoneLayout::INVALID_HANDLE;
    mLightAndFogZoneHandle = cZoneLayout::INVALID_HANDLE;
    for (u32 i = 0; i < 3; i++) {
        mZoneUnitCtrlHandle[i] = cZoneLayout::INVALID_HANDLE;
    }
    mZoneStatusHandle = cZoneLayout::INVALID_HANDLE;
    mpSoundAreaInfo = nullptr;
    mpSoundTrigger = nullptr;
    mpSoundGenerator = nullptr;
    mpSoundOcclusion = nullptr;
    mGrassReceiverTime = 0;
    mpGrassReceiver = nullptr;
    mpSbcGeometry = nullptr;
}

inline MtAllocator* uStagePartsCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uStagePartsCtrl::DTI);
}

inline void uStagePartsCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uStagePartsCtrl::DTI)->memFree(p_addr);
}

inline void uStagePartsCtrl::uStageCustomCtrlKill() {
    if (this->mpOccluder == nullptr) {
        return;
    }
    static_cast<sOccluderEx*>(::sOccluder::mpInstance)->::sOccluderEx::partsFinal();
    if (this->mpOccluder == nullptr) {
        return;
    }
    this->mpOccluder->::cResource::release();
    this->mpOccluder = nullptr;
}

inline void uStagePartsMdl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uStagePartsMdl::DTI)->memFree(p_addr);
}

inline void uStagePartsMdl::releaseNavigationMesh() {
    static_cast<sAIExt*>(::sAI::mpInstance)->::sAIExt::resetNavigationMesh(static_cast<void*>(this), this->mNavMeshSetHandle);
    this->mNavMeshSetHandle = -1;
    if (this->mpNaviMesh == nullptr) {
        return;
    }
    this->mpNaviMesh->::cResource::release();
    this->mpNaviMesh = nullptr;
}
