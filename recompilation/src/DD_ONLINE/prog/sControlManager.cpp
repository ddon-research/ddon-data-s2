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

sControlManager* sControlManager::mpInstance;

inline sControlManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::MyDTI sControlManager::DTI("sControlManager", &::cSystem::DTI, 288ul, 0u, 0u);

inline sControlManager::cDispPriorityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sControlManager::cDispPriorityData::MyDTI sControlManager::cDispPriorityData::DTI("sControlManager::cDispPriorityData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sControlManager::MyDTI::newInstance() const {
    return new (16u) sControlManager;
}

void* sControlManager::operator new(size_t sz, u32 align) {
    return sControlManager::getAllocator()->memAlloc(sz, align, sControlManager::DTI.getID());
}

MtObject* sControlManager::cDispPriorityData::MyDTI::newInstance() const {
    return new (16u) sControlManager::cDispPriorityData;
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

void sControlManager::setTotalDispUnitNum(u32 num) {
    mTotalDispUnitNum = 80;
    mRealDispUnitMaxNum = 40;
    mLoadCtrlMaxNum = 40;
}

void sControlManager::setDispMaxDist(f32 dist) {
    mDispMaxDist = dist;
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

void sControlManager::moveCtrlDispEnable() {
    mDispArray.clear(false);
    setDispOffAll();
    if (getUnitNum() != 0) {
        MtTypedArray<CtrlDispParam> dispList(getUnitNum());
        CtrlDispParam* pBuff = static_cast<CtrlDispParam*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(CtrlDispParam) * getUnitNum(), 16u));
        for (u8 i = 0; i < getUnitNum(); i++) {
        }
        updateDispCtrlList(dispList, pBuff);
        dispList.sort(sortPriority, 0);
        dispOnList(dispList);
        checkNpcExMotionLoad(dispList);
        mDispObjModelNum = 0;
        setDispEnableAll();
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pBuff);
    }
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

bool sControlManager::update() {
    bool modified = mbModify;
    for (u32 i = 0; i < mDelArray.length(); i++) {
        uControl* p = mDelArray[i];
        if (p != nullptr) {
            if (p->isEnable()) {
                p->setFix(false);
                p->kill();
            }
            mRefArray.erase(p);
            modified = true;
        }
    }
    mDelArray.clear(true);
    u32 num = mRefArray.length();
    for (u32 i = 0; i < num; i++) {
        uControl* p = getUnitDirect(i);
        if (p == nullptr || !isEnableUnit(p)) {
            mRefArray.erase(i);
            num--;
            i--;
            modified = true;
        }
    }
    u32 add = mAddArray.length();
    if (add != 0) {
        if (add > mRefArray.capacity() - mRefArray.length()) {
            mRefArray.reserve(mRefArray.length() + add + 16);
        }
        for (u32 i = 0; i < add; i++) {
            uControl* pbm = mAddArray[i];
            if (pbm != nullptr && pbm->isEnable()) {
                mRefArray.add(pbm);
                modified = true;
            }
        }
    }
    mAddArray.clear(true);
    mbModify = false;
    return modified;
}

void sControlManager::addUnit(uControl* pUnit) {
    addUnit(pUnit, pUnit->getUniqueId(), 6u, pUnit->getUnitGroup(), 1u);
}

void sControlManager::addUnit(uControl* p, u32 unique_id, u32 line, u64 unit_group, u32 add_type) {
    if (p == nullptr) {
        return;
    }
    if (add_type == ADD_TYPE_TOP) {
        sUnit::getInstance()->addTop(static_cast<MOVE_LINE>(line), p, unit_group);
    } else {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), p, unit_group);
    }
    lock();
    mAddArray.add(p);
    unlock();
    p->setUnitParam(unique_id);
}

uControl* sControlManager::createControl(u8 ctrlType, u32 gitk, u32 uniqId, u32 unitId, cContextInstance* pContext) {
    u64 group = 0;
    uControl* pCtrl = nullptr;
    
    switch (ctrlType) {
    case 16:
        pCtrl = static_cast<uControl*>(uControlNpc::DTI.newInstance());
        break;
    case 32:
        pCtrl = static_cast<uControl*>(uControlEnemy::DTI.newInstance());
        break;
    default:
        pCtrl = static_cast<uControl*>(uControl::DTI.newInstance());
        break;
    }
    
    if (pCtrl != nullptr) {
        pCtrl->setCtrlType(ctrlType);
        pCtrl->setUnitParam(uniqId);
        pCtrl->setUnitInfo(gitk, uniqId, unitId);
        pCtrl->setContextInst(pContext);
        if (pCtrl->initialize(gitk, uniqId)) {
            switch (ctrlType) {
            case 0:
                group = sUnitExt::GPT_PLAYER;
                break;
            case 8:
                group = sUnitExt::GPT_CMC;
                break;
            case 16:
                group = sUnitExt::GPT_NPC;
                break;
            case 32:
                group = sUnitExt::GPT_ENEMY;
                break;
            case 48:
                group = sUnitExt::GPT_OBJ2;
                break;
            default:
                break;
            }
            addUnit(pCtrl, uniqId, sUnitExt::ML_CTRL, group, 1);
        } else {
            delete pCtrl;
            pCtrl = nullptr;
        }
    }
    
    return pCtrl;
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

bool sControlManager::isEnableUnit(uControl* pUnit) {
    if (pUnit != nullptr) {
        return pUnit->isEnable();
    } else {
        return false;
    }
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

void sControlManager::dispOnList(MtTypedArray<sControlManager::CtrlDispParam>& List) {
    u32 dispNum = 0;
    mLoadCtrlNum = 0;
    for (u32 i = 0; i < List.length(); i++) {
        uControl* pCtrl = List[i]->pCtrl;
        if (pCtrl->getObjModel() != nullptr && !pCtrl->isEnemy()) {
            mDispObjModelNum++;
            if (pCtrl->isFadeOut()) {
                dispNum++;
                mFadeUnitNum++;
            }
        }
    }
    for (u32 i = 0; i < List.length(); i++) {
        uControl* pCtrl = List[i]->pCtrl;
        if (pCtrl != nullptr && pCtrl->isEnable()) {
            pCtrl->setLoadPriority(i);
            pCtrl->setPriorityNo(List[i]->Priority);
            mDispArray.add(pCtrl);
            if (checkForceDispOff(List[i])) {
                pCtrl->setDispEnable(false);
            } else if (List[i]->PriorityType <= 1) {
                pCtrl->setDispEnable(true);
                dispNum += !pCtrl->isEnemy();
            } else if (dispNum < mTotalDispUnitNum) {
                if (pCtrl->getObjModel() != nullptr) {
                    pCtrl->setDispEnable(true);
                    dispNum++;
                } else if (mFadeUnitNum + dispNum < mTotalDispUnitNum && (mLoadCtrlNum == 0 || isLoadCtrl(pCtrl))) {
                    pCtrl->setDispEnable(true);
                    mLoadCtrlNum++;
                    dispNum++;
                }
            }
        }
    }
}

__attribute__((weak)) void sControlManager::checkNpcExMotionLoad(MtTypedArray<sControlManager::CtrlDispParam>& dispList) {
    DDON_STUB("sControlManager::checkNpcExMotionLoad")
    /* stub */
}

void sControlManager::setDispEnableAll() {
    bool mGetNpcData = false;
    mEmCreateFlg = false;
    mNoBakedUnit = 0;
    mDispObjModelNum = 0;
    mRealDispUnitNum = 0;
    uControl* pCtrl;
    for (u32 i = 0; i < mDispArray.length(); i++) {
        pCtrl = mDispArray[i];
        if (pCtrl && pCtrl->getObjModel() && pCtrl->getObjModel()->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(pCtrl->getObjModel());
            if (!pHm->isBaked() && sUnit::getInstance()->isGroupMove(pHm)) {
                mNoBakedUnit++;
            }
        }
    }
    for (u32 i = 0; i < mDispArray.length(); i++) {
        pCtrl = mDispArray[i];
        if (!pCtrl) {
            continue;
        }
        if (pCtrl->isFadeOut()) {
            if (pCtrl->fadeUnit()) {
                deleteObjModel(pCtrl);
            }
        } else if (pCtrl->isDispEnable()) {
            mGetNpcData = dispObjModel(pCtrl);
        } else if ((pCtrl->isNpc() && (static_cast<uControlNpc*>(pCtrl)->isFsmEventNpc() || sFlag::getInstance()->chkFlag_SystemFix(7))) ||
                   (pCtrl->isEnemy() && !static_cast<uControlEnemy*>(pCtrl)->isFsmEvent() && sFlag::getInstance()->chkFlag_SystemFix(8)) ||
                   !pCtrl->getObjModel()) {
            deleteObjModel(pCtrl);
        } else if (pCtrl->isPlayer() || pCtrl->isPawn() || pCtrl->isNpc()) {
            pCtrl->setFadeOut();
            mFadeUnitNum++;
        } else {
            pCtrl->setFadeOut();
        }
    }
    if (mGetPawnNpcUniqueId != static_cast<u32>(-1) && !mGetNpcData) {
        mGetPawnNpcUniqueId = static_cast<u32>(-1);
    }
}

__attribute__((weak)) void sControlManager::parallelUpdateDispCtrlList(uintptr params) {
    DDON_STUB("sControlManager::parallelUpdateDispCtrlList")
    /* stub */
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

__attribute__((weak)) bool sControlManager::checkForceDispOff(sControlManager::CtrlDispParam* pParam) {
    DDON_STUB("sControlManager::checkForceDispOff")
    return {};
}

void sControlManager::deleteObjModel(uControl* pCtrl) {
    if (pCtrl == nullptr) {
        return;
    }
    uDDOModel* pObj = pCtrl->getObjModel();
    if (pCtrl->mCtrlType == 0x40) {
        return;
    }
    if (pObj != nullptr) {
        if (pObj == sPlayerManager::getInstance()->mpMyPlayer) {
            return;
        }
        if (pObj->isHuman()) {
            if (pCtrl->mContextInterface.getStageNo() != sGame::getInstance()->getStageNo()) {
                uHuman* pHm = static_cast<uHuman*>(pObj);
                if (pHm->mVanishEffectType != nHuman::VANISH_EFFECT_WARP_MOVE) {
                    pHm->setVanishEffect(nHuman::VANISH_EFFECT_SIMPLE);
                }
            }
        }
        killUnit(pObj);
        pCtrl->setOwner(nullptr);
        if (pCtrl->getLoadPriority() > mTotalDispUnitNum) {
            pCtrl->releaseArchive();
            if (pCtrl->isNpc()) {
                uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
                pCtrlNpc->setNpcInfo(false);
            }
            cPlayerLoadManager& load_mgr = cContextInterface::getPlayerLoadMgr(pCtrl->getContextInst());
            load_mgr.returnTicket();
        }
        pCtrl->setDisableDispTimer(mDisableDispTime);
    } else {
        cPlayerLoadManager& load_mgr = cContextInterface::getPlayerLoadMgr(pCtrl->getContextInst());
        bool isArcLoad = pCtrl->isArcLoadStart() || pCtrl->isArcLoadFinish();
        if (pCtrl->isPlayer() || pCtrl->isPawn()) {
            isArcLoad |= (load_mgr.getLoadStatus() != 0);
        }
        if (isArcLoad) {
            if (pCtrl->getLoadPriority() > mTotalDispUnitNum) {
                if (pCtrl->isNpc()) {
                    uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
                    pCtrlNpc->setNpcInfo(false);
                }
                pCtrl->releaseArchive();
                cPlayerLoadManager& load_mgr = cContextInterface::getPlayerLoadMgr(pCtrl->getContextInst());
                load_mgr.returnTicket();
                pCtrl->setDisableDispTimer(mDisableDispTime);
            }
        }
        if (pCtrl->isNpc()) {
            uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
            if (pCtrl->getUniqueId() == mGetPawnNpcUniqueId) {
                if (!pCtrlNpc->isCharaData()) {
                    mGetPawnNpcUniqueId = 0xffffffffu;
                    pCtrlNpc->resetRnoGetPawnData();
                }
            }
        }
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

void sControlManager::createNpcModel(uControlNpc* pCtrlNpc) {
    if (!pCtrlNpc) {
        return;
    }
    if (pCtrlNpc->isNpcArc()) {
        if (!pCtrlNpc->isArcLoadStart()) {
            pCtrlNpc->setupArcLoad();
            MT_CHAR arcName[1024];
            snprintf(arcName, 1024, "n%04d", pCtrlNpc->getNpcId());
            u32 tagId = rArchiveListArray::convTagId(arcName);
            pCtrlNpc->addArcTag(tagId);
            if (pCtrlNpc->getUnitType() == 3) {
                MT_CHAR arcPath[1024];
                tagId = rArchiveListArray::convTagId(nEnemy::makeAltPath(pCtrlNpc->getUnitTypeParam(), arcPath));
                pCtrlNpc->addArcTag(tagId);
            }
            if (!sArchiveManager::getInstance()->isEnableArcTag(tagId)) {
                pCtrlNpc->setNpcArc(false);
            } else {
                pCtrlNpc->startArcLoad();
                if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isFsmEvent()) {
                    sEventManager::getInstance()->setTagIdHaveOM(pCtrlNpc, pCtrlNpc->getNpcId());
                }
                pCtrlNpc->updateArcLoad();
            }
        }
        u32 voiceType = sNpcManager::getInstance()->getNpcVoiceType(pCtrlNpc->getNpcId());
        if (sNpcManager::getInstance()->isCommonVoiceCategory(voiceType)) {
            u32 voiceCategory = sNpcManager::getInstance()->getCommonVoiceCategory(voiceType);
            if (sNpcManager::getInstance()->isInvalidCommonVoiceArc(voiceCategory)) {
                sNpcManager::getInstance()->loadCommonVoiceArc(voiceType);
            }
        }
    }
    if (pCtrlNpc->isNpcArc() && !pCtrlNpc->isArcLoadFinish()) {
        return;
    }
    bool isArcLoad = false;
    if (pCtrlNpc->isNpcArc() || pCtrlNpc->mIsPawnData) {
        if (!pCtrlNpc->isNpcInfo()) {
            pCtrlNpc->setEquipInfo();
            MT_CHAR alt[1024];
            MT_CHAR tag[1024];
            snprintf(alt, 1024, "n%04d", pCtrlNpc->getNpcId());
            snprintf(tag, 1024, "RES_ID_NED_N%04d_%02d", pCtrlNpc->getNpcId(), pCtrlNpc->getClothType());
            rNpcEditData* pData = static_cast<rNpcEditData*>(sArchiveManager::getInstance()->createRes(alt, tag, 1, false));
            if (pData && pData->mItem) {
                pCtrlNpc->setNpcItem(pData->mItem);
            }
            u32 unitType = pCtrlNpc->getUnitType();
            if (unitType == 7 || unitType == 8) {
                u32 unitIndex = pCtrlNpc->getUnitTypeParam();
                pCtrlNpc->setHumanData(unitType, unitIndex);
            } else if (unitType == 11) {
                pCtrlNpc->setNpcItem(3);
            }
            if (pData) {
                pData->release();
            }
            rCharacterEdit* pEdit = nullptr;
            if (!pCtrlNpc->mIsEditData) {
                pCtrlNpc->setJobParam();
                MT_CHAR path[1024];
                snprintf(path, 1024, "obj\\np\\np400000\\edit\\n%04d_00", pCtrlNpc->getNpcId());
                pEdit = static_cast<rCharacterEdit*>(sResource::getInstance()->create(rCharacterEdit::DTI, path, 128));
            }
            u32 prio = 1;
            if (pCtrlNpc->getPriorityNo() <= mLoadHighPrioriryNo) {
                prio = 3;
            }
            pCtrlNpc->mContextInterface.getPlayerLoadMgr().loadRequest(pCtrlNpc, pEdit, prio);
            if (pCtrlNpc->getNpcId() == 7100) {
                pCtrlNpc->mContextInterface.getPlayerLoadMgr().condisionReset(pCtrlNpc->getContextInst());
            }
            pCtrlNpc->setNpcInfo(true);
            if (pEdit) {
                pEdit->release();
            }
            return;
        }
        isArcLoad = pCtrlNpc->mContextInterface.getPlayerLoadMgr().isLoadFinish();
    }
    if (pCtrlNpc->isNpcInfo() && !isArcLoad) {
        return;
    }
    if (mRealDispUnitMaxNum < mRealDispUnitNum) {
        return;
    }
    if (pCtrlNpc->getUnitType() == 3) {
        u32 eneyEnumId = nEnemy::findEnemyEnumID(pCtrlNpc->getUnitTypeParam());
        uDDOModel* pEnemy = sSetManager::getInstance()->createEmUnit(pCtrlNpc->getUniqueId(), eneyEnumId);
        applyNpcEnemyInfo(pEnemy, pCtrlNpc);
    } else {
        bool isLight = true;
        bool isPartnerPawn = false;
        if (pCtrlNpc->hasFsmRes() || pCtrlNpc->isAttend()) {
            isLight = false;
        }
        if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isMyRoomStage() && pCtrlNpc->getNpcId() == 7100) {
            isLight = false;
            isPartnerPawn = true;
        }
        uDDOModel* pNpc = static_cast<uDDOModel*>(sNpcManager::getInstance()->createUnit(pCtrlNpc->getUniqueId(), pCtrlNpc->getUnitId(), isLight, isPartnerPawn).mpUnit);
        applyNpcInfo(pNpc, pCtrlNpc);
        ++mNoBakedUnit;
        pCtrlNpc->setForceDispTimer(mForceDispTime);
        if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isMyRoomStage() && pCtrlNpc->getNpcId() == 7100) {
            sNpcManager::getInstance()->clearChangeEquipMyRoom();
        }
    }
}

void sControlManager::applyNpcEnemyInfo(uDDOModel* pModel, uControlNpc* pCtrlNpc) {
    if (pModel == nullptr || pCtrlNpc == nullptr) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(pModel);
    pCtrlNpc->setOwner(pModel);
    pModel->setMaster(true);
    pModel->setCtrl(pCtrlNpc);
    pModel->setPos(pCtrlNpc->getNetPos());
    pModel->setAngle(pCtrlNpc->getNetDir());
    pModel->setFinalAngleY(pCtrlNpc->getNetDir(), -1.0f);
    pEnemy->setBigUIFlag(false);
    pEnemy->setStartThinkTbl(0);
    pModel->setLayoutId(pCtrlNpc->getLayoutId());
    pModel->setSplitId(pCtrlNpc->getSplitId());
    pModel->setSetNo(pCtrlNpc->getSetNo());
    pModel->setGroupParam(pCtrlNpc->getGroupParam());
    pModel->setQuestId(pCtrlNpc->getQuestId());
    {
        cpNpc* pCmp = new (16u) cpNpc;
        pCmp->setNpcId(pCtrlNpc->getNpcId());
        pCmp->setOwner(pModel);
        pCmp->setParent(pModel->getRootComponent());
    }
    {
        cpTalk* pCmp = new (16u) cpTalk;
        if (pCmp != nullptr) {
            pCmp->setParent(pModel->getRootComponent());
            pCmp->setOwner(pModel);
            pCmp->setNpcId(pCtrlNpc->getNpcId());
            pCmp->loadMsgData();
            pCmp->setVoiceData(pCtrlNpc->getVoiceType());
            pCmp->setName(sNpcManager::getInstance()->getNpcName(pCtrlNpc->getNpcId()));
        }
    }
    pEnemy->setDefNPCMotAct(1);
    cContextInterface::setMainEncountArea(pCtrlNpc->getContextInst(), -1);
    pModel->setTouchType(nDDOModel::TOUCH_NPC);
}

void sControlManager::applyNpcInfo(uDDOModel* pModel, uControlNpc* pCtrlNpc) {
    if (!pModel || !pCtrlNpc) {
        return;
    }
    
    uNpc* pNpc = static_cast<uNpc*>(pModel);
    
    pCtrlNpc->setOwner(pModel);
    pModel->setCtrl(pCtrlNpc);
    pModel->setPos(pCtrlNpc->getNetPos());
    pNpc->setNpcId(pCtrlNpc->getNpcId());
    pModel->setAngle(pCtrlNpc->getNetDir());
    pModel->setFinalAngleY(pCtrlNpc->getNetDir(), -1.0f);
    pNpc->setBtlBgmReqNo(pCtrlNpc->getBtlBgmReqNo());
    pNpc->setIsAdvantageBgm(pCtrlNpc->isAdvantageBgm());
    
    cpComponent* pCpRoot = pModel->getRootComponent();
    cpTalk* pTalk = nullptr;
    if (pCpRoot) {
        pTalk = static_cast<cpTalk*>(pCpRoot->find(cpTalk::DTI, true, true));
        if (pTalk) {
            pTalk->setNpcId(pCtrlNpc->getNpcId());
            pTalk->setVoiceData(pCtrlNpc->mVoiceType);
        }
    }
    
    if (!pCtrlNpc->mIsCommunicate) {
        pModel->setMaster(true);
    }
    
    pModel->setLayoutId(pCtrlNpc->getLayoutId());
    pModel->setSplitId(pCtrlNpc->getSplitId());
    pModel->setSetNo(pCtrlNpc->getSetNo());
    pModel->setGroupParam(pCtrlNpc->getGroupParam());
    pModel->setQuestId(pCtrlNpc->getQuestId());
}

void sControlManager::createPlayerModel(uControl* pCtrl) {
    if (pCtrl == nullptr) {
        return;
    }
    cContextInstance* p_inst = pCtrl->getContextInst();
    if (p_inst == nullptr) {
        return;
    }
    cContextInstance* p_hm_inst = static_cast<cContextInstance*>(p_inst->cast(cContextInstHm::DTI));
    if (p_hm_inst == nullptr) {
        return;
    }
    bool isMaster = true;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        isMaster = sContextManager::getInstance()->getContextMyPlayer() == p_inst;
        if (pCtrl->isPawn()) {
            const cContextInstHm* pOwner = sContextManager::getInstance()->getContextPartyPlayer(pCtrl->mContextInterface.getPawnOwnerCharacterId(), 0);
            if (pOwner != nullptr) {
                uControl* pOwnerCtrl = sControlManager::getInstance()->getUnit(pOwner);
                if (pOwnerCtrl != nullptr && pOwnerCtrl->isMaster()) {
                    isMaster = true;
                }
            }
        }
    } else {
        u32 characterId;
        if (cContextInterface::getHumanType(p_hm_inst) == 1) {
            characterId = cContextInterface::getPawnOwnerCharacterId(p_hm_inst);
        } else {
            characterId = cContextInterface::getPlCharacterId(p_hm_inst);
        }
        isMaster = sGame::getInstance()->isMySelfCharacterId(characterId);
    }
    if (mRealDispUnitMaxNum < mRealDispUnitNum) {
        return;
    }
    if (!isMaster) {
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
            return;
        }
        if (cContextInterface::getSetWaitFlag(p_inst)) {
            return;
        }
    }
    uHuman* pPl = sGame::getInstance()->createPlayerUnit(pCtrl);
    if (pPl != nullptr) {
        applyPlayerInfo(pPl, pCtrl);
        ++mNoBakedUnit;
        pCtrl->setForceDispTimer(mForceDispTime);
    }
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

const MtDTI& sControlManager::getDTI() const {
    return sControlManager::DTI;
}

const MtDTI& sControlManager::cDispPriorityData::getDTI() const {
    return sControlManager::cDispPriorityData::DTI;
}

template MtTypedArray<sControlManager::cDispPriorityData>::~MtTypedArray();

template MtTypedArray<uControl>::~MtTypedArray();

template MtTypedArray<sControlManager::CtrlDispParam>::~MtTypedArray();

