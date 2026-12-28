// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uSoundOcclusion.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtCollisionDefine.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nSoundZone.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rZone.h"
#include "../../XFramework/sZone.h"
#include "uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* cSoundOcclusionLayoutInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cSoundOcclusionLayoutInfo::DTI)->memAlloc(sz, align, ::cSoundOcclusionLayoutInfo::DTI.getID());
}
inline cSoundOcclusionLayoutInfo::cSoundOcclusionLayoutInfo() {
    mUseType = 0;
    mBoundingBoxIndex = 0;
    mHollowManagerIndex = -1;
    mContentsIndex[0] = -1;
    mContentsIndex[1] = -1;
}

inline void* nSoundOcclusion::cBaseContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundOcclusion::cBaseContents::DTI)->memAlloc(sz, align, ::nSoundOcclusion::cBaseContents::DTI.getID());
}
inline nSoundOcclusion::cBaseContents::cBaseContents() {
    setContentsName("Base");
    mFlgUse = true;
    setAttribute(0x4000u, true);
    mOption = static_cast<nSoundOcclusion::OPTION>(0);
    mHollowId = -1;
    mHollowPriority = 0;
    mVolumeRate = 1.0f;
    for (u32 i = 0; i < 4; i++) {
        mSurroundDist[i] = 0.0f;
    }
}

inline nSoundOcclusion::cCategory::cCategory() {
    setCategoryName("SoundOcclusion");
    setExtendObjectDTI(::cSoundOcclusionLayoutInfo::DTI);
    setAttribute(0x1200u);
    setDefaultShapeType(9u);
    setBroadPhaseSearchMode(0u);
    setAttribute(0x10000u, true);
}

MtObject* nSoundOcclusion::cCategory::MyDTI::newInstance() const {
    return nullptr;
}

nSoundOcclusion::cCategory::~cCategory() {
}

MtUI* nSoundOcclusion::cCategory::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundOcclusion::cCategory::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
}

MtObject* nSoundOcclusion::cBaseContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundOcclusion::cBaseContents;
}

nSoundOcclusion::cBaseContents::~cBaseContents() {
}

void nSoundOcclusion::cBaseContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "HollowID", &mHollowId, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "HollowPriority", &mHollowPriority, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Option", reinterpret_cast<u32*>(&mOption), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Line [0 - 1]", &mSurroundDist[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Line [0 - 3]", &mSurroundDist[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Line [1 - 2]", &mSurroundDist[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Line [2 - 3]", &mSurroundDist[3], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "VolumeRate", &mVolumeRate, 0u, 0u);
}

MtUI* nSoundOcclusion::cBaseContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundOcclusion::cFreeWorkContents::MyDTI::newInstance() const {
    return new (16u) nSoundOcclusion::cFreeWorkContents;
}

nSoundOcclusion::cFreeWorkContents::~cFreeWorkContents() {
}

void nSoundOcclusion::cFreeWorkContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork0", &mFreeWork[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork1", &mFreeWork[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork2", &mFreeWork[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork3", &mFreeWork[3], 0u, 0u);
}

MtUI* nSoundOcclusion::cFreeWorkContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* uSoundOcclusion::cOcclusionGroupManager::MyDTI::newInstance() const {
    return new (16u) uSoundOcclusion::cOcclusionGroupManager;
}

uSoundOcclusion::cOcclusionGroupManager::~cOcclusionGroupManager() {
}

void uSoundOcclusion::cOcclusionGroupManager::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::cGroupManager::createProperty(s);
}

MtUI* uSoundOcclusion::cOcclusionGroupManager::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::cGroupManager::createUI(prop);
}

MtObject* uSoundOcclusion::cBoundingBox::MyDTI::newInstance() const {
    return new (16u) uSoundOcclusion::cBoundingBox;
}

uSoundOcclusion::cBoundingBox::~cBoundingBox() {
    if (mpStaticBoundingArray != nullptr) {
        MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(mpStaticBoundingArray));
        mpStaticBoundingArray = nullptr;
    }
    if (mpDynamicBoundingArray == nullptr) {
        return;
    }
    MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(mpDynamicBoundingArray));
    mpDynamicBoundingArray = nullptr;
}

void uSoundOcclusion::cBoundingBox::createProperty(MtPropertyList& s) {
}

MtUI* uSoundOcclusion::cBoundingBox::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uSoundOcclusion::cBoundingBox::createAllBoundingBox(cZoneLayout* pZone) {
    if (pZone == nullptr) {
        return;
    }
    u32 pairWorkNum;
    PairWork* t0 = createPairWork(pZone, false, &pairWorkNum);
    if (mpStaticBoundingArray != nullptr) {
        MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(mpStaticBoundingArray));
        mpStaticBoundingArray = nullptr;
    }
    mpStaticBoundingArray = createBoundingBox(pZone, t0, pairWorkNum, &mStaticBoundingNum);
    if (t0 != nullptr) {
        MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(t0));
    }
    PairWork* t1 = createPairWork(pZone, true, &pairWorkNum);
    if (mpDynamicBoundingArray != nullptr) {
        MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(mpDynamicBoundingArray));
        mpDynamicBoundingArray = nullptr;
    }
    mpDynamicBoundingArray = createBoundingBox(pZone, t1, pairWorkNum, &mDynamicBoundingNum);
    if (t1 == nullptr) {
        return;
    }
    MtMemory::mpAllocatorType[14]->memFree(static_cast<void*>(t1));
}

uSoundOcclusion::cBoundingBox::PairWork* uSoundOcclusion::cBoundingBox::createPairWork(cZoneLayout* pZone, bool isDynamic, u32* pPairWorkNum) {
    if (pPairWorkNum == nullptr) {
        return nullptr;
    }
    *pPairWorkNum = 0;
    const u32 layoutNum = pZone->getLayoutElementNum();
    u32 activeIndexNum = 0;
    u32* pActiveIndex = static_cast<u32*>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(sizeof(u32) * layoutNum, 16));
    if (pActiveIndex == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < layoutNum; i++) {
        nSoundOcclusion::cBaseContents* pContents = static_cast<nSoundOcclusion::cBaseContents*>(nSoundZone::getContentsFromZoneLayout(pZone, i, 0));
        if (pContents != nullptr && ((pContents->mOption & nSoundOcclusion::OPTION_DYNAMIC_MOVE) != 0) == isDynamic) {
            pActiveIndex[activeIndexNum] = i;
            activeIndexNum++;
        }
    }
    if (activeIndexNum == 0) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pActiveIndex);
        return nullptr;
    }
    PairWork* pPairWork = new PairWork[activeIndexNum];
    if (pPairWork == nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pActiveIndex);
        return nullptr;
    }
    for (u32 i = 0; i < activeIndexNum; i++) {
        pPairWork[i].MyLayoutIndex = pActiveIndex[i];
    }
    MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pActiveIndex);
    const f32 NONE_PAIR_DISTANCE = 3000.0f;
    const f32 NONE_PAIR_DISTANCE_SQ = NONE_PAIR_DISTANCE * NONE_PAIR_DISTANCE;
    bool loopSign = true;
    while (loopSign) {
        bool isPair = false;
        for (u32 i = 0; i < activeIndexNum; i++) {
            if (pPairWork[i].IsEnd) {
                continue;
            }
            nZone::ShapeInfoBase* pShape = nSoundZone::getShapeFromZoneLayout(pZone, pPairWork[i].MyLayoutIndex);
            if (pShape == nullptr) {
                continue;
            }
            pPairWork[i].NearWorkIndex = 0xFFFFFFFF;
            f32 minDistSq = 3.40282347e+38f;
            for (u32 k = 0; k < activeIndexNum; k++) {
                if (i == k) {
                    continue;
                }
                if (pPairWork[k].IsEnd) {
                    continue;
                }
                nZone::ShapeInfoBase* pShapeSub = nSoundZone::getShapeFromZoneLayout(pZone, pPairWork[k].MyLayoutIndex);
                if (pShapeSub == nullptr) {
                    continue;
                }
                const f32 distSq = (pShape->getCenterPos() - pShapeSub->getCenterPos()).lengthSq();
                if (distSq < minDistSq) {
                    minDistSq = distSq;
                    pPairWork[i].NearWorkIndex = k;
                }
            }
            if (pPairWork[i].NearWorkIndex == 0xFFFFFFFF) {
                pPairWork[i].IsEnd = true;
            } else if (minDistSq > NONE_PAIR_DISTANCE_SQ) {
                pPairWork[i].NearWorkIndex = 0xFFFFFFFF;
                pPairWork[i].IsEnd = true;
            } else {
                pPairWork[i].NearDist = sqrtf(minDistSq);
                isPair = true;
            }
        }
        if (!isPair) {
            break;
        }
        for (u32 i = 0; i < activeIndexNum; i++) {
            if (pPairWork[i].IsEnd) {
                continue;
            }
            for (u32 k = 0; k < activeIndexNum; k++) {
                if (i == k) {
                    continue;
                }
                if (pPairWork[k].IsEnd) {
                    continue;
                }
                if (pPairWork[i].NearWorkIndex == k && pPairWork[k].NearWorkIndex == i) {
                    pPairWork[i].IsEnd = true;
                    pPairWork[k].IsEnd = true;
                }
            }
        }
    }
    *pPairWorkNum = activeIndexNum;
    return pPairWork;
}

uSoundOcclusion::cBoundingBox::BoundingWork* uSoundOcclusion::cBoundingBox::createBoundingBox(cZoneLayout* pZone, uSoundOcclusion::cBoundingBox::PairWork* pairWork, const u32 pairWorkNum, u16* pBoundingNum) {
    *pBoundingNum = 0;
    const u32 layoutNum = pZone->getLayoutElementNum();
    if (layoutNum == 0) {
        return nullptr;
    }
    BoundingWork* tempBounding = new BoundingWork[layoutNum];
    if (!tempBounding) {
        return nullptr;
    }
    u16 boundingNum = 0;
    for (u32 i = 0; i < pairWorkNum; ++i) {
        if (!pairWork[i].IsSetBounding) {
            if (pairWork[i].NearWorkIndex == 0xFFFFFFFF) {
                tempBounding[boundingNum].PairIndex[0] = pairWork[i].MyLayoutIndex;
                pairWork[i].IsSetBounding = true;
            } else {
                tempBounding[boundingNum].PairIndex[0] = pairWork[i].MyLayoutIndex;
                tempBounding[boundingNum].PairIndex[1] = pairWork[pairWork[i].NearWorkIndex].MyLayoutIndex;
                pairWork[i].IsSetBounding = true;
                pairWork[pairWork[i].NearWorkIndex].IsSetBounding = true;
            }
            ++boundingNum;
        }
    }
    if (boundingNum == 0) {
        delete[] tempBounding;
        return nullptr;
    }
    BoundingWork* bounding = new BoundingWork[boundingNum];
    if (!bounding) {
        delete[] tempBounding;
        return nullptr;
    }
    cSoundOcclusionLayoutInfo* pLayoutInfo;
    for (u32 i = 0; i < boundingNum; ++i) {
        bounding[i].PairIndex[0] = tempBounding[i].PairIndex[0];
        bounding[i].PairIndex[1] = tempBounding[i].PairIndex[1];
        pLayoutInfo = static_cast<cSoundOcclusionLayoutInfo*>(nSoundZone::getLayoutInfoFromZoneLayout(pZone, bounding[i].PairIndex[0]));
        if (pLayoutInfo) {
            pLayoutInfo->setBoundingBoxIndex(i);
        }
        pLayoutInfo = static_cast<cSoundOcclusionLayoutInfo*>(nSoundZone::getLayoutInfoFromZoneLayout(pZone, bounding[i].PairIndex[1]));
        if (pLayoutInfo) {
            pLayoutInfo->setBoundingBoxIndex(i);
        }
        calcSetAABB(pZone, &bounding[i]);
    }
    delete[] tempBounding;
    *pBoundingNum = boundingNum;
    return bounding;
}

void uSoundOcclusion::cBoundingBox::calcSetAABB(cZoneLayout* pZone, uSoundOcclusion::cBoundingBox::BoundingWork* pBoundingWork) {
    nZone::ShapeInfoBase* pShape = nSoundZone::getShapeFromZoneLayout(pZone, pBoundingWork->PairIndex[0]);
    nZone::ShapeInfoPanel* pPanel;
    MtVector3 vertex[4];
    if (pShape && pShape->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
        pPanel = static_cast<nZone::ShapeInfoPanel*>(pShape);
        for (u32 i = 0; i < 4; ++i) {
            vertex[i] = pPanel->getVertex(i);
        }
        pBoundingWork->AABB.minpos = checkGetMin(vertex[0], vertex[1], vertex[2], vertex[3]);
        pBoundingWork->AABB.maxpos = checkGetMax(vertex[0], vertex[1], vertex[2], vertex[3]);
    }
    pShape = nSoundZone::getShapeFromZoneLayout(pZone, pBoundingWork->PairIndex[1]);
    if (pShape && pShape->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
        pPanel = static_cast<nZone::ShapeInfoPanel*>(pShape);
        for (u32 i = 0; i < 4; ++i) {
            vertex[i] = pPanel->getVertex(i);
        }
        const MtVector3 min = checkGetMin(vertex[0], vertex[1], vertex[2], vertex[3]);
        pBoundingWork->AABB.minpos = pBoundingWork->AABB.minpos.minimize(min);
        const MtVector3 max = checkGetMax(vertex[0], vertex[1], vertex[2], vertex[3]);
        pBoundingWork->AABB.maxpos = pBoundingWork->AABB.maxpos.maximize(max);
    }
}

MtObject* uSoundOcclusion::cHollowManager::MyDTI::newInstance() const {
    return new (16u) uSoundOcclusion::cHollowManager;
}

uSoundOcclusion::cHollowManager::~cHollowManager() {
    if (mpIndexArray == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uSoundOcclusion::cHollowManager::DTI)->memFree(static_cast<void*>(mpIndexArray));
}

void uSoundOcclusion::cHollowManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHollowId", &mHollowId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndexArrayNum", &mIndexArrayNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpIndexArray", mpIndexArray, 33u, mIndexArrayNum);
}

MtUI* uSoundOcclusion::cHollowManager::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uSoundOcclusion::MyDTI::newInstance() const {
    return new (16u) uSoundOcclusion;
}

void* uSoundOcclusion::operator new(size_t sz, u32 align) {
    return uSoundOcclusion::getAllocator()->memAlloc(sz, align, uSoundOcclusion::DTI.getID());
}

uSoundOcclusion::uSoundOcclusion() : mpHollowManager(nullptr), mHollowManagerNum(0), mIsUseZoneSystemSpaceDivision(true) {
}

uSoundOcclusion::~uSoundOcclusion() {
    if (mpHollowManager != nullptr) {
        delete[] mpHollowManager;
        mpHollowManager = nullptr;
    }
    cSoundZoneListener* pListener = getZoneListener();
    sZone::getInstance()->removeListener(pListener);
}

void uSoundOcclusion::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneListener", static_cast<MtObject*>(&mZoneListener), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUseZoneSystemSpaceDivision", &mIsUseZoneSystemSpaceDivision, 0u, 0u);
    if (mpHollowManager == nullptr) {
        return;
    }
    s << MtProperty(static_cast<MtObject*>(this), "mpHollowManager", static_cast<MtObject*>(mpHollowManager), 36u, mHollowManagerNum);
}

MtUI* uSoundOcclusion::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::createUI(prop);
}

void uSoundOcclusion::setup() {
    this->uSoundZoneBase::setup();
}

void uSoundOcclusion::draw(cDraw* pDraw) {
}

void uSoundOcclusion::move() {
    if (mpParentModel) {
        mFollowMatrix = mpParentModel->getWorldMatrix(mParentJntNo);
    }
    updateZoneHit();
    bool isDynamic = followMatrixOcc();
    if (!mIsUseZoneSystemSpaceDivision && isDynamic) {
        mBoundingBox.createDynamicBoundingBox(getZoneLayout());
    }
    mFollowMatrixOld = mFollowMatrix;
}

bool uSoundOcclusion::followMatrixOcc() {
    if (mpParentModel == nullptr) {
        return false;
    }
    if (mFollowMatrix.m[0] == mFollowMatrixOld.m[0] &&
        mFollowMatrix.m[1] == mFollowMatrixOld.m[1] &&
        mFollowMatrix.m[2] == mFollowMatrixOld.m[2] &&
        mFollowMatrix.m[3] == mFollowMatrixOld.m[3]) {
        return false;
    }
    cBoundingBox::BoundingWork* pBounding = mBoundingBox.getDynamicBounding();
    if (pBounding == nullptr) {
        return false;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return false;
    }
    const u32 boundingNum = mBoundingBox.getDynamicBoundingNum();
    for (u32 i = 0; i < boundingNum; ++i) {
        for (u32 k = 0; k < 2; ++k) {
            nZone::cLayoutElement* pLayout = pZone->getLayoutElement(pBounding[i].PairIndex[k]);
            if (pLayout == nullptr) {
                continue;
            }
            nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
            if (pShape == nullptr) {
                continue;
            }
            cSoundLayoutInfo* pLayoutInfo = static_cast<cSoundLayoutInfo*>(pLayout->getExtendObj());
            if (pLayoutInfo == nullptr) {
                continue;
            }
            const nZone::ShapeInfoBase* pOriginalShape = pLayoutInfo->getOriginalShape();
            if (pOriginalShape == nullptr) {
                continue;
            }
            pLayout->setDynamic(true);
            pOriginalShape->mulMatrix(*pShape, mFollowMatrix);
        }
    }
    return true;
}

void uSoundOcclusion::errorCheckZoneLayout(cZoneLayout* pZone) {
}

void uSoundOcclusion::setupFromResource(rZone* pRes) {
    this->uSoundZoneBase::setupFromResource(pRes);
    setUseTypeAll();
    mBoundingBox.createAllBoundingBox(getZoneLayout());
    createHollowManager(pRes);
    setMaxVolumeRateToHollowManagerAll(pRes);
}

void uSoundOcclusion::setUseTypeAll() {
    cZoneLayout* pZone = getZoneLayout();
    if (!pZone) {
        return;
    }
    const u32 layoutNum = pZone->getLayoutElementNum();
    for (u32 i = 0; i < layoutNum; i++) {
        nZone::cLayoutElement* pLayout = pZone->getLayoutElement(i);
        if (!pLayout) {
            continue;
        }
        cSoundOcclusionLayoutInfo* pLayoutInfo = static_cast<cSoundOcclusionLayoutInfo*>(pLayout->getExtendObj());
        if (!pLayoutInfo) {
            continue;
        }
        nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
        if (pShape && pShape->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
            u32 contentsIndex = pLayoutInfo->getContentsIndex(0);
            nSoundOcclusion::cBaseContents* pContents = static_cast<nSoundOcclusion::cBaseContents*>(pLayout->getContents(contentsIndex));
            if (pContents) {
                if (pContents->mOption & nSoundOcclusion::OPTION_DYNAMIC_MOVE) {
                    pLayoutInfo->setUseType(cSoundOcclusionLayoutInfo::USE_TYPE_DYNAMIC);
                } else {
                    pLayoutInfo->setUseType(cSoundOcclusionLayoutInfo::USE_TYPE_STATIC);
                }
            }
        } else {
            pLayoutInfo->setUseType(cSoundOcclusionLayoutInfo::USE_TYPE_NONE);
        }
    }
}

__attribute__((weak)) void uSoundOcclusion::createHollowManager(rZone* pRZone) {
    DDON_STUB("uSoundOcclusion::createHollowManager")
    /* stub */
}

void uSoundOcclusion::setMaxVolumeRateToHollowManagerAll(rZone* pRZone) {
    for (u32 i = 0; i < mHollowManagerNum; i++) {
        cHollowManager& NowHollowManager = mpHollowManager[i];
        cZoneLayout* pZone = getZoneLayout();
        if (pZone == nullptr) {
            return;
        }
        f32 maxVolRate = -1.0f;
        for (u32 i = 0; i < NowHollowManager.getZoneLayoutIndexNum(); i++) {
            const u32 LayoutIndex = NowHollowManager.getZoneLayoutIndex(i);
            nZone::cLayoutElement* pLayout = pRZone->getLayoutElement(LayoutIndex);
            if (pLayout == nullptr) {
                continue;
            }
            cSoundOcclusionLayoutInfo* pLayoutInfo = static_cast<cSoundOcclusionLayoutInfo*>(pLayout->getExtendObj());
            if (pLayoutInfo == nullptr) {
                continue;
            }
            nSoundOcclusion::cBaseContents* pContents = static_cast<nSoundOcclusion::cBaseContents*>(nSoundZone::getContentsFromLayout(pLayout, 0));
            if (pContents == nullptr) {
                continue;
            }
            maxVolRate = pContents->mVolumeRate > maxVolRate ? pContents->mVolumeRate : maxVolRate;
        }
        NowHollowManager.setMaxVolumeRate(static_cast<s32>(maxVolRate));
    }
}

void uSoundOcclusion::setupFromResource(rZone* pRes, const MtVector3& pos) {
    this->uSoundZoneBase::setupFromResource(pRes, pos);
    setUseTypeAll();
    mBoundingBox.createAllBoundingBox(getZoneLayout());
    createHollowManager(pRes);
    setMaxVolumeRateToHollowManagerAll(pRes);
}

__attribute__((weak)) f32 uSoundOcclusion::calcOcclusionVolumeRate(const MtVector3& listenerPos, const MtVector3& requestPos) {
    DDON_STUB("uSoundOcclusion::calcOcclusionVolumeRate")
    return {};
}

__attribute__((weak)) f32 uSoundOcclusion::calcOcclusionVolumeRateSub(const MtLineSegment& line, uSoundOcclusion::cBoundingBox::BoundingWork* boundingArray, const u32 arrayNum, bool* pIsHit) {
    DDON_STUB("uSoundOcclusion::calcOcclusionVolumeRateSub")
    return {};
}

bool uSoundOcclusion::isHitPanelVsLine(const nZone::ShapeInfoPanel& Panel, const MtLineSegment& line, uSoundOcclusion::HIT_PANEL_INFO* pHitInfo) const {
    if (pHitInfo == nullptr) {
        return false;
    }
    MtTriangle triangle;
    MtVector3 hitPos;
    triangle = Panel.getTriangle(0);
    if (MtCollision::intersect(triangle, line, hitPos)) {
        pHitInfo->HitType = HIT_TRIANGLE_301;
        pHitInfo->HitPos = hitPos;
        return true;
    }
    triangle = Panel.getTriangle(1);
    if (MtCollision::intersect(triangle, line, hitPos)) {
        pHitInfo->HitType = HIT_TRIANGLE_231;
        pHitInfo->HitPos = hitPos;
        return true;
    }
    return false;
}

__attribute__((weak)) u32 uSoundOcclusion::checkHitHollow(cZoneLayout* pZone, nZone::cLayoutElement* pHitLayout, cSoundOcclusionLayoutInfo* pHitLayoutInfo, nSoundOcclusion::cBaseContents* pHitContents, const MtLineSegment& line, uSoundOcclusion::HIT_PANEL_INFO* pHitInfo) {
    DDON_STUB("uSoundOcclusion::checkHitHollow")
    return {};
}

__attribute__((weak)) f32 uSoundOcclusion::occlusionSurrounding(nZone::ShapeInfoPanel* pPanel, nSoundOcclusion::cBaseContents* pContents, const uSoundOcclusion::HIT_PANEL_INFO& hitInfo) {
    DDON_STUB("uSoundOcclusion::occlusionSurrounding")
    return {};
}

MtObject* cSoundOcclusionLayoutInfo::MyDTI::newInstance() const {
    return new (16u) ::cSoundOcclusionLayoutInfo;
}

cSoundOcclusionLayoutInfo::~cSoundOcclusionLayoutInfo() {
}

MtUI* cSoundOcclusionLayoutInfo::createUI(MtProperty& prop) {
    return this->cSoundLayoutInfo::createUI(prop);
}

void cSoundOcclusionLayoutInfo::createProperty(MtPropertyList& s) {
    this->cSoundLayoutInfo::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUseType", &mUseType, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBoundingBoxIndex", &mBoundingBoxIndex, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHollowManagerIndex", &mHollowManagerIndex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mContentsIndex", &mContentsIndex[0], 33u, 2u);
}

void cSoundOcclusionLayoutInfo::setContentsIndex(nZone::cLayoutElement* pLayout) {
    if (pLayout == nullptr) {
        return;
    }
    mContentsIndex[0] = static_cast<int>(pLayout->getContentsIndex(nSoundOcclusion::cBaseContents::DTI, 0u));
    mContentsIndex[1] = static_cast<int>(pLayout->getContentsIndex(nSoundOcclusion::cFreeWorkContents::DTI, 0u));
}

s32 cSoundOcclusionLayoutInfo::getContentsIndex(u32 index) {
    if (index <= 1u) {
        return mContentsIndex[index];
    } else {
        return -1;
    }
}

MtObject* cSoundOcclusionListener::MyDTI::newInstance() const {
    return new (16u) cSoundOcclusionListener;
}

cSoundOcclusionListener::~cSoundOcclusionListener() {
}

void cSoundOcclusionListener::notified(const nZone::cLayoutElement& e) {
}

const MtDTI& nSoundOcclusion::cCategory::getDTI() const {
    return nSoundOcclusion::cCategory::DTI;
}

const MtDTI& nSoundOcclusion::cBaseContents::getDTI() const {
    return nSoundOcclusion::cBaseContents::DTI;
}

const MtDTI& nSoundOcclusion::cFreeWorkContents::getDTI() const {
    return nSoundOcclusion::cFreeWorkContents::DTI;
}

const MtDTI& uSoundOcclusion::cOcclusionGroupManager::getDTI() const {
    return uSoundOcclusion::cOcclusionGroupManager::DTI;
}

const MtDTI& uSoundOcclusion::cBoundingBox::getDTI() const {
    return uSoundOcclusion::cBoundingBox::DTI;
}

const MtDTI& uSoundOcclusion::cHollowManager::getDTI() const {
    return uSoundOcclusion::cHollowManager::DTI;
}

const MtDTI& cSoundOcclusionListener::getDTI() const {
    return cSoundOcclusionListener::DTI;
}

const MtDTI& uSoundOcclusion::getDTI() const {
    return uSoundOcclusion::DTI;
}

const MtDTI* uSoundOcclusion::getGroupManagerDTI() const {
    return &uSoundOcclusion::cOcclusionGroupManager::DTI;
}

cSoundZoneListener* uSoundOcclusion::getZoneListener() {
    return &mZoneListener;
}

MtVector3 uSoundOcclusion::getZoneListenerPos() {
    return (&mZoneListener)->myPos();
}

void uSoundOcclusion::setZoneListenerPos(const MtVector3& NewListenerPos) {
    (&mZoneListener)->setMyPos(NewListenerPos);
}

const MtDTI& cSoundOcclusionLayoutInfo::getDTI() const {
    return cSoundOcclusionLayoutInfo::DTI;
}

inline nSoundOcclusion::cCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundOcclusion::cCategory::MyDTI nSoundOcclusion::cCategory::DTI("nSoundOcclusion::cCategory", &::nSoundZoneBase::cSoundZoneContents::DTI, 32ul, 0u, 1u);

inline nSoundOcclusion::cBaseContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundOcclusion::cBaseContents::MyDTI nSoundOcclusion::cBaseContents::DTI("nSoundOcclusion::cBaseContents", &::nSoundOcclusion::cCategory::DTI, 56ul, 0u, 0u);

inline nSoundOcclusion::cFreeWorkContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundOcclusion::cFreeWorkContents::MyDTI nSoundOcclusion::cFreeWorkContents::DTI("nSoundOcclusion::cFreeWorkContents", &::nSoundOcclusion::cCategory::DTI, 48ul, 0u, 0u);

inline uSoundOcclusion::cOcclusionGroupManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundOcclusion::cOcclusionGroupManager::MyDTI uSoundOcclusion::cOcclusionGroupManager::DTI("uSoundOcclusion::cOcclusionGroupManager", &::uSoundZoneBase::cGroupManager::DTI, 56ul, 0u, 0u);

inline uSoundOcclusion::cBoundingBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundOcclusion::cBoundingBox::MyDTI uSoundOcclusion::cBoundingBox::DTI("uSoundOcclusion::cBoundingBox", &::MtObject::DTI, 32ul, 0u, 0u);

inline uSoundOcclusion::cHollowManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundOcclusion::cHollowManager::MyDTI uSoundOcclusion::cHollowManager::DTI("uSoundOcclusion::cHollowManager", &::MtObject::DTI, 32ul, 0u, 0u);

inline uSoundOcclusion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundOcclusion::MyDTI uSoundOcclusion::DTI("uSoundOcclusion", &::uSoundZoneBase::DTI, 384ul, 0u, 0u);

inline cSoundOcclusionLayoutInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundOcclusionLayoutInfo::MyDTI cSoundOcclusionLayoutInfo::DTI("cSoundOcclusionLayoutInfo", &::cSoundLayoutInfo::DTI, 40ul, 0u, 0u);

inline cSoundOcclusionListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundOcclusionListener::MyDTI cSoundOcclusionListener::DTI("cSoundOcclusionListener", &::cSoundZoneListener::DTI, 64ul, 0u, 0u);

