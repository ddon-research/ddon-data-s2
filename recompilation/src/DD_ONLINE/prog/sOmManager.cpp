// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "sOmManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cComponentManager.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cScenario.h"
#include "cScenarioElement.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpOmComponent.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rCollision.h"
#include "rEffectProvider.h"
#include "rEventParam.h"
#include "rGatheringItem.h"
#include "rObjCollision.h"
#include "rOmKey.h"
#include "rOmLoadList.h"
#include "rOmParam.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "rTable.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uOmInstancing.h"
#include "uOmModel.h"
#include "uPlayer.h"
#include "../../XFramework/uScreenSpace.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 keyTypeTbl[86] = {
    511000,
    522413,
    511001,
    522413,
    511002,
    522413,
    511050,
    522413,
    511051,
    522413,
    511052,
    522413,
    511070,
    522403,
    511071,
    522403,
    511072,
    522403,
    511080,
    522403,
    511150,
    522413,
    511090,
    522403,
    511120,
    522403,
    511121,
    522413,
    510272,
    522413,
    510273,
    522400,
    510320,
    522400,
    510321,
    522403,
    510350,
    522400,
    510351,
    522413,
    510370,
    522403,
    510371,
    522403,
    510372,
    522413,
    510353,
    522413,
    510410,
    522400,
    510411,
    522410,
    510412,
    522403,
    510413,
    522413,
    510280,
    522400,
    510281,
    522410,
    510282,
    522400,
    510283,
    522410,
    510290,
    522403,
    510291,
    522413,
    510292,
    522403,
    510293,
    522413,
    510294,
    522403,
    510295,
    522413,
    511053,
    522410,
    511223,
    522410,
    511233,
    522413,
    511181,
    522413,
    511250,
    522413,
};

static const u32 keyColorTbl[42] = {
    1027,
    2,
    1028,
    2,
    1029,
    2,
    1030,
    2,
    1031,
    2,
    1032,
    2,
    1033,
    2,
    1034,
    2,
    1035,
    2,
    1038,
    2,
    1040,
    2,
    1047,
    2,
    1048,
    2,
    7578,
    2,
    1048,
    2,
    1037,
    0,
    1041,
    0,
    1042,
    0,
    7589,
    0,
    7590,
    0,
    7591,
    0,
};

static const s32 sOmManager__BadPicth[5] = {
    -200,
    -100,
    0,
    100,
    200,
};

static u32 sOmManager__OmParamTblNum[64];

static u32 sOmManager__OmParamTbl[64][64][2];

const MtDTI& sOmManager::getDTI() const {
    return sOmManager::DTI;
}

void* sOmManager::operator new(size_t sz, u32 align) {
    return sOmManager::getAllocator()->memAlloc(sz, align, sOmManager::DTI.getID());
}

bool sOmManager::addOmArcLoader(s32 omID, u32 thisID, f32 len, u32 prio, bool bOmIns) {
    s32 index = findLoader(omID);
    if (index < 0) {
        cOmArcLoader* pload = new (16) cOmArcLoader;
        pload->reqLoad(omID, len, prio);
        pload->addRefCnt();
        mArcLoader.add(pload);
        return true;
    }
    cOmArcLoader* pload = mArcLoader[index];
    pload->addRefCnt();
    if (pload->mLoadLength > len) {
        pload->mLoadLength = len;
    }
    return false;
}

bool sOmManager::isEnableArc(s32 omID) {
    if (omID == 0x7f990) {
        return true;
    }
    lock();
    s32 lindex = findLoader(omID);
    if (lindex != -1) {
        cOmArcLoader* pload = mArcLoader[lindex];
        bool ret = pload->isEnableArc();
        unlock();
        return ret;
    }
    unlock();
    return false;
}

void sOmManager::addOmArcLoaderLock(s32 omID, u32 thisID, f32 len, u32 prio, bool bOmIns) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (addOmArcLoader(omID, u32(), len, prio, false)) {
            mbSortLoader = true;
        }
    } else {
        if (addOmArcLoader(omID, thisID, len, prio, false)) {
            mbSortLoader = true;
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sOmManager::releaseOmArcLoaderLock(s32 omID, u32 thisID) {
    lock();
    releaseOmArcLoader(omID, thisID);
    mbSortLoader = true;
    unlock();
}

void sOmManager::releaseOmArcLoaderAll() {
    if (mArcLoader.mAutoDelete) {
        u32 v3_0;
        if (mArcLoader.mLength != 0) {
            u32 v0_0 = mArcLoader.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mArcLoader.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mArcLoader.mpArray[i0_3];
                    v1_0 = mArcLoader.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mArcLoader.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mArcLoader.mLength = 0;
    if (mbLoadNyoro) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mbLoadNyoro = false;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        (sOmManager::mpInstance)->mArcNyoro.cArcLoaderBase::releaseArc();
    }
}

cOmControl* sOmManager::createOmCtrl(s32 omID, bool isQuest, u32 questNo, s32 stageNo) {
    if (omID > 0) {
        cOmParam* pparam = sOmManager::getInstance()->findOmParam(omID);
        if (pparam != nullptr) {
            if (pparam->mDetailBehavior & 0x10u) {
                cOmControl* pctrl = sOmManager::getInstance()->createOmInsCtrl(omID);
                if (pctrl == nullptr) {
                    return nullptr;
                }
                pctrl->mpOmParam = pparam;
                pctrl->mbOmIns = true;
                return pctrl;
            }
        }
    }
    
    cOmControl* pctrl = new (16u) cOmControl;
    if (pctrl == nullptr) {
        return nullptr;
    }
    
    if (isQuest) {
        pctrl->mIsQuest = true;
        pctrl->mQuestNo = questNo;
        pctrl->mStageNo = stageNo;
    }
    
    lock();
    mAddOmCtrlArray.add(pctrl);
    unlock();
    
    return pctrl;
}

void sOmManager::releaseOmCtrl(cOmControl* pctrl) {
    if (pctrl != nullptr) {
        const cOmParam* pparam = pctrl->getOmParam();
        if (pparam != nullptr) {
            if ((pparam->mDetailBehavior & 16u) != 0) {
                releaseOmInsCtrl(pctrl);
                return;
            } else {
                if ((pparam->mUseComponent & 2u) != 0) {
                    uOmModel* puom = static_cast<uOmModel*>(pctrl->getUnit());
                    if (puom != nullptr) {
                        if (puom->mComponentMgr.getRootComponent() != nullptr) {
                            cpComponent* t0 = puom->mComponentMgr.getRootComponent()->find(cpOmDoor::DTI, true, true);
                            if (t0 != nullptr) {
                                static_cast<cpOmBase*>(t0)->setLinkNavEnd(true);
                            }
                        }
                    }
                }
                if (static_cast<unsigned int>(pparam->mOmID - 522232) <= 4) {
                    uOmModel* puom = static_cast<uOmModel*>(pctrl->getUnit());
                    if (puom != nullptr) {
                        if (puom->mComponentMgr.getRootComponent() != nullptr) {
                            cpComponent* t1 = puom->mComponentMgr.getRootComponent()->find(cpOmBadStatus::DTI, true, true);
                            if (t1 != nullptr) {
                                static_cast<cpOmBadStatus*>(t1)->killBadStatus();
                            }
                        }
                    }
                }
            }
        }
    } else {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            goto region_7fcc80;
        }
    }
    u32 v3_0;
    v3_0 = mDelOmCtrlArray.mLength;
    if (v3_0 != 0) {
        MtObject* * v3_2 = mDelOmCtrlArray.mpArray;
        unsigned int i3_1 = 0;
        for (;;) {
            if (pctrl == v3_2[i3_1]) {
                break;
            } else {
                if ((i3_1 + 1u) < v3_0) {
                    i3_1 = i3_1 + 1u;
                } else {
                    goto region_7fcb78;
                }
            }
        }
        if (i3_1 != 0xFFFFFFFFu) {
            goto region_7fcc58;
        }
    }
    region_7fcb78:;
    returnTicket(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pctrl) + 224));
    u32 t2;
    t2 = mDelOmCtrlArray.mLength;
    u32 t3;
    t3 = mDelOmCtrlArray.mBufsiz;
    if (t2 < t3) {
        mDelOmCtrlArray.mLength = t2 + 1u;
        mDelOmCtrlArray.mpArray[t2] = static_cast<MtObject*>(pctrl);
    } else {
        void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
        memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
        memcpy(t4, static_cast<const void*>(mDelOmCtrlArray.mpArray), static_cast<size_t>(mDelOmCtrlArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelOmCtrlArray.mpArray));
        mDelOmCtrlArray.mpArray = static_cast<MtObject* *>(t4);
        mDelOmCtrlArray.mBufsiz = t3 + 32u;
        u32 t5 = mDelOmCtrlArray.mLength;
        mDelOmCtrlArray.mLength = t5 + 1u;
        mDelOmCtrlArray.mpArray[t5] = static_cast<MtObject*>(pctrl);
    }
    pctrl->reqKillCtrl();
    region_7fcc58:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    } else {
        return;
    }
    region_7fcc80:;
    abort();
}

cOmControl* sOmManager::getOmCtrl(u32 uniqueId) {
    if (mRefOmCtrlArray.mLength != 0) {
        u32 i = 0;
        do {
            cOmControl* p = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i)]);
            if (p != nullptr) {
                if (p->mLot.mUniqueId == uniqueId) {
                    return p;
                }
            }
            i += 1u;
        } while (i < mRefOmCtrlArray.mLength);
    }
    return nullptr;
}

cOmControl* sOmManager::getOmCtrlFromIndex(u32 index) {
    if (index < mRefOmCtrlArray.mLength) {
        return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)]);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sOmManager::moveControl() {
    DDON_STUB("sOmManager::moveControl")
    /* stub */
}

void sOmManager::linkControl(cOmControl* pctrl) {
    if (pctrl == nullptr) {
        return;
    }
    sOmManager* v1_5 = sOmManager::getInstance();
    u32 num = v1_5->mRefOmCtrlArray.mLength;
    if (num != 0) {
        MtObject* * v1_2 = v1_5->mRefOmCtrlArray.getBuffer();
        for (unsigned int i1_3 = 0;;) {
            cOmControl* pctrl2 = static_cast<cOmControl*>(v1_2[static_cast<int>(i1_3)]);
            if (pctrl2 != nullptr) {
                unsigned long v2_0 = pctrl2->mLot.mUniqueId;
                if (pctrl->mLot.mUID[0] == v2_0) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v2_0 == pctrl->mLot.mUID[1]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v2_0 == pctrl->mLot.mUID[2]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v2_0 == pctrl->mLot.mUID[3]) {
                    pctrl2->mCtrlRno = 1;
                }
            }
            if (num != (i1_3 + 1u)) {
                i1_3 += 1u;
            } else {
                break;
            }
        }
    }
    sOmManager* v8_5;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        v8_5 = v1_5;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            v8_5 = sOmManager::getInstance();
        } else {
            abort();
            return;
        }
    }
    if (v8_5->mAddOmCtrlArray.mLength != 0) {
        MtObject* * v9_0 = v8_5->mAddOmCtrlArray.getBuffer();
        unsigned int i9_2 = 0;
        num = v8_5->mAddOmCtrlArray.mLength;
        for (;;) {
            cOmControl* pctrl2 = static_cast<cOmControl*>(v9_0[static_cast<int>(i9_2)]);
            if (pctrl2 != nullptr) {
                unsigned long v10_2 = pctrl2->mLot.mUniqueId;
                if (pctrl->mLot.mUID[0] == v10_2) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v10_2 == pctrl->mLot.mUID[1]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v10_2 == pctrl->mLot.mUID[2]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v10_2 == pctrl->mLot.mUID[3]) {
                    pctrl2->mCtrlRno = 1;
                }
            }
            if (num != (i9_2 + 1u)) {
                i9_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sOmManager::linkLink(cOmControl* pctrl) {
    if (pctrl == nullptr) {
        return;
    }
    sOmManager* v1_5 = sOmManager::getInstance();
    u32 num = v1_5->mRefOmCtrlArray.mLength;
    if (num != 0) {
        MtObject* * v1_2 = v1_5->mRefOmCtrlArray.getBuffer();
        for (unsigned int i1_3 = 0;;) {
            cOmControl* pctrl2 = static_cast<cOmControl*>(v1_2[static_cast<int>(i1_3)]);
            if (pctrl2 != nullptr) {
                unsigned long v2_0 = pctrl2->mLot.mUniqueId;
                if (pctrl->mLot.mUID[0] == v2_0) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v2_0 == pctrl->mLot.mUID[1]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v2_0 == pctrl->mLot.mUID[2]) {
                    pctrl2->mCtrlRno = 1;
                }
            }
            if (num != (i1_3 + 1u)) {
                i1_3 += 1u;
            } else {
                break;
            }
        }
    }
    sOmManager* v7_5;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        v7_5 = v1_5;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            v7_5 = sOmManager::getInstance();
        } else {
            abort();
            return;
        }
    }
    if (v7_5->mAddOmCtrlArray.mLength != 0) {
        MtObject* * v8_0 = v7_5->mAddOmCtrlArray.getBuffer();
        unsigned int i8_2 = 0;
        num = v7_5->mAddOmCtrlArray.mLength;
        for (;;) {
            cOmControl* pctrl2 = static_cast<cOmControl*>(v8_0[static_cast<int>(i8_2)]);
            if (pctrl2 != nullptr) {
                unsigned long v9_2 = pctrl2->mLot.mUniqueId;
                if (pctrl->mLot.mUID[0] == v9_2) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v9_2 == pctrl->mLot.mUID[1]) {
                    pctrl2->mCtrlRno = 1;
                }
                if (v9_2 == pctrl->mLot.mUID[2]) {
                    pctrl2->mCtrlRno = 1;
                }
            }
            if (num != (i8_2 + 1u)) {
                i8_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sOmManager::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    u32 num;
    u32 cnt;
    num = mRefOmCtrlArray.length();
    for (cnt = 0; cnt < num; cnt++) {
        cOmControl* pctrl = mRefOmCtrlArray[cnt];
        if (pctrl != nullptr) {
            const cOmParam* pparam = pctrl->getOmParam();
            if (pparam != nullptr) {
                if ((pparam->mUseComponent & 0xA040000u) == 0) {
                    MtMatrix mat;
                    mat.setRotateQuaternion(pctrl->mLot.mQuat);
                    mat.m[3] = MtVector4(sWorldOffset::getInstance()->getOffsetPos(pctrl->mLot.mPos), 1.0f);
                    pctrl->updateSbc(mat);
                }
            }
        }
    }
    num = mTreeIns.length();
    for (cnt = 0; cnt < num; cnt++) {
        cOmTreeControl* pctrl = mTreeIns[cnt];
        if (pctrl != nullptr) {
            MtMatrix mat;
            mat.setRotateQuaternion(pctrl->mQuat);
            mat.m[3] = MtVector4(sWorldOffset::getInstance()->getOffsetPos(pctrl->mPos), 1.0f);
            pctrl->updateSbc(mat);
        }
    }
    num = mOmIns.length();
    for (cnt = 0; cnt < num; cnt++) {
        cOmControl* pctrl = mOmIns[cnt];
        if (pctrl != nullptr) {
            MtMatrix mat;
            mat.setRotateQuaternion(pctrl->mLot.mQuat);
            mat.m[3] = MtVector4(sWorldOffset::getInstance()->getOffsetPos(pctrl->mLot.mPos), 1.0f);
            pctrl->updateSbc(mat);
        }
    }
}

cOmControl* sOmManager::createOmInsCtrl(s32 omID) {
    cOmControl* pctrl = new (16u) cOmControl;
    if (pctrl == nullptr) {
        return nullptr;
    }
    
    if (mThreadSafe | cSystem::mJobSafe) {
        mCS.lock();
    }
    pctrl->mCtrlType = 1u;
    mOmIns.add(pctrl);
    if (mThreadSafe | cSystem::mJobSafe) {
        mCS.unlock();
    }
    return pctrl;
}

void sOmManager::releaseOmInsCtrl(cOmControl* pctrl) {
    if (pctrl != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        u32 v0_0 = mDelOmIns.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_2 = mDelOmIns.mpArray;
            unsigned int i0_1 = 0;
            for (;;) {
                if (pctrl == v0_2[i0_1]) {
                    break;
                } else {
                    if ((i0_1 + 1u) < v0_0) {
                        i0_1 = i0_1 + 1u;
                    } else {
                        returnTicket(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pctrl) + 224));
                        u32 t0 = mDelOmIns.mLength;
                        u32 t1 = mDelOmIns.mBufsiz;
                        if (t0 < t1) {
                            mDelOmIns.mLength = t0 + 1u;
                            mDelOmIns.mpArray[t0] = static_cast<MtObject*>(pctrl);
                        } else {
                            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                            memcpy(t2, static_cast<const void*>(mDelOmIns.mpArray), static_cast<size_t>(mDelOmIns.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelOmIns.mpArray));
                            mDelOmIns.mpArray = static_cast<MtObject* *>(t2);
                            mDelOmIns.mBufsiz = t1 + 32u;
                            u32 t3 = mDelOmIns.mLength;
                            mDelOmIns.mLength = t3 + 1u;
                            mDelOmIns.mpArray[t3] = static_cast<MtObject*>(pctrl);
                        }
                        pctrl->reqKillCtrl();
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                        return;
                    }
                }
            }
            if (i0_1 != 0xFFFFFFFFu) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            }
        }
    } else {
        return;
    }
    returnTicket(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pctrl) + 224));
    u32 t0 = mDelOmIns.mLength;
    u32 t1 = mDelOmIns.mBufsiz;
    if (t0 < t1) {
        mDelOmIns.mLength = t0 + 1u;
        mDelOmIns.mpArray[t0] = static_cast<MtObject*>(pctrl);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mDelOmIns.mpArray), static_cast<size_t>(mDelOmIns.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelOmIns.mpArray));
        mDelOmIns.mpArray = static_cast<MtObject* *>(t2);
        mDelOmIns.mBufsiz = t1 + 32u;
        u32 t3 = mDelOmIns.mLength;
        mDelOmIns.mLength = t3 + 1u;
        mDelOmIns.mpArray[t3] = static_cast<MtObject*>(pctrl);
    }
    pctrl->reqKillCtrl();
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

uOmSwingInstancing* sOmManager::getOmInsUnit(s32 omID) {
    if (mpuOmIns.mLength != 0) {
        u32 ucnt = 0;
        do {
            uOmSwingInstancing* puins = static_cast<uOmSwingInstancing*>(mpuOmIns.getBuffer()[static_cast<int>(ucnt)]);
            if (puins != nullptr) {
                if (puins->mOmID == omID) {
                    return puins;
                }
            }
            ucnt += 1u;
        } while (ucnt < mpuOmIns.mLength);
    }
    return nullptr;
}

uOmSwingInstancing* sOmManager::createOmInsUnit(s32 omID) {
    cOmParam* pparam = sOmManager::getInstance()->findOmParam(omID);
    if (pparam == nullptr) {
        return nullptr;
    }
    
    uOmSwingInstancing* puins = new (16u) uOmSwingInstancing;
    if (puins == nullptr) {
        return nullptr;
    }
    
    puins->mWorldOffset = sWorldOffset::getInstance()->getWorldOffset();
    puins->mWorldAbsOffset = sWorldOffset::getInstance()->getWorldAbsoluteOffset();
    if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        puins->applyWorldOffset(puins->mWorldAbsOffset, MtVector3::Zero);
    }
    
    puins->mOmID = omID;
    
    lock();
    mpuOmIns.add(puins);
    unlock();
    
    if (pparam->isOmStatus(0x80u)) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_OBJ), puins, sUnitExt::GPT_OBJ);
    } else {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_OBJ2), puins, sUnitExt::GPT_OBJ2);
    }
    
    return puins;
}

void sOmManager::deleteOmInsUnit(uOmSwingInstancing* puins) {
    if (puins == nullptr) {
        return;
    }
    lock();
    mpuOmIns.erase(puins);
    puins->kill();
    unlock();
}

cOmTreeControl* sOmManager::createTreeInsCtrl(s32 omID) {
    if (omID <= 0) {
        return nullptr;
    }
    
    cOmParam* pparam = sOmManager::getInstance()->findOmParam(omID);
    if (pparam == nullptr) {
        return nullptr;
    }
    
    cOmTreeControl* pctrl = new (16u) cOmTreeControl;
    if (pctrl == nullptr) {
        return nullptr;
    }
    
    pctrl->mOmID = omID;
    pctrl->mpOmParam = pparam;
    pctrl->mUniqueId = reinterpret_cast<uintptr>(pctrl);
    
    lock();
    mTreeIns.add(pctrl);
    unlock();
    
    return pctrl;
}

void sOmManager::releaseTreeInsCtrl(cOmTreeControl* pctrl) {
    // Approximate from the ELF
    if (pctrl == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v2_0 = mTreeIns.mLength;
    if (v2_0 != 0) {
        MtObject* * v2_1 = mTreeIns.mpArray;
        unsigned int i2_3 = 0;
        u32 v5_0;
        unsigned int v5_8;
        unsigned int v6_1;
        u32 v6_2;
        unsigned int v6_3;
        for (;;) {
            if (pctrl == v2_1[i2_3]) {
                if (!mTreeIns.mAutoDelete) {
                    v5_0 = v2_0;
                } else {
                    delete pctrl;
                    v5_0 = mTreeIns.mLength;
                }
                v5_8 = i2_3 + 1u;
                if (v5_8 < v5_0) {
                    v6_1 = v5_8;
                    v6_2 = v5_0;
                    v6_3 = i2_3;
                    for (;;) {
                        mTreeIns.mpArray[v6_3] = mTreeIns.mpArray[v6_1];
                        if (v6_2 != (v6_1 + 1u)) {
                            v6_3 = v6_1;
                            v6_1 = v6_1 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                mTreeIns.mLength = v5_0 - 1u;
                break;
            } else {
                if ((i2_3 + 1u) < v2_0) {
                    i2_3 = i2_3 + 1u;
                } else {
                    break;
                }
            }
        }
    }
    delete pctrl;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

uOmSwingInstancing* sOmManager::getTreeInsUnit(s32 omID) {
    if (mpuTreeIns.mLength != 0) {
        u32 ucnt = 0;
        do {
            uOmSwingInstancing* puins = static_cast<uOmSwingInstancing*>(mpuTreeIns.getBuffer()[static_cast<int>(ucnt)]);
            if (puins != nullptr) {
                if (puins->mOmID == omID) {
                    return puins;
                }
            }
            ucnt += 1u;
        } while (ucnt < mpuTreeIns.mLength);
    }
    return nullptr;
}

uOmSwingInstancing* sOmManager::createTreeInsUnit(s32 omID) {
    cOmParam* pparam = sOmManager::getInstance()->findOmParam(omID);
    if (pparam == nullptr) {
        return nullptr;
    }
    
    uOmSwingInstancing* puins = new (16u) uOmSwingInstancing;
    if (puins == nullptr) {
        return nullptr;
    }
    
    puins->mWorldOffset = sWorldOffset::getInstance()->getWorldOffset();
    puins->mWorldAbsOffset = sWorldOffset::getInstance()->getWorldAbsoluteOffset();
    if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        puins->applyWorldOffset(puins->mWorldAbsOffset, MtVector3::Zero);
    }
    
    lock();
    puins->mOmID = omID;
    mpuTreeIns.add(puins);
    unlock();
    
    if (pparam->isOmStatus(0x80u)) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_OBJ), puins, sUnitExt::GPT_OBJ);
    } else {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_OBJ2), puins, sUnitExt::GPT_OBJ2);
    }
    
    return puins;
}

void sOmManager::deleteTreeInsUnit(uOmSwingInstancing* puins) {
    if (puins == nullptr) {
        return;
    }
    lock();
    mpuTreeIns.erase(puins);
    puins->kill();
    unlock();
}

bool sOmManager::isCreatableUnit() {
    return sPlayerManager::getInstance()->mpMyPlayer != nullptr;
}

void sOmManager::fadeIn(f32 frame) {
    mbBell = false;
    mRnoFade = 1;
    mFadeFrame = frame;
    mBellTimer = 450.0f;
}

bool sOmManager::isDoor(u32 uniqueId) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i0 = 0;
        do {
            if (mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 224)) == uniqueId) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 144)) != 0) {
                        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 144)) + 16)) & 2) >> 1);
                    } else {
                        return false;
                    }
                }
            }
            i0 += 1u;
        } while (i0 < mRefOmCtrlArray.mLength);
    }
    return false;
}

bool sOmManager::isCanOpenDoor(u32 uniqueId) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i0 = 0;
        do {
            if (mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 224)) == uniqueId) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 144)) != 0) {
                        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 144)) + 16)) & 2) >> 1);
                    } else {
                        return false;
                    }
                }
            }
            i0 += 1u;
        } while (i0 < mRefOmCtrlArray.mLength);
    }
    return false;
}

bool sOmManager::isKeyDoor(u32 uniqueId) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i0 = 0;
        do {
            cOmControl* pctrl = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]);
            if (pctrl != nullptr) {
                if (pctrl->mLot.mUniqueId == uniqueId) {
                    if (pctrl->mpOmParam != nullptr) {
                        if ((pctrl->mpOmParam->mUseComponent & 2u) != 0) {
                            return pctrl->mLot.mKeyNo != 0;
                        }
                    }
                    return false;
                }
            }
            i0 += 1u;
        } while (i0 < mRefOmCtrlArray.mLength);
    }
    return false;
}

bool sOmManager::isCloseDoor(u32 uniqueId) {
    u32 v0_1 = mRefOmCtrlArray.mLength;
    bool b3_0;
    if (v0_1 == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_2 = mRefOmCtrlArray.getBuffer();
        for (unsigned int i0_0 = 0;;) {
            MtObject* t0 = v0_2[static_cast<int>(i0_0)];
            if (t0 != nullptr) {
                cOmControl* pctrl = static_cast<cOmControl*>(t0);
                uintptr t1 = pctrl->mLot.mUniqueId;
                if (t1 == uniqueId) {
                    uOmModel* puom = static_cast<uOmModel*>(pctrl->getUnit());
                    if (puom != nullptr) {
                        cpComponent* t2 = puom->mComponentMgr.getRootComponent();
                        if (t2 != nullptr) {
                            cpComponent* t3 = t2->find(cpOmDoor::DTI, true, true);
                            if (t3 != nullptr) {
                                cpOmDoor* pcp = static_cast<cpOmDoor*>(t3);
                                b3_0 = pcp->mRno == 1;
                            } else {
                                b3_0 = false;
                            }
                        } else {
                            b3_0 = false;
                        }
                    } else {
                        b3_0 = false;
                    }
                    return b3_0;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

bool sOmManager::isOpenEndDoor(u32 uniqueId) {
    u32 v0_1 = mRefOmCtrlArray.mLength;
    bool b3_0;
    if (v0_1 == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_2 = mRefOmCtrlArray.getBuffer();
        for (unsigned int i0_0 = 0;;) {
            if (v0_2[static_cast<int>(i0_0)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_0)]) + 224)) == uniqueId) {
                    uOmModel* puom = static_cast<uOmModel*>(static_cast<cOmControl*>(v0_2[static_cast<int>(i0_0)])->getUnit());
                    if (puom != nullptr) {
                        if (puom->mComponentMgr.getRootComponent() != nullptr) {
                            cpComponent* t0 = puom->mComponentMgr.getRootComponent()->find(cpOmDoor::DTI, true, true);
                            if (t0 != nullptr) {
                                cpOmDoor* pcp = static_cast<cpOmDoor*>(t0);
                                if (pcp->mRno == 24) {
                                    if (puom->mMotion[0].isMotionEnd()) {
                                        b3_0 = true;
                                        return b3_0;
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

bool sOmManager::isOpenEndDoorHalf(u32 uniqueId) {
    cOmControl* pctrl = getOmCtrl(uniqueId);
    if (pctrl == nullptr) {
        return false;
    }
    uBaseModel* pubm = pctrl->getUnit();
    if (pubm == nullptr) {
        return false;
    }
    uOmModel* puom = static_cast<uOmModel*>(pubm);
    cpOmDoor* pcp = nullptr;
    cpComponent* pRoot = puom->getRootComponent();
    if (pRoot != nullptr) {
        pcp = static_cast<cpOmDoor*>(pRoot->find(cpOmDoor::DTI, true, true));
    }
    if (pcp == nullptr) {
        return false;
    }
    switch (pcp->mRno) {
    case 18:
    case 19:
    case 20:
    case 24:
        return true;
    }
    return false;
}

bool sOmManager::isOnMyPLElfSW(u32 uniqueId) {
    u32 v0_1 = mRefOmCtrlArray.mLength;
    bool b3_0;
    if (v0_1 == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_2 = mRefOmCtrlArray.getBuffer();
        for (unsigned int i0_0 = 0;;) {
            if (v0_2[static_cast<int>(i0_0)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_0)]) + 224)) == uniqueId) {
                    uOmModel* puom = static_cast<uOmModel*>(static_cast<cOmControl*>(v0_2[static_cast<int>(i0_0)])->getUnit());
                    if (puom != nullptr) {
                        if (puom->mComponentMgr.getRootComponent() != nullptr) {
                            cpOmElfSW* pcp = static_cast<cpOmElfSW*>(puom->mComponentMgr.getRootComponent()->find(cpOmElfSW::DTI, true, true));
                            if (pcp != nullptr) {
                                b3_0 = pcp->mbOnMyPL;
                            } else {
                                b3_0 = false;
                            }
                        } else {
                            b3_0 = false;
                        }
                    } else {
                        b3_0 = false;
                    }
                    return b3_0;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

bool sOmManager::isOpenedElfSW(u32 uniqueId) {
    cOmControl* pctrl = nullptr;
    for (u32 i = 0; i < mRefOmCtrlArray.length(); i++) {
        cOmControl* p = mRefOmCtrlArray[i];
        if (p != nullptr && p->mLot.mUniqueId == uniqueId) {
            pctrl = p;
            break;
        }
    }
    if (pctrl != nullptr) {
        uBaseModel* pubm = pctrl->getUnit();
        if (pubm != nullptr) {
            uOmModel* puom = static_cast<uOmModel*>(pubm);
            cpOmElfSW* pcp = nullptr;
            cpComponent* pRoot = puom->getRootComponent();
            if (pRoot != nullptr) {
                pcp = static_cast<cpOmElfSW*>(pRoot->find(cpOmElfSW::DTI, true, true));
            }
            if (pcp != nullptr) {
                return pcp->mRno == 3;
            }
        }
    }
    return true;
}

bool sOmManager::isBreakable(u32 uniqueId) {
    // Approximate from the ELF
    u32 v0_1 = mRefOmCtrlArray.mLength;
    bool b3_0;
    if (v0_1 == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_2 = mRefOmCtrlArray.getBuffer();
        for (unsigned int i0_0 = 0;;) {
            MtObject* t0 = v0_2[static_cast<int>(i0_0)];
            if (t0 != nullptr) {
                cOmControl* pctrl = static_cast<cOmControl*>(t0);
                if (pctrl->mLot.mUniqueId == uniqueId) {
                    uOmModel* puom = static_cast<uOmModel*>(pctrl->getUnit());
                    if (puom != nullptr) {
                        if (puom->mComponentMgr.getRootComponent() != nullptr) {
                            cpComponent* t1 = puom->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true);
                            if (t1 != nullptr) {
                                cpOmBreak* pcp = static_cast<cpOmBreak*>(t1);
                                if (pcp->mbBroken) {
                                    b3_0 = false;
                                } else {
                                    const cOmParam* t2 = pctrl->getOmParam();
                                    if (t2 != nullptr) {
                                        if (((t2->mUseComponent >> 8) & 2u) != 0) {
                                            if ((t2->mUseComponent & 0x40000u) != 0) {
                                                b3_0 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) == 0x7F7D9;
                                            } else {
                                                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) <= 522889) {
                                                    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) <= 502549) {
                                                        if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) - 0x7AAC6u) <= 1u) {
                                                            b3_0 = false;
                                                        } else {
                                                            b3_0 = pctrl->hasSBC();
                                                        }
                                                    } else {
                                                        if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) <= 522369) {
                                                            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) - 0x7AB16u) <= 10u) {
                                                                if (((1027u >> (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) - 0x7AB16u) & 31u)) & 1u) != 0) {
                                                                    b3_0 = false;
                                                                } else {
                                                                    b3_0 = pctrl->hasSBC();
                                                                }
                                                            } else {
                                                                b3_0 = pctrl->hasSBC();
                                                            }
                                                        } else {
                                                            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) <= 522729) {
                                                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) == 0x7F882) {
                                                                    b3_0 = false;
                                                                } else {
                                                                    b3_0 = pctrl->hasSBC();
                                                                }
                                                            } else {
                                                                if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) - 0x7F9EAu) <= 20u) {
                                                                    if (((0x100C01u >> (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) - 0x7F9EAu) & 31u)) & 1u) != 0) {
                                                                        b3_0 = false;
                                                                    } else {
                                                                        b3_0 = pctrl->hasSBC();
                                                                    }
                                                                } else {
                                                                    b3_0 = pctrl->hasSBC();
                                                                }
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 136)) == 0x7FA8A) {
                                                        b3_0 = false;
                                                    } else {
                                                        b3_0 = pctrl->hasSBC();
                                                    }
                                                }
                                            }
                                        } else {
                                            b3_0 = false;
                                        }
                                    } else {
                                        b3_0 = false;
                                    }
                                }
                            } else {
                                b3_0 = false;
                            }
                        } else {
                            b3_0 = false;
                        }
                    } else {
                        b3_0 = false;
                    }
                    return b3_0;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

bool sOmManager::isUseItem(u32 uniqueID) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i0 = 0;
        do {
            if (mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 224)) == uniqueID) {
                    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0)]) + 169)) & 16) >> 4);
                }
            }
            i0 += 1u;
        } while (i0 < mRefOmCtrlArray.mLength);
    }
    return false;
}

void sOmManager::setOpenDoor(u32 uniqueId) {
    cOmControl* pctrl = getOmCtrl(uniqueId);
    if (pctrl != nullptr) {
        InsValue pack;
        stInsValue::Data data;
        data.mRno = 6;
        pack.setU32(data.mU32);
        pctrl->sendPacket(pack);
    }
}

u32 sOmManager::getLadderHeight(u32 uniqueID) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i3 = 0;
        do {
            cOmControl* pctrl = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i3)]);
            if (pctrl != nullptr) {
                if (pctrl->mLot.mUniqueId == uniqueID) {
                    if ((pctrl->mpOmParam->mUseComponent & 64u) != 0) {
                        return pctrl->mLot.mHeight;
                    } else {
                        return 0;
                    }
                }
            }
            i3 += 1u;
        } while (i3 < mRefOmCtrlArray.mLength);
    }
    return 0;
}

bool sOmManager::isInsideGrp(u32 group, const MtSphere& sh, bool isall) {
    u32 onum = 0;
    cOmControl* pctrls[32];
    getInstance()->getOmCtrlGrp(pctrls, onum, group);
    if (onum == 0) {
        return false;
    }
    u32 innum = 0;
    for (u32 ocnt = 0; ocnt < onum; ocnt++) {
        if (pctrls[ocnt] == nullptr) {
            continue;
        }
        MtVector3 pos = pctrls[ocnt]->getWorldPos();
        if (nDDOMath::isInSide(MtVector3(sh.pos), pos, sh.r, -1.0f)) {
            innum++;
        }
    }
    if (!isall) {
        return innum != 0;
    }
    return innum == onum;
}

bool sOmManager::isInAtkOm(const MtVector3& realPos, f32 length) {
    u32 num = mRefOmCtrlArray.mLength;
    bool b3_0;
    if (num == 0) {
        b3_0 = false;
    } else {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mRefOmCtrlArray.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                cOmControl* pctrl = static_cast<cOmControl*>(t0);
                if (pctrl->mpuModel != nullptr) {
                    const cOmParam* t1 = pctrl->getOmParam();
                    if (t1 != nullptr) {
                        if (t1->mShotGroup == 0) {
                            if (t1->mbAtk) {
                                if (t1->mOmID <= 508160) {
                                    if (static_cast<unsigned int>(t1->mOmID - 508000) <= 43) {
                                        if (((0xF00C0100001ul >> (static_cast<unsigned int>(t1->mOmID - 508000) & 63)) & 1ul) == 0) {
                                            if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                                b3_0 = true;
                                                return b3_0;
                                            }
                                        }
                                    } else {
                                        if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                            b3_0 = true;
                                            return b3_0;
                                        }
                                    }
                                } else {
                                    if (t1->mOmID != 508161) {
                                        if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                            b3_0 = true;
                                            return b3_0;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (t1->mOmID <= 508160) {
                                if (static_cast<unsigned int>(t1->mOmID - 508000) <= 43) {
                                    if (((0xF00C0100001ul >> (static_cast<unsigned int>(t1->mOmID - 508000) & 63)) & 1ul) == 0) {
                                        if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                            b3_0 = true;
                                            return b3_0;
                                        }
                                    }
                                } else {
                                    if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                        b3_0 = true;
                                        return b3_0;
                                    }
                                }
                            } else {
                                if (t1->mOmID != 508161) {
                                    if (nDDOMath::isInSide(realPos, pctrl->mLot.mPos, length, -1.0f)) {
                                        b3_0 = true;
                                        return b3_0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((i0_3 + 1u) < num) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

u32 sOmManager::getAtkOmPosNum() {
    return mAtkOmPosNum;
}

const MtVector3& sOmManager::getAtkOmPosNum(u32 index) {
    if (index < mAtkOmPosNum) {
        return mAtkOmPos[index];
    } else {
        return MtVector3::Zero;
    }
}

cOmControl* sOmManager::getTarasuk() {
    if (mFastOmCtrlArray.mLength != 0) {
        u32 cnt = 0;
        do {
            cOmControl* pctrl = static_cast<cOmControl*>(mFastOmCtrlArray.getBuffer()[static_cast<int>(cnt)]);
            if (pctrl != nullptr) {
                if (pctrl->mpuModel != nullptr) {
                    if (pctrl->mOmID == 522940) {
                        return pctrl;
                    }
                }
            }
            cnt += 1u;
        } while (cnt < mFastOmCtrlArray.mLength);
    }
    return nullptr;
}

void sOmManager::setTarasukSBCPartsOff(cOmControl* pctrl) {
    if (pctrl == nullptr) {
        return;
    }
    pctrl->setActiveAllSbcParts(false);
    pctrl->setActiveSbc(true, 0u, 0u, 0u);
    pctrl->setActiveSbc(true, 1u, 0u, 0u);
}

void sOmManager::setSBC(cOmControl* pctrl, bool sbc_on) {
    if (pctrl == nullptr) {
        return;
    }
    pctrl->setActiveAllSbcParts(sbc_on);
}

__attribute__((weak)) void sOmManager::setSBCPosAngle(cOmControl* pctrl, MtVector3& sbc_pos, MtVector3& sbc_angle) {
    DDON_STUB("sOmManager::setSBCPosAngle")
    /* stub */
}

bool sOmManager::getActiveSBC(cOmControl* pctrl, u32 partsNo) {
    if (pctrl == nullptr) {
        return false;
    }
    for (u32 type = 0; type < 2; type++) {
        for (u32 index = 0; index < 2; index++) {
            sCollision::SBC_HANDLE handle = pctrl->mhSbc[type][index];
            u32 num = sCollision::getInstance()->getSbcPartsNumFromHandle(handle);
            for (u32 cnt = 0; cnt < num; cnt++) {
                if (cnt == partsNo) {
                    bool isON = sCollision::getInstance()->getPartsActive(handle, partsNo);
                    if (isON) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool sOmManager::isMoveFloorNow() {
    return mbMoveFloorNow;
}

MtVector3 sOmManager::getOmRealPos(u32 index) {
    if (index < mRefOmCtrlArray.mLength) {
        if (mRefOmCtrlArray.getBuffer()[static_cast<int>(index)] != nullptr) {
            return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mPos;
        }
    }
    return MtVector3::Zero;
}

u32 sOmManager::getOmMapIcon(u32 index) {
    if (index < mRefOmCtrlArray.mLength) {
        if (mRefOmCtrlArray.getBuffer()[static_cast<int>(index)] != nullptr) {
            if (!static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mbMapNone) {
                if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam != nullptr) {
                    if ((static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mUseComponent & 2u) != 0) {
                        return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                    } else {
                        if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID <= 522231) {
                            if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID <= 512123) {
                                if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID <= 510469) {
                                    switch (static_cast<unsigned int>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID - 510430)) {
                                        case 0:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 1:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 2:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 11:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 12:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 13:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 14:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 15:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 16:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 17:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        case 18:
                                        {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        }
                                        default:
                                        {
                                            return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mMapIcon;
                                        }
                                    }
                                } else {
                                    if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID != 510470) {
                                        if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID == 510471) {
                                            return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                        } else {
                                            return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mMapIcon;
                                        }
                                    } else {
                                        return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                    }
                                }
                            } else {
                                if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID == 512124) {
                                    return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                } else {
                                    if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID == 512126) {
                                        return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                                    } else {
                                        return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mMapIcon;
                                    }
                                }
                            }
                        } else {
                            if (static_cast<unsigned int>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mOmID - 522232) <= 4) {
                                return static_cast<u32>(static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mMapIcon);
                            } else {
                                return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mMapIcon;
                            }
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool sOmManager::isClosedByCtrl(cOmControl* pctrl) {
    DDON_STUB("sOmManager::isClosedByCtrl")
    return {};
}

bool sOmManager::isCtrled(cOmControl* pctrl) {
    if (pctrl == nullptr) {
        return false;
    }
    if (pctrl->mpOmParam == nullptr) {
        return false;
    }
    if (pctrl->mCtrlRno == 2) {
        return false;
    }
    if (pctrl->mCtrlRno == 1) {
        return true;
    }
    bool isCtrl = false;
    u32 num = mRefOmCtrlArray.length();
    for (u32 cnt = 0; cnt < num; ++cnt) {
        cOmControl* pctrl2 = mRefOmCtrlArray[cnt];
        if (pctrl2 == nullptr) {
            continue;
        }
        if (!pctrl2->mbHasCtrl) {
            continue;
        }
        if (pctrl2->mLot.mUID[0] == pctrl->mLot.mUniqueId) {
            isCtrl = true;
        }
        if (pctrl2->mLot.mUID[1] == pctrl->mLot.mUniqueId) {
            isCtrl = true;
        }
        if (pctrl2->mLot.mUID[2] == pctrl->mLot.mUniqueId) {
            isCtrl = true;
        }
        if (pctrl2->mLot.mUID[3] == pctrl->mLot.mUniqueId) {
            isCtrl = true;
        }
        if (isCtrl) {
            break;
        }
    }
    if (pctrl->mCtrlRno == 0) {
        if (isCtrl) {
            pctrl->mCtrlRno = 1;
        } else {
            pctrl->mCtrlRno = 2;
        }
    }
    return isCtrl;
}

s32 sOmManager::isCtrledEM(uCharacter* puc) {
    if (puc == nullptr) {
        return -1;
    }
    if (!puc->isEnemy() && !puc->isHumanEnemy()) {
        return -1;
    }
    u32 uid = puc->getUnitParam();
    u32 grp = nLayout::getUniqueIDLayoutGroup(uid);
    u32 num = mRefOmCtrlArray.length();
    for (u32 cnt = 0; cnt < num; ++cnt) {
        cOmControl* pctrl2 = mRefOmCtrlArray[cnt];
        if (pctrl2 == nullptr) {
            continue;
        }
        if (!pctrl2->mbHasCtrl) {
            continue;
        }
        for (u32 ucnt = 0; ucnt < 4; ++ucnt) {
            if (pctrl2->mLot.mUID[ucnt] == uid) {
                if (pctrl2->mLot.mState[ucnt] == 5) {
                    return 2;
                }
                return 1;
            }
            if (pctrl2->mLot.mTransition[ucnt] == 4) {
                u32 grp2 = nLayout::getUniqueIDLayoutGroup(pctrl2->mLot.mUID[ucnt]);
                if (grp2 == grp) {
                    if (pctrl2->mLot.mState[ucnt] == 5) {
                        return 2;
                    }
                    return 1;
                }
            }
        }
    }
    return -1;
}

void sOmManager::getOmMapErase(u32 index, MtVector3& out_pos, MtVector3& out_rot, MtVector3& out_scale) {
    if (index < mRefOmCtrlArray.mLength) {
        MtObject* t0 = mRefOmCtrlArray.getBuffer()[static_cast<int>(index)];
        if (t0 != nullptr) {
            cOmControl* pctrl = static_cast<cOmControl*>(t0);
            if (pctrl->mOmID == 522920) {
                out_pos.x = pctrl->mLot.mPos.x;
                out_pos.y = pctrl->mLot.mPos.y;
                out_pos.z = pctrl->mLot.mPos.z;
                out_pos.pad_ = 0.0f;
                if (0.999999f > __builtin_fabsf(pctrl->mLot.mQuat.w)) {
                    if ((((pctrl->mLot.mQuat.x * pctrl->mLot.mQuat.x) + (pctrl->mLot.mQuat.y * pctrl->mLot.mQuat.y)) + (pctrl->mLot.mQuat.z * pctrl->mLot.mQuat.z)) > 1.0000001e-6f) {
                        float t1 = acosf(pctrl->mLot.mQuat.w);
                        _FSin(t1, 0u, 0);
                        out_rot.y = t1 + t1;
                    } else {
                        out_rot.y = 0.0f;
                    }
                } else {
                    out_rot.y = 0.0f;
                }
                out_scale.x = pctrl->mLot.mScale.x;
                out_scale.y = pctrl->mLot.mScale.y;
                out_scale.z = pctrl->mLot.mScale.z;
                out_scale.pad_ = 0.0f;
            }
        }
    }
}

void sOmManager::getOmBadStatus(u32 index, MtVector3& out_pos, f32& out_radius, f32& out_height) {
    if (index < mRefOmCtrlArray.mLength) {
        if (mRefOmCtrlArray.getBuffer()[static_cast<int>(index)] != nullptr) {
            if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam != nullptr) {
                if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mpOmParam->mMapIcon == 37) {
                    out_pos.x = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mBadPos.x;
                    out_pos.y = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mBadPos.y;
                    out_pos.z = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mBadPos.z;
                    out_pos.pad_ = 0.0f;
                    out_radius = 100.0f * static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mBadRadius;
                    out_height = 100.0f * static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(index)])->mLot.mBadHeight;
                }
            }
        }
    }
}

void sOmManager::callBackUseItemReq(void* param) {
}

u32 sOmManager::getGatherGrp(cOmControl* pctrl) {
    if (pctrl != nullptr) {
        const cOmParam* pparam = pctrl->getOmParam();
        if (pparam != nullptr) {
            if ((pparam->mUseComponent & 0x80000u) == 0) {
                if ((pparam->mUseComponent & 0x100000u) != 0) {
                    return 2;
                } else {
                    return ((pparam->mUseComponent & 8u) == 0) ? (pparam->mUseComponent & 4u) : 3u;
                }
            } else {
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void sOmManager::loadNyoro() {
    if (!mbLoadNyoro) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mbLoadNyoro = true;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
            sOmManager* t0 = sOmManager::getInstance();
            t0->mArcNyoro.loadReqTag(rArchiveListArray::convTagId("EM011400"), static_cast<s16>(0));
        } else {
            sOmManager* t0 = sOmManager::getInstance();
            t0->mArcNyoro.loadReqTag(rArchiveListArray::convTagId("EM011400"), static_cast<s16>(0));
        }
    }
}

void sOmManager::releaseNyoro() {
    if (!mbLoadNyoro) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mbLoadNyoro = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    (sOmManager::mpInstance)->mArcNyoro.cArcLoaderBase::releaseArc();
}

bool sOmManager::addBad(u32 omID, s32& pitch) {
    // Approximate from the ELF
    unsigned int i0_0;
    unsigned int* p0_1;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            if (mBadNum > 4u) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return false;
            } else {
                i0_0 = 0;
                p0_1 = &mBadOmID[0];
            }
        } else {
            abort();
        }
    } else {
        if (mBadNum > 4u) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return false;
        } else {
            i0_0 = 0;
            p0_1 = &mBadOmID[0];
        }
    }
    for (;;) {
        if ((*p0_1) != 0) {
            if ((i0_0 + 1u) > 4u) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return false;
            } else {
                i0_0 += 1u;
                p0_1 += 1;
            }
        } else {
            if (i0_0 != 0xFFFFFFFFu) {
                mBadOmID[static_cast<int>(i0_0)] = omID;
                pitch = sOmManager__BadPicth[static_cast<int>(i0_0)];
                mBadNum = mBadNum + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
                        return true;
                    } else {
                        break;
                    }
                } else {
                    return true;
                }
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return false;
            }
        }
    }
    abort();
}

void sOmManager::deleteBad(u32 omID) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mBadOmID[0] == omID) {
        mBadOmID[0] = 0;
    }
    if (mBadOmID[1] == omID) {
        mBadOmID[1] = 0;
    }
    if (mBadOmID[2] == omID) {
        mBadOmID[2] = 0;
    }
    if (mBadOmID[3] == omID) {
        mBadOmID[3] = 0;
    }
    if (mBadOmID[4] == omID) {
        mBadOmID[4] = 0;
    }
    mBadNum = mBadNum - 1u;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sOmManager::startCutscene(const MtTypedArray<cEventParam::cOmList>* pomlist) {
    // Approximate from the ELF
    mbCutscene = true;
    mpCutSceneOmList = pomlist;
    mCutsceneLoadFrame = 0;
    mCutsceneLoadOMIDNum = 0;
    mCutsceneMoveOMIDNum = 0;
    u32 num = pomlist->mLength;
    if (num != 0) {
        u32 v0_0 = 0;
        const MtTypedArray<cEventParam::cOmList>* v0_3 = pomlist;
        for (unsigned int i0_8 = 0;;) {
            MtObject* * t0 = v0_3->mpArray;
            MtObject* t1 = t0[i0_8];
            if (t1 != nullptr) {
                cEventParam::cOmList* pom = static_cast<cEventParam::cOmList*>(t1);
                u16 t2 = pom->mCtrlType;
                if (t2 == 4) {
                    if (v0_0 <= 63u) {
                        u32 t3 = pom->mOmId;
                        mCutsceneLoadOMID[v0_0] = static_cast<int>(t3);
                        bool t4 = cSystem::mJobSafe;
                        bool t5 = mThreadSafe;
                        if (t4 || t5) {
                            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                            float t7 = 10000.0f;
                            if (addOmArcLoader(static_cast<s32>(t3), u32(), t7, 0u, false)) {
                                mbSortLoader = true;
                            }
                        } else {
                            float t7 = 10000.0f;
                            if (addOmArcLoader(static_cast<s32>(t3), t2, t7, 0u, false)) {
                                mbSortLoader = true;
                            }
                        }
                        bool t9 = cSystem::mJobSafe;
                        bool t10 = mThreadSafe;
                        if (t9 || t10) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                        u32 t12 = mCutsceneLoadOMIDNum;
                        mCutsceneLoadOMIDNum = t12 + 1u;
                        if ((i0_8 + 1u) >= num) {
                            break;
                        } else {
                            v0_0 = t12 + 1u;
                            v0_3 = mpCutSceneOmList;
                            i0_8 = i0_8 + 1u;
                        }
                    } else {
                        break;
                    }
                } else {
                    if ((i0_8 + 1u) >= num) {
                        break;
                    } else {
                        v0_3 = mpCutSceneOmList;
                        i0_8 = i0_8 + 1u;
                    }
                }
            } else {
                if ((i0_8 + 1u) >= num) {
                    break;
                } else {
                    v0_3 = mpCutSceneOmList;
                    i0_8 = i0_8 + 1u;
                }
            }
        }
        if (num != 0) {
            for (unsigned int i2_0 = 0;;) {
                const MtTypedArray<cEventParam::cOmList>* t13 = mpCutSceneOmList;
                MtObject* * t14 = t13->mpArray;
                MtObject* t15 = t14[i2_0];
                if (t15 != nullptr) {
                    cEventParam::cOmList* pom = static_cast<cEventParam::cOmList*>(t15);
                    u16 t16 = pom->mCtrlType;
                    if (t16 == 3) {
                        u32 t17 = mCutsceneLoadOMIDNum;
                        if (t17 > 63u) {
                            break;
                        } else {
                            u32 t18 = pom->mOmId;
                            u32 t19 = mCutsceneMoveOMIDNum;
                            mCutsceneMoveOMID[t19] = static_cast<int>(t18);
                            u32 t20 = mCutsceneMoveOMIDNum;
                            mCutsceneMoveOMIDNum = t20 + 1u;
                        }
                    }
                }
                if ((i2_0 + 1u) < num) {
                    i2_0 = i2_0 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void sOmManager::endCutscene() {
    mbCutscene = false;
    mpCutSceneOmList = nullptr;
    u32 cnt = 0;
    if (mCutsceneLoadOMIDNum != 0) {
        do {
            releaseOmArcLoaderLock(mCutsceneLoadOMID[cnt], 1u);
            cnt += 1u;
        } while (cnt < mCutsceneLoadOMIDNum);
    }
}

void sOmManager::callBackInsSync(const COmData& data) {
    mInstanceAreaData.mInsSyncUID[mInstanceAreaData.mInsSyncNum] = data.m_ulKey;
    mInsSyncVal[mInstanceAreaData.mInsSyncNum] = data.m_ulValue;
    mInstanceAreaData.mInsSyncNum = mInstanceAreaData.mInsSyncNum + 1u;
}

__attribute__((weak)) void sOmManager::callBackInsSyncExchange(const COmData& data, u32 valOld) {
    DDON_STUB("sOmManager::callBackInsSyncExchange")
    /* stub */
}

void sOmManager::callBackInsSyncAll(const MtTypedArray<CDataOmData>& omlist) {
    u32 num = omlist.length();
    setInsSyncNum(num);
    for (u32 cnt = 0; cnt < num; cnt++) {
        CDataOmData* pdata = omlist[cnt];
        if (pdata != nullptr) {
            setInsSyncUID(pdata->m_ulKey, cnt);
            mInsSyncVal[cnt] = pdata->m_ulValue;
        }
    }
}

__attribute__((weak)) void sOmManager::moveInsSync() {
    DDON_STUB("sOmManager::moveInsSync")
    /* stub */
}

bool sOmManager::isDoneGimmick(u32 in_uid) {
    u32 InsSyncNum = getInsSyncNum();
    if (InsSyncNum) {
        stInsValue::Data data;
        for (s32 cnt = InsSyncNum - 1; cnt >= 0; --cnt) {
            u32 uid = getInsSyncUID(cnt);
            if (uid == in_uid) {
                data.mU32 = mInsSyncVal[cnt];
                return data.mGimmick;
            }
        }
    }
    return false;
}

uBaseModel* sOmManager::getLayoutUnit(u32 uniqueId) {
    if (mRefOmCtrlArray.mLength != 0) {
        unsigned int i1 = 0;
        do {
            if (mRefOmCtrlArray.getBuffer()[static_cast<int>(i1)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i1)]) + 224)) == uniqueId) {
                    return static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i1)])->getUnit();
                }
            }
            i1 += 1u;
        } while (i1 < mRefOmCtrlArray.mLength);
    }
    return nullptr;
}

__attribute__((weak)) void sOmManager::moveAQC() {
    DDON_STUB("sOmManager::moveAQC")
    /* stub */
}

void sOmManager::setUnitGroup(bool flag, s32 omNo, u32 setGroup) {
    u32 num = mRefOmCtrlArray.mLength;
    if (num != 0) {
        for (unsigned int i0_9 = 0;;) {
            if (mRefOmCtrlArray.getBuffer()[static_cast<int>(i0_9)] != nullptr) {
                if (static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0_9)])->mLot.mOmID == omNo) {
                    uBaseModel* t0 = static_cast<cOmControl*>(mRefOmCtrlArray.getBuffer()[static_cast<int>(i0_9)])->getUnit();
                    if (t0 != nullptr) {
                        bool t1 = t0->checkUnitGroup(setGroup);
                        if (flag) {
                            if (!t1) {
                                sUnit::getInstance()->setUnitGroup(static_cast<cUnit*>(t0), setGroup);
                            }
                        } else {
                            if (t1) {
                                sUnit::getInstance()->removeUnitGroup(static_cast<cUnit*>(t0), setGroup);
                            }
                        }
                    }
                }
            }
            if (num != (i0_9 + 1u)) {
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mpuOmIns.mLength != 0) {
        unsigned int i3_3 = 0;
        num = mpuOmIns.mLength;
        for (;;) {
            MtObject* t2 = mpuOmIns.getBuffer()[static_cast<int>(i3_3)];
            if (t2 != nullptr) {
                uOmSwingInstancing* pIns = static_cast<uOmSwingInstancing*>(t2);
                if (pIns->mpControl != nullptr) {
                    if (pIns->mpControl->mLot.mOmID == omNo) {
                        bool t3 = static_cast<cUnit*>(t2)->checkUnitGroup(setGroup);
                        if (flag) {
                            if (!t3) {
                                sUnit::getInstance()->setUnitGroup(static_cast<cUnit*>(t2), setGroup);
                            }
                        } else {
                            if (t3) {
                                sUnit::getInstance()->removeUnitGroup(static_cast<cUnit*>(t2), setGroup);
                            }
                        }
                    }
                }
            }
            if (num != (i3_3 + 1u)) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sOmManager::setUnitGroup(bool flag, uBaseModel* pMdl, u32 setGroup) {
    if (pMdl == nullptr) {
        return;
    }
    bool t0 = pMdl->checkUnitGroup(setGroup);
    if (flag) {
        if (!t0) {
            sUnit::getInstance()->setUnitGroup(static_cast<cUnit*>(pMdl), setGroup);
        }
    } else {
        if (t0) {
            sUnit::getInstance()->removeUnitGroup(static_cast<cUnit*>(pMdl), setGroup);
        }
    }
}

void sOmManager::setOMPResource(rOmParam* pr) {
    if (mprOmParam == pr) {
        return;
    }
    if (mprOmParam != nullptr) {
        mprOmParam->release();
        mprOmParam = nullptr;
    }
    mprOmParam = pr;
    if (pr != nullptr) {
        pr->addRef();
    }
    lock();
    memset(sOmManager__OmParamTbl, 0, sizeof(sOmManager__OmParamTbl));
    memset(sOmManager__OmParamTblNum, 0, sizeof(sOmManager__OmParamTblNum));
    if (pr != nullptr) {
        u32 num = pr->getDataNum();
        for (u32 cnt = 0; cnt < num; ++cnt) {
            cOmParam* t0 = pr->getData(cnt);
            if (t0 == nullptr) {
                continue;
            }
            if (t0->mOmID < 0) {
                continue;
            }
            u32 hash = t0->mOmID % 64;
            sOmManager__OmParamTbl[hash][sOmManager__OmParamTblNum[hash]][0] = t0->mOmID;
            sOmManager__OmParamTbl[hash][sOmManager__OmParamTblNum[hash]][1] = cnt;
            ++sOmManager__OmParamTblNum[hash];
        }
    }
    u32 num = mRefOmCtrlArray.length();
    for (u32 cnt = 0; cnt < num; ++cnt) {
        cOmControl* pcontrol = mRefOmCtrlArray[cnt];
        if (pcontrol == nullptr) {
            continue;
        }
        pcontrol->mpOmParam = nullptr;
        if (pcontrol->mOmID == 0) {
            continue;
        }
        pcontrol->mpOmParam = findOmParam(pcontrol->mOmID);
    }
    num = mOmIns.length();
    for (u32 cnt = 0; cnt < num; ++cnt) {
        cOmControl* pcontrol = mOmIns[cnt];
        if (pcontrol == nullptr) {
            continue;
        }
        pcontrol->mpOmParam = nullptr;
        if (pcontrol->mOmID == 0) {
            continue;
        }
        pcontrol->mpOmParam = findOmParam(pcontrol->mOmID);
    }
    num = mTreeIns.length();
    for (u32 cnt = 0; cnt < num; ++cnt) {
        cOmTreeControl* pcontrol = mTreeIns[cnt];
        if (pcontrol == nullptr) {
            continue;
        }
        pcontrol->mpOmParam = nullptr;
        if (pcontrol->mOmID == 0) {
            continue;
        }
        pcontrol->mpOmParam = findOmParam(pcontrol->mOmID);
    }
    unlock();
}

__attribute__((weak)) void sOmManager::getKeyTypeColor(s32 omID, u32 keyNo, u32& out_type, u32& out_color, MtVector3& out_ofs) {
    DDON_STUB("sOmManager::getKeyTypeColor")
    /* stub */
}

void sOmManager::loadCommonRes() {
    rOmParam* promp = static_cast<rOmParam*>(sResource::getInstance()->create(rOmParam::DTI, "obj\\om\\pmparam", 1u));
    setOMPResource(promp);
    if (promp != nullptr) {
        promp->release();
    }
    rShlParamList* prshl = static_cast<rShlParamList*>(sResource::getInstance()->create(rShlParamList::DTI, "obj\\om\\om_common", 1u));
    setSHLResource(prshl);
    if (prshl != nullptr) {
        prshl->release();
    }
    for (u32 cnt = 0; cnt < 4; cnt++) {
        MtString path;
        path.format("obj\\om\\om522540\\collision\\om52254%01d_h00", cnt);
        rCollision* prc = static_cast<rCollision*>(sResource::getInstance()->create(rCollision::DTI, path, 1u));
        mprSbc[cnt] = prc;
        if (prc != nullptr) {
            prc->release();
        }
    }
    {
        MtString path;
        path.format("sound\\se\\om\\om_keyopen\\om_keyopen");
        rSoundRequest* pr = static_cast<rSoundRequest*>(sResource::getInstance()->create(rSoundRequest::DTI, path, 1u));
        mprSRQR = pr;
        if (pr != nullptr) {
            pr->release();
        }
        path.format("sound\\se\\om\\om522500\\om522500");
        pr = static_cast<rSoundRequest*>(sResource::getInstance()->create(rSoundRequest::DTI, path, 1u));
        mprPRT = pr;
        if (pr != nullptr) {
            pr->release();
        }
        path.format("obj\\om\\om522500\\collision\\om522500");
        rObjCollision* prCol = static_cast<rObjCollision*>(sResource::getInstance()->create(rObjCollision::DTI, path, 1u));
        mprPRTCol = prCol;
        if (prCol != nullptr) {
            prCol->release();
        }
    }
    mprGatheringItem = static_cast<rGatheringItem*>(sResource::getInstance()->create(rGatheringItem::DTI, "param\\gathering_item", 1u));
    {
        MtString path;
        path.format("ps4_rom\\om\\om_game_common");
    }
    rOmKey* prkey = static_cast<rOmKey*>(sResource::getInstance()->create(rOmKey::DTI, "obj\\om\\omkey", 1u));
    setOMKResource(prkey);
    if (prkey != nullptr) {
        prkey->release();
    }
    mpOmLoadList = static_cast<rOmLoadList*>(sArchiveManager::getInstance()->createRes(rOmLoadList::DTI, "etc\\om_load_list", 1u, false));
}

void sOmManager::releasCommonRes() {
    if (mprOmParam != nullptr) {
        mprOmParam->release();
        mprOmParam = nullptr;
    }
    if (mprOmKey != nullptr) {
        mprOmKey->release();
        mprOmKey = nullptr;
    }
    if (mprShlParamList != nullptr) {
        mprShlParamList->release();
        mprShlParamList = nullptr;
    }
    if (mprGatheringItem != nullptr) {
        mprGatheringItem->release();
        mprGatheringItem = nullptr;
    }
    if (mprGameCommon != nullptr) {
        mprGameCommon->release();
        mprGameCommon = nullptr;
    }
    mprSbc[0].releasePtr();
    mprSbc[1].releasePtr();
    mprSbc[2].releasePtr();
    mprSbc[3].releasePtr();
    mprSRQR.releasePtr();
    mprPRT.releasePtr();
    mprPRTCol.releasePtr();
    if (mpOmLoadList == nullptr) {
        return;
    }
    mpOmLoadList->release();
    mpOmLoadList = nullptr;
}

cOmParam* sOmManager::findOmParam(s32 omID) {
    if (omID < 0) {
        return nullptr;
    }
    rOmParam* pr = mprOmParam;
    if (pr == nullptr) {
        return nullptr;
    }
    u32 hash = omID % 64;
    u32 num = sOmManager__OmParamTblNum[hash];
    for (u32 cnt = 0; cnt < num; ++cnt) {
        if (sOmManager__OmParamTbl[hash][cnt][0] == omID) {
            u32 index = sOmManager__OmParamTbl[hash][cnt][1];
            return pr->getData(index);
        }
    }
    return nullptr;
}

sOmManager::sOmManager() {
    sOmManager::mpInstance = this;
    mprOmParam = nullptr;
    mprOmKey = nullptr;
    mprShlParamList = nullptr;
    mprGatheringItem = nullptr;
    init();
    mArcLoader.setAutoDelete(true);
    initAQC();
    setInsSyncNum(0u);
    mFadeFrame = 0.0f;
    mRnoFade = 0u;
    mDiffuseTime = sMain::getInstance()->getFps();
    mDiffuseIntensityMax = 5.0f;
    mDiffuseIntensityMin = 1.0f;
    initShell();
    mbLoadEnd = false;
    mbLoadArc = false;
    mbLoadStart = false;
    mLoadFrame = 0u;
    mDelayCount = 0u;
    mbSortLoader = false;
    mLoadLength = 100.0f;
    mbLoadStop = false;
    mbPLStopEnable = true;
    mbPLStop = false;
    mPLStopLen = 4.0f;
    mPLNoZoneLen = 10.0f;
    mbTimeSplit = true;
    mbDeleteAll = false;
    mOmCtrlCnt = 0u;
    mOmCtrlFreq = 30u;
    mOmInsCnt = 0u;
    mOmInsFreq = 30u;
    mTreeInsCnt = 0u;
    mTreeInsFreq = 30u;
    mbBell = false;
    mBellTimer = 0.0f;
    mTorque = MtVector3(2000.0f, 2000.0f, 5000.0f);
    mTorqueTime = 3.0f;
    initWarpList();
    mpCutSceneOmList = nullptr;
    mprGameCommon = nullptr;
    mbCutscene = false;
    memset(mBadOmID, 0, sizeof(mBadOmID));
    mBadNum = 0u;
    mAtkOmPosNum = 0u;
    memset(mAtkOmPos, 0, sizeof(mAtkOmPos));
    memset(mbMoveFloor, 0, sizeof(mbMoveFloor));
    mbMoveFloorReset = false;
    mbMoveFloorNow = false;
}

__attribute__((noinline)) sOmManager::~sOmManager() {
    DDON_STUB("sOmManager::~sOmManager")
    /* stub */
}

void sOmManager::init() {
    this->sUnitManager::init();
}

void sOmManager::reset() {
    this->sUnitManager::reset();
    mRnoFade = 0;
    releaseAllOmCtrlDirect();
    releaseWarpList();
}

void sOmManager::clear() {
    this->sUnitManager::clear();
    mRnoFade = 0;
    mLoadFrame = 0;
    mbLoadArc = false;
    mbLoadStart = false;
    mbLoadEnd = false;
    mbMoveFloorNow = false;
    mbMoveFloor[0] = false;
    mbMoveFloor[1] = false;
    mbMoveFloor[2] = false;
    mbMoveFloorReset = false;
    mBadOmID[3] = 0;
    mBadOmID[4] = 0;
    mBadOmID[1] = 0;
    mBadOmID[2] = 0;
    mBadNum = 0;
    mBadOmID[0] = 0;
    releaseAllOmCtrlDirect();
}

__attribute__((weak)) void sOmManager::move() {
    DDON_STUB("sOmManager::move")
    /* stub */
}

void sOmManager::releaseAllOmCtrlDirect() {
    // Approximate from the ELF
    mbDeleteAll = true;
    u32 num = mpuOmIns.mLength;
    if (num != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mpuOmIns.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<uOmSwingInstancing*>(mpuOmIns.getBuffer()[static_cast<int>(i0_3)])->kill();
                mpuOmIns.getBuffer()[static_cast<int>(i0_3)] = nullptr;
            }
            if (num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpuOmIns.mAutoDelete) {
        u32 v4_0;
        if (mpuOmIns.mLength != 0) {
            u32 v2_0 = mpuOmIns.mLength;
            unsigned int i2_3 = 0;
            u32 v3_0;
            for (;;) {
                if (mpuOmIns.mpArray[i2_3] != nullptr) {
                    delete mpuOmIns.mpArray[i2_3];
                    if ((i2_3 + 1u) < mpuOmIns.mLength) {
                        v2_0 = mpuOmIns.mLength;
                        i2_3 += 1u;
                    } else {
                        v3_0 = mpuOmIns.mLength;
                        break;
                    }
                } else {
                    if ((i2_3 + 1u) < v2_0) {
                        i2_3 += 1u;
                    } else {
                        v3_0 = v2_0;
                        break;
                    }
                }
            }
            v4_0 = v3_0;
        } else {
            v4_0 = 0;
        }
        memset(static_cast<void*>(mpuOmIns.mpArray), 0, static_cast<size_t>(v4_0) * 8);
    }
    mpuOmIns.mLength = 0;
    if (mDelOmIns.mAutoDelete) {
        u32 v8_0;
        if (mDelOmIns.mLength != 0) {
            u32 v6_0 = mDelOmIns.mLength;
            unsigned int i6_3 = 0;
            u32 v7_0;
            for (;;) {
                if (mDelOmIns.mpArray[i6_3] != nullptr) {
                    delete mDelOmIns.mpArray[i6_3];
                    if ((i6_3 + 1u) < mDelOmIns.mLength) {
                        v6_0 = mDelOmIns.mLength;
                        i6_3 += 1u;
                    } else {
                        v7_0 = mDelOmIns.mLength;
                        break;
                    }
                } else {
                    if ((i6_3 + 1u) < v6_0) {
                        i6_3 += 1u;
                    } else {
                        v7_0 = v6_0;
                        break;
                    }
                }
            }
            v8_0 = v7_0;
        } else {
            v8_0 = 0;
        }
        memset(static_cast<void*>(mDelOmIns.mpArray), 0, static_cast<size_t>(v8_0) * 8);
    }
    mDelOmIns.mLength = 0;
    if (mOmIns.mLength != 0) {
        u32 v10_0 = mOmIns.mLength;
        for (unsigned int i10_3 = 0;;) {
            if (mOmIns.mpArray[i10_3] != nullptr) {
                delete mOmIns.mpArray[i10_3];
                if ((i10_3 + 1u) < mOmIns.mLength) {
                    v10_0 = mOmIns.mLength;
                    i10_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((i10_3 + 1u) < v10_0) {
                    i10_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mOmIns.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOmIns.mpArray));
    }
    mOmIns.mpArray = nullptr;
    mOmIns.mBufsiz = 0;
    mOmIns.mLength = 0;
    if (mpuTreeIns.mLength != 0) {
        unsigned int i12_3 = 0;
        num = mpuTreeIns.mLength;
        for (;;) {
            if (mpuTreeIns.getBuffer()[static_cast<int>(i12_3)] != nullptr) {
                static_cast<uOmSwingInstancing*>(mpuTreeIns.getBuffer()[static_cast<int>(i12_3)])->kill();
                mpuTreeIns.getBuffer()[static_cast<int>(i12_3)] = nullptr;
            }
            if (num != (i12_3 + 1u)) {
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpuTreeIns.mAutoDelete) {
        u32 v16_0;
        if (mpuTreeIns.mLength != 0) {
            u32 v14_0 = mpuTreeIns.mLength;
            unsigned int i14_3 = 0;
            u32 v15_0;
            for (;;) {
                if (mpuTreeIns.mpArray[i14_3] != nullptr) {
                    delete mpuTreeIns.mpArray[i14_3];
                    if ((i14_3 + 1u) < mpuTreeIns.mLength) {
                        v14_0 = mpuTreeIns.mLength;
                        i14_3 += 1u;
                    } else {
                        v15_0 = mpuTreeIns.mLength;
                        break;
                    }
                } else {
                    if ((i14_3 + 1u) < v14_0) {
                        i14_3 += 1u;
                    } else {
                        v15_0 = v14_0;
                        break;
                    }
                }
            }
            v16_0 = v15_0;
        } else {
            v16_0 = 0;
        }
        memset(static_cast<void*>(mpuTreeIns.mpArray), 0, static_cast<size_t>(v16_0) * 8);
    }
    mpuTreeIns.mLength = 0;
    if (mTreeIns.mLength != 0) {
        u32 v18_0 = mTreeIns.mLength;
        for (unsigned int i18_3 = 0;;) {
            if (mTreeIns.mpArray[i18_3] != nullptr) {
                delete mTreeIns.mpArray[i18_3];
                if ((i18_3 + 1u) < mTreeIns.mLength) {
                    v18_0 = mTreeIns.mLength;
                    i18_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((i18_3 + 1u) < v18_0) {
                    i18_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mTreeIns.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTreeIns.mpArray));
    }
    mTreeIns.mpArray = nullptr;
    mTreeIns.mBufsiz = 0;
    mTreeIns.mLength = 0;
    if (mRefOmCtrlArray.mLength != 0) {
        u32 v20_0 = mRefOmCtrlArray.mLength;
        for (unsigned int i20_3 = 0;;) {
            if (mRefOmCtrlArray.mpArray[i20_3] != nullptr) {
                delete mRefOmCtrlArray.mpArray[i20_3];
                if ((i20_3 + 1u) < mRefOmCtrlArray.mLength) {
                    v20_0 = mRefOmCtrlArray.mLength;
                    i20_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((i20_3 + 1u) < v20_0) {
                    i20_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mRefOmCtrlArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRefOmCtrlArray.mpArray));
    }
    mRefOmCtrlArray.mpArray = nullptr;
    mRefOmCtrlArray.mBufsiz = 0;
    mRefOmCtrlArray.mLength = 0;
    if (mAddOmCtrlArray.mLength != 0) {
        u32 v22_0 = mAddOmCtrlArray.mLength;
        for (unsigned int i22_3 = 0;;) {
            if (mAddOmCtrlArray.mpArray[i22_3] != nullptr) {
                delete mAddOmCtrlArray.mpArray[i22_3];
                if ((i22_3 + 1u) < mAddOmCtrlArray.mLength) {
                    v22_0 = mAddOmCtrlArray.mLength;
                    i22_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((i22_3 + 1u) < v22_0) {
                    i22_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mAddOmCtrlArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddOmCtrlArray.mpArray));
    }
    mAddOmCtrlArray.mpArray = nullptr;
    mAddOmCtrlArray.mBufsiz = 0;
    mAddOmCtrlArray.mLength = 0;
    if (mDelOmCtrlArray.mAutoDelete) {
        u32 v26_0;
        if (mDelOmCtrlArray.mLength != 0) {
            u32 v24_0 = mDelOmCtrlArray.mLength;
            unsigned int i24_3 = 0;
            u32 v25_0;
            for (;;) {
                if (mDelOmCtrlArray.mpArray[i24_3] != nullptr) {
                    delete mDelOmCtrlArray.mpArray[i24_3];
                    if ((i24_3 + 1u) < mDelOmCtrlArray.mLength) {
                        v24_0 = mDelOmCtrlArray.mLength;
                        i24_3 += 1u;
                    } else {
                        v25_0 = mDelOmCtrlArray.mLength;
                        break;
                    }
                } else {
                    if ((i24_3 + 1u) < v24_0) {
                        i24_3 += 1u;
                    } else {
                        v25_0 = v24_0;
                        break;
                    }
                }
            }
            v26_0 = v25_0;
        } else {
            v26_0 = 0;
        }
        memset(static_cast<void*>(mDelOmCtrlArray.mpArray), 0, static_cast<size_t>(v26_0) * 8);
    }
    mDelOmCtrlArray.mLength = 0;
    releaseOmArcLoaderAll();
    mbDeleteAll = false;
}

void sOmManager::moveParallel(uintptr interlockAddr) {
    s32* p_interlock = reinterpret_cast<s32*>(interlockAddr);
    for (;;) {
        // workaround
        s32 index = sceAtomicDecrement32(p_interlock) - 1;
        if (index < 0) {
            break;
        }
        cOmControl* pctrl = nullptr;
        if (mbTimeSplit) {
            switch (mMoveType) {
            case 0: {
                u32 cnt = index % mOmCtrlFreq;
                if (cnt == mOmCtrlCnt) {
                    pctrl = mRefOmCtrlArray[index];
                }
                break;
            }
            case 1: {
                u32 cnt = index % mOmInsFreq;
                if (cnt == mOmInsCnt) {
                    pctrl = mOmIns[index];
                }
                break;
            }
            case 2: {
                u32 cnt = index % mTreeInsFreq;
                if (cnt == mTreeInsCnt) {
                    cOmTreeControl* ptree = mTreeIns[index];
                    if (ptree != nullptr) {
                        ptree->move();
                    }
                }
                break;
            }
            }
        } else {
            switch (mMoveType) {
            case 0:
                pctrl = mRefOmCtrlArray[index];
                break;
            case 1:
                pctrl = mOmIns[index];
                break;
            case 2: {
                cOmTreeControl* ptree = mTreeIns[index];
                if (ptree != nullptr) {
                    ptree->move();
                }
                break;
            }
            }
        }
        if (pctrl != nullptr) {
            pctrl->move();
        }
    }
}

void sOmManager::startStageInit() {
    mLoadFrame = 0;
    mbLoadStart = true;
    mbLoadEnd = false;
    mbLoadArc = false;
    mDelayCount = 0;
}

__attribute__((weak)) bool sOmManager::isStageInitOK() {
    DDON_STUB("sOmManager::isStageInitOK")
    return {};
}

u32 sOmManager::getGatheringItem(u32 type, u32* buff, u32 buff_size) {
    unsigned int v2_7;
    if (mprGatheringItem == nullptr) {
        v2_7 = 0;
    } else {
        if (mprGatheringItem->getDataNum() == 0) {
            v2_7 = 0;
        } else {
            unsigned int i0_9 = 0;
            unsigned int i0_10 = 0;
            unsigned int v1_9;
            for (;;) {
                cGatheringItem* t0 = mprGatheringItem->getData(i0_10);
                if (t0 == nullptr) {
                    v1_9 = i0_9;
                } else {
                    if (t0->mType != type) {
                        v1_9 = i0_9;
                    } else {
                        if (buff != nullptr) {
                            if (i0_9 < buff_size) {
                                buff[i0_9] = t0->mItemNo;
                            }
                        }
                        v1_9 = i0_9 + 1u;
                    }
                }
                if ((i0_10 + 1u) < mprGatheringItem->getDataNum()) {
                    i0_9 = v1_9;
                    i0_10 += 1u;
                } else {
                    v2_7 = v1_9;
                    break;
                }
            }
        }
    }
    return v2_7;
}

bool sOmManager::isQuestFlag(cOmControl* pctrl, u32 flagNo) const {
    if (pctrl != nullptr) {
        if (pctrl->mLot.mbMyQuest) {
            return sQuestManagerExt::getInstance()->isMyQuestFlag(flagNo);
        } else {
            return sQuestManagerExt::getInstance()->isQuestFlag(flagNo);
        }
    } else {
        return false;
    }
}

bool sOmManager::isQuestFlag(cOmControl* pctrl, u32 flagNo, nQuest::QUEST_ID questId) const {
    if (pctrl != nullptr) {
        if (pctrl->mLot.mbMyQuest) {
            bool t0 = sQuestManagerExt::getInstance()->isMyQuestFlag(flagNo, questId);
            return t0;
        } else {
            bool t1 = sQuestManagerExt::getInstance()->isQuestFlag(flagNo, questId);
            return t1;
        }
    } else {
        return false;
    }
}

void sOmManager::setShell(const MtVector3& pos, uDDOModel* pudmg) {
    if (get603000() == nullptr) {
        return;
    }
    if (pudmg != nullptr) {
        sEffectExt::EfcParam param;
        param.setParent(pudmg, -1);
        MtVector3 ofs = pos - pudmg->mPos;
        param.setPos(ofs);
        rEffectProvider* pr = static_cast<rEffectProvider*>(sResource::getInstance()->create(rEffectProvider::DTI, "effect\\epv\\om\\p_om603000", 1u));
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pr, 8, 0, param, pudmg);
        if (pr != nullptr) {
            pr->release();
        }
        rSoundRequest* prsrq = static_cast<rSoundRequest*>(sResource::getInstance()->create(rSoundRequest::DTI, "sound\\se\\om\\om603000\\om603000", 1u));
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(prsrq, 75u, reinterpret_cast<uintptr>(this), pos, 0u, nullptr, nullptr);
        if (prsrq != nullptr) {
            prsrq->release();
        }
    }
    for (u32 scnt = 0; scnt < mHitShellNum; scnt++) {
        uOmShell* pus = new (16u) uOmShell();
        if (pus != nullptr) {
            pus->mDelayTimer = static_cast<f32>(scnt) * sOmManager::getInstance()->mDelayTimeScale;
            pus->mStartPos = pos;
            pus->setPos(pos);
            sUnit::getInstance()->addBottom(LINE_8, pus, static_cast<u64>(0u));
        }
    }
}

void sOmManager::add603000(cOmControl* pctrl) {
    // Approximate from the ELF
    if (pctrl == nullptr) {
        return;
    }
    if (m60300Num > 3u) {
        return;
    }
    cOmControl* * p0 = &mpCtrl603000[0];
    u32 cnt = 0;
    do {
        if ((*p0) == nullptr) {
            *p0 = pctrl;
            m60300Num = m60300Num + 1u;
            return;
        }
        p0 += static_cast<int>(1);
        cnt += 1u;
    } while (cnt <= 3u);
}

void sOmManager::remove603000(cOmControl* pctrl) {
    cOmControl* * p0 = &mpCtrl603000[0];
    u32 cnt = 0;
    if (pctrl != nullptr) {
        do {
            if (pctrl == (*p0)) {
                *p0 = nullptr;
                m60300Num = m60300Num - 1u;
                return;
            }
            p0 += static_cast<int>(1);
            cnt += 1u;
        } while (cnt <= 3u);
    }
}

void sOmManager::releaseWarpList() {
    if (mWarpList.mLength != 0) {
        u32 v0_0 = mWarpList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mWarpList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mWarpList.mpArray[i0_3];
                v1_0 = mWarpList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWarpList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mWarpList.mpArray));
    }
    mWarpList.mpArray = nullptr;
    mWarpList.mBufsiz = 0;
    mWarpList.mLength = 0;
    if (mWarpArcLoader.mLength != 0) {
        u32 v3_0 = mWarpArcLoader.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mWarpArcLoader.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mWarpArcLoader.mpArray[i3_3];
                v4_0 = mWarpArcLoader.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWarpArcLoader.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mWarpArcLoader.mpArray));
    }
    mWarpArcLoader.mpArray = nullptr;
    mWarpArcLoader.mBufsiz = 0;
    mWarpArcLoader.mLength = 0;
    mpWarpNearest = nullptr;
    if (mpOmLoadList != nullptr) {
        mpOmLoadList->release();
        mpOmLoadList = nullptr;
    }
}

f32 sOmManager::getWarpDist(sOmManager::cWarpData* data, MtVector3& pos) {
    f32 dist = 1000000.0f;
    if (data != nullptr) {
        MtVector3 pl_pos = sPlayerManager::getInstance()->getMyPlayer()->getWorldPos() + MtVector3(0.0f, 50.0f, 0.0f);
        switch (data->mType) {
        case 1: {
            cOmControl* pCtrl = static_cast<cOmControl*>(data->mpOwner);
            if (pCtrl != nullptr) {
                pos = pCtrl->getWorldPos() + MtVector3(0.0f, 50.0f, 0.0f);
                dist = (pl_pos - pos).length();
            }
            break;
        }
        case 2: {
            cScenario* pSce = static_cast<cScenario*>(data->mpOwner);
            if (pSce != nullptr && pSce->getArea() != nullptr) {
                pos = pSce->getArea()->getCenter();
                dist = (pl_pos - pos).length();
            }
            break;
        }
        }
    }
    return dist;
}

void sOmManager::addWarpList(MtObject* owner) {
    if (owner == nullptr) {
        return;
    }
    for (u32 i = 0; i < mWarpList.length(); i++) {
        cWarpData* data = mWarpList[i];
        if (data != nullptr && data->mpOwner == owner) {
            return;
        }
    }
    lock();
    if (owner->isKindOf(cOmControl::DTI)) {
        cOmControl* pCtrl = static_cast<cOmControl*>(owner);
        if (pCtrl->mOmID == 511151) {
            unlock();
            return;
        }
        for (u32 i = 0; i < 3; i++) {
            if (pCtrl->mLot.mStageNo[i] == 0 && pCtrl->mLot.mStartPosNo[i] == 0) {
                continue;
            }
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isHouse(pCtrl->mLot.mStageNo[i])) {
                continue;
            }
            if (pCtrl->mLot.mStageNo[i] == sGame::getInstance()->getStageNo()) {
                continue;
            }
            cWarpData* data = new (16u) cWarpData();
            if (data != nullptr) {
                data->mType = 1;
                data->mNextStageNo = pCtrl->mLot.mStageNo[i];
                data->mNextStartPos = pCtrl->mLot.mStartPosNo[i];
                data->mpOwner = owner;
                mWarpList.add(data);
            }
        }
    } else if (owner->isKindOf(cScenario::DTI)) {
        cScenario* pSce = static_cast<cScenario*>(owner);
        cScenarioArg* pArg = pSce->getArg();
        if (pArg != nullptr && pArg->isKindOf(cScenarioArg_AreaJump::DTI)) {
            cScenarioArg_AreaJump* pArg = static_cast<cScenarioArg_AreaJump*>(pSce->getArg());
            if (pArg != nullptr && pSce->getArea() != nullptr) {
                if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isHouse(pArg->mStageNo)) {
                    if (pArg->mStageNo != sGame::getInstance()->getStageNo()) {
                        cWarpData* data = new (16u) cWarpData();
                        if (data != nullptr) {
                            data->mType = 2;
                            data->mNextStageNo = pArg->mStageNo;
                            data->mNextStartPos = pArg->mPosNo;
                            data->mpOwner = owner;
                            mWarpList.add(data);
                        }
                    }
                }
            }
        }
    }
    unlock();
}

void sOmManager::deleteWarpList(MtObject* owner) {
    if (owner == nullptr) {
        return;
    }
    lock();
    for (u32 i = 0; i < mWarpList.length(); i++) {
        cWarpData* data = mWarpList[i];
        if (data != nullptr && data->mpOwner == owner) {
            if (mpWarpNearest == data) {
                mpWarpNearest = nullptr;
            }
            mWarpList.erase(data);
            i--;
        }
    }
    unlock();
}

__attribute__((weak)) void sOmManager::moveWarpList() {
    DDON_STUB("sOmManager::moveWarpList")
    /* stub */
}

void sOmManager::addWarpArcLoader(s32 stageNo, s32 startPos) {
    if (mpOmLoadList != nullptr) {
        cOmLoadList* pList = mpOmLoadList->searchData(stageNo, startPos);
        if (pList != nullptr) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            if (pList->mOmList.mLength != 0) {
                unsigned int i0_3 = 0;
                const MtDTI* v1_0;
                for (;;) {
                    MtObject* v1_9 = pList->mOmList.mpArray[i0_3];
                    const MtDTI& t0 = v1_9->getDTI();
                    MT_CTSTR v1_1 = cOmLoadList::cOmList::DTI.mName;
                    v1_0 = &t0;
                    for (;;) {
                        if (v1_1 != v1_0->mName) {
                            if (v1_0->mpParent != nullptr) {
                                v1_0 = v1_0->mpParent;
                            } else {
                                break;
                            }
                        } else {
                            if (v1_9 != nullptr) {
                                cOmLoadList::cOmList* pData = static_cast<cOmLoadList::cOmList*>(v1_9);
                                addWarpArcLoaderSub(pData->mOmId);
                            }
                            break;
                        }
                    }
                    if ((i0_3 + 1u) < pList->mOmList.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sOmManager::addWarpArcLoaderSub(u32 omID) {
    cOmArcLoader* find_pload = nullptr;
    u32 num = mWarpArcLoader.length();
    for (u32 cnt = 0; cnt < num; cnt++) {
        cOmArcLoader* pload = mWarpArcLoader[cnt];
        if (pload != nullptr) {
            if (pload->mOmID == omID) {
                pload->addRefCnt();
                find_pload = pload;
                break;
            }
        }
    }
    if (find_pload == nullptr) {
        cOmArcLoader* pload = new (16) cOmArcLoader;
        if (pload != nullptr) {
            pload->reqLoad(omID, 10000.0f, cOmArcLoader::LOAD_PRIO_LOW);
            pload->addRefCnt();
            mWarpArcLoader.add(pload);
        }
    }
}

void sOmManager::eraseWarpArcLoader() {
    lock();
    for (u32 cnt = 0; cnt < mWarpArcLoader.length(); cnt++) {
        cOmArcLoader* pload = mWarpArcLoader[cnt];
        if (pload != nullptr && pload->mRefCnt <= 0) {
            mWarpArcLoader.erase(pload);
            cnt--;
        }
    }
    unlock();
}

inline sOmManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOmManager::MyDTI sOmManager::DTI("sOmManager", &::sUnitManager::DTI, 20816ul, 0u, 0u);

sOmManager* sOmManager::mpInstance;

MtObject* sOmManager::MyDTI::newInstance() const {
    return new (16u) sOmManager;
}

const MtDTI& sOmManager::cOmArcLoader::getDTI() const {
    return sOmManager::cOmArcLoader::DTI;
}

sOmManager::cOmArcLoader::~cOmArcLoader() {
    mArc.releaseArc();
    mRnoArc = 0;
}

__attribute__((weak)) void sOmManager::cOmArcLoader::move() {
    DDON_STUB("sOmManager::cOmArcLoader::move")
    /* stub */
}

bool sOmManager::cOmArcLoader::sortFunc(const sOmManager::cOmArcLoader* pa, const sOmManager::cOmArcLoader* pb, u32) {
    if (pb->mLoadPrio >= pa->mLoadPrio) {
        return pa->mLoadLength > pb->mLoadLength;
    } else {
        return true;
    }
}

bool sOmManager::cOmArcLoader::isEnableArc() const {
    return mRnoArc == 3;
}

inline sOmManager::cOmArcLoader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOmManager::cOmArcLoader::MyDTI sOmManager::cOmArcLoader::DTI("sOmManager::cOmArcLoader", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* sOmManager::cOmArcLoader::MyDTI::newInstance() const {
    return new (16u) cOmArcLoader;
}

const MtDTI& sOmManager::cWarpData::getDTI() const {
    return sOmManager::cWarpData::DTI;
}

inline sOmManager::cWarpData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOmManager::cWarpData::MyDTI sOmManager::cWarpData::DTI("sOmManager::cWarpData", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sOmManager::cWarpData::MyDTI::newInstance() const {
    return new (16u) sOmManager::cWarpData;
}

const MtDTI& sOmManager::cClanEmblemTextureCtrl::getDTI() const {
    return sOmManager::cClanEmblemTextureCtrl::DTI;
}

sOmManager::cClanEmblemTextureCtrl::~cClanEmblemTextureCtrl() {
    if (mpScreenSpace != nullptr) {
        mpScreenSpace->kill();
        mpScreenSpace = nullptr;
    }
    if (mpRenderTargetTexture == nullptr) {
        return;
    }
    mpRenderTargetTexture->release();
    mpRenderTargetTexture = nullptr;
}

void sOmManager::cClanEmblemTextureCtrl::setup() {
    rRenderTargetTexture* t0 = mpRenderTargetTexture;
    if (t0 != nullptr) {
        t0->release();
        mpRenderTargetTexture = nullptr;
        sArchiveManager* t2 = sArchiveManager::getInstance();
        cResource* t3 = t2->createRes("clankyoten", "RES_ID_CLAN_EMBLEM_TX", 1u, false);
        mpRenderTargetTexture = static_cast<rRenderTargetTexture*>(t3);
        bool t5 = createScreenSpace();
        rRenderTargetTexture* t7 = mpRenderTargetTexture;
        if (t7 != nullptr) {
            uScreenSpace* t8 = mpScreenSpace;
            if (t8 != nullptr) {
                rRenderTargetTexture* t9 = t8->mpRenderTarget;
                if (t9 != nullptr) {
                    t9->release();
                    t8->mpRenderTarget = nullptr;
                    t8->releaseTexture();
                    t8->mpRenderTarget = t7;
                    t7->addRef();
                    rRenderTargetTexture* t13 = t8->mpRenderTarget;
                    t8->createDepth(t13);
                } else {
                    t8->releaseTexture();
                    t8->mpRenderTarget = t7;
                    t7->addRef();
                    rRenderTargetTexture* t13 = t8->mpRenderTarget;
                    t8->createDepth(t13);
                }
            }
        }
    } else {
        sArchiveManager* t2 = sArchiveManager::getInstance();
        cResource* t3 = t2->createRes("clankyoten", "RES_ID_CLAN_EMBLEM_TX", 1u, false);
        mpRenderTargetTexture = static_cast<rRenderTargetTexture*>(t3);
        bool t5 = createScreenSpace();
        rRenderTargetTexture* t7 = mpRenderTargetTexture;
        if (t7 != nullptr) {
            uScreenSpace* t8 = mpScreenSpace;
            if (t8 != nullptr) {
                rRenderTargetTexture* t9 = t8->mpRenderTarget;
                if (t9 != nullptr) {
                    t9->release();
                    t8->mpRenderTarget = nullptr;
                    t8->releaseTexture();
                    t8->mpRenderTarget = t7;
                    t7->addRef();
                    rRenderTargetTexture* t13 = t8->mpRenderTarget;
                    t8->createDepth(t13);
                } else {
                    t8->releaseTexture();
                    t8->mpRenderTarget = t7;
                    t7->addRef();
                    rRenderTargetTexture* t13 = t8->mpRenderTarget;
                    t8->createDepth(t13);
                }
            }
        }
    }
}

bool sOmManager::cClanEmblemTextureCtrl::createScreenSpace() {
    // Approximate from the ELF
    uScreenSpace* j0;
    if (mpScreenSpace != nullptr) {
        delete mpScreenSpace;
        mpScreenSpace = nullptr;
    }
    uScreenSpace* t0 = new (16u) uScreenSpace;
    if ((mpScreenSpace = t0) != nullptr) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16)) & 0xFC00FFFFu) | 0x10000u;
        uScreenSpace* t1 = mpScreenSpace;
        t1->mSceneView = 32;
        t1->mLayer = 1;
        t1->mPriority = 0;
        if (t1->mTextureSize != 0) {
            if (t1->mpRenderTarget == nullptr) {
                t1->createTexture(0u);
                uScreenSpace* t2 = mpScreenSpace;
                j0 = t2;
            } else {
                j0 = t1;
            }
        } else {
            j0 = t1;
        }
        j0->mDepthToAlpha = true;
        j0->mDraw2D = false;
        j0->mFXAA = false;
        sUnit::getInstance()->addBottom(LINE_20, static_cast<cUnit*>(j0), sUnitExt::GPT_UI_SUB);
        return true;
    } else {
        return false;
    }
}

void sOmManager::cClanEmblemTextureCtrl::release() {
    if (mpScreenSpace != nullptr) {
        mpScreenSpace->kill();
        mpScreenSpace = nullptr;
    }
    if (mpRenderTargetTexture == nullptr) {
        return;
    }
    mpRenderTargetTexture->release();
    mpRenderTargetTexture = nullptr;
}

inline sOmManager::cClanEmblemTextureCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOmManager::cClanEmblemTextureCtrl::MyDTI sOmManager::cClanEmblemTextureCtrl::DTI("sOmManager::cClanEmblemTextureCtrl", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sOmManager::cClanEmblemTextureCtrl::MyDTI::newInstance() const {
    return new (16u) sOmManager::cClanEmblemTextureCtrl;
}

