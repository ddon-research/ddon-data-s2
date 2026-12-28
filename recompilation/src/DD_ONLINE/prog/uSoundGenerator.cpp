// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSoundGenerator.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nSoundZone.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rSoundRequest.h"
#include "rSoundSequenceSe.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/rZone.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uCoord.h"
#include "uPlayer.h"
#include "uSoundOcclusion.h"
#include "uSoundSequenceSe.h"
#include "uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* nSoundGenerator::cFreeWorkContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundGenerator::cFreeWorkContents::DTI)->memAlloc(sz, align, ::nSoundGenerator::cFreeWorkContents::DTI.getID());
}
inline nSoundGenerator::cFreeWorkContents::cFreeWorkContents() {
    setContentsName("FreeWork");
    for (u32 i = 0; i < 4; i++) {
        mFreeWork[i] = 0;
    }
}

inline void* nSoundGenerator::cSeqSeContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundGenerator::cSeqSeContents::DTI)->memAlloc(sz, align, ::nSoundGenerator::cSeqSeContents::DTI.getID());
}
inline nSoundGenerator::cSeqSeContents::cSeqSeContents() {
    setContentsName("SequenceSe");
    mpSequenceSe = nullptr;
}

inline void* nSoundGenerator::cStreamContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundGenerator::cStreamContents::DTI)->memAlloc(sz, align, ::nSoundGenerator::cStreamContents::DTI.getID());
}
inline nSoundGenerator::cStreamContents::cStreamContents() {
    setContentsName("Stream");
    mStreamRequestNo = 0;
    mpStreamRequest = nullptr;
}

inline void* nSoundGenerator::cSeContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundGenerator::cSeContents::DTI)->memAlloc(sz, align, ::nSoundGenerator::cSeContents::DTI.getID());
}
inline nSoundGenerator::cSeContents::cSeContents() {
    setContentsName("Se");
    mRequestNo = 0;
    mpRequest = nullptr;
}

inline void* nSoundGenerator::cBaseContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundGenerator::cBaseContents::DTI)->memAlloc(sz, align, ::nSoundGenerator::cBaseContents::DTI.getID());
}
inline nSoundGenerator::cBaseContents::cBaseContents() {
    setContentsName("Base");
    mFlgUse = true;
    setAttribute(0x4000u, true);
    mStopDist = 0.0f;
}

using s32 = int;
void CheckMoveLine(sSound::VoiceAccessor& va, s32 line);
void SoundCallBack(sSound::VoiceAccessor& va, void* p_data);

void CheckMoveLine(sSound::VoiceAccessor& va, s32 line) {
    for (cUnit* pUnit = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(line)); pUnit != nullptr; pUnit = pUnit->getNextUnit()) {
        if (pUnit->isKindOf(uSoundOcclusion::DTI)) {
            uSoundOcclusion* pOcc = static_cast<uSoundOcclusion*>(pUnit);
            f32 volumeRate = pOcc->calcOcclusionVolumeRate(pOcc->getZoneListener()->myPos(), va.getPosition());
            va.setVolumeRatio(volumeRate);
        }
    }
}

void SoundCallBack(sSound::VoiceAccessor& va, void* p_data) {
    s32 lineNum = sUnit::getInstance()->getLineNum();
    uSoundGenerator* pGen = static_cast<uSoundGenerator*>(p_data);
    if (pGen != nullptr) {
        s32 line = pGen->getOcclusionMoveLine();
        if (line >= 0 && line < lineNum) {
            CheckMoveLine(va, line);
            return;
        }
    }
    for (s32 i = 0; i < lineNum; i++) {
        CheckMoveLine(va, i);
    }
}

MtObject* nSoundGenerator::cCategory::MyDTI::newInstance() const {
    return nullptr;
}

nSoundGenerator::cCategory::~cCategory() {
}

MtUI* nSoundGenerator::cCategory::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cCategory::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
}

MtObject* nSoundGenerator::cBaseContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundGenerator::cBaseContents;
}

nSoundGenerator::cBaseContents::~cBaseContents() {
}

MtUI* nSoundGenerator::cBaseContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cBaseContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    createPropertyForUI(s);
}

void nSoundGenerator::cBaseContents::createPropertyForUI(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "StopDist", &mStopDist, 0u, 0u);
}

MtObject* nSoundGenerator::cSeContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundGenerator::cSeContents;
}

nSoundGenerator::cSeContents::~cSeContents() {
    if (mpRequest == nullptr) {
        return;
    }
    mpRequest->release();
    mpRequest = nullptr;
}

MtUI* nSoundGenerator::cSeContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cSeContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    createPropertyForUI(s);
}

void nSoundGenerator::cSeContents::createPropertyForUI(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequest", "resource", static_cast<void*>(&mpRequest), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequestNo", &mRequestNo, 0u, 0u);
}

MtObject* nSoundGenerator::cStreamContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundGenerator::cStreamContents;
}

nSoundGenerator::cStreamContents::~cStreamContents() {
    if (mpStreamRequest == nullptr) {
        return;
    }
    mpStreamRequest->release();
    mpStreamRequest = nullptr;
}

MtUI* nSoundGenerator::cStreamContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cStreamContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    createPropertyForUI(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mStreamRequestNo", &mStreamRequestNo, 3u, 0u);
}

void nSoundGenerator::cStreamContents::createPropertyForUI(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequest", "resource", static_cast<void*>(&mpStreamRequest), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequestNo", &mStreamRequestNo, 0u, 0u);
}

MtObject* nSoundGenerator::cSeqSeContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundGenerator::cSeqSeContents;
}

nSoundGenerator::cSeqSeContents::~cSeqSeContents() {
    if (mpSequenceSe == nullptr) {
        return;
    }
    mpSequenceSe->release();
    mpSequenceSe = nullptr;
}

MtUI* nSoundGenerator::cSeqSeContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cSeqSeContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    createPropertyForUI(s);
}

void nSoundGenerator::cSeqSeContents::createPropertyForUI(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "SequenceSe", "resource", static_cast<void*>(&mpSequenceSe), 0u, 0u);
}

MtObject* nSoundGenerator::cFreeWorkContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundGenerator::cFreeWorkContents;
}

nSoundGenerator::cFreeWorkContents::~cFreeWorkContents() {
}

MtUI* nSoundGenerator::cFreeWorkContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundGenerator::cFreeWorkContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    createPropertyForUI(s);
}

void nSoundGenerator::cFreeWorkContents::createPropertyForUI(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork0", &mFreeWork[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork1", &mFreeWork[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork2", &mFreeWork[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork3", &mFreeWork[3], 0u, 0u);
}

MtObject* uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::MyDTI::newInstance() const {
    return new (16u) uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation;
}

uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::~cSoundPlayInfomation() {
    if (mpUSequenceSe == nullptr) {
        return;
    }
    if ((mpUSequenceSe->mBeFlag - 3u) > 1u) {
        mpUSequenceSe->kill();
    }
}

MtUI* uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpUSequenceSe", reinterpret_cast<MtObject* *>(&mpUSequenceSe), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLayoutUniqueId", &mLayoutUniqueId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRequestPos", &mRequestPos, 1u, 0u);
}

MtObject* uSoundGenerator::cGeneratorGroupManager::MyDTI::newInstance() const {
    return new (16u) uSoundGenerator::cGeneratorGroupManager;
}

uSoundGenerator::cGeneratorGroupManager::~cGeneratorGroupManager() {
    if (mpPlayInfomation != nullptr) {
        delete[] mpPlayInfomation;
    }
}

MtUI* uSoundGenerator::cGeneratorGroupManager::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::cGroupManager::createUI(prop);
}

void uSoundGenerator::cGeneratorGroupManager::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::cGroupManager::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "PlayInfomation", reinterpret_cast<MT_MFUNC>(&::uSoundGenerator::cGeneratorGroupManager::getPlayInfomation), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::uSoundGenerator::cGeneratorGroupManager::getPlayInfomationNum), static_cast<MT_MFUNC>(0));
}

uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation* uSoundGenerator::cGeneratorGroupManager::getPlayInfomation(u32 index) {
    if (mpPlayInfomation != nullptr) {
        if (index < getPlayInfomationNum()) {
            return &mpPlayInfomation[index];
        }
    }
    return nullptr;
}

u32 uSoundGenerator::cGeneratorGroupManager::getPlayInfomationNum() const {
    if (mpResourceGroupManager->mGroupID != -1) {
        return 1;
    } else {
        return mpResourceGroupManager->getGroupLayoutIndexNum();
    }
}

uSoundSequenceSe* uSoundGenerator::cGeneratorGroupManager::makeSequenceSeUnit(nZone::cLayoutElement& NowLayout) {
    if (mpResourceGroupManager->mGroupID != -1) {
        if ((mpPlayInfomation != nullptr) && (mpPlayInfomation->getSequenceSeUnit() != nullptr)) {
            return mpPlayInfomation->getSequenceSeUnit();
        }
        uSoundSequenceSe* t0 = new (16u) uSoundSequenceSe;
        if (t0 != nullptr) {
            if (mpPlayInfomation != nullptr) {
                if (!mpResourceGroupManager->isNoGroupLayoutManager()) {
                    mpPlayInfomation->mpUSequenceSe = t0;
                }
            }
            sUnit::getInstance()->addBottom(LINE_16, static_cast<cUnit*>(t0), u64(0));
            return t0;
        } else {
            return nullptr;
        }
    } else {
        u32 t1 = NowLayout.mIndexOfLayoutGroup;
        if ((mpPlayInfomation != nullptr) && (mpPlayInfomation[t1].getSequenceSeUnit() != nullptr)) {
            return mpPlayInfomation[t1].getSequenceSeUnit();
        }
        uSoundSequenceSe* t2 = new (16u) uSoundSequenceSe;
        if (t2 != nullptr) {
            if (mpPlayInfomation != nullptr) {
                if (mpResourceGroupManager->mGroupID == -1) {
                    mpPlayInfomation[t1].mpUSequenceSe = t2;
                }
            }
            sUnit::getInstance()->addBottom(LINE_16, static_cast<cUnit*>(t2), u64(0));
            return t2;
        } else {
            return nullptr;
        }
    }
}

void uSoundGenerator::cGeneratorGroupManager::evRegisterResource() {
    if (mpPlayInfomation != nullptr) {
        delete[] mpPlayInfomation;
        mpPlayInfomation = nullptr;
    }
    if (isNoGroupLayoutManager()) {
        const u32 LayoutNum = getGroupLayoutIndexNum();
        mpPlayInfomation = new (16u) cSoundPlayInfomation[LayoutNum];
    } else {
        mpPlayInfomation = new (16u) cSoundPlayInfomation[1];
    }
}

MtObject* uSoundGenerator::MyDTI::newInstance() const {
    return new (16u) uSoundGenerator;
}

void* uSoundGenerator::operator new(size_t sz, u32 align) {
    return uSoundGenerator::getAllocator()->memAlloc(sz, align, uSoundGenerator::DTI.getID());
}

uSoundGenerator::uSoundGenerator() : mOcclusionMoveLine(-1) {
}

uSoundGenerator::~uSoundGenerator() {
    sZone::getInstance()->removeListener(static_cast<cZoneListener*>(&mZoneListener));
}

void uSoundGenerator::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneListener", static_cast<MtObject*>(&mZoneListener), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionMoveLine", &mOcclusionMoveLine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "StopAll", static_cast<MT_MFUNC>(&::uSoundGenerator::allStopNowRequest), 0u);
}

void uSoundGenerator::allStopNowRequest() {
    const u32 GroupManagerNum = getGroupManagerNum();
    for (u32 i = 0; i < GroupManagerNum; i++) {
        cGeneratorGroupManager* pMyGroupManager = static_cast<cGeneratorGroupManager*>(getGroupManager(i));
        if (pMyGroupManager != nullptr) {
            if (pMyGroupManager->isNoGroupLayoutManager()) {
                allStopNowRequestForNonGroup(*pMyGroupManager);
            } else {
                allStopNowRequestForGroup(*pMyGroupManager);
            }
        }
    }
}

MtUI* uSoundGenerator::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::createUI(prop);
}

void uSoundGenerator::move() {
    setZoneListener();
    if (mpParentModel) {
        mFollowMatrix = mpParentModel->getWorldMatrix(mParentJntNo);
    }
    updateZoneHit();
    followMatrix();
    followQuatMatrix();
    sZone::getInstance()->moveListener(mZoneListener);
    generateMain();
    mFollowMatrixOld = mFollowMatrix;
}

void uSoundGenerator::generateMain() {
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    const MtVector3 listenerPos = mZoneListener.myPos();
    for (u32 i = 0; i < GroupManagerNum - 1; i++) {
        cGeneratorGroupManager* pGroupManager = static_cast<cGeneratorGroupManager*>(getGroupManager(i));
        if (pGroupManager == nullptr) {
            continue;
        }
        if (!pGroupManager->isEnable()) {
            return;
        }
        const s32 nearIndex = checkInLayout(pGroupManager);
        nZone::cLayoutElement* pLayout;
        MtVector3 RequestPos;
        if (nearIndex >= 0) {
            pLayout = pZone->getLayoutElement(nearIndex);
            RequestPos = listenerPos;
        } else {
            checkLayoutPosDist(pGroupManager, listenerPos, &pLayout, &RequestPos);
        }
        if (pLayout != nullptr) {
            generate(*pZone, *pGroupManager, *pLayout, RequestPos);
        }
    }
    cGeneratorGroupManager* pGroupManager = static_cast<cGeneratorGroupManager*>(getGroupManager(GroupManagerNum - 1));
    if (pGroupManager == nullptr) {
        return;
    }
    if (!pGroupManager->isEnable()) {
        return;
    }
    const MtMatrix& ZoneMatrix = mZoneListener.getZoneLayoutWorldMatrix();
    const MtMatrix& ZoneInverseMatrix = mZoneListener.getZoneLayoutWorldInverseMatrix();
    const bool IsRotateZone = mZoneListener.isRotateZoneLayout();
    const MtVector3& ZoneWorldOffset = mZoneListener.getZoneLayoutWorldOffset();
    const u32 LayoutNum = pGroupManager->getGroupLayoutIndexNum();
    for (u32 j = 0; j < LayoutNum; j++) {
        const s32 NowLayoutIndex = pGroupManager->getGroupLayoutIndex(j);
        nZone::cLayoutElement* pNowLayout = pZone->getLayoutElement(NowLayoutIndex);
        if (pNowLayout == nullptr) {
            continue;
        }
        if (!pNowLayout->isEnable()) {
            continue;
        }
        MtVector3 RequestPos;
        if (isHitLayout(*pNowLayout)) {
            RequestPos = listenerPos;
        } else {
            nZone::ShapeInfoBase* pShape = pNowLayout->getShapeInfo();
            if (pShape == nullptr) {
                continue;
            }
            const MtVector3 CheckPos = IsRotateZone ? MtVector3(listenerPos.transform(ZoneInverseMatrix)) : listenerPos - ZoneWorldOffset;
            MtContact contact;
            pShape->getClosest(CheckPos, contact);
            RequestPos = IsRotateZone ? MtVector3(contact.pos.transform(ZoneMatrix)) : contact.pos + ZoneWorldOffset;
        }
        generate(*pZone, *pGroupManager, *pNowLayout, RequestPos);
    }
}

void uSoundGenerator::sync() {
    this->uSoundZoneBase::sync();
    const u32 GroupManagerNum = getGroupManagerNum();
    for (u32 i = 0; i < GroupManagerNum; i++) {
        cGeneratorGroupManager* pMyGroupManager = static_cast<cGeneratorGroupManager*>(getGroupManager(i));
        if (pMyGroupManager != nullptr) {
            pMyGroupManager->update();
        }
    }
}

s32 uSoundGenerator::checkInLayout(uSoundGenerator::cGeneratorGroupManager* pGroupManager) {
    if (pGroupManager == nullptr) {
        return -1;
    }
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return -1;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return -1;
    }
    const u32 arrayNum = pGroupManager->getGroupLayoutIndexNum();
    for (u32 i = 0; i < arrayNum; i++) {
        const s32 NowLayoutIndex = pGroupManager->getGroupLayoutIndex(i);
        nZone::cLayoutElement* pNowLayout = pZone->getLayoutElement(NowLayoutIndex);
        if (pNowLayout == nullptr) {
            continue;
        }
        if (!pNowLayout->isEnable()) {
            continue;
        }
        if (isHitLayout(*pNowLayout)) {
            return NowLayoutIndex;
        }
    }
    return -1;
}

void uSoundGenerator::checkLayoutPosDist(uSoundGenerator::cGeneratorGroupManager* pGroupManager, const MtVector3& listenerPos, nZone::cLayoutElement* * ppLayout, MtVector3* pPos) {
    if (pGroupManager == nullptr) {
        return;
    }
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    nZone::cLayoutElement* pNearLayout = nullptr;
    f32 minDist = FLT_MAX;
    MtVector3 nearPos(MtVector3::Zero);
    const u32 arrayNum = pGroupManager->getGroupLayoutIndexNum();
    for (u32 i = 0; i < arrayNum; i++) {
        const s32 NowLayoutIndex = pGroupManager->getGroupLayoutIndex(i);
        nZone::cLayoutElement* pLayout = pZone->getLayoutElement(NowLayoutIndex);
        if (pLayout == nullptr) {
            continue;
        }
        if (!pLayout->isEnable()) {
            continue;
        }
        MtVector3 pos(MtVector3::Zero);
        f32 dist = 0.0f;
        calcLayoutPosDistMain(*pLayout, listenerPos, pos, dist);
        if (dist < minDist) {
            nearPos = pos;
            minDist = dist;
            pNearLayout = pLayout;
        }
    }
    *ppLayout = pNearLayout;
    *pPos = nearPos;
}

__attribute__((weak)) void uSoundGenerator::generate(cZoneLayout& MyZoneLayout, uSoundGenerator::cGeneratorGroupManager& TargetGroupManager, nZone::cLayoutElement& TargetLayoutElement, const MtVector3& pos) {
    DDON_STUB("uSoundGenerator::generate")
    /* stub */
}

void uSoundGenerator::calcLayoutPosDistMain(const nZone::cLayoutElement& TargetLayout, const MtVector3& pos, MtVector3& NearPos, f32& Dist) {
    nZone::ShapeInfoBase* pShape = TargetLayout.getShapeInfo();
    if (pShape == nullptr) {
        return;
    }
    const MtMatrix& ZoneMatrix = mZoneListener.getZoneLayoutWorldMatrix();
    const MtMatrix& ZoneInverseMatrix = mZoneListener.getZoneLayoutWorldInverseMatrix();
    const bool IsRotateZone = mZoneListener.isRotateZoneLayout();
    const MtVector3& ZoneWorldOffset = mZoneListener.getZoneLayoutWorldOffset();
    const MtVector3 CheckPos = IsRotateZone ? MtVector3(pos.transform(ZoneInverseMatrix)) : pos - ZoneWorldOffset;
    MtContact contact;
    pShape->getClosest(CheckPos, contact);
    NearPos = IsRotateZone ? MtVector3(contact.pos.transform(ZoneMatrix)) : contact.pos + ZoneWorldOffset;
    Dist = contact.distance;
}

void uSoundGenerator::allStopNowRequestCommon(uSoundGenerator::cGeneratorGroupManager& TargetGroupManager, u32 PlayLayoutUniqueID) {
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    nZone::cLayoutElement* pLayout = pZone->getLayoutElementFromUniqueID(PlayLayoutUniqueID);
    if (pLayout == nullptr) {
        return;
    }
    cSoundGeneratorLayoutInfo* pLayoutInfo = static_cast<cSoundGeneratorLayoutInfo*>(pLayout->getExtendObj());
    if (pLayoutInfo == nullptr) {
        return;
    }
    
    u32 thisId = static_cast<u32>(reinterpret_cast<uintptr>(&TargetGroupManager));
    if (TargetGroupManager.mpResourceGroupManager->mGroupID == rZone::INVALID_GROUP_ID) {
        thisId = static_cast<u32>(reinterpret_cast<uintptr>(pLayout));
    }
    
    const u32 ContentsIndexSE = pLayoutInfo->getContentsIndex(1u);
    nSoundGenerator::cSeContents* pSeContents = static_cast<nSoundGenerator::cSeContents*>(pLayout->getContents(ContentsIndexSE));
    if (pSeContents != nullptr && *reinterpret_cast<rSoundRequest**>(reinterpret_cast<char*>(pSeContents) + 0x20) != nullptr) {
        u32 t4 = *reinterpret_cast<u32*>(reinterpret_cast<char*>(pSeContents) + 0x1c);
        static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(
            *reinterpret_cast<rSoundRequest**>(reinterpret_cast<char*>(pSeContents) + 0x20), t4, thisId, sSoundExt::SE_SEARCH_KEY_ALL);
    }
    
    const u32 ContentsIndexStream = pLayoutInfo->getContentsIndex(2u);
    nSoundGenerator::cStreamContents* pStreamContents = static_cast<nSoundGenerator::cStreamContents*>(pLayout->getContents(ContentsIndexStream));
    if (pStreamContents != nullptr && *reinterpret_cast<rSoundStreamRequest**>(reinterpret_cast<char*>(pStreamContents) + 0x20) != nullptr) {
        u32 t5 = *reinterpret_cast<u32*>(reinterpret_cast<char*>(pStreamContents) + 0x1c);
        static_cast<sSoundExt*>(sSound::getInstance())->stopStream(
            *reinterpret_cast<rSoundStreamRequest**>(reinterpret_cast<char*>(pStreamContents) + 0x20), t5, thisId, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    }
    
    if (nSoundZone::getContentsFromLayout(pLayout, 0u) == nullptr) {
        return;
    }
    auto* t1 = static_cast<cGeneratorGroupManager*>(getGroupManagerFromLayout(pLayout));
    if (t1 == nullptr) {
        return;
    }
    auto* t3 = *reinterpret_cast<cGeneratorGroupManager::cSoundPlayInfomation**>(reinterpret_cast<char*>(t1) + 0x38);
    uSoundSequenceSe** t2;
    if (t1->mpResourceGroupManager->mGroupID != rZone::INVALID_GROUP_ID) {
        if (t3 == nullptr) {
            return;
        }
        t2 = reinterpret_cast<uSoundSequenceSe**>(reinterpret_cast<char*>(t3) + 0x28);
    } else {
        if (t3 == nullptr) {
            return;
        }
        t2 = reinterpret_cast<uSoundSequenceSe**>(reinterpret_cast<char*>(t3 + *reinterpret_cast<u32*>(reinterpret_cast<char*>(pLayout) + 0x34)) + 0x28);
    }
    if (*t2 != nullptr) {
        *reinterpret_cast<s8*>(reinterpret_cast<char*>(*t2) + 0x48) = uSoundSequenceSe::STATE_STOP;
    }
}

void uSoundGenerator::playSequenceSe(nZone::cLayoutElement* pLayout, nSoundGenerator::cSeqSeContents* pContents, const MtVector3& pos) {
    if (pLayout == nullptr || pContents == nullptr) {
        return;
    }
    nSoundGenerator::cBaseContents* pBaseContents = static_cast<nSoundGenerator::cBaseContents*>(nSoundZone::getContentsFromLayout(pLayout, 0));
    if (pBaseContents == nullptr) {
        return;
    }
    cGeneratorGroupManager* pGroup = static_cast<cGeneratorGroupManager*>(getGroupManagerFromLayout(pLayout));
    if (pGroup == nullptr) {
        return;
    }
    uSoundSequenceSe* pUnit = pGroup->getSequenceSeUnit(*pLayout);
    if (pUnit == nullptr) {
        pUnit = pGroup->makeSequenceSeUnit(*pLayout);
        if (pUnit == nullptr) {
            return;
        }
    }
    pUnit->setSequenceSe(pContents->getSequenceSeResource());
    pUnit->setSeqState(1);
    pUnit->setRequestMode(3);
    pUnit->setCallPos(pos);
    pUnit->setIsSetCallPos(true);
}

MtObject* cSoundGeneratorLayoutInfo::MyDTI::newInstance() const {
    return new (16u) cSoundGeneratorLayoutInfo;
}

cSoundGeneratorLayoutInfo::~cSoundGeneratorLayoutInfo() {
}

MtUI* cSoundGeneratorLayoutInfo::createUI(MtProperty& prop) {
    return this->cSoundLayoutInfo::createUI(prop);
}

void cSoundGeneratorLayoutInfo::createProperty(MtPropertyList& s) {
    this->cSoundLayoutInfo::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mContentsIndex", &mContentsIndex[0], 32u, 5u);
}

void cSoundGeneratorLayoutInfo::setContentsIndex(nZone::cLayoutElement* pLayout) {
    if (pLayout == nullptr) {
        return;
    }
    mContentsIndex[0] = static_cast<int>(pLayout->getContentsIndex(nSoundGenerator::cBaseContents::DTI, 0u));
    mContentsIndex[1] = static_cast<int>(pLayout->getContentsIndex(nSoundGenerator::cSeContents::DTI, 0u));
    mContentsIndex[2] = static_cast<int>(pLayout->getContentsIndex(nSoundGenerator::cStreamContents::DTI, 0u));
    mContentsIndex[3] = static_cast<int>(pLayout->getContentsIndex(nSoundGenerator::cSeqSeContents::DTI, 0u));
    mContentsIndex[4] = static_cast<int>(pLayout->getContentsIndex(nSoundGenerator::cFreeWorkContents::DTI, 0u));
}

s32 cSoundGeneratorLayoutInfo::getContentsIndex(u32 index) {
    if (index <= 4u) {
        return mContentsIndex[index];
    } else {
        return -1;
    }
}

MtObject* cSoundGeneratorListener::MyDTI::newInstance() const {
    return new (16u) cSoundGeneratorListener;
}

cSoundGeneratorListener::~cSoundGeneratorListener() {
}

void cSoundGeneratorListener::notified(const nZone::cLayoutElement& e) {
    MtObject* v0_3 = e.getExtendObj();
    if (v0_3 != nullptr) {
        const MtDTI& t0 = e.mpShapeInfo->getDTI();
        MT_CTSTR v0_1 = nZone::ShapeInfoGlobal::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (!static_cast<sSoundExt*>(sSound::getInstance())->mIsGlobalGeneratorZoneOut) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16)) | 1;
                }
                return;
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16)) | 1;
        static_cast<sSoundExt*>(sSound::getInstance())->mIsOtherGeneratorZoneIn = true;
    }
}

const MtDTI& nSoundGenerator::cCategory::getDTI() const {
    return nSoundGenerator::cCategory::DTI;
}

const MtDTI& nSoundGenerator::cBaseContents::getDTI() const {
    return nSoundGenerator::cBaseContents::DTI;
}

const MtDTI& nSoundGenerator::cSeContents::getDTI() const {
    return nSoundGenerator::cSeContents::DTI;
}

const MtDTI& nSoundGenerator::cStreamContents::getDTI() const {
    return nSoundGenerator::cStreamContents::DTI;
}

const MtDTI& nSoundGenerator::cSeqSeContents::getDTI() const {
    return nSoundGenerator::cSeqSeContents::DTI;
}

const MtDTI& nSoundGenerator::cFreeWorkContents::getDTI() const {
    return nSoundGenerator::cFreeWorkContents::DTI;
}

const MtDTI& uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::getDTI() const {
    return uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::DTI;
}

const MtDTI& uSoundGenerator::cGeneratorGroupManager::getDTI() const {
    return uSoundGenerator::cGeneratorGroupManager::DTI;
}

const MtDTI& cSoundGeneratorListener::getDTI() const {
    return cSoundGeneratorListener::DTI;
}

const MtDTI& uSoundGenerator::getDTI() const {
    return uSoundGenerator::DTI;
}

const MtDTI* uSoundGenerator::getGroupManagerDTI() const {
    return &uSoundGenerator::cGeneratorGroupManager::DTI;
}

cSoundZoneListener* uSoundGenerator::getZoneListener() {
    return &mZoneListener;
}

MtVector3 uSoundGenerator::getZoneListenerPos() {
    return (&mZoneListener)->myPos();
}

void uSoundGenerator::setZoneListenerPos(const MtVector3& NewListenerPos) {
    (&mZoneListener)->setMyPos(NewListenerPos);
}

const MtDTI& cSoundGeneratorLayoutInfo::getDTI() const {
    return cSoundGeneratorLayoutInfo::DTI;
}

inline nSoundGenerator::cCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cCategory::MyDTI nSoundGenerator::cCategory::DTI("nSoundGenerator::cCategory", &::nSoundZoneBase::cSoundZoneContents::DTI, 32ul, 0u, 1u);

inline nSoundGenerator::cBaseContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cBaseContents::MyDTI nSoundGenerator::cBaseContents::DTI("nSoundGenerator::cBaseContents", &::nSoundGenerator::cCategory::DTI, 32ul, 0u, 0u);

inline nSoundGenerator::cSeContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cSeContents::MyDTI nSoundGenerator::cSeContents::DTI("nSoundGenerator::cSeContents", &::nSoundGenerator::cCategory::DTI, 40ul, 0u, 0u);

inline nSoundGenerator::cStreamContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cStreamContents::MyDTI nSoundGenerator::cStreamContents::DTI("nSoundGenerator::cStreamContents", &::nSoundGenerator::cCategory::DTI, 40ul, 0u, 0u);

inline nSoundGenerator::cSeqSeContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cSeqSeContents::MyDTI nSoundGenerator::cSeqSeContents::DTI("nSoundGenerator::cSeqSeContents", &::nSoundGenerator::cCategory::DTI, 40ul, 0u, 0u);

inline nSoundGenerator::cFreeWorkContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundGenerator::cFreeWorkContents::MyDTI nSoundGenerator::cFreeWorkContents::DTI("nSoundGenerator::cFreeWorkContents", &::nSoundGenerator::cCategory::DTI, 48ul, 0u, 0u);

inline uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::MyDTI uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation::DTI("uSoundGenerator::cGeneratorGroupManager::cSoundPlayInfomation", &::MtObject::DTI, 48ul, 0u, 0u);

inline uSoundGenerator::cGeneratorGroupManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundGenerator::cGeneratorGroupManager::MyDTI uSoundGenerator::cGeneratorGroupManager::DTI("uSoundGenerator::cGeneratorGroupManager", &::uSoundZoneBase::cGroupManager::DTI, 64ul, 0u, 0u);

inline uSoundGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundGenerator::MyDTI uSoundGenerator::DTI("uSoundGenerator", &::uSoundZoneBase::DTI, 336ul, 0u, 0u);

inline cSoundGeneratorLayoutInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundGeneratorLayoutInfo::MyDTI cSoundGeneratorLayoutInfo::DTI("cSoundGeneratorLayoutInfo", &::cSoundLayoutInfo::DTI, 40ul, 0u, 0u);

inline cSoundGeneratorListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundGeneratorListener::MyDTI cSoundGeneratorListener::DTI("cSoundGeneratorListener", &::cSoundZoneListener::DTI, 64ul, 0u, 0u);

