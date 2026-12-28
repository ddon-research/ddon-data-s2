// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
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

MtObject* cpObjCollisionBase::MyDTI::newInstance() const {
    return nullptr;
}

cpObjCollisionBase::cpObjCollisionBase() {
    mUID = 0;
    if (sObjCollision::getInstance() != nullptr) {
        mUID = sObjCollision::getInstance()->createUID();
    }
    mNodeUID = 0;
    for (u32 i = 0; i < 8; ++i) {
        mSharedUID[i] = 0;
    }
    for (u32 i = 0; i < 16; ++i) {
        mpResource[i] = nullptr;
        mpAttackParam[i] = nullptr;
    }
    mLayer = 0xffffffffffffffffu;
    initLinkCache();
    mPush = MtVector3::Zero;
    for (u32 i = 0; i < 6; ++i) {
        mDistance[i] = -1.0f;
        mPushTmp[i] = MtVector3::Zero;
        mpPushModelTmp[i] = nullptr;
    }
    mHitGroup = 9999;
    mPushGroup = 0;
    mFlag = 0;
    mInnerFlag = 0;
    mpModel = nullptr;
    mIsMotSeqColNoEntry = false;
    clearColNodeProgFlag();
}

cpObjCollisionBase::~cpObjCollisionBase() {
    deleteNodeAll();
    for (u32 i = 0; i < 16; i++) {
        if (mpResource[i] && mpResource[i]->mpAttackParam) {
            sObjCollision::getInstance()->releaseResFromObjCol(mpResource[i]);
        }
        if (mpAttackParam[i]) {
            sObjCollision::getInstance()->releaseAttackParamTable(mpAttackParam[i]);
        }
        if (mpResource[i]) {
            mpResource[i]->release();
            mpResource[i] = nullptr;
        }
        if (mpAttackParam[i]) {
            mpAttackParam[i]->release();
            mpAttackParam[i] = nullptr;
        }
    }
}

void cpObjCollisionBase::deleteNodeAll() {
    u32 Num = mNodeArray.length();
    for (u32 i = 0; i < Num; i++) {
        cHitNode* pNode = static_cast<cHitNode*>(mNodeArray[i]);
        if (pNode != nullptr) {
            sAIPawnNotice::getInstance()->reqDelHitNodeNotice(pNode);
        }
    }
    mNodeArray.deleteAll(true);
}

void cpObjCollisionBase::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpObjCollisionBase::setup() {
    cpComponent::setup();
    if (mpModel != nullptr) {
        mpModel->callbackMoveEnd.add(this, &cpObjCollisionBase::callbackMoveEnd, "");
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compSync.add(this, &cpObjCollisionBase::compSync, "");
        pRootComponent->compMoveAfter.add(this, &cpObjCollisionBase::compMoveAfter, "");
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

void cpObjCollisionBase::compSync() {
    syncCache();
}

void cpObjCollisionBase::compMoveAfter() {
    initTmpCache();
    mColNodeProgFlag = 0;
}

void cpObjCollisionBase::move() {
    mInnerFlag = 0;
    updateCache();
    updateLinkCache();
    mPushNodeArray.clear(true);
}

__attribute__((weak)) void cpObjCollisionBase::syncCache() {
    DDON_STUB("cpObjCollisionBase::syncCache")
    /* stub */
}

void cpObjCollisionBase::initTmpCache() {
    mHitCacheHandleNum[0] = 0;
    if (mHitCacheHandleTmpSize != 0) {
        unsigned int* v0_0 = mpHitCacheHandleTmp[0];
        unsigned int i0_1 = 0;
        u32 v1_2;
        for (;;) {
            v0_0[i0_1] = 0xFFFFFFFF;
            v1_2 = mHitCacheHandleTmpSize;
            if ((i0_1 + 1u) < v1_2) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
        mHitCacheHandleNum[1] = 0;
        if (v1_2 != 0) {
            unsigned int* v2_0 = mpHitCacheHandleTmp[1];
            unsigned int i2_1 = 0;
            u32 v3_2;
            for (;;) {
                v2_0[i2_1] = 0xFFFFFFFF;
                v3_2 = mHitCacheHandleTmpSize;
                if ((i2_1 + 1u) < v3_2) {
                    i2_1 += 1u;
                } else {
                    break;
                }
            }
            mHitCacheHandleNum[2] = 0;
            if (v3_2 == 0) {
                goto region_4d556a;
            } else {
                unsigned int* v4_0 = mpHitCacheHandleTmp[2];
                unsigned int i4_1 = 0;
                u32 v5_2;
                for (;;) {
                    v4_0[i4_1] = 0xFFFFFFFF;
                    v5_2 = mHitCacheHandleTmpSize;
                    if ((i4_1 + 1u) < v5_2) {
                        i4_1 += 1u;
                    } else {
                        break;
                    }
                }
                mHitCacheHandleNum[3] = 0;
                if (v5_2 == 0) {
                    goto region_4d5574;
                } else {
                    unsigned int* v6_0 = mpHitCacheHandleTmp[3];
                    unsigned int i6_1 = 0;
                    u32 v7_2;
                    for (;;) {
                        v6_0[i6_1] = 0xFFFFFFFF;
                        v7_2 = mHitCacheHandleTmpSize;
                        if ((i6_1 + 1u) < v7_2) {
                            i6_1 += 1u;
                        } else {
                            break;
                        }
                    }
                    mHitCacheHandleNum[4] = 0;
                    if (v7_2 == 0) {
                        goto region_4d557e;
                    } else {
                        unsigned int* v8_0 = mpHitCacheHandleTmp[4];
                        unsigned int i8_1 = 0;
                        u32 v9_2;
                        for (;;) {
                            v8_0[i8_1] = 0xFFFFFFFF;
                            v9_2 = mHitCacheHandleTmpSize;
                            if ((i8_1 + 1u) < v9_2) {
                                i8_1 += 1u;
                            } else {
                                break;
                            }
                        }
                        mHitCacheHandleNum[5] = 0;
                        if (v9_2 == 0) {
                            goto region_4d5588;
                        } else {
                            unsigned int* v10_0 = mpHitCacheHandleTmp[5];
                            for (unsigned int i10_1 = 0;;) {
                                v10_0[i10_1] = 0xFFFFFFFF;
                                if ((i10_1 + 1u) < mHitCacheHandleTmpSize) {
                                    i10_1 += 1u;
                                } else {
                                    break;
                                }
                            }
                            goto region_4d5588;
                        }
                    }
                }
            }
        }
    } else {
        mHitCacheHandleNum[1] = 0;
    }
    mHitCacheHandleNum[2] = 0;
    region_4d556a:;
    mHitCacheHandleNum[3] = 0;
    region_4d5574:;
    mHitCacheHandleNum[4] = 0;
    region_4d557e:;
    mHitCacheHandleNum[5] = 0;
    region_4d5588:;
    if (mHitCacheMergeSize != 0) {
        for (unsigned int i17_3 = 0;;) {
            mpHitCacheMerge[i17_3].clear();
            if ((i17_3 + 1u) < mHitCacheMergeSize) {
                i17_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cpObjCollisionBase::kill() {
}

void cpObjCollisionBase::updatePtr() {
    cpComponent::updatePtr();
    if (mpModel && !mpModel->isEnable()) {
        mpModel = nullptr;
    }
    for (u32 i = 0; i < mHitCacheSize; i++) {
        uDDOModel*& pModel = mpHitCache[i].mpAtkModel;
        if (pModel && !pModel->isEnable()) {
            pModel = nullptr;
        }
    }
    mIgnorePush.updatePtr();
    mGripAttackOnly.updatePtr();
    mIgnoreList.updatePtr();
}

void cpObjCollisionBase::killNode(u32 bank, u32 index) {
    if (bank >= 16) {
        return;
    }
    
    rObjCollision* pRes = mpResource[bank];
    if (pRes == nullptr) {
        return;
    }
    
    cCollIndex* pCollIndex = pRes->mpCollIndex->getData(index);
    if (pCollIndex == nullptr) {
        return;
    }
    
    u32 Num = mNodeArray.length();
    for (u32 i = 0; i < Num; ++i) {
        cHitNode* pNode = static_cast<cHitNode*>(mNodeArray[i]);
        if (pNode != nullptr && pNode->mpCollIndex == pCollIndex) {
            pNode->kill();
        }
    }
}

void cpObjCollisionBase::killNode(cHitNode* pNode) {
    if (pNode == nullptr) {
        return;
    }
    pNode->mKillReq = true;
}

void cpObjCollisionBase::killNodeAll() {
    if (mNodeArray.mLength != 0) {
        u32 v0_0 = mNodeArray.mLength;
        for (MtObject* * p0_1 = mNodeArray.mpArray;;) {
            cHitNode* pNode = static_cast<cHitNode*>(*p0_1);
            if (pNode != nullptr) {
                pNode->mKillReq = true;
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

cHitNode* cpObjCollisionBase::createNodeFromIndex(u32 bank, s32 index, bool MotionSync, u32 ExplicitUID) {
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

__attribute__((weak)) cHitNode* cpObjCollisionBase::createNodeCore(rObjCollision* pRes, rAttackParam* pAttackParamRes, cCollNode* pCollNode, cAttackParam* pAttackParam, cCollIndex* pSrcIndex, bool MotionSync, u32 ExplicitUID) {
    DDON_STUB("cpObjCollisionBase::createNodeCore")
    return nullptr;
}

cHitNode* cpObjCollisionBase::createNode(u32 bank, s32 NodeNo, s32 AttackNo, u32 ExplicitUID) {
    if (bank >= 16) {
        return nullptr;
    }
    cHitNode* pNode = nullptr;
    rObjCollision* pRes = mpResource[bank];
    if (pRes == nullptr || mpModel == nullptr) {
        return nullptr;
    }
    cCollNode* pCollNode = nullptr;
    cAttackParam* pAttackParam = nullptr;
    rAttackParam* pAttackParamRes = nullptr;
    if (NodeNo >= 0 && pRes->mpCollNode != nullptr && pRes->mpCollNode->getDataNum() != 0) {
        pCollNode = pRes->mpCollNode->getData(NodeNo);
    }
    if (AttackNo >= 0) {
        if (mpAttackParam[bank] == nullptr) {
            if (pRes->mpAttackParam != nullptr && pRes->mpAttackParam->getDataNum() != 0) {
                pAttackParam = pRes->mpAttackParam->getData(AttackNo);
            }
            pAttackParamRes = pRes->mpAttackParam;
        } else {
            pAttackParam = mpAttackParam[bank]->getData(AttackNo);
            pAttackParamRes = mpAttackParam[bank];
        }
    }
    if (pCollNode != nullptr) {
        pNode = createNodeCore(mpResource[bank], pAttackParamRes, pCollNode, pAttackParam, nullptr, false, ExplicitUID);
    }
    return pNode;
}

u32 cpObjCollisionBase::createNodeUID(cCollIndex* pSrcIndex) {
    u32 uid = 0;
    if (pSrcIndex) {
        if (pSrcIndex->mLinkID) {
            if (pSrcIndex->mLinkTop) {
                uid = makeUID();
                for (u32 i = 0; i < 4; i++) {
                    cObjHitCache* pCache = &mLinkCache[i];
                    if (pCache->mLinkID == pSrcIndex->mLinkID) {
                        pCache->mLinkID = pSrcIndex->mLinkID;
                        pCache->mUID = uid;
                        pCache->mTimer = 210.0f;
                        return uid;
                    }
                }
                for (u32 i = 0; i < 4; i++) {
                    cObjHitCache* pCache = &mLinkCache[i];
                    if (pCache->mLinkID == 0) {
                        pCache->mLinkID = pSrcIndex->mLinkID;
                        pCache->mUID = uid;
                        pCache->mTimer = 210.0f;
                        return uid;
                    }
                }
                f32 OldestTimer = 3.40282347e+38f;
                u32 OldestIndex = 0;
                for (u32 i = 0; i < 4; i++) {
                    cObjHitCache* pCache = &mLinkCache[i];
                    if (OldestTimer > pCache->mTimer) {
                        OldestTimer = pCache->mTimer;
                        OldestIndex = i;
                    }
                }
                cObjHitCache* pCache = &mLinkCache[OldestIndex];
                pCache->mLinkID = pSrcIndex->mLinkID;
                pCache->mUID = uid;
                pCache->mTimer = 210.0f;
                return uid;
            }
            for (u32 i = 0; i < 4; i++) {
                cObjHitCache* pCache = &mLinkCache[i];
                if (pCache->mLinkID == pSrcIndex->mLinkID) {
                    return pCache->mUID;
                }
            }
        }
        uid = makeUID();
    }
    return uid;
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

void cpObjCollisionBase::updateNode() {
    u32 Num = mNodeArray.length();
    MtArray NodeArray;
    for (u32 i = 0; i < Num; i++) {
        cHitNode* pNode = static_cast<cHitNode*>(mNodeArray[i]);
        if (pNode != nullptr) {
            if (pNode->mKillReq) {
                if (mpModel != nullptr) {
                    mpModel->callbackKillNode(pNode);
                }
                sAIPawnNotice::getInstance()->reqDelHitNodeNotice(pNode);
                delete pNode;
            } else {
                NodeArray.add(pNode);
            }
        }
    }
    mNodeArray.clear(false);
    for (u32 i = 0; i < NodeArray.length(); i++) {
        cHitNode* pNode = static_cast<cHitNode*>(NodeArray[i]);
        if (pNode != nullptr) {
            pNode->updateNode();
            mNodeArray.add(pNode);
        }
    }
}

__attribute__((weak)) void cpObjCollisionBase::entryNode() {
    DDON_STUB("cpObjCollisionBase::entryNode")
    /* stub */
}

void cpObjCollisionBase::callbackSequenceTrigger(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    if (!mIsMotSeqColNoEntry && page == 0 && static_cast<s32>(bit) >= 0 && static_cast<s32>(bit) < 30) {
        u32 bank = work / 1000;
        u32 index = work % 1000;
        if (bank < 16) {
            rObjCollision* pRes = mpResource[bank];
            if (pRes != nullptr) {
                createNodeFromIndex(bank, index, true, 0xffffffff);
            }
        }
    }
}

void cpObjCollisionBase::callbackSequenceRelease(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    if (mIsMotSeqColNoEntry || page != 0 || static_cast<s32>(bit) < 0 || static_cast<s32>(bit) > 29) {
        return;
    }
    u32 bank = work / 1000;
    u32 index = work % 1000;
    if (work > 15999) {
        return;
    }
    rObjCollision* pRes = mpResource[bank];
    if (pRes != nullptr) {
        killNode(bank, index);
    }
}

void cpObjCollisionBase::callbackSetMotion(u32 blend, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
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

void cpObjCollisionBase::callbackNodeHit(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool IsHit) {
    if (!mpModel) {
        return;
    }
    if (!pNode || !pThisNode) {
        return;
    }
    
    cpObjCollisionBase* pObjCollAtk = static_cast<cpObjCollisionBase*>(pThisNode->getOwner());
    cpObjCollisionBase* pObjCollDfd = static_cast<cpObjCollisionBase*>(pNode->getOwner());
    if (pObjCollAtk == pObjCollDfd || !pObjCollAtk || !pObjCollDfd) {
        return;
    }
    
    if (!pObjCollAtk->mpModel || !pObjCollDfd->mpModel) {
        return;
    }
    
    cHitNode* pHitNodeAtk = static_cast<cHitNode*>(pThisNode->getUserDataPtr());
    cHitNode* pHitNodeDfd = static_cast<cHitNode*>(pNode->getUserDataPtr());
    cHitGeom* pDfdGeom = nullptr;
    cHitGeom* pAtkGeom;
    
    if (pHitNodeAtk) {
        pAtkGeom = static_cast<cHitGeom*>(pHitNodeAtk->mGeomArray.at(HitGeomThisID));
        if (!pAtkGeom->mIsActive) {
            return;
        }
    }
    if (pHitNodeDfd) {
        pDfdGeom = static_cast<cHitGeom*>(pHitNodeDfd->mGeomArray.at(HitGeomID));
        if (!pDfdGeom->mIsActive) {
            return;
        }
    }
    
    if (mode == sCollision::PHASE_ENUM) {
        if (pHitNodeAtk && pHitNodeDfd) {
            u32 AtkAttr = pObjCollAtk->mpModel->replaceCollisionAttr(pHitNodeAtk->mpCollNode->getAttr(), pHitNodeAtk->mpCollNode);
            u32 DfdAttr = pObjCollDfd->mpModel->replaceCollisionAttr(pHitNodeDfd->mpCollNode->getAttr(), pHitNodeDfd->mpCollNode);
    
            calcPush(pObjCollAtk, pObjCollDfd, AtkAttr, DfdAttr, pContact, pHitNodeAtk, pHitNodeDfd);
    
            if ((AtkAttr & 0x4a3) && (DfdAttr & 0x344)) {
                if (pObjCollDfd->checkHitCache(pHitNodeAtk->mUID)) {
                    return;
                }
    
                f32 keep_frame;
                if (AtkAttr & 0x888) {
                    keep_frame = 0.0f;
                } else {
                    keep_frame = 90.0f;
                }
    
                if (pHitNodeAtk->mpAttackParam && pHitNodeAtk->mpAttackParam->mMultiHit) {
                    if (pObjCollAtk->mpModel) {
                        keep_frame = static_cast<f32>(pHitNodeAtk->mpAttackParam->mMultiHitResetTime2);
                    }
                }
    
                pObjCollDfd->addHitCacheByThread(pObjCollAtk->mpModel, pObjCollDfd->mpModel, pHitNodeAtk, pHitNodeDfd, pAtkGeom, pDfdGeom, keep_frame);
            }
        }
    }
}

__attribute__((weak)) void cpObjCollisionBase::calcPush(cpObjCollisionBase* pObjCollAtk, cpObjCollisionBase* pObjCollDfd, u32 AtkAttr, u32 DfdAttr, MtContact* pContact, cHitNode* pAtkNode, cHitNode* pDfdNode) {
    DDON_STUB("cpObjCollisionBase::calcPush")
    /* stub */
}

void cpObjCollisionBase::addHitCacheByThread(uDDOModel* pAtkModel, uDDOModel* pDfdModel, cHitNode* pAtkNode, cHitNode* pDfdNode, cHitGeom* pAtkGeom, cHitGeom* pDfdGeom, f32 keep_frame) {
    if (mpModel == nullptr) {
        return;
    }
    if (pAtkNode == nullptr || pDfdNode == nullptr) {
        return;
    }
    nObjCollision::HIT_CACHE_HANDLE Handle = 0xffffffff;
    cObjHitCache* pCache = sObjCollision::getInstance()->allocObjHitTempCache(Handle);
    if (pCache == nullptr || Handle == 0xffffffff) {
        return;
    }
    if (pCache->mUID != 0) {
        return;
    }
    u32 thread_index = sMain::getInstance()->getJobThreadIndex();
    u32 cacheindex = mHitCacheHandleNum[thread_index];
    if (mHitCacheHandleTmpSize <= cacheindex) {
        return;
    }
    if (!registHitCache(pCache, pAtkModel, pDfdModel, pAtkNode, pDfdNode, pAtkGeom, pDfdGeom, keep_frame)) {
        return;
    }
    mpHitCacheHandleTmp[thread_index][cacheindex] = Handle;
    mHitCacheHandleNum[thread_index]++;
}

bool cModelList::find(uDDOModel* pModel) {
    return sObjCollision::getInstance()->findModelList(*this, pModel);
}

const cHitGeom* cpObjCollisionBase::findClosest(const MtVector3& pos, u32 attr, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    const cHitGeom* pClosestGeom = nullptr;
    if (mpModel == nullptr) {
        return pClosestGeom;
    }
    const cHitGeom* pGeom;
    MtVector3 tmp_cpos, tmp_normal;
    f32 MinDist = 3.40282347e+38f;
    f32 dist;
    ResultHitPos = pos;
    tmp_cpos = pos;
    tmp_normal = ResultHitNormal;
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        pGeom = itr.getGeom();
        if (pGeom == nullptr || pGeom->mpNode == nullptr) {
            continue;
        }
        if (!pGeom->mIsActive) {
            continue;
        }
        u32 CollAttr = mpModel->replaceCollisionAttr(pGeom->mpNode->mpCollNode->getAttr(), pGeom->mpNode->mpCollNode);
        if (attr != 0 && (attr & CollAttr) == 0) {
            continue;
        }
        if (pGeom->mpSrcGeom == nullptr) {
            continue;
        }
        switch (pGeom->mpSrcGeom->mShape) {
        case 0: {
            const MtSphere* pSphere = pGeom->getSphere();
            if (pSphere != nullptr) {
                nDDOMath::closest(pos, *pSphere, tmp_cpos, tmp_normal);
                dist = (pos - tmp_cpos).lengthSq();
                if (dist < MinDist) {
                    ResultHitPos = tmp_cpos;
                    ResultHitNormal = tmp_normal;
                    MinDist = dist;
                    pClosestGeom = pGeom;
                }
            }
            break;
        }
        case 1: {
            const MtCapsule* pCapsule = pGeom->getCapsule();
            if (pCapsule != nullptr) {
                nDDOMath::closest(pos, *pCapsule, tmp_cpos, tmp_normal);
                dist = (pos - tmp_cpos).lengthSq();
                if (dist < MinDist) {
                    ResultHitPos = tmp_cpos;
                    ResultHitNormal = tmp_normal;
                    MinDist = dist;
                    pClosestGeom = pGeom;
                }
            }
            break;
        }
        }
    }
    return pClosestGeom;
}

const cHitGeom* cpObjCollisionBase::findIntersect(const MtLineSegment& sg, u32 attr, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    const cHitGeom* pClosestGeom = nullptr;
    if (mpModel == nullptr) {
        return pClosestGeom;
    }
    const cHitGeom* pGeom;
    MtVector3 tmp_cpos, tmp_normal;
    f32 MinDist = 3.40282347e+38f;
    f32 dist;
    ResultHitPos = sg.p1;
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        pGeom = itr.getGeom();
        if (pGeom == nullptr || pGeom->mpNode == nullptr) {
            continue;
        }
        if (!pGeom->mIsActive) {
            continue;
        }
        u32 CollAttr = mpModel->replaceCollisionAttr(pGeom->mpNode->mpCollNode->getAttr(), pGeom->mpNode->mpCollNode);
        if (attr != 0 && (CollAttr & attr) == 0) {
            continue;
        }
        if (pGeom->mpSrcGeom == nullptr) {
            continue;
        }
        switch (pGeom->mpSrcGeom->mShape) {
        case 0: {
            const MtSphere* pSphere = pGeom->getSphere();
            if (pSphere != nullptr) {
                f32 line_t;
                MtContact ContactSG;
                MtContact ContactGeom;
                bool isHit = MtCollision::find(sg, *pSphere, &line_t, &ContactSG, &ContactGeom);
                if (isHit) {
                    dist = (sg.p0 - ContactGeom.pos).lengthSq();
                    if (dist < MinDist) {
                        ResultHitPos = ContactGeom.pos;
                        ResultHitNormal = ContactGeom.normal;
                        MinDist = dist;
                        pClosestGeom = pGeom;
                    }
                }
            }
            break;
        }
        case 1: {
            const MtCapsule* pCapsule = pGeom->getCapsule();
            if (pCapsule != nullptr) {
                f32 line_t;
                MtContact ContactSG;
                MtContact ContactGeom;
                bool isHit = MtCollision::find(sg, *pCapsule, &line_t, &ContactSG, &ContactGeom);
                if (isHit) {
                    dist = (sg.p0 - ContactGeom.pos).lengthSq();
                    if (dist < MinDist) {
                        ResultHitPos = ContactGeom.pos;
                        ResultHitNormal = ContactGeom.normal;
                        MinDist = dist;
                        pClosestGeom = pGeom;
                    }
                }
            }
            break;
        }
        }
    }
    return pClosestGeom;
}

bool cpObjCollisionBase::findIntersect(const MtSphere& sphere, u32 attr, MtTypedArray<cHitGeom>& result) {
    result.clear(true);
    if (mpModel == nullptr) {
        return false;
    }
    cHitGeom* pGeom = nullptr;
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        pGeom = itr.getGeom();
        if (pGeom == nullptr || pGeom->mpNode == nullptr) {
            continue;
        }
        if (!pGeom->mIsActive) {
            continue;
        }
        u32 CollAttr = mpModel->replaceCollisionAttr(pGeom->mpNode->mpCollNode->getAttr(), pGeom->mpNode->mpCollNode);
        if (attr != 0 && (CollAttr & attr) == 0) {
            continue;
        }
        if (pGeom->mpSrcGeom == nullptr) {
            continue;
        }
        switch (pGeom->mpSrcGeom->mShape) {
        case 0: {
            const MtSphere* pSphere = pGeom->getSphere();
            if (pSphere == nullptr) {
                continue;
            }
            bool hit = MtCollision::intersect(sphere, *pSphere);
            if (hit) {
                result.add(pGeom);
            }
            break;
        }
        case 1: {
            const MtCapsule* pCapsule = pGeom->getCapsule();
            if (pCapsule == nullptr) {
                continue;
            }
            bool hit = MtCollision::intersect(*pCapsule, sphere);
            if (hit) {
                result.add(pGeom);
            }
            break;
        }
        }
    }
    return result.mLength != 0;
}

bool cpObjCollisionBase::findIntersect(const MtCapsule& capsule, u32 attr, MtTypedArray<cHitGeom>& result) {
    result.clear(true);
    if (mpModel == nullptr) {
        return false;
    }
    cHitGeom* pGeom = nullptr;
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        pGeom = itr.getGeom();
        if (pGeom == nullptr || pGeom->mpNode == nullptr) {
            continue;
        }
        if (!pGeom->mIsActive) {
            continue;
        }
        u32 CollAttr = mpModel->replaceCollisionAttr(pGeom->mpNode->mpCollNode->getAttr(), pGeom->mpNode->mpCollNode);
        if (attr != 0 && (CollAttr & attr) == 0) {
            continue;
        }
        if (pGeom->mpSrcGeom == nullptr) {
            continue;
        }
        switch (pGeom->mpSrcGeom->mShape) {
        case 0: {
            const MtSphere* pSphere = pGeom->getSphere();
            if (pSphere != nullptr) {
                bool hit = MtCollision::intersect(capsule, *pSphere);
                if (hit) {
                    result.add(pGeom);
                }
            }
            break;
        }
        case 1: {
            const MtCapsule* pCapsule = pGeom->getCapsule();
            if (pCapsule != nullptr) {
                bool hit = MtCollision::intersect(capsule, *pCapsule);
                if (hit) {
                    result.add(pGeom);
                }
            }
            break;
        }
        }
    }
    return result.mLength != 0;
}

const cHitGeom* cpObjCollisionBase::getGeom(u16 NodeIndex, u16 GeomIndex) {
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        const cHitGeom* pGeom = itr.getGeom();
        if (pGeom != nullptr) {
            if (pGeom->mpSrcNode != nullptr && pGeom->mpSrcNode->mIndex == NodeIndex && pGeom->mpSrcGeom != nullptr && pGeom->mpSrcGeom->mIndex == GeomIndex) {
                return pGeom;
            }
        }
    }
    return nullptr;
}

void cpObjCollisionBase::calcHitPos(cObjHitCache* pCache, MtVector3& HitPos, MtVector3& HitNormal) {
    if (pCache == nullptr) {
        return;
    }
    if (pCache->mpAtkModel == nullptr) {
        return;
    }
    if (pCache->mpAtkNode == nullptr) {
        return;
    }
    if (pCache->mpDfdNode == nullptr) {
        return;
    }
    if (pCache->mpAtkGeom == nullptr) {
        return;
    }
    if (pCache->mpDfdGeom == nullptr) {
        return;
    }
    if (pCache->mpAtkGeom->mpSrcGeom == nullptr) {
        return;
    }
    if (pCache->mpDfdGeom->mpSrcGeom == nullptr) {
        return;
    }
    if (pCache->mpAtkNode->getAttackParam() == nullptr) {
        return;
    }
    uDDOModel* pAtkModel = pCache->mpAtkModel;
    uDDOModel* pDfdModel = pCache->mpDfdModel;
    const cAttackParam* pAttackParam = pCache->mpAtkNode->getAttackParam();
    cHitGeom* pAtkGeom = pCache->mpAtkGeom;
    cHitGeom* pDfdGeom = pCache->mpDfdGeom;
    HitPos = MtVector3::Zero;
    HitNormal = MtVector3::AxisX;
    const MtSphere* pAtkSphere = nullptr;
    const MtSphere* pDfdSphere = nullptr;
    const MtCapsule* pAtkCapsule = nullptr;
    const MtCapsule* pDfdCapsule = nullptr;
    const MtOBB* pDfdOBB = nullptr;
    MtContact AtkContact;
    MtContact DfdContact;
    u32 AtkGeomType = pAtkGeom->mpSrcGeom->mShape;
    u32 DfdGeomType = pDfdGeom->mpSrcGeom->mShape;
    switch (AtkGeomType) {
    case 0:
        if (pAtkGeom->isInterpolate()) {
            pAtkCapsule = pAtkGeom->getInterpolateCapsule();
            AtkGeomType = 1;
        } else {
            pAtkSphere = pAtkGeom->getSphere();
        }
        break;
    case 1:
        pAtkCapsule = pAtkGeom->getCapsule();
        break;
    case 2:
        return;
    }
    switch (DfdGeomType) {
    case 0:
        if (pDfdGeom->isInterpolate()) {
            pDfdCapsule = pDfdGeom->getInterpolateCapsule();
            DfdGeomType = 1;
        } else {
            pDfdSphere = pDfdGeom->getSphere();
        }
        break;
    case 1:
        pDfdCapsule = pDfdGeom->getCapsule();
        break;
    case 2:
        pDfdOBB = pDfdGeom->getOBB();
        break;
    }
    if (AtkGeomType == 0 && DfdGeomType == 0) {
        if (pAtkSphere != nullptr && pDfdSphere != nullptr) {
            nDDOMath::closest(pAtkModel->getWorldPos(), *pDfdSphere, HitPos, HitNormal);
            MtCollision::closest(*pAtkSphere, *pDfdSphere, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = pAtkModel->getWorldPos() - pDfdModel->getWorldPos();
        }
    } else if (AtkGeomType == 0 && DfdGeomType == 1) {
        if (pAtkSphere != nullptr && pDfdCapsule != nullptr) {
            nDDOMath::closest(pAtkModel->getWorldPos(), *pDfdCapsule, HitPos, HitNormal);
            MtCollision::closest(*pAtkSphere, *pDfdCapsule, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = pAtkModel->getWorldPos() - pDfdModel->getWorldPos();
        }
    } else if (AtkGeomType == 0 && DfdGeomType == 2) {
        if (pAtkSphere != nullptr && pDfdOBB != nullptr) {
            MtCollision::closest(*pAtkSphere, *pDfdOBB, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = DfdContact.normal;
        }
    }
    if (AtkGeomType == 1 && DfdGeomType == 0) {
        if (pAtkCapsule != nullptr && pDfdSphere != nullptr) {
            nDDOMath::closest(pAtkModel->getWorldPos(), *pDfdSphere, HitPos, HitNormal);
            MtCollision::closest(*pAtkCapsule, *pDfdSphere, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = pAtkModel->getWorldPos() - pDfdModel->getWorldPos();
        }
    } else if (AtkGeomType == 1 && DfdGeomType == 1) {
        if (pAtkCapsule != nullptr && pDfdCapsule != nullptr) {
            nDDOMath::closest(pAtkModel->getWorldPos(), *pDfdCapsule, HitPos, HitNormal);
            MtCollision::closest(*pAtkCapsule, *pDfdCapsule, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = pAtkModel->getWorldPos() - pDfdModel->getWorldPos();
        }
    } else if (AtkGeomType == 1 && DfdGeomType == 2) {
        if (pAtkCapsule != nullptr && pDfdOBB != nullptr) {
            MtCollision::closest(*pAtkCapsule, *pDfdOBB, &AtkContact, &DfdContact);
            HitPos = DfdContact.pos;
            HitNormal = pAtkModel->getWorldPos() - pDfdModel->getWorldPos();
        }
    }
    MtVector3 spDir;
    if (pAtkModel->isShlBase()) {
        const uShlBase* pShlBase = static_cast<const uShlBase*>(pAtkModel);
        spDir = pShlBase->mShlMoveDir;
    } else {
        spDir = pAtkModel->getWorldMatrix(-1).m[2];
    }
    if (pAtkModel->isShlBase() && (pAttackParam->mDamageFlag & 8) == 0) {
        HitNormal = -spDir;
    }
    if (pAttackParam->mDamageFlag & 2) {
        HitNormal = -spDir;
    } else if (pAttackParam->mDamageFlag & 1) {
        HitNormal = pAtkModel->getWorldPos() - HitPos;
    }
    HitNormal = pAtkModel->callbackReplaceHitNormal(HitNormal);
    HitNormal.y = 0.0f;
    if (HitNormal.lengthSq() > 1.1920929e-07f) {
        HitNormal.setLength(1.0f);
    }
    MtMatrix DamageAngle;
    DamageAngle.setRotateY(pAttackParam->mDamageAngle * 0.0174532942f);
    HitNormal = HitNormal.transformNormal(DamageAngle);
}

__attribute__((weak)) bool cpObjCollisionBase::isFriendHitAttr(u32 AtkHitGroup, u32 DfdHitGroup) {
    DDON_STUB("cpObjCollisionBase::isFriendHitAttr")
    return {};
}

void cpObjCollisionBase::allHangedRemove() {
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

void cpObjCollisionBase::setLayerBit(u64 bit) {
    mLayer = bit;
}

void cpObjCollisionBase::setLayerOn(u32 no, bool on) {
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
    return ((mLayer >> (no & 63u)) & 1ul) != 0;
}

void cpObjCollisionBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    cGeomIterator itr;
    for (itr.begin(this, 0); !itr.isEnd(); itr.next()) {
        cHitGeom* pGeom = itr.getGeom();
        if (pGeom != nullptr) {
            pGeom->applyWorldOffset(offset, absolute_offset);
        }
    }
}

void cpObjCollisionBase::makeSharedUID() {
    for (u32 i = 0; i < 8; ++i) {
        mSharedUID[i] = makeUID();
    }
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

void cpObjCollisionBase::initCache() {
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

bool cpObjCollisionBase::checkRange(cObjHitCache* pCache) {
    if (pCache == nullptr) {
        return false;
    }
    if (pCache->mpAtkNode == nullptr) {
        return false;
    }
    if (pCache->mpAtkNode->getObjCollision() == nullptr) {
        return false;
    }
    if (pCache->mpAtkNode->mpObjCollision->mpModel == nullptr) {
        return false;
    }
    MtVector3 org_pos;
    MtVector3 hit_pos;
    MtVector3 hit_normal;
    MtVector3 dir;
    MtVector3 dirXZ;
    MtVector3 dirYZ;
    MtMatrix& mat = pCache->mpDfdGeom->mRangeCheckMat;
    bool xz_hit = false;
    const cAttackParam* pAttackParam = pCache->mpAtkNode->mpAttackParam;
    if (pAttackParam == nullptr) {
        return false;
    }
    calcHitPos(pCache, hit_pos, hit_normal);
    dirXZ = hit_normal.transformNormal(mat.transpose());
    dirXZ.y = 0.0f;
    if (dirXZ.lengthSq() < 1.1920929e-07f) {
        return false;
    }
    dirXZ = dirXZ.normalizeFast();
    MtVector3 ang0s;
    MtVector3 ang0e;
    f32 start;
    f32 end;
    start = pCache->mpDfdGeom->mpSrcGeom->mAngle0.x;
    end = pCache->mpDfdGeom->mpSrcGeom->mAngle0.y;
    if (start > end) {
        f32 tmp = start;
        start = end;
        end = tmp;
    }
    ang0s.x = sinf(start * 0.0174532942f);
    ang0s.y = 0.0f;
    ang0s.z = cosf(start * 0.0174532942f);
    ang0e.x = sinf(end * 0.0174532942f);
    ang0e.y = 0.0f;
    ang0e.z = cosf(end * 0.0174532942f);
    MtVector3 op0 = ang0s.outerProduct(dirXZ);
    MtVector3 op1 = dirXZ.outerProduct(ang0e);
    if (op0.innerProduct(op1) > 0.0f && op0.y > 0.0f) {
        xz_hit = true;
    }
    if (pCache->mpDfdGeom->mpSrcGeom->mShape == 1 || !xz_hit) {
        return xz_hit;
    }
    {
        MtMatrix mat2;
        nDDOMath::calcRotateVectorYZPos(mat2, mat.m[1], hit_normal, mat.m[3]);
        dirYZ = hit_normal.transformNormal(mat2.transpose());
        dirYZ.x = 0.0f;
        if (dirYZ.lengthSq() < 1.1920929e-07f) {
            xz_hit = false;
            return xz_hit;
        }
        dirYZ = dirYZ.normalizeFast();
        MtVector3 ang1s;
        MtVector3 ang1e;
        start = pCache->mpDfdGeom->mpSrcGeom->mAngle1.x;
        end = pCache->mpDfdGeom->mpSrcGeom->mAngle1.y;
        if (start > end) {
            f32 tmp = start;
            start = end;
            end = tmp;
        }
        ang1s.x = 0.0f;
        ang1s.y = -sinf(start * 0.0174532942f);
        ang1s.z = cosf(start * 0.0174532942f);
        ang1e.x = 0.0f;
        ang1e.y = -sinf(end * 0.0174532942f);
        ang1e.z = cosf(end * 0.0174532942f);
        MtVector3 op0 = ang1s.outerProduct(dirYZ);
        MtVector3 op1 = dirYZ.outerProduct(ang1e);
                if (op0.innerProduct(op1) > 0.0f && op0.x > 0.0f) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void cpObjCollisionBase::executeCallback(cObjHitCache* pCache) {
    DDON_STUB("cpObjCollisionBase::executeCallback")
    /* stub */
}

bool cpObjCollisionBase::isThrough(uDDOModel* pAtkModel, uDDOModel* pDfdModel) const {
    if (pAtkModel == nullptr || pDfdModel == nullptr) {
        return true;
    }
    MtVector3 JntPosAtk = pAtkModel->getWorldPos();
    MtVector3 JntPosDfd = pDfdModel->getWorldPos();
    uModel::Joint* pJntAtk = pAtkModel->getJointFromNo(0);
    uModel::Joint* pJntDfd = pDfdModel->getJointFromNo(0);
    if (pJntAtk != nullptr) {
        JntPosAtk = pJntAtk->getWorldPos();
    }
    if (pJntDfd != nullptr) {
        JntPosDfd = pJntDfd->getWorldPos();
    }
    if (pAtkModel->mIsAimCheck) {
        JntPosAtk = pAtkModel->mPos;
    }
    if (pAtkModel->mIsCoreSearch) {
        JntPosAtk = pAtkModel->mPos;
    }
    JntPosAtk += MtVector3::AxisY * 100.0f;
    JntPosDfd += MtVector3::AxisY * 100.0f;
    MtLineSegment sg;
    sg.p0 = JntPosAtk;
    sg.p1 = JntPosDfd;
    u32 filter = 0x20070000;
    if (pDfdModel->isEnemy()) {
        if ((pDfdModel->mObjStatus & 0x80000000ul) || (pDfdModel->mObjStatusOld & 0x80000000ul)) {
            return true;
        }
    }
    if (pAtkModel->mIsAimCheck) {
        filter |= 0x101;
    }
    sCollision::Param param(0x7FFFFFFFu, 0x3FFFFFFFu, nullptr, 0, 10, nullptr, true, 1, 0, true);
    param.setCollisionTarget(1, filter, 1, true);
    sCollision::TriangleInfo tri;
    bool isBothSide = false;
    u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, isBothSide, &tri, param);
    if (hit != 0) {
        if (pDfdModel->isKindOf(uOmModel::DTI)) {
            uOmModel* pOmModel = static_cast<uOmModel*>(pDfdModel);
            for (u32 type = 0; type < 2; type++) {
                for (u32 index = 0; index <= 1; index++) {
                    if (pOmModel->getSBCHandle(type, index) == tri.SbcHandle) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return true;
}

bool cpObjCollisionBase::checkList(cHitInfo* pHitInfo) {
    if (!pHitInfo) {
        return true;
    }
    bool hit = !mIgnorePush.find(pHitInfo->mpDfdModel);
    uDDOModel* pAtkModel = pHitInfo->mpAtkModel;
    if (pAtkModel && pAtkModel->isShlBase()) {
        uShlBase* pShl = static_cast<uShlBase*>(pAtkModel);
        if (pHitInfo->getAttackParam() && (pHitInfo->getAttackParam()->mFlag3 & 0x200000)) {
            pAtkModel = pShl->getOwner();
        }
    }
    if (pAtkModel && pAtkModel->getObjCollisionPtr()) {
        if (pAtkModel->getObjCollisionPtr()->mIgnoreList.find(pHitInfo->mpDfdModel)) {
            hit = false;
        }
    }
    if (pHitInfo->getAttackParam()) {
        if ((pHitInfo->getAttackParam()->mFlag3 & 1) && pAtkModel) {
            if (pAtkModel->getObjCollisionPtr()) {
                if (!pAtkModel->getObjCollisionPtr()->mGripAttackOnly.find(pHitInfo->mpDfdModel)) {
                    hit = false;
                }
            }
        }
    }
    if (pHitInfo->getAttackParam()) {
        if ((pHitInfo->getAttackParam()->mFlag3 & 0x1000) && pAtkModel) {
            if (pAtkModel->getObjCollisionPtr()) {
                if (pAtkModel->getObjCollisionPtr()->mHangedList.find(pHitInfo->mpDfdModel)) {
                    hit = false;
                }
            }
        }
    }
    if (pHitInfo->getAttackParam()) {
        if ((pHitInfo->getAttackParam()->mFlag3 & 0x80000) && pAtkModel) {
            if (pAtkModel->getObjCollisionPtr()) {
                if (!pAtkModel->getObjCollisionPtr()->mHangedList.find(pHitInfo->mpDfdModel)) {
                    hit = false;
                }
            }
        }
    }
    if (pHitInfo->getAttackParam()) {
        if (pHitInfo->getAttackParam()->mFlag3 & 0x1000000) {
            if (!pHitInfo->mpDfdModel->isObjStatus(512)) {
                hit = false;
            }
        }
    }
    return hit;
}

bool cpObjCollisionBase::isCollisionGeomActive(u32 regionNo) const {
    u32 nodeNum = mNodeArray.length();
    for (u32 nodeIndex = 0; nodeIndex < nodeNum; nodeIndex++) {
        cHitNode* pNode = static_cast<cHitNode*>(mNodeArray[nodeIndex]);
        if (pNode != nullptr) {
            const cCollNode* pCollNode = pNode->mpCollNode;
            if (pCollNode != nullptr) {
                u32 geomNum = pNode->mGeomArray.length();
                for (u32 i = 0; i < geomNum; i++) {
                    const cHitGeom* pGeom = static_cast<cHitGeom*>(pNode->mGeomArray[i]);
                    if (pGeom != nullptr && pGeom->mpSrcGeom != nullptr) {
                        if (pGeom->mIsActive) {
                            if (pGeom->mpSrcGeom->mRegionNo == regionNo) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

nObjCollision::HIT_GROUP_BIT cpObjCollisionBase::getHitGroupAtk(cHitInfo* pHitInfo) {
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
    if (pHitInfoAfter != nullptr) {
        if (pHitInfoAfter->mCommonInfo.mpDfdModel != nullptr) {
            if (pHitInfoAfter->mCommonInfo.mpDfdModel->getObjCollisionPtr() != nullptr) {
                return static_cast<nObjCollision::HIT_GROUP_BIT>(static_cast<unsigned int>(1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pHitInfoAfter->mCommonInfo.mpDfdModel->getObjCollisionPtr()) + 704)) & 31)));
            }
        }
    }
    return nObjCollision::HIT_GROUP_NONE_B;
}

bool cpObjCollisionBase::isAttackHitSub(u32 filter, bool test) {
    if ((filter & 0xff000000) == 0x01000000) {
        filter = makeOpponentHitGroupMask(filter);
    }
    cHitFlag *pHitFlag = test ? &mHitTestFlag : &mHitFlag;
    return (pHitFlag->mAttackHit & filter) != 0;
}

MtObject* cHitInfo::MyDTI::newInstance() const {
    return new (16u) cHitInfo;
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
        if (mpAtkModel->mIsShlBase) {
            return static_cast<uShlBase*>(mpAtkModel)->getOwner();
        } else {
            return mpAtkModel;
        }
    } else {
        return nullptr;
    }
}

bool cHitInfo::isAttackerShl() const {
    if (mpAtkModel != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpAtkModel->mUnitId) & 32) >> 5);
    } else {
        return false;
    }
}

void cpObjCollisionBase::doBitCommand(u32 index, u32 commandSet) {
    mLayer = static_cast<unsigned int>(mBitCtrl.doBitCommand(index, commandSet));
}

void cpObjCollisionBase::setBitTableRes(rBitTable* pRes) {
    mBitCtrl.setResource(pRes);
}

MtObject* cpObjCollisionBase::cHitFlag::MyDTI::newInstance() const {
    return new (16u) cpObjCollisionBase::cHitFlag;
}

MtObject* cModelList::MyDTI::newInstance() const {
    return new (16u) cModelList;
}

void cModelList::add(uDDOModel* pModel) {
    sObjCollision::getInstance()->addModelList(*this, pModel);
}

void cModelList::add_unsafe(uDDOModel* pModel) {
    for (u32 i = 0; i < mModelList.length(); i++) {
        if (mModelList[i] == pModel) {
            return;
        }
    }
    if (mModelList.length() == 0) {
        mModelList.add(pModel);
        return;
    }
    for (u32 i = 0; i < mModelList.length(); i++) {
        if (mModelList[i] == nullptr) {
            mModelList[i] = pModel;
            return;
        }
    }
    mModelList.add(pModel);
}

void cModelList::remove(uDDOModel* pModel) {
    sObjCollision::getInstance()->removeModelList(*this, pModel);
}

void cModelList::remove_unsafe(uDDOModel* pModel) {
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

void cModelList::clear() {
    sObjCollision::getInstance()->clearModelList(*this);
}

void cModelList::clear_unsafe() {
    for (u32 i = 0; i < mModelList.length(); i++) {
        mModelList[i] = nullptr;
    }
}

const MtDTI& cpObjCollisionBase::getDTI() const {
    return cpObjCollisionBase::DTI;
}

const MtDTI& cHitInfo::getDTI() const {
    return cHitInfo::DTI;
}

const MtDTI& cModelList::getDTI() const {
    return cModelList::DTI;
}

const MtDTI& cpObjCollisionBase::cHitFlag::getDTI() const {
    return cpObjCollisionBase::cHitFlag::DTI;
}

inline cpObjCollisionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpObjCollisionBase::MyDTI cpObjCollisionBase::DTI("cpObjCollisionBase", &::cpComponent::DTI, 1440ul, 0u, 1u);

inline cHitInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitInfo::MyDTI cHitInfo::DTI("cHitInfo", &::MtObject::DTI, 1792ul, 0u, 0u);

inline cpObjCollisionBase::cHitFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpObjCollisionBase::cHitFlag::MyDTI cpObjCollisionBase::cHitFlag::DTI("cpObjCollisionBase::cHitFlag", &::MtObject::DTI, 56ul, 0u, 0u);

inline cModelList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cModelList::MyDTI cModelList::DTI("cModelList", &::MtObject::DTI, 40ul, 0u, 0u);

template <unsigned int chachSize, unsigned int chachTempSize>
void* cpObjCollisionInst<chachSize, chachTempSize>::operator new(size_t sz, u32 align) {
    return ::cpObjCollisionInst<chachSize, chachTempSize>::getAllocator()->memAlloc(sz, align, ::cpObjCollisionInst<chachSize, chachTempSize>::DTI.MtDTI::getID());
}

template void* cpObjCollisionInst<128, 64>::operator new(long unsigned int, unsigned int);

template void* cpObjCollisionInst<64, 8>::operator new(long unsigned int, unsigned int);

template const MtDTI& cpObjCollisionInst<128, 64>::getDTI() const;

