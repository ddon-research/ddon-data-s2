// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "cpObjCollision.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomCapsule.h"
#include "../../MT/MtGeomOBB.h"
#include "../../MT/MtGeomSphere.h"
#include "../../MT/MtGeometry3D.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "cBitCtrl.h"
#include "cDelegate.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cObjHitCache.h"
#include "cOcdDamageInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "cpSequenceCtrl.h"
#include "cpWorkRate.h"
#include "../../XFramework/nCollisionNode.h"
#include "../../generated/shared/nDDOMath.h"
#include "nObjCollision.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rCollIndex.h"
#include "rCollNode.h"
#include "rObjCollision.h"
#include "rPushRate.h"
#include "sAIPawnNotice.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cHitInfo::getDTI() const {
    return cHitInfo::DTI;
}

cHitInfo::~cHitInfo() {
    if (mpGuardInfo != nullptr) {
        delete mpGuardInfo;
        mpGuardInfo = nullptr;
    }
    if (mpAttackParam == nullptr) {
        return;
    }
    delete mpAttackParam;
    mpAttackParam = nullptr;
}

const cAttackParam* cHitInfo::getDefendParam() {
    if (mpDfdNode != nullptr) {
        return mpDfdNode->getAttackParam();
    } else {
        return nullptr;
    }
}

const cAttackParam* cHitInfo::getAttackParam(u32 index) {
    if (mpAtkNode != nullptr) {
        return mpAtkNode->getAttackParamFromAttackNo(index);
    } else {
        return nullptr;
    }
}

void cHitInfo::setAttackParam(const cAttackParam* pAttackParam) {
    if (mpAtkNode == nullptr) {
        return;
    }
    if (mpAttackParam == nullptr) {
        return;
    }
    if (pAttackParam == nullptr) {
        return;
    }
    mpAtkNode->setAttackParam(pAttackParam);
    mpAttackParam->copy(*pAttackParam);
}

uDDOModel* cHitInfo::getAttackerUnitPtr() const {
    if (mpAtkModel != nullptr) {
        if ((mpAtkModel->mUnitId & 32u) != 0) {
            return static_cast<uShlBase*>(mpAtkModel)->getOwner();
        } else {
            return mpAtkModel;
        }
    } else {
        return nullptr;
    }
}

bool cHitInfo::isAttackerShl() const {
    // Approximate from the ELF
    if (mpAtkModel != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpAtkModel->mUnitId) & 32) >> 5);
    } else {
        return false;
    }
}

inline cHitInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitInfo::MyDTI cHitInfo::DTI("cHitInfo", &::MtObject::DTI, 1792ul, 0u, 0u);

MtObject* cHitInfo::MyDTI::newInstance() const {
    return new (16u) cHitInfo;
}

const MtDTI& cModelList::getDTI() const {
    return cModelList::DTI;
}

void cModelList::add(uDDOModel* pModel) {
    sObjCollision::getInstance()->addModelList(*this, pModel);
}

void cModelList::remove(uDDOModel* pModel) {
    sObjCollision::getInstance()->removeModelList(*this, pModel);
}

bool cModelList::find(uDDOModel* pModel) {
    return sObjCollision::getInstance()->findModelList(*this, pModel);
}

void cModelList::clear() {
    sObjCollision::getInstance()->clearModelList(*this);
}

void cModelList::add_unsafe(uDDOModel* pModel) {
    // Approximate from the ELF
    u32 v0_0 = mModelList.mLength;
    if (v0_0 == 0) {
        u32 t1 = mModelList.mBufsiz;
        if (t1 != 0) {
            mModelList.mLength = 1;
            *mModelList.mpArray = static_cast<MtObject*>(pModel);
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mModelList.mpArray), static_cast<size_t>(mModelList.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mModelList.mpArray));
            mModelList.mpArray = static_cast<MtObject* *>(t2);
            mModelList.mBufsiz = t1 + 32u;
            u32 t3 = mModelList.mLength;
            mModelList.mLength = t3 + 1u;
            mModelList.mpArray[t3] = static_cast<MtObject*>(pModel);
        }
        return;
    } else {
        MtObject* * v0_1 = mModelList.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if (pModel == v0_1[static_cast<int>(i0_2)]) {
                return;
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v0_0 == 0) {
            u32 t1 = mModelList.mBufsiz;
            if (t1 != 0) {
                mModelList.mLength = 1;
                *mModelList.mpArray = static_cast<MtObject*>(pModel);
            } else {
                void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                memcpy(t2, static_cast<const void*>(mModelList.mpArray), static_cast<size_t>(mModelList.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mModelList.mpArray));
                mModelList.mpArray = static_cast<MtObject* *>(t2);
                mModelList.mBufsiz = t1 + 32u;
                u32 t3 = mModelList.mLength;
                mModelList.mLength = t3 + 1u;
                mModelList.mpArray[t3] = static_cast<MtObject*>(pModel);
            }
            return;
        } else {
            MtObject* * v2_1 = mModelList.getBuffer();
            for (unsigned int i2_2 = 0;;) {
                if (v2_1[static_cast<int>(i2_2)] == nullptr) {
                    v2_1[static_cast<int>(i2_2)] = static_cast<MtObject*>(pModel);
                    return;
                } else {
                    if ((i2_2 + 1u) < v0_0) {
                        i2_2 += 1u;
                    } else {
                        break;
                    }
                }
            }
            u32 t0 = mModelList.mBufsiz;
            if (v0_0 < t0) {
                mModelList.mLength = v0_0 + 1u;
                mModelList.mpArray[v0_0] = static_cast<MtObject*>(pModel);
            } else {
                void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t0 + 32u) * 8, 16u);
                memset(t2, 0, static_cast<size_t>(t0 + 32u) * 8);
                memcpy(t2, static_cast<const void*>(mModelList.mpArray), static_cast<size_t>(mModelList.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mModelList.mpArray));
                mModelList.mpArray = static_cast<MtObject* *>(t2);
                mModelList.mBufsiz = t0 + 32u;
                u32 t3 = mModelList.mLength;
                mModelList.mLength = t3 + 1u;
                mModelList.mpArray[t3] = static_cast<MtObject*>(pModel);
            }
            return;
        }
    }
}

void cModelList::remove_unsafe(uDDOModel* pModel) {
    // Approximate from the ELF
    u32 v0_0 = mModelList.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mModelList.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if (pModel != v0_1[static_cast<int>(i0_2)]) {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            } else {
                v0_1[static_cast<int>(i0_2)] = nullptr;
                return;
            }
        }
    }
}

bool cModelList::find_unsafe(uDDOModel* pModel) {
    // Approximate from the ELF
    if (mModelList.mLength != 0) {
        u32 i = 0;
        do {
            if (pModel == mModelList.getBuffer()[static_cast<int>(i)]) {
                return true;
            }
            i += 1u;
        } while (i < mModelList.mLength);
    }
    return false;
}

bool cModelList::isEmpty_unsafe() {
    // Approximate from the ELF
    u32 v0_1 = mModelList.mLength;
    bool b0_0;
    if (v0_1 == 0) {
        b0_0 = true;
    } else {
        MtObject* * v0_2 = mModelList.getBuffer();
        b0_0 = true;
        for (unsigned int i0_3 = 0;;) {
            if (v0_2[static_cast<int>(i0_3)] == nullptr) {
                if ((i0_3 + 1u) < v0_1) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            } else {
                b0_0 = false;
                return b0_0;
            }
        }
    }
    return b0_0;
}

void cModelList::clear_unsafe() {
    // Approximate from the ELF
    u32 v0_0 = mModelList.mLength;
    if (v0_0 != 0) {
        for (unsigned int i0_1 = 0;;) {
            mModelList.getBuffer()[static_cast<int>(i0_1)] = nullptr;
            if ((i0_1 + 1u) < v0_0) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
}

inline cModelList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cModelList::MyDTI cModelList::DTI("cModelList", &::MtObject::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cModelList::MyDTI::newInstance() const {
    DDON_STUB("cModelList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpObjCollisionBase::getDTI() const {
    return cpObjCollisionBase::DTI;
}

void cpObjCollisionBase::setResource(rObjCollision* pRes, u32 bank) {
    if (bank <= 15u) {
        if (mpResource[bank] != nullptr) {
            sObjCollision::getInstance()->releaseResFromObjCol(mpResource[bank]);
            if (mpResource[bank] != nullptr) {
                mpResource[bank]->cResource::release();
                mpResource[bank] = nullptr;
            }
        }
        mpResource[bank] = pRes;
        if (pRes != nullptr) {
            sObjCollision::getInstance()->registResFromObjCol(pRes);
            mpResource[bank]->cResource::addRef();
        }
    }
}

void cpObjCollisionBase::setAttackParam(rAttackParam* pRes, u32 bank) {
    // Approximate from the ELF
    if (bank <= 15u) {
        if (mpAttackParam[bank] != nullptr) {
            sObjCollision::getInstance()->releaseAttackParamTable(mpAttackParam[bank]);
            if (mpAttackParam[bank] != nullptr) {
                mpAttackParam[bank]->cResource::release();
                mpAttackParam[bank] = nullptr;
            }
        }
        mpAttackParam[bank] = pRes;
        if (pRes != nullptr) {
            u32 v0_10 = pRes->getDataNum();
            if (static_cast<int>(v0_10) > 0) {
                for (unsigned int i0_3 = 0;;) {
                    cAttackParam* t0 = pRes->getData(i0_3);
                    if (t0 != nullptr) {
                        t0->mIndex = static_cast<unsigned short>(i0_3);
                    }
                    if (v0_10 != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mpAttackParam[bank] != nullptr) {
                sObjCollision::getInstance()->registAttackParamTable(mpAttackParam[bank], true);
                mpAttackParam[bank]->cResource::addRef();
                return;
            }
        }
    }
}

u32 cpObjCollisionBase::objAdjust(MtVector3& NewPos, MtVector3& OldPos) {
    f32 t0 = OldPos.y;
    f32 t1 = mPush.y;
    f32 t2 = OldPos.z;
    f32 t3 = mPush.z;
    NewPos.x = OldPos.x + mPush.x;
    NewPos.y = t0 + t1;
    NewPos.z = t2 + t3;
    NewPos.pad_ = 0.0f;
    return 0;
}

__attribute__((weak)) const cHitGeom* cpObjCollisionBase::findClosest(const MtVector3& pos, u32 attr, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    DDON_STUB("cpObjCollisionBase::findClosest")
    return nullptr;
}

__attribute__((weak)) const cHitGeom* cpObjCollisionBase::findIntersect(const MtLineSegment& sg, u32 attr, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    DDON_STUB("cpObjCollisionBase::findIntersect")
    return nullptr;
}

__attribute__((weak)) bool cpObjCollisionBase::findIntersect(const MtSphere& sphere, u32 attr, MtTypedArray<cHitGeom>& result) {
    DDON_STUB("cpObjCollisionBase::findIntersect")
    return {};
}

__attribute__((weak)) bool cpObjCollisionBase::findIntersect(const MtCapsule& capsule, u32 attr, MtTypedArray<cHitGeom>& result) {
    DDON_STUB("cpObjCollisionBase::findIntersect")
    return {};
}

__attribute__((weak)) const cHitGeom* cpObjCollisionBase::getGeom(u16 NodeIndex, u16 GeomIndex) {
    DDON_STUB("cpObjCollisionBase::getGeom")
    return nullptr;
}

__attribute__((weak)) void cpObjCollisionBase::calcHitPos(cObjHitCache* pCache, MtVector3& HitPos, MtVector3& HitNormal) {
    DDON_STUB("cpObjCollisionBase::calcHitPos")
    /* stub */
}

__attribute__((weak)) bool cpObjCollisionBase::isFriendHitAttr(u32 AtkHitGroup, u32 DfdHitGroup) {
    DDON_STUB("cpObjCollisionBase::isFriendHitAttr")
    return {};
}

void cpObjCollisionBase::allHangedRemove() {
    // Approximate from the ELF
    u32 v0_8 = mHangedList.mModelList.mLength;
    if (v0_8 != 0) {
        for (u32 i = 0;;) {
            if (mHangedList.mModelList.mpArray[i] != nullptr) {
                if (static_cast<cUnit*>(mHangedList.mModelList.mpArray[i])->isEnable()) {
                    if (static_cast<uDDOModel*>(mHangedList.mModelList.mpArray[i])->isHuman()) {
                        static_cast<uHuman*>(mHangedList.mModelList.mpArray[i])->requestClimbEnd();
                    }
                }
            }
            if (v0_8 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpObjCollisionBase::setLayerOn(u32 no, bool on) {
        u64 layer = mLayer;
        u64 bit = u64(1) << no;
        if (on) {
            layer |= bit;
        } else {
            layer &= ~bit;
        }
        mLayer = layer;
}

bool cpObjCollisionBase::isLayerOn(u32 no) {
    // Approximate from the ELF
    return ((static_cast<unsigned long>(mLayer) >> static_cast<unsigned long>(no & 63u)) & 1ul) != 0;
}

void cpObjCollisionBase::setLayerBit(u64 bit) {
    mLayer = bit;
}

void cpObjCollisionBase::doBitCommand(u32 index, u32 commandSet) {
    mLayer = static_cast<unsigned int>(mBitCtrl.doBitCommand(index, commandSet));
}

void cpObjCollisionBase::setBitTableRes(rBitTable* pRes) {
    mBitCtrl.setResource(pRes);
}

__attribute__((weak)) void cpObjCollisionBase::makeSharedUID() {
    DDON_STUB("cpObjCollisionBase::makeSharedUID")
    /* stub */
}

void cpObjCollisionBase::copySharedUID(cpObjCollisionBase* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    mSharedUID[0] = pSrc->mSharedUID[0];
    mSharedUID[1] = pSrc->mSharedUID[1];
    mSharedUID[2] = pSrc->mSharedUID[2];
    mSharedUID[3] = pSrc->mSharedUID[3];
    mSharedUID[4] = pSrc->mSharedUID[4];
    mSharedUID[5] = pSrc->mSharedUID[5];
    mSharedUID[6] = pSrc->mSharedUID[6];
    mSharedUID[7] = pSrc->mSharedUID[7];
}

__attribute__((weak)) bool cpObjCollisionBase::isAttackHitSub(u32 filter, bool test) {
    DDON_STUB("cpObjCollisionBase::isAttackHitSub")
    return {};
}

nObjCollision::HIT_GROUP_BIT cpObjCollisionBase::getHitGroupAtk(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        if (pHitInfo->mpAtkModel != nullptr) {
            if (pHitInfo->mpAtkModel->getObjCollisionPtr() != nullptr) {
                return static_cast<nObjCollision::HIT_GROUP_BIT>(static_cast<unsigned int>(1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pHitInfo->mpAtkModel->getObjCollisionPtr()) + 704)) & 31)));
            }
        }
    }
    return nObjCollision::HIT_GROUP_NONE_B;
}

nObjCollision::HIT_GROUP_BIT cpObjCollisionBase::getHitGroupDfd(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        if (pHitInfo->mpDfdModel != nullptr) {
            if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                return static_cast<nObjCollision::HIT_GROUP_BIT>(static_cast<unsigned int>(1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pHitInfo->mpDfdModel->getObjCollisionPtr()) + 704)) & 31)));
            }
        }
    }
    return nObjCollision::HIT_GROUP_NONE_B;
}

nObjCollision::HIT_GROUP_BIT cpObjCollisionBase::getHitGroupAtk(cHitInfoAfter* pHitInfoAfter) {
    // Approximate from the ELF
    if (pHitInfoAfter != nullptr) {
        if (pHitInfoAfter->mCommonInfo.getAttckerPtr() != nullptr) {
            uDDOModel* t1 = pHitInfoAfter->mCommonInfo.getAttckerPtr();
            cpObjCollisionBase* t3 = t1->mGuardComponent.mpObjCollision;
            if (t3 != nullptr) {
                uDDOModel* t4 = pHitInfoAfter->mCommonInfo.getAttckerPtr();
                return static_cast<nObjCollision::HIT_GROUP_BIT>(static_cast<unsigned int>(1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t4->getObjCollisionPtr()) + 704)) & 31)));
            } else {
                return nObjCollision::HIT_GROUP_NONE_B;
            }
        } else {
            return nObjCollision::HIT_GROUP_NONE_B;
        }
    } else {
        return nObjCollision::HIT_GROUP_NONE_B;
    }
}

nObjCollision::HIT_GROUP_BIT cpObjCollisionBase::getHitGroupDfd(cHitInfoAfter* pHitInfoAfter) {
    // Approximate from the ELF
    if (pHitInfoAfter != nullptr) {
        if (pHitInfoAfter->mCommonInfo.mpDfdModel != nullptr) {
            if (pHitInfoAfter->mCommonInfo.mpDfdModel->getObjCollisionPtr() != nullptr) {
                return static_cast<nObjCollision::HIT_GROUP_BIT>(static_cast<unsigned int>(1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pHitInfoAfter->mCommonInfo.mpDfdModel->getObjCollisionPtr()) + 704)) & 31)));
            }
        }
    }
    return nObjCollision::HIT_GROUP_NONE_B;
}

cpObjCollisionBase::cpObjCollisionBase() {
    DDON_STUB("cpObjCollisionBase::cpObjCollisionBase")
    /* stub */
}

__attribute__((noinline)) cpObjCollisionBase::~cpObjCollisionBase() {
    DDON_STUB("cpObjCollisionBase::~cpObjCollisionBase")
    /* stub */
}

void cpObjCollisionBase::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpObjCollisionBase::setup() {
    DDON_STUB("cpObjCollisionBase::setup")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::move() {
    DDON_STUB("cpObjCollisionBase::move")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::kill() {
}

__attribute__((weak)) void cpObjCollisionBase::updatePtr() {
    DDON_STUB("cpObjCollisionBase::updatePtr")
    /* stub */
}

void cpObjCollisionBase::compSync() {
    syncCache();
}

void cpObjCollisionBase::compMoveAfter() {
    initTmpCache();
    mColNodeProgFlag = 0;
}

void cpObjCollisionBase::update() {
    updateNode();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        entryNode();
    }
}

__attribute__((weak)) cHitNode* cpObjCollisionBase::createNodeFromIndex(u32 bank, s32 index, bool MotionSync, u32 ExplicitUID) {
    if (bank >= 16u) {
        return nullptr;
    }
    rObjCollision* pRes = mpResource[bank];
    if (pRes == nullptr) {
        return nullptr;
    }
    void* t1 = *reinterpret_cast<void**>(reinterpret_cast<char*>(pRes) + 0x70);
    cCollIndex* pCollIndex = (*reinterpret_cast<cCollIndex* (**)(void*, s32)>(*static_cast<char**>(t1) + 0x88))(t1, index);
    if (pCollIndex == nullptr) {
        return nullptr;
    }
    if (mpModel == nullptr) {
        return nullptr;
    }
    cCollNode* pCollNode = nullptr;
    if (*reinterpret_cast<rCollNode**>(reinterpret_cast<char*>(pRes) + 0x78) != nullptr) {
        rCollNode* t2 = *reinterpret_cast<rCollNode**>(reinterpret_cast<char*>(pRes) + 0x78);
        if ((*reinterpret_cast<u32 (**)(rCollNode*)>(*reinterpret_cast<char**>(t2) + 0x98))(t2) != 0) {
            s32 t3 = *reinterpret_cast<short*>(reinterpret_cast<char*>(pCollIndex) + 0x8);
            if (t3 >= 0) {
                rCollNode* t4 = *reinterpret_cast<rCollNode**>(reinterpret_cast<char*>(pRes) + 0x78);
                pCollNode = (*reinterpret_cast<cCollNode* (**)(rCollNode*, s32)>(*reinterpret_cast<char**>(t4) + 0x88))(t4, t3);
            }
        }
    }
    rAttackParam* pAttackParamRes = nullptr;
    cAttackParam* pAttackParam = nullptr;
    if (*reinterpret_cast<short*>(reinterpret_cast<char*>(pCollIndex) + 0xa) >= 0) {
        if (mpAttackParam[bank] != nullptr) {
            pAttackParam = (*reinterpret_cast<cAttackParam* (**)(rAttackParam*, s32)>(*reinterpret_cast<char**>(mpAttackParam[bank]) + 0x88))(
                mpAttackParam[bank], *reinterpret_cast<short*>(reinterpret_cast<char*>(pCollIndex) + 0xa));
            pAttackParamRes = mpAttackParam[bank];
        } else {
            if (*reinterpret_cast<rAttackParam**>(reinterpret_cast<char*>(pRes) + 0x80) != nullptr) {
                rAttackParam* t5 = *reinterpret_cast<rAttackParam**>(reinterpret_cast<char*>(pRes) + 0x80);
                if ((*reinterpret_cast<u32 (**)(rAttackParam*)>(*reinterpret_cast<char**>(t5) + 0x98))(t5) != 0) {
                    rAttackParam* t6 = *reinterpret_cast<rAttackParam**>(reinterpret_cast<char*>(pRes) + 0x80);
                    pAttackParam = (*reinterpret_cast<cAttackParam* (**)(rAttackParam*, s32)>(*reinterpret_cast<char**>(t6) + 0x88))(
                        t6, *reinterpret_cast<short*>(reinterpret_cast<char*>(pCollIndex) + 0xa));
                    pAttackParamRes = *reinterpret_cast<rAttackParam**>(reinterpret_cast<char*>(pRes) + 0x80);
                }
            }
        }
    }
    if (pCollNode == nullptr) {
        return nullptr;
    }
    cHitNode* pNode = createNodeCore(mpResource[bank], pAttackParamRes, pCollNode, pAttackParam, pCollIndex, MotionSync, ExplicitUID);
    return pNode;
}

__attribute__((weak)) cHitNode* cpObjCollisionBase::createNode(u32 bank, s32 NodeNo, s32 AttackNo, u32 ExplicitUID) {
    DDON_STUB("cpObjCollisionBase::createNode")
    return nullptr;
}

__attribute__((weak)) cHitNode* cpObjCollisionBase::createNodeCore(rObjCollision* pRes, rAttackParam* pAttackParamRes, cCollNode* pCollNode, cAttackParam* pAttackParam, cCollIndex* pSrcIndex, bool MotionSync, u32 ExplicitUID) {
    DDON_STUB("cpObjCollisionBase::createNodeCore")
    return nullptr;
}

__attribute__((weak)) void cpObjCollisionBase::killNode(u32 bank, u32 index) {
    DDON_STUB("cpObjCollisionBase::killNode")
    /* stub */
}

void cpObjCollisionBase::killNode(cHitNode* pNode) {
    if (pNode == nullptr) {
        return;
    }
    pNode->mKillReq = true;
}

void cpObjCollisionBase::killNodeAll() {
    // Approximate from the ELF
    if (mNodeArray.mLength != 0) {
        u32 v0_0 = mNodeArray.mLength;
        for (MtObject* * p0_1 = mNodeArray.mpArray;;) {
            if ((*p0_1) != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p0_1) + 189) = 1;
            }
            if ((v0_0 - 1u) != 0) {
                v0_0 += 0xFFFFFFFFu;
                p0_1 += 1;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpObjCollisionBase::callbackSequenceTrigger(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    DDON_STUB("cpObjCollisionBase::callbackSequenceTrigger")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::callbackSequenceRelease(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    DDON_STUB("cpObjCollisionBase::callbackSequenceRelease")
    /* stub */
}

void cpObjCollisionBase::callbackSetMotion(u32 blend, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    // Approximate from the ELF
    if (blend == 0) {
        if (mNodeArray.mLength != 0) {
            u32 v0_0 = mNodeArray.mLength;
            for (MtObject* * p0_1 = mNodeArray.mpArray;;) {
                if ((*p0_1) != nullptr) {
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p0_1) + 188)) != 0) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p0_1) + 189) = 1;
                    }
                }
                if ((v0_0 - 1u) != 0) {
                    v0_0 += 0xFFFFFFFFu;
                    p0_1 += 1;
                } else {
                    break;
                }
            }
        }
    }
}

void cpObjCollisionBase::callbackMoveEnd() {
    mHitFlag.mHealedHit = 0;
    mHitFlag.mGuardedHit = 0;
    mHitFlag.mHealHit = 0;
    mHitFlag.mPushHit = 0;
    mHitFlag.mGuardHit = 0;
    mHitFlag.mCatchHit = 0;
    mHitFlag.mCaughtHit = 0;
    mHitFlag.mCheckHit = 0;
    mHitFlag.mCheckedHit = 0;
    mHitFlag.mAttackHit = 0;
    mHitFlag.mDamageHit = 0;
    mHitTestFlag.mHealedHit = 0;
    mHitTestFlag.mGuardedHit = 0;
    mHitTestFlag.mHealHit = 0;
    mHitTestFlag.mPushHit = 0;
    mHitTestFlag.mGuardHit = 0;
    mHitTestFlag.mCatchHit = 0;
    mHitTestFlag.mCaughtHit = 0;
    mHitTestFlag.mCheckHit = 0;
    mHitTestFlag.mCheckedHit = 0;
    mHitTestFlag.mAttackHit = 0;
    mHitTestFlag.mDamageHit = 0;
}

__attribute__((weak)) void cpObjCollisionBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("cpObjCollisionBase::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::entryNode() {
    DDON_STUB("cpObjCollisionBase::entryNode")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::updateNode() {
    DDON_STUB("cpObjCollisionBase::updateNode")
    /* stub */
}

void cpObjCollisionBase::deleteNodeAll() {
    // Approximate from the ELF
    u32 v0_8 = mNodeArray.mLength;
    if (v0_8 == 0) {
        if (mNodeArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeArray.mpArray));
        }
        mNodeArray.mpArray = nullptr;
        mNodeArray.mBufsiz = 0;
        mNodeArray.mLength = 0;
        return;
    } else {
        for (u32 i = 0;;) {
            if (mNodeArray.mpArray[i] != nullptr) {
                sAIPawnNotice::getInstance()->reqDelHitNodeNotice(static_cast<cHitNode*>(mNodeArray.mpArray[i]));
            }
            if (v0_8 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
        if (mNodeArray.mLength == 0) {
            if (mNodeArray.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeArray.mpArray));
            }
            mNodeArray.mpArray = nullptr;
            mNodeArray.mBufsiz = 0;
            mNodeArray.mLength = 0;
            return;
        } else {
            u32 v3_0 = mNodeArray.mLength;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mNodeArray.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mNodeArray.mpArray[i3_3];
                    v4_0 = mNodeArray.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            if (mNodeArray.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeArray.mpArray));
            }
            mNodeArray.mpArray = nullptr;
            mNodeArray.mBufsiz = 0;
            mNodeArray.mLength = 0;
            return;
        }
    }
}

__attribute__((weak)) void cpObjCollisionBase::callbackNodeHit(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool IsHit) {
    DDON_STUB("cpObjCollisionBase::callbackNodeHit")
    /* stub */
}

void cpObjCollisionBase::initCache() {
    // Approximate from the ELF
    if (mHitCacheSize == 0) {
        initTmpCache();
        return;
    }
    u32 i = 0;
    do {
        mpHitCache[i].clear();
        i += 1u;
    } while (i < mHitCacheSize);
    initTmpCache();
}

__attribute__((weak)) void cpObjCollisionBase::initTmpCache() {
    DDON_STUB("cpObjCollisionBase::initTmpCache")
    /* stub */
}

__attribute__((weak)) bool cpObjCollisionBase::isThrough(uDDOModel* pAtkModel, uDDOModel* pDfdModel) const {
    DDON_STUB("cpObjCollisionBase::isThrough")
    return {};
}

__attribute__((weak)) void cpObjCollisionBase::addHitCacheByThread(uDDOModel* pAtkModel, uDDOModel* pDfdModel, cHitNode* pAtkNode, cHitNode* pDfdNode, cHitGeom* pAtkGeom, cHitGeom* pDfdGeom, f32 keep_frame) {
    DDON_STUB("cpObjCollisionBase::addHitCacheByThread")
    /* stub */
}

__attribute__((weak)) bool cpObjCollisionBase::checkRange(cObjHitCache* pCache) {
    DDON_STUB("cpObjCollisionBase::checkRange")
    return {};
}

__attribute__((weak)) void cpObjCollisionBase::executeCallback(cObjHitCache* pCache) {
    DDON_STUB("cpObjCollisionBase::executeCallback")
    /* stub */
}

__attribute__((weak)) bool cpObjCollisionBase::checkList(cHitInfo* pHitInfo) {
    DDON_STUB("cpObjCollisionBase::checkList")
    return {};
}

__attribute__((weak)) u32 cpObjCollisionBase::createNodeUID(cCollIndex* pSrcIndex) {
    DDON_STUB("cpObjCollisionBase::createNodeUID")
    return {};
}

__attribute__((weak)) void cpObjCollisionBase::calcPush(cpObjCollisionBase* pObjCollAtk, cpObjCollisionBase* pObjCollDfd, u32 AtkAttr, u32 DfdAttr, MtContact* pContact, cHitNode* pAtkNode, cHitNode* pDfdNode) {
    DDON_STUB("cpObjCollisionBase::calcPush")
    /* stub */
}

__attribute__((weak)) void cpObjCollisionBase::syncCache() {
    DDON_STUB("cpObjCollisionBase::syncCache")
    /* stub */
}

bool cpObjCollisionBase::isCollisionGeomActive(u32 regionNo) const {
    // Approximate from the ELF
    u32 nodeNum = mNodeArray.mLength;
    if (nodeNum != 0) {
        MtObject* * v0_4 = mNodeArray.mpArray;
        u32 nodeIndex = 0;
        u32 i;
        for (;;) {
            if (v0_4[nodeIndex] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_4[nodeIndex]) + 160)) != 0) {
                    u32 geomNum = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[nodeIndex]) + 88);
                    if (geomNum != 0) {
                        unsigned long v1_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_4[nodeIndex]) + 104);
                        i = 0;
                        for (;;) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_1 + static_cast<unsigned long>(i * 8u)) + 0)) != 0) {
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_1 + static_cast<unsigned long>(i * 8u)) + 0)) + 8)) != 0) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_1 + static_cast<unsigned long>(i * 8u)) + 0)) + 56)) != 0) {
                                        if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_1 + static_cast<unsigned long>(i * 8u)) + 0)) + 8)) + 20)) == regionNo) {
                                            return true;
                                        }
                                    }
                                }
                            }
                            if ((i + 1u) < geomNum) {
                                i = i + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            if ((nodeIndex + 1u) < nodeNum) {
                nodeIndex = nodeIndex + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

inline cpObjCollisionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpObjCollisionBase::MyDTI cpObjCollisionBase::DTI("cpObjCollisionBase", &::cpComponent::DTI, 1440ul, 0u, 1u);

MtObject* cpObjCollisionBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cpObjCollisionBase::cHitFlag::getDTI() const {
    return cpObjCollisionBase::cHitFlag::DTI;
}

inline cpObjCollisionBase::cHitFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpObjCollisionBase::cHitFlag::MyDTI cpObjCollisionBase::cHitFlag::DTI("cpObjCollisionBase::cHitFlag", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cpObjCollisionBase::cHitFlag::MyDTI::newInstance() const {
    return new (16u) cpObjCollisionBase::cHitFlag;
}

template const MtDTI& cpObjCollisionInst<128, 64>::getDTI() const;

