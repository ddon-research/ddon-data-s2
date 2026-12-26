// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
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
#include "cGeneralPoint.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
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

using u32 = unsigned int;
bool sortPriority(const sControlManager::CtrlDispParam* a, const sControlManager::CtrlDispParam* b, u32 Param);

const MtDTI& sControlManager::getDTI() const {
    return sControlManager::DTI;
}

void* sControlManager::operator new(size_t sz, u32 align) {
    return sControlManager::getAllocator()->memAlloc(sz, align, sControlManager::DTI.getID());
}

sControlManager::sControlManager() {
    mRefArray.clear(true);
    mAddArray.clear(true);
    mDelArray.clear(true);
    mDispArray.clear(true);
    mbModify = false;
    mpInstance = this;
    mFarDist = 1500.0f;
    mDispMaxDist = 6000.0f;
    mTotalDispUnitNum = 20;
    mNpcLoadArcDist = 9000.0f;
    mNpcReleaseArcDist = 10000.0f;
    mDisableDispTime = 3.0f;
    mForceDispTime = sMain::getInstance()->getFps() * 2.0f;
    mGetPawnNpcUniqueId = 0xffffffffu;
    initDispPriorityData();
    mEmCreateFlg = false;
    mNoBakedUnit = 0;
    mFadeUnitNum = 0;
    mFadeUnitMaxNum = 3;
    mDispObjModelNum = 0;
    mLoadCtrlNum = 0;
    mLoadCtrlMaxNum = 40;
    mRealDispUnitNum = 0;
    mRealDispUnitMaxNum = 10;
    mMemoryLimit = false;
    mAQC = true;
    mAQCmsec = 45.0f;
    mAQCUnitMinNum = 40;
    mAQCUnitMaxNum = 80;
}

sControlManager::~sControlManager() {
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

void sControlManager::move() {
    if (mAQC) {
        f32 fps = sMain::getInstance()->getActualFps();
        f32 msec = 1000.0f / fps;
    if (fps < 10.0f) {
        msec = 100.0f;
    }
        if (msec > mAQCmsec) {
            mRealDispUnitMaxNum = mAQCUnitMinNum;
        } else {
            mRealDispUnitMaxNum = mAQCUnitMaxNum;
        }
    }
    mMemoryLimit = false;
    u32 num = MtMemory::getAllocatorNum();
    for (u32 i = 0; i < num; i++) {
        MtAllocator* pAllocator = MtMemory::getAllocatorIndex(i);
        if (pAllocator == nullptr) {
            continue;
        }
        if (strcmp("Garlic", pAllocator->getName()) == 0) {
            MtHeapAllocator* pHeapAllocator = static_cast<MtHeapAllocator*>(pAllocator);
            if (pHeapAllocator->getMaxAvailSize() < 0x6400000) {
                mMemoryLimit = true;
            }
            break;
        }
    }
    update();
    moveCtrlDispEnable();
}

void sControlManager::clear() {
    update();
    u32 num = mRefArray.length();
    for (u32 i = 0; i < num; i++) {
        uControl* p = getUnitDirect(i);
        if (p != nullptr) {
            returnTicket(p->getUnitParam());
            p->setFix(false);
            p->kill();
            mRefArray[i] = nullptr;
        }
    }
    mRefArray.clear(true);
    mbModify = true;
}

__attribute__((weak)) bool sControlManager::update() {
    DDON_STUB("sControlManager::update")
    return {};
}

void sControlManager::addUnit(uControl* p, u32 unique_id, u32 line, u64 unit_group, u32 add_type) {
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

void sControlManager::killUnit(uDDOModel* pModel) {
    if (pModel != nullptr) {
        if (pModel->isNpc()) {
            sNpcManager::getInstance()->releaseUnit(pModel);
        } else if (pModel->mIsEnemy || pModel->mIsHumanEnemy) {
            sEnemyManager::getInstance()->releaseUnit(pModel);
        } else if (pModel->mIsPlayer || pModel->mIsPawn) {
            sPlayerManager::getInstance()->releaseUnit(pModel);
        }
    }
}

void sControlManager::releaseUnit(uControl* p) {
    if (p == nullptr) {
        return;
    } else {
        u32 v0_0 = mRefArray.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_2 = mRefArray.mpArray;
            unsigned int i0_1 = 0;
            for (;;) {
                if (p == v0_2[i0_1]) {
                    break;
                } else {
                    if ((i0_1 + 1u) < v0_0) {
                        i0_1 = i0_1 + 1u;
                    } else {
                        goto region_751cb4;
                    }
                }
            }
            if (i0_1 != 0xFFFFFFFFu) {
                goto region_751ceb;
            }
        }
    }
    region_751cb4:;
    u32 v3_0;
    v3_0 = mAddArray.mLength;
    if (v3_0 == 0) {
        return;
    } else {
        MtObject* * v3_2 = mAddArray.mpArray;
        unsigned int i3_1 = 0;
        for (;;) {
            if (p != v3_2[i3_1]) {
                if ((i3_1 + 1u) >= v3_0) {
                    return;
                } else {
                    i3_1 = i3_1 + 1u;
                }
            } else {
                break;
            }
        }
        if (i3_1 == 0xFFFFFFFFu) {
            return;
        }
    }
    region_751ceb:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            goto region_751e14;
        }
    }
    u32 v7_0;
    v7_0 = mDelArray.mLength;
    if (v7_0 != 0) {
        MtObject* * v7_2 = mDelArray.mpArray;
        unsigned int i7_1 = 0;
        for (;;) {
            if (p == v7_2[i7_1]) {
                break;
            } else {
                if ((i7_1 + 1u) < v7_0) {
                    i7_1 = i7_1 + 1u;
                } else {
                    goto region_751d38;
                }
            }
        }
        if (i7_1 != 0xFFFFFFFFu) {
            goto region_751dec;
        }
    }
    region_751d38:;
    returnTicket(p->getUnitParam());
    u32 t0;
    t0 = mDelArray.mLength;
    u32 t1;
    t1 = mDelArray.mBufsiz;
    if (t0 < t1) {
        mDelArray.mLength = t0 + 1u;
        mDelArray.mpArray[t0] = static_cast<MtObject*>(p);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mDelArray.mpArray), static_cast<size_t>(mDelArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
        mDelArray.mpArray = static_cast<MtObject* *>(t2);
        mDelArray.mBufsiz = t1 + 32u;
        u32 t3 = mDelArray.mLength;
        mDelArray.mLength = t3 + 1u;
        mDelArray.mpArray[t3] = static_cast<MtObject*>(p);
    }
    region_751dec:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    } else {
        return;
    }
    region_751e14:;
    abort();
}

void sControlManager::releaseUnitAllFromType(s32 Type, bool IsDeleteContext) {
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

void sControlManager::releaseUnitAll() {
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

uControl* sControlManager::getUnitFromUniqueId(u32 UniqueId) {
    u32 v0_0 = getUnitNum();
    if (v0_0 != 0) {
        MtObject* * v0_1 = mRefArray.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            uControl* pCtrl = static_cast<uControl*>(v0_1[static_cast<int>(i0_2)]);
            if (pCtrl != nullptr) {
                if (pCtrl->mUniqueId == UniqueId) {
                    return pCtrl;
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
            uControl* pCtrl = static_cast<uControl*>(v3_2[static_cast<int>(i3_1)]);
            if (pCtrl != nullptr) {
                if (pCtrl->mUniqueId == UniqueId) {
                    v5_3 = pCtrl;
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

bool sControlManager::isExistEnemyFromGroup(u32 group) {
    if (sUnit::getInstance()->mMoveLine[6].mpTop != nullptr) {
        cUnit* v0_3 = sUnit::getInstance()->mMoveLine[6].mpTop;
        const MtDTI* v1_0;
        for (;;) {
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v1_1 = uControlEnemy::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 == v1_0->mName) {
                    uControlEnemy* pCtrlEm = static_cast<uControlEnemy*>(v0_3);
                    if ((pCtrlEm->mLayout.mLayoutId.mLayoutID >> 10) == group) {
                        return true;
                    } else {
                        break;
                    }
                } else {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
            if (v0_3->mpNextUnit != nullptr) {
                v0_3 = v0_3->mpNextUnit;
            } else {
                break;
            }
        }
    }
    return false;
}

__attribute__((weak)) void sControlManager::parallelUpdateDispCtrlList(uintptr params) {
    DDON_STUB("sControlManager::parallelUpdateDispCtrlList")
    /* stub */
}

__attribute__((weak)) void sControlManager::moveCtrlDispEnable() {
    DDON_STUB("sControlManager::moveCtrlDispEnable")
    /* stub */
}

void sControlManager::updateDispCtrlList(MtTypedArray<sControlManager::CtrlDispParam>& List, sControlManager::CtrlDispParam* pBuff) {
    volatile s32 interlock = 0;
    CtrlDispParam** container = static_cast<CtrlDispParam**>(alloca(sizeof(CtrlDispParam*) * mRefArray.length()));
    memset(container, 0, sizeof(CtrlDispParam*) * mRefArray.length());
    PARALLEL_PARAMETERS params;
    params.param0 = reinterpret_cast<uintptr>(&interlock);
    params.param1 = reinterpret_cast<uintptr>(pBuff);
    params.param2 = reinterpret_cast<uintptr>(container);
    for (u32 i = 0; i < sMain::getInstance()->getJobThreadNum(); i++) {
        sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sControlManager::parallelUpdateDispCtrlList), reinterpret_cast<u64>(&params));
    }
    sMain::getInstance()->executeJob(sMain::JOB_DYNAMICPTR);
    const u32 unit_num = getUnitNum();
    for (u32 i = 0; i < unit_num; i++) {
        if (container[i] != nullptr) {
            List.add(container[i]);
        }
    }
}

u8 sControlManager::getDispPriorityType(uControl* pCtrl) {
    u8 t1 = ELSE_NPC;
    if (pCtrl != nullptr) {
        if (pCtrl->mCtrlType == 32 || pCtrl->mCtrlType == 48) {
            t1 = FORCE_DISP;
        } else if (pCtrl->mCtrlType == 0) {
            if (isMySelfCtrl(pCtrl)) {
                t1 = MY_PLAYER;
            } else if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->mStageType != 1) {
                t1 = FORCE_DISP;
            } else if (pCtrl->mpModel != nullptr && pCtrl->isInForceDispTime()) {
                t1 = LOAD_CTRL;
            } else if (sContextManager::getInstance()->isPartyMember(cContextInterface::getPlCharacterId(pCtrl->getContextInst()), 0)) {
                t1 = PT_PLAYER;
            } else {
                t1 = ELSE_PLAYER;
            }
        } else if (pCtrl->mCtrlType == 8) {
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->mStageType != 1) {
                t1 = FORCE_DISP;
            } else if (pCtrl->mpModel != nullptr && pCtrl->isInForceDispTime()) {
                t1 = LOAD_CTRL;
            } else {
                t1 = PT_PAWN;
            }
        } else if (pCtrl->mCtrlType == 16) {
            uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
            if (pCtrlNpc->mIsFsmEventNpc || pCtrlNpc->hasFsmRes()) {
                t1 = FORCE_DISP;
            } else if (sTalkManager::getInstance()->getTalkTarget() != nullptr && pCtrl->getObjModel() == sTalkManager::getInstance()->getTalkTarget()) {
                t1 = FORCE_DISP;
            } else if (pCtrl->mpModel != nullptr && pCtrl->isInForceDispTime()) {
                t1 = LOAD_CTRL;
            } else if (sQuestManagerExt::getInstance()->getHaveQuestTalkScheduleId(pCtrl->getNpcId())) {
                t1 = QUEST_NPC;
            } else if (sNpcManager::getInstance()->isHaveFunction(pCtrl->getNpcId())) {
                t1 = FUNC_NPC;
            } else {
                t1 = ELSE_NPC;
            }
        }
    }
    return t1;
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
            uControl* pCtrl = reinterpret_cast<uControl*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8));
            uDDOModel* t1 = pCtrl->mpModel;
            if (t1 == nullptr) {
                v1_0 = i0_3;
            } else {
                if (pCtrl->isEnemy()) {
                    v1_0 = i0_3;
                } else {
                    u32 t3 = mDispObjModelNum;
                    mDispObjModelNum = t3 + 1u;
                    bool t4 = pCtrl->isFadeOut();
                    if (!t4) {
                        v1_0 = i0_3;
                    } else {
                        u32 t5 = mFadeUnitNum;
                        mFadeUnitNum = t5 + 1u;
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
                MtObject* * t7 = List.getBuffer();
                MtObject* t8 = t7[static_cast<int>(i3_9)];
                uControl* t9 = static_cast<CtrlDispParam*>(t8)->pCtrl;
                if (t9 != nullptr) {
                    unsigned int t10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t9) + 16);
                    if (t9->isEnable()) {
                        t9->mLoadPriority = i3_9;
                        MtObject* t11 = t7[static_cast<int>(i3_9)];
                        unsigned char t12 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t11) + 20);
                        t9->mPriorityNo = t12;
                        u32 t13 = mDispArray.mLength;
                        u32 t14 = mDispArray.mBufsiz;
                        if (t13 < t14) {
                            mDispArray.mLength = t13 + 1u;
                            MtObject* * t15 = mDispArray.mpArray;
                            t15[t13] = static_cast<MtObject*>(t9);
                        } else {
                            MtAllocator* t16 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                            unsigned long t18 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t16) + 0);
                            void* t19 = t16->memAlloc(static_cast<size_t>(t14 + 32u) * 8, 16u);
                            memset(t19, 0, static_cast<size_t>(t14 + 32u) * 8);
                            MtObject* * t22 = mDispArray.mpArray;
                            u32 t23 = mDispArray.mLength;
                            memcpy(t19, static_cast<const void*>(t22), static_cast<size_t>(t23) * 8);
                            MtAllocator* t25 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                            unsigned long t27 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t25) + 0);
                            MtObject* * t28 = mDispArray.mpArray;
                            t25->memFree(static_cast<void*>(t28));
                            mDispArray.mpArray = static_cast<MtObject* *>(t19);
                            mDispArray.mBufsiz = t14 + 32u;
                            u32 t30 = mDispArray.mLength;
                            mDispArray.mLength = t30 + 1u;
                            mDispArray.mpArray[t30] = static_cast<MtObject*>(t9);
                        }
                        MtObject* * t31 = List.getBuffer();
                        MtObject* t32 = t31[static_cast<int>(i3_9)];
                        if (checkForceDispOff(static_cast<CtrlDispParam*>(t32))) {
                            t9->mIsDisp = false;
                        } else {
                            MtObject* * t34 = List.getBuffer();
                            MtObject* t35 = t34[static_cast<int>(i3_9)];
                            u8 t36 = static_cast<CtrlDispParam*>(t35)->PriorityType;
                            if (t36 <= 1) {
                                t9->mIsDisp = true;
                                u8 t37 = t9->mCtrlType;
                                u32 t38 = dispNum;
                                dispNum = t38 + (t37 != 32);
                            } else {
                                u32 t39 = mTotalDispUnitNum;
                                u32 t40 = dispNum;
                                if (t40 < t39) {
                                    uDDOModel* t41 = t9->mpModel;
                                    if (t41 != nullptr) {
                                        t9->mIsDisp = true;
                                        u32 t42 = dispNum;
                                        dispNum = t42 + 1u;
                                    } else {
                                        u32 t43 = mFadeUnitNum;
                                        u32 t44 = dispNum;
                                        if ((t43 + t44) < t39) {
                                            u32 t45 = mLoadCtrlNum;
                                            if (t45 != 0) {
                                                u8 t46 = t9->mCtrlType;
                                                if ((t46 | 8) == 8) {
                                                    cContextInstance* t47 = t9->getContextInst();
                                                    cPlayerLoadManager& t48 = cContextInterface::getPlayerLoadMgr(t47);
                                                    s32 t49 = t48.getLoadStatus();
                                                    if (t49 != 0) {
                                                        if (t49 != 5) {
                                                            t9->mIsDisp = true;
                                                            u32 t6 = mLoadCtrlNum;
                                                            mLoadCtrlNum = t6 + 1u;
                                                            u32 t42 = dispNum;
                                                            dispNum = t42 + 1u;
                                                        }
                                                    }
                                                } else {
                                                    if (t9->mArcLoadMgr.isArcLoad()) {
                                                        if (!t9->isArcLoadFinish()) {
                                                            t9->mIsDisp = true;
                                                            u32 t6 = mLoadCtrlNum;
                                                            mLoadCtrlNum = t6 + 1u;
                                                            u32 t42 = dispNum;
                                                            dispNum = t42 + 1u;
                                                        }
                                                    }
                                                }
                                            } else {
                                                t9->mIsDisp = true;
                                                u32 t6 = mLoadCtrlNum;
                                                mLoadCtrlNum = t6 + 1u;
                                                u32 t42 = dispNum;
                                                dispNum = t42 + 1u;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                u32 t51 = List.mLength;
                if ((i3_9 + 1u) < t51) {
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

uControl* sControlManager::getUnit(const cContextInstance* pContextInst) {
    u32 v0_3 = getUnitNum();
    MtObject* v5_0;
    if (v0_3 != 0) {
        MtObject* * v0_2 = mRefArray.getBuffer();
        for (unsigned int i0_1 = 0;;) {
            uControl* pCtrl = static_cast<uControl*>(v0_2[static_cast<int>(i0_1)]);
            if (pCtrl != nullptr) {
                if (pContextInst == pCtrl->mpContextInst) {
                    v5_0 = pCtrl;
                    return static_cast<uControl*>(v5_0);
                }
            }
            if ((i0_1 + 1u) < v0_3) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
    u32 v3_0 = mAddArray.mLength;
    if (v3_0 == 0) {
        v5_0 = nullptr;
    } else {
        MtObject* * v3_2 = mAddArray.getBuffer();
        for (unsigned int i3_1 = 0;;) {
            uControl* pCtrl = static_cast<uControl*>(v3_2[static_cast<int>(i3_1)]);
            if (pCtrl != nullptr) {
                if (pContextInst == pCtrl->mpContextInst) {
                    v5_0 = pCtrl;
                    break;
                }
            }
            if ((i3_1 + 1u) < v3_0) {
                i3_1 += 1u;
            } else {
                v5_0 = nullptr;
                break;
            }
        }
    }
    return static_cast<uControl*>(v5_0);
}

uDDOModel* sControlManager::getUnitFSMDemo(u32 type, u32 group, u32 id) {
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

void sControlManager::applyEnemyInfo(uDDOModel* pModel, uControlEnemy* pCtrlEm) {
    if (pModel == nullptr || pCtrlEm == nullptr) {
        return;
    }
    uEnemy* pEm = static_cast<uEnemy*>(pModel);
    pEm->setCtrl(pCtrlEm);
    pEm->setPos(pCtrlEm->getSetPos());
    pEm->setAngle(pCtrlEm->getSetDir());
    pEm->setFinalAngleY(pCtrlEm->getSetDir(), 0.0f);
    pEm->setArcPtr(pCtrlEm->getArcPtr(0), pCtrlEm->getArcTagId(0));
    bool initSet = false;
    bool isMasterContext = false;
    if (pEm->getContextInst() != nullptr) {
        initSet = !pEm->getContextInst()->isCreateFirst();
        isMasterContext = sGame::getInstance()->isMySelfPartyMemberIndex(cContextInterface::getMasterIndex(pEm->getContextInst()));
    }
    if (initSet && isMasterContext) {
        cContextInterface::setNetPos(pEm->getContextInst(), nullptr, pEm->getPos());
    }
    pEm->setStartThinkTbl(pCtrlEm->getStartThinkTbl());
    if (pCtrlEm->getStartThinkTbl() != 0 && initSet) {
        pEm->setStartWait(true, false);
    }
    if (!initSet) {
        bool enable = cContextInterface::getEnemyStartWait(pEm->getContextInst(), nullptr);
        pEm->setStartWait(enable, false);
    }
    pEm->setLv(pCtrlEm->getLv());
    pEm->setBloodEnemy(pCtrlEm->isBloodEnemy());
    pEm->setAreaBoss(pCtrlEm->isAreaBoss());
    pEm->setTargetType(pCtrlEm->getTargetType());
    pEm->setBigUIFlag(pCtrlEm->isBigUI());
    pEm->setBtlBgmReqNo(pCtrlEm->getBtlBgmReqNo());
    pEm->setIsAdvantageBgm(pCtrlEm->isAdvantageBgm());
    pEm->setNamedId(pCtrlEm->getNamedParamsId());
    pEm->setNamedScaleRate(pCtrlEm->getSetScale());
    pEm->setEmReactNo(pCtrlEm->getEmReactNo());
    if (initSet) {
        pEm->setEnemyWaitting(pCtrlEm->isWaitting(), false);
    } else {
        bool enable = cContextInterface::getEnemyWaitting(pEm->getContextInst(), nullptr);
        pEm->setEnemyWaitting(enable, false);
    }
    pEm->setLayoutId(pCtrlEm->getLayoutId());
    pEm->setSplitId(pCtrlEm->getSplitId());
    pEm->setSetNo(pCtrlEm->getSetNo());
    pEm->setGroupParam(pCtrlEm->getGroupParam());
    pEm->setLifeAreaGroup(pCtrlEm->getLifeAreaGroup());
    pEm->setQuestId(pCtrlEm->getQuestId());
    if (pCtrlEm->isSetFsm()) {
        pEm->loadFsm(pCtrlEm->getFsmPath());
    }
    if (!pCtrlEm->mContextInterface.getMasterChangeFlag()) {
        pEm->setMaster(true);
    }
    if (pCtrlEm->isReturnPoint2nd()) {
        MtVector3 pos = pCtrlEm->getSetPos();
        f32 min_dist = 0.0f;
        cGeneralPointLifeArea* p_area = nullptr;
        cGeneralPointIterator it;
        it.categoryFlag().set(4);
        it.setObjectID(0);
        for (it.toBegin(); !it.isEnd(); it.toNext()) {
            cGeneralPointLifeArea* p_gp = it.getGpCast<cGeneralPointLifeArea>();
            if (p_gp == nullptr) {
                continue;
            }
            s32 gp_group = p_gp->mGroup;
            if (gp_group == 0) {
                continue;
            }
            if (gp_group != pCtrlEm->getLifeAreaGroup()) {
                continue;
            }
            f32 dist = (pos - p_gp->mPos).lengthSq();
            if (dist < min_dist || min_dist == 0.0f) {
                min_dist = dist;
                p_area = p_gp;
            }
        }
        if (p_area != nullptr) {
            pCtrlEm->setSetPos(p_area->mPos);
            pCtrlEm->setSetDir(p_area->mAngle.y);
            bool enable = cContextInterface::getEnemyStartWait(pEm->getContextInst(), nullptr);
            if (!enable) {
                pEm->setPos(pCtrlEm->getSetPos());
                pEm->setAngle(pCtrlEm->getSetDir());
                pEm->setFinalAngleY(pCtrlEm->getSetDir(), 0.0f);
            }
        }
    }
}

void sControlManager::applyHumanEnemyInfo(uDDOModel* pModel, uControlEnemy* pCtrlEm) {
    if (pModel == nullptr) {
        return;
    }
    if (pCtrlEm == nullptr) {
        return;
    }
    pModel->mpCtrl = static_cast<uControl*>(pCtrlEm);
    pModel->mContextInterface.mpContextInstance = pModel->getContextInst();
    pModel->mContextInterface.mpContextCharacter = pModel->getContext();
    MtVector3 frame72(pCtrlEm->getSetPos());
    pModel->mPos.x = frame72.x;
    pModel->mPos.y = frame72.y;
    pModel->mPos.z = frame72.z;
    pModel->mPos.pad_ = 0.0f;
    pModel->setAngle(pCtrlEm->getSetDir());
    pModel->setFinalAngleY(pCtrlEm->getSetDir(), 0.0f);
    rArchive* t1 = pCtrlEm->mArcLoadMgr.getArcPtr(0u);
    pModel->setArcPtr(t1, pCtrlEm->mArcLoadMgr.getArcTag(0u));
    uHumanEnemy* pHm = static_cast<uHumanEnemy*>(pModel);
    pHm->mThinkTbl_Select = pCtrlEm->getStartThinkTbl();
    pHm->mIsBloodEnemy = pCtrlEm->isBloodEnemy();
    pHm->mIsAreaBoss = pCtrlEm->isAreaBoss();
    pHm->mTargetType = pCtrlEm->getTargetType();
    pHm->mIsBigUI = pCtrlEm->isBigUI();
    pHm->mBattleBgmReqNo = pCtrlEm->getBtlBgmReqNo();
    pHm->mIsAdvantageBgm = pCtrlEm->isAdvantageBgm();
    static_cast<uCharacter*>(pModel)->setNamedId(pCtrlEm->getNamedParamsId());
    pHm->mNamedScaleRate = pCtrlEm->getSetScale();
    nLayout::stLayoutID frame80;
    frame80.mLayoutID = pCtrlEm->mLayout.mLayoutId.mLayoutID;
    pModel->setLayoutId(frame80);
    nLayout::stSplitID frame88;
    frame88.mSplitID = pCtrlEm->mLayout.mSplitId.mSplitID;
    pModel->setSplitId(frame88);
    pModel->setSetNo(pCtrlEm->mLayout.mSetNo);
    pModel->setGroupParam(pCtrlEm->mLayout.mpGroupParam);
    pHm->mLifeAreaGroup = pCtrlEm->getLifeAreaGroup();
    pModel->setQuestId(pCtrlEm->getQuestId());
    nHuman::JOB_ENUM t3 = uHumanEnemy::getJobIDFromEmID(pHm->getEnemyID());
    cContextInterface::setJob(pModel->mContextInterface.mpContextInstance, static_cast<unsigned char>(t3));
    cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pCtrlEm->getContextInst());
    if (pPlInfo != nullptr) {
        unsigned short t4 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pCtrlEm) + 668);
        u32 t5 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(pPlInfo->mCurrentJob_pri));
        pPlInfo->mJobInfoList.elems[(t5 <= 9u) ? t5 : 0u].mLv_pri = t4;
    }
    cContextInstance* t6 = pCtrlEm->getContextInst();
    if (t6 == nullptr) {
        return;
    }
    cContextInterface::getPlayerLoadMgr(pCtrlEm->mContextInterface.mpContextInstance).requestHumanEnemyEquipRes(static_cast<uHuman*>(pModel), static_cast<cContextInstHm*>(t6));
    sEnemyManager* t7 = sEnemyManager::getInstance();
    if (t7->isHumanEnemyMontageRandom(cContextInterface::getHmEmPresetId(t6))) {
        return;
    }
    pHm->mIsMontageRandom = false;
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
    if (getUnitNum() != 0) {
        u32 v0_0 = getUnitNum();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mRefArray.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                uControl* pCtrl = static_cast<uControl*>(t0);
                if (pCtrl->mCtrlType == 16) {
                    if (sNpcManager::getInstance()->getNpcUnitType(static_cast<u32>(pCtrl->mNpcId)) == 17) {
                        if (sTalkManager::getInstance()->isChangeClanManager()) {
                            sControlManager::getInstance()->releaseUnit(pCtrl);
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

void sControlManager::initDispPriorityData() {
    static const u8 initData[18][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {4, 0}, {6, 0}, {7, 0}, {8, 0}, {3, 1}, {5, 0}, {4, 1}, {6, 1}, {7, 1}, {5, 1}, {8, 1}};
    for (u32 i = 0; i < 18; i++) {
        cDispPriorityData* pData = new (16) cDispPriorityData;
        pData->mPriorityType = initData[i][0];
        pData->mCameraLengthType = initData[i][1];
        pData->mPriority = static_cast<u16>(i);
        mDispPriorityData.add(pData);
    }
    mLoadHighPrioriryNo = 9;
}

sControlManager* sControlManager::mpInstance;

inline sControlManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::MyDTI sControlManager::DTI("sControlManager", &::cSystem::DTI, 288ul, 0u, 0u);

MtObject* sControlManager::MyDTI::newInstance() const {
    return new (16u) sControlManager;
}

const MtDTI& sControlManager::cDispPriorityData::getDTI() const {
    return sControlManager::cDispPriorityData::DTI;
}

inline sControlManager::cDispPriorityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::cDispPriorityData::MyDTI sControlManager::cDispPriorityData::DTI("sControlManager::cDispPriorityData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sControlManager::cDispPriorityData::MyDTI::newInstance() const {
    return new (16u) sControlManager::cDispPriorityData;
}

bool sortPriority(const sControlManager::CtrlDispParam* a, const sControlManager::CtrlDispParam* b, u32 Param) {
    if (b->Priority >= a->Priority) {
        if (a->Priority == b->Priority) {
            if (a->distCamToNpc > b->distCamToNpc) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

template MtTypedArray<sControlManager::CtrlDispParam>::~MtTypedArray();

template MtTypedArray<sControlManager::cDispPriorityData>::~MtTypedArray();

template MtTypedArray<uControl>::~MtTypedArray();

