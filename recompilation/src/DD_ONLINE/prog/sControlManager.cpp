// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sControlManager.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cNetGameServer.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cZoneUnitCtrl.h"
#include "cpComponent.h"
#include "cpLayout.h"
#include "cpNpc.h"
#include "cpTalk.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rLayoutGroupParam.h"
#include "rLocationData.h"
#include "rNpcEditData.h"
#include "rStageInfo.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "sGeneralPoint.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sControlManager::getDTI() const {
    return sControlManager::DTI;
}

void* sControlManager::operator new(size_t sz, u32 align) {
    return sControlManager::getAllocator()->memAlloc(sz, align, sControlManager::DTI.getID());
}

sControlManager::sControlManager() {
    DDON_STUB("sControlManager::sControlManager")
    /* stub */
}

__attribute__((noinline)) sControlManager::~sControlManager() {
    // Approximate from the ELF
    if (mDispPriorityData.mLength != 0) {
        u32 v0_0 = mDispPriorityData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDispPriorityData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDispPriorityData.mpArray[i0_3];
                v1_0 = mDispPriorityData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDispPriorityData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDispPriorityData.mpArray));
    }
    mDispPriorityData.mpArray = nullptr;
    mDispPriorityData.mBufsiz = 0;
    mDispPriorityData.mLength = 0;
}

void sControlManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "UnitList", static_cast<MtObject*>(&mRefArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Add List", static_cast<MtObject*>(&mAddArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Del List", static_cast<MtObject*>(&mDelArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "表示最大距離", &mDispMaxDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "遠くと判定する距離", &mFarDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "表示ユニット数", &mTotalDispUnitNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NPCの拡張モーションをロードする距離", &mNpcLoadArcDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NPCの拡張モーションを解放する距離", &mNpcReleaseArcDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "表示禁止時間", &mDisableDispTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "強制表示時間", &mForceDispTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ベイクしてないユニット数", &mNoBakedUnit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "フェード中ユニット数", &mFadeUnitNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "フェード中ユニットの最大数", &mFadeUnitMaxNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "モデル数", &mDispObjModelNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ロード中のコントローラー数", &mLoadCtrlNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ロード中のコントローラー最大数", &mLoadCtrlMaxNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "実際に表示しているユニット数", &mRealDispUnitNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "実際に表示するユニット最大数", &mRealDispUnitMaxNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "MemLimit", &mMemoryLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAQC", &mAQC, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAQCmsec", &mAQCmsec, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAQCUnitMinNum", &mAQCUnitMinNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAQCUnitMaxNum", &mAQCUnitMaxNum, 0u, 0u);
}

MtUI* sControlManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sControlManager::init() {
    // Approximate from the ELF
    if (mRefArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRefArray.mpArray));
    }
    mRefArray.mpArray = nullptr;
    mRefArray.mLength = 0;
    mRefArray.mBufsiz = 0;
    if (mAddArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
    }
    mAddArray.mpArray = nullptr;
    mAddArray.mLength = 0;
    mAddArray.mBufsiz = 0;
    if (mDelArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
    }
    mDelArray.mpArray = nullptr;
    mDelArray.mLength = 0;
    mDelArray.mBufsiz = 0;
    if (mDispArray.mBufsiz <= 99u) {
        void* t0 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(800ul, 16u);
        memset(t0, 0, 800ul);
        memcpy(t0, static_cast<const void*>(mDispArray.mpArray), static_cast<size_t>(mDispArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDispArray.mpArray));
        mDispArray.mpArray = static_cast<MtObject* *>(t0);
        mDispArray.mBufsiz = 100;
    }
}

void sControlManager::reset() {
    releaseUnitAll();
}

__attribute__((weak)) void sControlManager::move() {
    DDON_STUB("sControlManager::move")
    /* stub */
}

__attribute__((weak)) void sControlManager::clear() {
    DDON_STUB("sControlManager::clear")
    /* stub */
}

__attribute__((weak)) bool sControlManager::update() {
    DDON_STUB("sControlManager::update")
    return {};
}

__attribute__((weak)) void sControlManager::addUnit(uControl* p, u32 unique_id, u32 line, u64 unit_group, u32 add_type) {
    // Approximate from the ELF
    if (p == nullptr) {
        return;
    }
    if (add_type != 0) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), static_cast<cUnit*>(p), unit_group);
    } else {
        sUnit::getInstance()->addTop(static_cast<MOVE_LINE>(line), static_cast<cUnit*>(p), unit_group);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mAddArray.mLength;
        u32 t1 = mAddArray.mBufsiz;
        if (t0 < t1) {
            mAddArray.mLength = t0 + 1u;
            mAddArray.mpArray[t0] = static_cast<MtObject*>(p);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            p->mUnitParam = unique_id;
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mAddArray.mpArray), static_cast<size_t>(mAddArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
            mAddArray.mpArray = static_cast<MtObject* *>(t2);
            mAddArray.mBufsiz = t1 + 32u;
            u32 t3 = mAddArray.mLength;
            mAddArray.mLength = t3 + 1u;
            mAddArray.mpArray[t3] = static_cast<MtObject*>(p);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            p->mUnitParam = unique_id;
        }
    } else {
        u32 t0 = mAddArray.mLength;
        u32 t1 = mAddArray.mBufsiz;
        if (t0 < t1) {
            mAddArray.mLength = t0 + 1u;
            mAddArray.mpArray[t0] = static_cast<MtObject*>(p);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            p->mUnitParam = unique_id;
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mAddArray.mpArray), static_cast<size_t>(mAddArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
            mAddArray.mpArray = static_cast<MtObject* *>(t2);
            mAddArray.mBufsiz = t1 + 32u;
            u32 t3 = mAddArray.mLength;
            mAddArray.mLength = t3 + 1u;
            mAddArray.mpArray[t3] = static_cast<MtObject*>(p);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            p->mUnitParam = unique_id;
        }
    }
}

void sControlManager::addUnit(uControl* pUnit) {
    addUnit(pUnit, pUnit->getUniqueId(), 6u, pUnit->getUnitGroup(), 1u);
}

__attribute__((weak)) uControl* sControlManager::createControl(u8 ctrlType, u32 gitk, u32 uniqId, u32 unitId, cContextInstance* pContext) {
    DDON_STUB("sControlManager::createControl")
    return nullptr;
}

__attribute__((weak)) void sControlManager::killUnit(uDDOModel* pModel) {
    DDON_STUB("sControlManager::killUnit")
    /* stub */
}

__attribute__((weak)) void sControlManager::releaseUnit(uControl* p) {
    DDON_STUB("sControlManager::releaseUnit")
    /* stub */
}

void sControlManager::releaseUnitAllFromType(s32 Type, bool IsDeleteContext) {
    // Approximate from the ELF
    u32 num = mRefArray.mLength;
    if (num != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mRefArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                if (static_cast<unsigned int>(static_cast<uControl*>(mRefArray.getBuffer()[static_cast<int>(i0_3)])->mCtrlType) == static_cast<unsigned int>(Type)) {
                    releaseUnit(static_cast<uControl*>(mRefArray.getBuffer()[static_cast<int>(i0_3)]));
                    mRefArray.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                }
            }
            if (num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void sControlManager::releaseUnitAll() {
    // Approximate from the ELF
    update();
    u32 num = mRefArray.mLength;
    if (num != 0) {
        unsigned int i0_3 = 0;
        MtObject* * v1_0;
        for (;;) {
            if (mRefArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                releaseUnit(static_cast<uControl*>(mRefArray.getBuffer()[static_cast<int>(i0_3)]));
            }
            v1_0 = mRefArray.getBuffer();
            v1_0[static_cast<int>(i0_3)] = nullptr;
            if (num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mbModify = true;
    if (mRefArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRefArray.mpArray));
    }
    mRefArray.mpArray = nullptr;
    mRefArray.mBufsiz = 0;
    mRefArray.mLength = 0;
    if (mAddArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
    }
    mAddArray.mpArray = nullptr;
    mAddArray.mLength = 0;
    mAddArray.mBufsiz = 0;
    if (mDispArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDispArray.mpArray));
    }
    mDispArray.mpArray = nullptr;
    mDispArray.mLength = 0;
    mDispArray.mBufsiz = 0;
}

__attribute__((weak)) uControl* sControlManager::getUnitFromUniqueId(u32 UniqueId) {
    // Approximate from the ELF
    u32 v0_0 = getUnitNum();
    if (v0_0 != 0) {
        MtObject* * v0_1 = mRefArray.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[static_cast<int>(i0_2)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 372)) == UniqueId) {
                    return static_cast<uControl*>(v0_1[static_cast<int>(i0_2)]);
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    u32 v3_0 = mAddArray.mLength;
    MtObject* v5_3;
    if (v3_0 == 0) {
        v5_3 = nullptr;
    } else {
        MtObject* * v3_2 = mAddArray.getBuffer();
        for (unsigned int i3_1 = 0;;) {
            if (v3_2[static_cast<int>(i3_1)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[static_cast<int>(i3_1)]) + 372)) == UniqueId) {
                    v5_3 = v3_2[static_cast<int>(i3_1)];
                    break;
                }
            }
            if ((i3_1 + 1u) < v3_0) {
                i3_1 += 1u;
            } else {
                v5_3 = nullptr;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<uControl*>(v5_3);
}

__attribute__((weak)) bool sControlManager::isExistEnemyFromGroup(u32 group) {
    DDON_STUB("sControlManager::isExistEnemyFromGroup")
    return {};
}

__attribute__((weak)) void sControlManager::parallelUpdateDispCtrlList(uintptr params) {
    DDON_STUB("sControlManager::parallelUpdateDispCtrlList")
    /* stub */
}

__attribute__((weak)) void sControlManager::moveCtrlDispEnable() {
    DDON_STUB("sControlManager::moveCtrlDispEnable")
    /* stub */
}

__attribute__((weak)) void sControlManager::updateDispCtrlList(MtTypedArray<sControlManager::CtrlDispParam>& List, sControlManager::CtrlDispParam* pBuff) {
    DDON_STUB("sControlManager::updateDispCtrlList")
    /* stub */
}

__attribute__((weak)) u8 sControlManager::getDispPriorityType(uControl* pCtrl) {
    DDON_STUB("sControlManager::getDispPriorityType")
    return {};
}

void sControlManager::dispOnList(MtTypedArray<sControlManager::CtrlDispParam>& List) {
    // Approximate from the ELF
    mLoadCtrlNum = 0;
    u32 v0_0 = List.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = List.getBuffer();
        unsigned int i0_2 = 0;
        unsigned int i0_3 = 0;
        unsigned int v1_0;
        for (;;) {
            MtObject* t0 = v0_1[static_cast<int>(i0_2)];
            unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8);
            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 80);
            if (t2 == 0) {
                v1_0 = i0_3;
            } else {
                unsigned char t3 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 104);
                if (t3 == 32) {
                    v1_0 = i0_3;
                } else {
                    u32 t4 = mDispObjModelNum;
                    mDispObjModelNum = t4 + 1u;
                    unsigned char t5 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 358);
                    if (t5 == 0) {
                        v1_0 = i0_3;
                    } else {
                        u32 t6 = mFadeUnitNum;
                        mFadeUnitNum = t6 + 1u;
                        v1_0 = i0_3 + 1u;
                    }
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 += 1u;
                i0_3 = v1_0;
            } else {
                break;
            }
        }
        if (v0_0 != 0) {
            u32 dispNum = v1_0;
            for (unsigned int i3_9 = 0;;) {
                MtObject* * t8 = List.getBuffer();
                MtObject* t9 = t8[static_cast<int>(i3_9)];
                uControl* t10 = static_cast<CtrlDispParam*>(t9)->pCtrl;
                if (t10 != nullptr) {
                    unsigned int t11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t10) + 16);
                    if (t10->isEnable()) {
                        t10->mLoadPriority = i3_9;
                        MtObject* t12 = t8[static_cast<int>(i3_9)];
                        unsigned char t13 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t12) + 20);
                        t10->mPriorityNo = t13;
                        u32 t14 = mDispArray.mLength;
                        u32 t15 = mDispArray.mBufsiz;
                        if (t14 < t15) {
                            mDispArray.mLength = t14 + 1u;
                            MtObject* * t16 = mDispArray.mpArray;
                            t16[t14] = static_cast<MtObject*>(t10);
                        } else {
                            MtAllocator* t17 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                            unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t17) + 0);
                            void* t20 = t17->memAlloc(static_cast<size_t>(t15 + 32u) * 8, 16u);
                            memset(t20, 0, static_cast<size_t>(t15 + 32u) * 8);
                            MtObject* * t23 = mDispArray.mpArray;
                            u32 t24 = mDispArray.mLength;
                            memcpy(t20, static_cast<const void*>(t23), static_cast<size_t>(t24) * 8);
                            MtAllocator* t26 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                            unsigned long t28 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t26) + 0);
                            MtObject* * t29 = mDispArray.mpArray;
                            t26->memFree(static_cast<void*>(t29));
                            mDispArray.mpArray = static_cast<MtObject* *>(t20);
                            mDispArray.mBufsiz = t15 + 32u;
                            u32 t31 = mDispArray.mLength;
                            mDispArray.mLength = t31 + 1u;
                            mDispArray.mpArray[t31] = static_cast<MtObject*>(t10);
                        }
                        MtObject* * t32 = List.getBuffer();
                        MtObject* t33 = t32[static_cast<int>(i3_9)];
                        if (checkForceDispOff(static_cast<CtrlDispParam*>(t33))) {
                            t10->mIsDisp = false;
                        } else {
                            MtObject* * t35 = List.getBuffer();
                            MtObject* t36 = t35[static_cast<int>(i3_9)];
                            u8 t37 = static_cast<CtrlDispParam*>(t36)->PriorityType;
                            if (t37 <= 1) {
                                t10->mIsDisp = true;
                                u8 t38 = t10->mCtrlType;
                                u32 t39 = dispNum;
                                dispNum = t39 + (t38 != 32);
                            } else {
                                u32 t40 = mTotalDispUnitNum;
                                u32 t41 = dispNum;
                                if (t41 < t40) {
                                    uDDOModel* t42 = t10->mpModel;
                                    if (t42 != nullptr) {
                                        t10->mIsDisp = true;
                                        u32 t43 = dispNum;
                                        dispNum = t43 + 1u;
                                    } else {
                                        u32 t44 = mFadeUnitNum;
                                        u32 t45 = dispNum;
                                        if ((t44 + t45) < t40) {
                                            u32 t46 = mLoadCtrlNum;
                                            if (t46 != 0) {
                                                u8 t47 = t10->mCtrlType;
                                                if ((t47 | 8) == 8) {
                                                    cContextInstance* t48 = t10->getContextInst();
                                                    cPlayerLoadManager& t49 = cContextInterface::getPlayerLoadMgr(t48);
                                                    s32 t50 = t49.getLoadStatus();
                                                    if (t50 != 0) {
                                                        if (t50 != 5) {
                                                            t10->mIsDisp = true;
                                                            u32 t7 = mLoadCtrlNum;
                                                            mLoadCtrlNum = t7 + 1u;
                                                            u32 t43 = dispNum;
                                                            dispNum = t43 + 1u;
                                                        }
                                                    }
                                                } else {
                                                    if (t10->mArcLoadMgr.isArcLoad()) {
                                                        if (!t10->isArcLoadFinish()) {
                                                            t10->mIsDisp = true;
                                                            u32 t7 = mLoadCtrlNum;
                                                            mLoadCtrlNum = t7 + 1u;
                                                            u32 t43 = dispNum;
                                                            dispNum = t43 + 1u;
                                                        }
                                                    }
                                                }
                                            } else {
                                                t10->mIsDisp = true;
                                                u32 t7 = mLoadCtrlNum;
                                                mLoadCtrlNum = t7 + 1u;
                                                u32 t43 = dispNum;
                                                dispNum = t43 + 1u;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                u32 t52 = List.mLength;
                if ((i3_9 + 1u) < t52) {
                    i3_9 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) bool sControlManager::checkForceDispOff(sControlManager::CtrlDispParam* pParam) {
    DDON_STUB("sControlManager::checkForceDispOff")
    return {};
}

__attribute__((weak)) void sControlManager::setDispEnableAll() {
    DDON_STUB("sControlManager::setDispEnableAll")
    /* stub */
}

__attribute__((weak)) uControl* sControlManager::getUnit(const cContextInstance* pContextInst) {
    DDON_STUB("sControlManager::getUnit")
    return nullptr;
}

uDDOModel* sControlManager::getUnitFSMDemo(u32 type, u32 group, u32 id) {
    // Approximate from the ELF
    switch (type) {
        case 0:
        {
            uDDOModel* pModel = sPlayerManager::getInstance()->getMyPlayer();
            if (pModel == nullptr) {
                uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(0u);
                if (pCtrl != nullptr) {
                    return pCtrl->getObjModel();
                } else {
                    return nullptr;
                }
            } else {
                return pModel;
            }
            break;
        }
        case 1:
        {
            u32 t0 = nLayout::createUniqueID(nLayout::U_NPC, group, id, sGame::getInstance()->getStageNo());
            uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(t0);
            if (pCtrl != nullptr) {
                return pCtrl->getObjModel();
            } else {
                return nullptr;
            }
            break;
        }
        case 2:
        {
            u32 uniqueId = nLayout::createUniqueID(nLayout::U_ENEMY, group, id, 31u, sGame::getInstance()->getStageNo());
            uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
            if (pCtrl != nullptr) {
                return pCtrl->getObjModel();
            } else {
                return nullptr;
            }
            break;
        }
        case 3:
        {
            u32 t0 = nLayout::createUniqueID(nLayout::U_OM, group, id, sGame::getInstance()->getStageNo());
            uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(t0);
            if (pCtrl != nullptr) {
                return pCtrl->getObjModel();
            } else {
                return nullptr;
            }
            break;
        }
        default:
        {
            uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(0u);
            if (pCtrl != nullptr) {
                return pCtrl->getObjModel();
            } else {
                return nullptr;
            }
            break;
        }
    }
}

void sControlManager::setTotalDispUnitNum(u32 num) {
    mTotalDispUnitNum = 80;
    mRealDispUnitMaxNum = 40;
    mLoadCtrlMaxNum = 40;
}

void sControlManager::setDispMaxDist(f32 dist) {
    mDispMaxDist = dist;
}

bool sControlManager::isEnableUnit(uControl* pUnit) {
    if (pUnit != nullptr) {
        return pUnit->isEnable();
    } else {
        return false;
    }
}

__attribute__((weak)) bool sControlManager::dispObjModel(uControl* pCtrl) {
    DDON_STUB("sControlManager::dispObjModel")
    return {};
}

void sControlManager::dispPlayerModel(uControl* pCtrl) {
    // Approximate from the ELF
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    cContextInstance* p_inst;
    if (pCtrl != nullptr) {
        if (sBakingJointOrder::getInstance()->isBakingJoint()) {
            if (mNoBakedUnit > 1u) {
                return;
            } else {
                p_inst = pCtrl->getContextInst();
                if (p_inst != nullptr) {
                    const MtDTI& t0 = p_inst->getDTI();
                    v0_1 = cContextInstHm::DTI.mName;
                    v0_0 = &t0;
                } else {
                    return;
                }
            }
        } else {
            p_inst = pCtrl->getContextInst();
            if (p_inst != nullptr) {
                const MtDTI& t0 = p_inst->getDTI();
                v0_1 = cContextInstHm::DTI.mName;
                v0_0 = &t0;
            } else {
                return;
            }
        }
    } else {
        return;
    }
    cContextInstHm* p_hm_inst;
    for (;;) {
        if (v0_1 == v0_0->mName) {
            p_hm_inst = static_cast<cContextInstHm*>(p_inst);
            break;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                p_hm_inst = nullptr;
                break;
            }
        }
    }
    sPlayerManager::playerSyncLoadCoreSub(p_hm_inst);
    if (cContextInterface::getPlayerLoadMgr(pCtrl->mContextInterface.mpContextInstance).isLoadFinish()) {
        createPlayerModel(pCtrl);
        return;
    }
}

__attribute__((weak)) void sControlManager::dispEnemyModel(uControl* pCtrl) {
    DDON_STUB("sControlManager::dispEnemyModel")
    /* stub */
}

__attribute__((weak)) void sControlManager::createPlayerModel(uControl* pCtrl) {
    DDON_STUB("sControlManager::createPlayerModel")
    /* stub */
}

__attribute__((weak)) void sControlManager::createNpcModel(uControlNpc* pCtrlNpc) {
    DDON_STUB("sControlManager::createNpcModel")
    /* stub */
}

__attribute__((weak)) void sControlManager::applyNpcInfo(uDDOModel* pModel, uControlNpc* pCtrlNpc) {
    DDON_STUB("sControlManager::applyNpcInfo")
    /* stub */
}

__attribute__((weak)) void sControlManager::applyNpcEnemyInfo(uDDOModel* pModel, uControlNpc* pCtrlNpc) {
    DDON_STUB("sControlManager::applyNpcEnemyInfo")
    /* stub */
}

__attribute__((weak)) void sControlManager::applyEnemyInfo(uDDOModel* pModel, uControlEnemy* pCtrlEm) {
    DDON_STUB("sControlManager::applyEnemyInfo")
    /* stub */
}

__attribute__((weak)) void sControlManager::applyHumanEnemyInfo(uDDOModel* pModel, uControlEnemy* pCtrlEm) {
    DDON_STUB("sControlManager::applyHumanEnemyInfo")
    /* stub */
}

__attribute__((weak)) void sControlManager::deleteObjModel(uControl* pCtrl) {
    DDON_STUB("sControlManager::deleteObjModel")
    /* stub */
}

__attribute__((weak)) void sControlManager::checkNpcExMotionLoad(MtTypedArray<sControlManager::CtrlDispParam>& dispList) {
    DDON_STUB("sControlManager::checkNpcExMotionLoad")
    /* stub */
}

void sControlManager::resetClanBaseManager() {
    // Approximate from the ELF
    if (getUnitNum() != 0) {
        u32 v0_0 = getUnitNum();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mRefArray.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                if (static_cast<uControl*>(t0)->mCtrlType == 16) {
                    if (sNpcManager::getInstance()->getNpcUnitType(static_cast<u32>(static_cast<uControl*>(t0)->mNpcId)) == 17) {
                        if (sTalkManager::getInstance()->isChangeClanManager()) {
                            sControlManager::getInstance()->releaseUnit(static_cast<uControl*>(t0));
                        }
                        return;
                    } else {
                        v1_0 = getUnitNum();
                    }
                } else {
                    v1_0 = v0_0;
                }
            } else {
                v1_0 = v0_0;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void sControlManager::initDispPriorityData() {
    DDON_STUB("sControlManager::initDispPriorityData")
    /* stub */
}

sControlManager* sControlManager::mpInstance;

inline sControlManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::MyDTI sControlManager::DTI("sControlManager", &::cSystem::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* sControlManager::MyDTI::newInstance() const {
    DDON_STUB("sControlManager::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sControlManager::cDispPriorityData::getDTI() const {
    return sControlManager::cDispPriorityData::DTI;
}

inline sControlManager::cDispPriorityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::cDispPriorityData::MyDTI sControlManager::cDispPriorityData::DTI("sControlManager::cDispPriorityData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sControlManager::cDispPriorityData::MyDTI::newInstance() const {
    return new (16u) sControlManager::cDispPriorityData;
}

template MtTypedArray<sControlManager::CtrlDispParam>::~MtTypedArray();

template MtTypedArray<sControlManager::cDispPriorityData>::~MtTypedArray();

template MtTypedArray<uControl>::~MtTypedArray();

