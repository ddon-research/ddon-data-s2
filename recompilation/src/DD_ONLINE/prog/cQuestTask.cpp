// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cQuestTask.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Quest.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycleQuestManagerBase.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "cGUIUtility.h"
#include "cHumanAction.h"
#include "cItemParam.h"
#include "cLightQuestManager.h"
#include "cMainQuestManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cPawnQuestManager.h"
#include "cPlayPointInfo.h"
#include "cQuestDeliverManager.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "cQuestManagerBase.h"
#include "cQuestMarkerManager.h"
#include "cQuestMemoryPool.h"
#include "cQuestPhaseManager.h"
#include "cQuestPhaseState.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestSyncDataManager.h"
#include "cQuestTaskParam.h"
#include "cScenario.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cWorldSettingQuestManager.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpLayout.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "nCastUtility.h"
#include "nDDOUtility.h"
#include "nLayout.h"
#include "nQuest.h"
#include "rEventParam.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "sClanKyoten.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sScenario.h"
#include "sScreenShot.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sTutorialGuide.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestPersonalData::getDTI() const {
    return cQuestPersonalData::DTI;
}

__attribute__((weak)) void cQuestPersonalData::pushPurpose(u32 purposeNo) {
    DDON_STUB("cQuestPersonalData::pushPurpose")
    /* stub */
}

__attribute__((weak)) bool cQuestPersonalData::isFlag(u32 flagNo) const {
    // Approximate from the ELF
    if (mQuestFlag.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestFlag.mpArray[i2]) + 8)) == flagNo) {
                return mQuestFlag.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestFlag.mLength);
    }
    return false;
}

__attribute__((weak)) bool cQuestPersonalData::isFlagFsm(u32 flagNo) const {
    // Approximate from the ELF
    if (mQuestFlagFsm.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestFlagFsm.mpArray[i2]) + 8)) == flagNo) {
                return mQuestFlagFsm.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestFlagFsm.mLength);
    }
    return false;
}

__attribute__((weak)) bool cQuestPersonalData::isLayoutFlag(u32 flagNo) const {
    // Approximate from the ELF
    if (mQuestLayoutFlag.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestLayoutFlag.mpArray[i2]) + 8)) == flagNo) {
                return mQuestLayoutFlag.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestLayoutFlag.mLength);
    }
    return false;
}

__attribute__((weak)) void cQuestPersonalData::deleteFlags() {
    // Approximate from the ELF
    if (mQuestFlag.mLength != 0) {
        u32 v0_0 = mQuestFlag.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mQuestFlag.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mQuestFlag.mpArray[i0_3];
                v1_0 = mQuestFlag.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlag.mpArray));
    }
    mQuestFlag.mpArray = nullptr;
    mQuestFlag.mBufsiz = 0;
    mQuestFlag.mLength = 0;
    if (mQuestFlagFsm.mLength != 0) {
        u32 v3_0 = mQuestFlagFsm.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mQuestFlagFsm.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mQuestFlagFsm.mpArray[i3_3];
                v4_0 = mQuestFlagFsm.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlagFsm.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlagFsm.mpArray));
    }
    mQuestFlagFsm.mpArray = nullptr;
    mQuestFlagFsm.mBufsiz = 0;
    mQuestFlagFsm.mLength = 0;
    if (mQuestLayoutFlag.mLength != 0) {
        u32 v6_0 = mQuestLayoutFlag.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mQuestLayoutFlag.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mQuestLayoutFlag.mpArray[i6_3];
                v7_0 = mQuestLayoutFlag.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestLayoutFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestLayoutFlag.mpArray));
    }
    mQuestLayoutFlag.mpArray = nullptr;
    mQuestLayoutFlag.mBufsiz = 0;
    mQuestLayoutFlag.mLength = 0;
}

__attribute__((weak)) void cQuestPersonalData::addTalkData(u32 npcId, u32 groupSerial) {
    // Approximate from the ELF
    u32 v0_0 = mTalkData.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mTalkData.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12)) == npcId) {
                if (v0_1[static_cast<int>(i0_2)] != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8) = groupSerial;
                    return;
                } else {
                    break;
                }
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    nQuest::cTalkData* t0 = new (16u) nQuest::cTalkData;
    if (t0 != nullptr) {
        t0->mNpcId = npcId;
        t0->mGroupSerial = groupSerial;
        u32 t1 = mTalkData.mLength;
        u32 t2 = mTalkData.mBufsiz;
        if (t1 < t2) {
            mTalkData.mLength = t1 + 1u;
            mTalkData.mpArray[t1] = static_cast<MtObject*>(t0);
        } else {
            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
            memcpy(t3, static_cast<const void*>(mTalkData.mpArray), static_cast<size_t>(mTalkData.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkData.mpArray));
            mTalkData.mpArray = static_cast<MtObject* *>(t3);
            mTalkData.mBufsiz = t2 + 32u;
            u32 t4 = mTalkData.mLength;
            mTalkData.mLength = t4 + 1u;
            mTalkData.mpArray[t4] = static_cast<MtObject*>(t0);
        }
    }
}

__attribute__((weak)) cQuestTask::cQuestProcess* cQuestPersonalData::getDeliverProcess(uControl* pCtrl) const {
    // Approximate from the ELF
    MtObject* v5_0;
    if (pCtrl == nullptr) {
        v5_0 = nullptr;
    } else {
        const u32 processNum = mProcessList.mLength;
        if (processNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                const nQuest::cDeliverTargetInfo* t0 = static_cast<cQuestTask::cQuestProcess*>(mProcessList.mpArray[i0_3])->getDeliverTargetInfo();
                if (t0 != nullptr) {
                    u32 t1 = t0->getStageNo();
                    if ((pCtrl->mLayout.mLayoutId.mLayoutID & 1023u) == t1) {
                        if (t0->isQuestSet()) {
                            if ((pCtrl->mUnitParam & 7u) == 7) {
                                u32 t2 = t0->getGroupNo();
                                if ((pCtrl->mLayout.mLayoutId.mLayoutID >> 10) == t2) {
                                    u32 t3 = t0->getSetNo();
                                    if (pCtrl->mLayout.mSetNo == static_cast<int>(t3)) {
                                        v5_0 = mProcessList.mpArray[i0_3];
                                        return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                                    }
                                }
                            }
                        } else {
                            u32 t4 = t0->getNpcId();
                            if (t4 == static_cast<unsigned int>(pCtrl->getNpcId())) {
                                v5_0 = mProcessList.mpArray[i0_3];
                                return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                            }
                        }
                    }
                }
                if ((i0_3 + 1u) < processNum) {
                    i0_3 = i0_3 + 1u;
                } else {
                    break;
                }
            }
        }
        const u32 npcId = pCtrl->getNpcId();
        if (processNum == 0) {
            v5_0 = nullptr;
        } else {
            MtObject* * v3_1 = mProcessList.mpArray;
            for (unsigned int i3_3 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_3]) + 176)) != npcId) {
                    if ((i3_3 + 1u) < processNum) {
                        i3_3 = i3_3 + 1u;
                    } else {
                        break;
                    }
                } else {
                    v5_0 = v3_1[i3_3];
                    return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                }
            }
            v5_0 = nullptr;
        }
    }
    return static_cast<cQuestTask::cQuestProcess*>(v5_0);
}

__attribute__((weak)) void cQuestPersonalData::onFlag(u32 flagNo, cQuestPersonalData::QuestFlagArray& flags) {
    DDON_STUB("cQuestPersonalData::onFlag")
    /* stub */
}

__attribute__((weak)) void cQuestPersonalData::move() {
    DDON_STUB("cQuestPersonalData::move")
    /* stub */
}

__attribute__((weak)) void cQuestPersonalData::addProcessForHelper(const CQuestProcessState* pProcessState) {
    DDON_STUB("cQuestPersonalData::addProcessForHelper")
    /* stub */
}

cQuestPersonalData::cQuestPersonalData(const cQuestPersonalData& obj) {
    DDON_STUB("cQuestPersonalData::cQuestPersonalData")
    /* stub */
}

__attribute__((noinline)) cQuestPersonalData::~cQuestPersonalData() {
    // Approximate from the ELF
    if (mTalkData.mLength != 0) {
        u32 v0_0 = mTalkData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkData.mpArray[i0_3];
                v1_0 = mTalkData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkData.mpArray));
    }
    mTalkData.mpArray = nullptr;
    mTalkData.mBufsiz = 0;
    mTalkData.mLength = 0;
    if (mProcessList.mLength != 0) {
        u32 v3_0 = mProcessList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mProcessList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mProcessList.mpArray[i3_3];
                v4_0 = mProcessList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mProcessList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mProcessList.mpArray));
    }
    mProcessList.mpArray = nullptr;
    mProcessList.mBufsiz = 0;
    mProcessList.mLength = 0;
    if (mAnnounceLog.mLength != 0) {
        u32 v6_0 = mAnnounceLog.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mAnnounceLog.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mAnnounceLog.mpArray[i6_3];
                v7_0 = mAnnounceLog.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAnnounceLog.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnnounceLog.mpArray));
    }
    mAnnounceLog.mpArray = nullptr;
    mAnnounceLog.mBufsiz = 0;
    mAnnounceLog.mLength = 0;
    if (mQuestFlag.mLength != 0) {
        u32 v9_0 = mQuestFlag.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mQuestFlag.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mQuestFlag.mpArray[i9_3];
                v10_0 = mQuestFlag.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlag.mpArray));
    }
    mQuestFlag.mpArray = nullptr;
    mQuestFlag.mBufsiz = 0;
    mQuestFlag.mLength = 0;
    if (mQuestFlagFsm.mLength != 0) {
        u32 v12_0 = mQuestFlagFsm.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mQuestFlagFsm.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mQuestFlagFsm.mpArray[i12_3];
                v13_0 = mQuestFlagFsm.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlagFsm.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlagFsm.mpArray));
    }
    mQuestFlagFsm.mpArray = nullptr;
    mQuestFlagFsm.mBufsiz = 0;
    mQuestFlagFsm.mLength = 0;
    if (mQuestLayoutFlag.mLength != 0) {
        u32 v15_0 = mQuestLayoutFlag.mLength;
        unsigned int i15_3 = 0;
        u32 v16_0;
        for (;;) {
            if (mQuestLayoutFlag.mpArray[i15_3] == nullptr) {
                v16_0 = v15_0;
            } else {
                delete mQuestLayoutFlag.mpArray[i15_3];
                v16_0 = mQuestLayoutFlag.mLength;
            }
            if ((i15_3 + 1u) < v16_0) {
                v15_0 = v16_0;
                i15_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestLayoutFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestLayoutFlag.mpArray));
    }
    mQuestLayoutFlag.mpArray = nullptr;
    mQuestLayoutFlag.mBufsiz = 0;
    mQuestLayoutFlag.mLength = 0;
}

__attribute__((weak)) void cQuestPersonalData::createProperty(MtPropertyList& s) {
}

inline cQuestPersonalData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::MyDTI cQuestPersonalData::DTI("cQuestPersonalData", &::MtObject::DTI, 224ul, 0u, 0u);

MtObject* cQuestPersonalData::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cQuestPersonalData;
}

const MtDTI& cQuestPersonalData::cQuestPurpose::getDTI() const {
    return cQuestPersonalData::cQuestPurpose::DTI;
}

cQuestPersonalData::cQuestPurpose::~cQuestPurpose() {
}

__attribute__((weak)) void cQuestPersonalData::cQuestPurpose::createProperty(MtPropertyList& s) {
}

inline cQuestPersonalData::cQuestPurpose::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::cQuestPurpose::MyDTI cQuestPersonalData::cQuestPurpose::DTI("cQuestPersonalData::cQuestPurpose", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestPersonalData::cQuestPurpose::MyDTI::newInstance() const {
    return new (16u) cQuestPersonalData::cQuestPurpose;
}

const MtDTI& cQuestPersonalData::cQuestFlag::getDTI() const {
    return cQuestPersonalData::cQuestFlag::DTI;
}

cQuestPersonalData::cQuestFlag::~cQuestFlag() {
}

__attribute__((weak)) void cQuestPersonalData::cQuestFlag::createProperty(MtPropertyList& s) {
}

inline cQuestPersonalData::cQuestFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::cQuestFlag::MyDTI cQuestPersonalData::cQuestFlag::DTI("cQuestPersonalData::cQuestFlag", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestPersonalData::cQuestFlag::MyDTI::newInstance() const {
    return new (16u) cQuestPersonalData::cQuestFlag;
}

const MtDTI& cQuestTask::getDTI() const {
    return cQuestTask::DTI;
}

void* cQuestTask::operator new(size_t sz, u32 align) {
    return cQuestTask::getAllocator()->memAlloc(sz, align, cQuestTask::DTI.getID());
}

__attribute__((weak)) void cQuestTask::setTaskParam(u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList) {
    DDON_STUB("cQuestTask::setTaskParam")
    /* stub */
}

__attribute__((weak)) void cQuestTask::setTaskParam(const CQuestList& param, const MtTypedArray<CDataQuestProcessState>& processList) {
    DDON_STUB("cQuestTask::setTaskParam")
    /* stub */
}

__attribute__((weak)) void cQuestTask::setTaskParam(const CQuestOrderList& param) {
    DDON_STUB("cQuestTask::setTaskParam")
    /* stub */
}

void cQuestTask::setHasDiscovered(bool isDiscovery) {
    mTaskParam.setDiscovery(isDiscovery);
}

__attribute__((weak)) void cQuestTask::setTaskParamForParty(const CQuestOrderList& param) {
    DDON_STUB("cQuestTask::setTaskParamForParty")
    /* stub */
}

__attribute__((weak)) void cQuestTask::setTaskParamForParty(const CQuestList& param, const MtTypedArray<CDataQuestProcessState>& processList) {
    DDON_STUB("cQuestTask::setTaskParamForParty")
    /* stub */
}

__attribute__((weak)) void cQuestTask::setEnemyInfoParam(const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList) {
    DDON_STUB("cQuestTask::setEnemyInfoParam")
    /* stub */
}

__attribute__((weak)) void cQuestTask::setLayoutFlagSetInfoList(const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    DDON_STUB("cQuestTask::setLayoutFlagSetInfoList")
    /* stub */
}

void cQuestTask::setSetQuestDetail(const CSetQuestDetail& detail, u32 areaId) {
    mTaskParam.setSetQuestDetail(detail);
    mTaskParam.setAreaId(areaId);
}

void cQuestTask::setLightQuestDetail(const CLightQuestDetail& detail) {
    mTaskParam.setLightQuestDetail(detail);
}

void cQuestTask::setQuestLogDetail(const u32& clearNum) {
    mTaskParam.setQuestLogDetail(clearNum);
}

__attribute__((weak)) u32 cQuestTask::getClearNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getClearNum();
}

u32 cQuestTask::getOrderNpcId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getNpcId();
}

const MtTime& cQuestTask::getEndDistributionData() {
    return mTaskParam.getEndDistributionData();
}

u32 cQuestTask::getOrderConditionNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionNum();
}

u32 cQuestTask::getOrderConditionType(u32 Idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionType(Idx);
}

MT_CTSTR cQuestTask::getOrderConditionMessage(u32 idx) const {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    return t0->getOrderConditionText(mTaskParam.getOrderConditionType(idx));
}

MT_CTSTR cQuestTask::getOrderConditionParamMessage(u32 idx, u32 paramIdx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionParamMessage(idx, paramIdx);
}

u32 cQuestTask::getBaseLevel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getBaseLevel();
}

bool cQuestTask::isDiscovery() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isDiscovery();
}

bool cQuestTask::isEndDistribution() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isEndDistribution();
}

bool cQuestTask::isEnableCancel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isEnableCancel();
}

void cQuestTask::setEnableCancel(bool isEnableCancel) {
    mTaskParam.setEnableCancel(isEnableCancel);
}

void cQuestTask::setTutorialGuide(bool isTutorialGuide) {
    mTaskParam.setTutorialGuide(isTutorialGuide);
}

nQuest::REPEAT_BONUS_TYPE cQuestTask::getRepeatBonusType() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRepeatBonusType();
}

u32 cQuestTask::getRepeatBonusParam() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRepeatBonusParam();
}

u32 cQuestTask::getNextRepeatBonusNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getNextRepeatBonusNum();
}

u32 cQuestTask::getAreaId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getAreaId();
}

u32 cQuestTask::getRewardAreaPoint() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getAreaPoint();
}

u32 cQuestTask::getRewardExp() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getExp();
}

u32 cQuestTask::getRewardGold() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getGold();
}

u32 cQuestTask::getRewardRim() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRim();
}

u32 cQuestTask::getUndiscoverItemId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverItemId();
}

u32 cQuestTask::getUndiscoverRewardExp() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverExp();
}

u32 cQuestTask::getUndiscoverRewardGold() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverGold();
}

u32 cQuestTask::getUndiscoverRewardRim() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverRim();
}

const nQuest::cFixRewardData* cQuestTask::getSelectReward(u32 idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getSelectReward(idx);
}

const nQuest::cRewardData* cQuestTask::getFixReward(u32 idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getFixReward(idx);
}

u32 cQuestTask::getRandomRewardNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRandomRewardNum();
}

u32 cQuestTask::getChargeRewardNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getChargeRewardNum();
}

void cQuestTask::setRandomRewardNum(u32 Num) {
    mTaskParam.setRandomRewardNum(Num);
}

void cQuestTask::setChargeRewardNum(u32 Num) {
    mTaskParam.setChargeRewardNum(Num);
}

u32 cQuestTask::getProgressBonusNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getProgressBonusNum();
}

void cQuestTask::setProgressBonusNum(u32 Num) {
    mTaskParam.setProgressBonusNum(Num);
}

u16 cQuestTask::getOrderLimit() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderLimit();
}

__attribute__((weak)) u32 cQuestTask::getCP() const {
    DDON_STUB("cQuestTask::getCP")
    return {};
}

u32 cQuestTask::getOriginalCP() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getCP();
}

bool cQuestTask::isClanQuest() const {
    return mTaskParam.getBoardType() == 2;
}

bool cQuestTask::isClanClear() {
    if (mTaskParam.getBoardType() == 2) {
        const u16 orderLimit = mTaskParam.getOrderLimit();
        const u32 clearNum = mTaskParam.getClearNum();
        if (orderLimit != 0) {
            return clearNum >= orderLimit;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) cQuestTaskParam& cQuestTask::getTaskParam() {
    return mTaskParam;
}

__attribute__((weak)) nQuest::cTalkData* cQuestTask::getTalkData(u32 npcId) const {
    DDON_STUB("cQuestTask::getTalkData")
    return nullptr;
}

__attribute__((weak)) void cQuestTask::addTalkData(u32 npcId, u32 groupSerial) {
    if (npcId == 0) {
        return;
    }
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->addTalkData(npcId, groupSerial);
        }
    } else {
        mpLeaderData->addTalkData(npcId, groupSerial);
    }
}

__attribute__((weak)) void cQuestTask::removeTalkData(u32 npcId) {
    DDON_STUB("cQuestTask::removeTalkData")
    /* stub */
}

__attribute__((weak)) void cQuestTask::resetDispOrderUI() {
    DDON_STUB("cQuestTask::resetDispOrderUI")
    /* stub */
}

void cQuestTask::setKeyItemPoint(u32 idx, u32 pt) {
    mTaskParam.setKeyItemPoint(idx, pt);
}

__attribute__((weak)) nQuest::RET_DISABLE_ORDER_CONDITION_TYPE cQuestTask::getEnableOrderList() const {
    DDON_STUB("cQuestTask::getEnableOrderList")
    return {};
}

nQuest::RET_DISABLE_ORDER_CONDITION_TYPE cQuestTask::getEnableOrderListMySelf() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getEnableOrderList();
}

bool cQuestTask::loadOrderConditionQuest() {
    return mTaskParam.loadOrderConditionQuest();
}

void cQuestTask::updateOrderConditionMsg() {
    mTaskParam.updateOrderConditionMsg();
}

__attribute__((weak)) bool cQuestTask::isOrder() const {
    cQuestPersonalData* pData = *(!mTaskParam.checkTaskState(0u) ? (&mpMyData) : (&mpLeaderData));
    if (pData != nullptr) {
        return pData->hasOrdered();
    } else {
        return false;
    }
}

bool cQuestTask::isMyOrder() const {
    if (mpMyData != nullptr) {
        return mpMyData->hasOrdered();
    } else {
        return false;
    }
}

bool cQuestTask::isWaitDeliver() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(6u);
}

bool cQuestTask::isPreWaitDeliver() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(5u);
}

bool cQuestTask::isDelete() const {
    bool t0 = mTaskParam.checkTaskState(3u);
    bool t1 = mTaskParam.checkTaskState(4u);
    return t0 || t1;
}

bool cQuestTask::isClear() const {
    // Approximate from the ELF
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return mpMyData->isClear();
        } else {
            return false;
        }
    } else {
        return mpLeaderData->isClear();
    }
}

bool cQuestTask::isClearMySelf() const {
    if (mpMyData != nullptr) {
        return mpMyData->isClear();
    } else {
        return false;
    }
}

bool cQuestTask::isCancelMySelf() const {
    if (mpMyData != nullptr) {
        return mpMyData->isCancel();
    } else {
        return false;
    }
}

bool cQuestTask::isReqCancel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(2u);
}

bool cQuestTask::isWaitOrder() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(8u);
}

bool cQuestTask::isHelper() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(0u);
}

__attribute__((weak)) void cQuestTask::setHelperCopyMyData(bool isHelp) {
    DDON_STUB("cQuestTask::setHelperCopyMyData")
    /* stub */
}

void cQuestTask::setHelper(bool isHelp) {
    setHelper(isHelp, true);
}

__attribute__((weak)) void cQuestTask::setHelper(bool isHelp, bool isDeletePersonalData) {
    DDON_STUB("cQuestTask::setHelper")
    /* stub */
}

void cQuestTask::pushHelper() {
    if (mTaskParam.checkTaskState(0u)) {
        mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_HELPER_OLD);
    } else {
        mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_HELPER_OLD);
    }
}

bool cQuestTask::isHelperOld() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(11u);
}

bool cQuestTask::mustCheckTouchNpc() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(7u);
}

void cQuestTask::setLeaderQuest(bool isLeaderQuest) {
    if (mTaskParam.checkTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST) != isLeaderQuest) {
        if (isLeaderQuest) {
            mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST);
        } else {
            mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST);
        }
    }
}

bool cQuestTask::isLeaderQuest() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(10u);
}

bool cQuestTask::isMyMainQuest() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(9u);
}

__attribute__((weak)) bool cQuestTask::isValid() const {
    DDON_STUB("cQuestTask::isValid")
    return {};
}

void cQuestTask::setLeaderOrder(bool isOrder) {
    if (mpLeaderData == nullptr) {
        return;
    }
    if (!isOrder) {
        return;
    }
    mpLeaderData->mIsOrder = isOrder;
}

void cQuestTask::orderQuest() {
    // Approximate from the ELF
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->mIsOrder = true;
            nQuest::QUEST_TYPE t0 = mTaskParam.getQuestType();
            if (t0 == nQuest::QUEST_TYPE_SET) {
                sQuestManagerExt::getInstance()->notifyOrderWorldQuest();
            } else {
                if (t0 == nQuest::QUEST_TYPE_LIGHT) {
                    sQuestManagerExt::getInstance()->notifyOrderLightQuest();
                }
            }
        } else {
            nQuest::QUEST_TYPE t0 = mTaskParam.getQuestType();
            if (t0 == nQuest::QUEST_TYPE_SET) {
                sQuestManagerExt::getInstance()->notifyOrderWorldQuest();
            } else {
                if (t0 == nQuest::QUEST_TYPE_LIGHT) {
                    sQuestManagerExt::getInstance()->notifyOrderLightQuest();
                }
            }
        }
    } else {
        mpLeaderData->mIsOrder = true;
        nQuest::QUEST_TYPE t0 = mTaskParam.getQuestType();
        if (t0 == nQuest::QUEST_TYPE_SET) {
            sQuestManagerExt::getInstance()->notifyOrderWorldQuest();
        } else {
            if (t0 == nQuest::QUEST_TYPE_LIGHT) {
                sQuestManagerExt::getInstance()->notifyOrderLightQuest();
            }
        }
    }
}

void cQuestTask::forceDelete() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_FORCE_DELETE);
}

void cQuestTask::updateState() {
    updateState(false);
}

__attribute__((weak)) void cQuestTask::updateState(bool isDeletePersonalData) {
    DDON_STUB("cQuestTask::updateState")
    /* stub */
}

void cQuestTask::myMainQuest() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_MY_MAIN_QUEST);
}

cQuestManagerBase* cQuestTask::getQuestManager() const {
    return mpParent;
}

__attribute__((weak)) nQuest::QUEST_ID cQuestTask::getQuestId() const {
    return mQuestId;
}

__attribute__((weak)) u32 cQuestTask::getQuestIdU32() const {
    DDON_STUB("cQuestTask::getQuestIdU32")
    return {};
}

__attribute__((weak)) nQuest::SCHEDULE_ID cQuestTask::getScheduleId() const {
    return mScheduleId;
}

__attribute__((weak)) u32 cQuestTask::getScheduleIdU32() const {
    DDON_STUB("cQuestTask::getScheduleIdU32")
    return {};
}

__attribute__((weak)) nQuest::QUEST_TYPE cQuestTask::getQuestType() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getQuestType();
}

void cQuestTask::overwriteEnemyDieNumForLight(u32 emDieNum) {
    // Approximate from the ELF
    if (mpMyData != nullptr) {
        u32 v0_0 = mpMyData->mProcessList.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_1 = mpMyData->mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_1[i0_2]) + 182)) != 0) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_1[i0_2] != nullptr) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 172) = emDieNum;
                    }
                    return;
                }
            }
        }
    }
}

u32 cQuestTask::getEnemyDieNumForLight() const {
    // Approximate from the ELF
    u32 v2_0;
    if (mpMyData == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_0 = mpMyData->mProcessList.mLength;
        if (v0_0 == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_1 = mpMyData->mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_1[i0_2]) + 182)) != 0) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_1[i0_2] == nullptr) {
                        v2_0 = 0;
                    } else {
                        v2_0 = static_cast<cQuestTask::cQuestProcess*>(v0_1[i0_2])->getDieEmNum();
                    }
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

__attribute__((weak)) bool cQuestTask::isSoloQuest() const {
    // Approximate from the ELF
    if (!nQuest::isSoloQuest(mTaskParam.getQuestType())) {
        if (!mTaskParam.isTutorialGuide()) {
            return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 705)) & 8) >> 3);
        }
    }
    return true;
}

__attribute__((weak)) void cQuestTask::setCyclePhaseQuest(bool isCyclePhaseQuest) {
    DDON_STUB("cQuestTask::setCyclePhaseQuest")
    /* stub */
}

bool cQuestTask::isProgressBonus() const {
    return mTaskParam.getProgressBonusNum() != 0;
}

void cQuestTask::addProcessState(const CQuestProcessState* pProcess) {
    addProcessState(pProcess, true);
}

__attribute__((weak)) void cQuestTask::addProcessState(const CQuestProcessState* pProcess, bool isOverWrite) {
    // Approximate from the ELF
    if (!mTaskParam.checkTaskState(0u)) {
        cQuestPersonalData* t1 = mpLeaderData;
        if (t1 != nullptr) {
            if (!!isOverWrite) {
                if (mpMyData != nullptr) {
                    delete mpMyData;
                    mpMyData = nullptr;
                    cQuestPersonalData* t2 = mpLeaderData;
                    mpMyData = t2;
                    mpLeaderData = nullptr;
                    t2->mPersonalDataType = PERSONAL_DATA_TYPE_MYSELF;
                    cQuestPersonalData* pPersonalData = mpMyData;
                    if (pPersonalData != nullptr) {
                        if (pProcess != nullptr) {
                            if (pPersonalData->getQuestTask()->mTaskParam.checkTaskState(8u)) {
                                cQuestTask* t3 = pPersonalData->getQuestTask();
                                if (static_cast<unsigned int>(t3->mWaitOrderProcessNo) == static_cast<unsigned int>(pProcess->m_usProcessNo)) {
                                    t3->mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
                                    t3->mWaitOrderProcessNo = 0;
                                    sQuestManagerExt::getInstance()->removeWaitOrder(t3->mScheduleId);
                                }
                                pPersonalData->addProcessForHelper(pProcess);
                            } else {
                                pPersonalData->addProcessForHelper(pProcess);
                            }
                        }
                    }
                } else {
                    mpMyData = t1;
                    mpLeaderData = nullptr;
                    t1->mPersonalDataType = PERSONAL_DATA_TYPE_MYSELF;
                    cQuestPersonalData* pPersonalData = mpMyData;
                    if (pPersonalData != nullptr) {
                        if (pProcess != nullptr) {
                            if (pPersonalData->getQuestTask()->mTaskParam.checkTaskState(8u)) {
                                cQuestTask* t3 = pPersonalData->getQuestTask();
                                if (static_cast<unsigned int>(t3->mWaitOrderProcessNo) == static_cast<unsigned int>(pProcess->m_usProcessNo)) {
                                    t3->mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
                                    t3->mWaitOrderProcessNo = 0;
                                    sQuestManagerExt::getInstance()->removeWaitOrder(t3->mScheduleId);
                                }
                                pPersonalData->addProcessForHelper(pProcess);
                            } else {
                                pPersonalData->addProcessForHelper(pProcess);
                            }
                        }
                    }
                }
            } else {
                cQuestPersonalData* pPersonalData = mpMyData;
                if (pPersonalData != nullptr) {
                    if (pProcess != nullptr) {
                        if (pPersonalData->getQuestTask()->mTaskParam.checkTaskState(8u)) {
                            cQuestTask* t3 = pPersonalData->getQuestTask();
                            if (static_cast<unsigned int>(t3->mWaitOrderProcessNo) == static_cast<unsigned int>(pProcess->m_usProcessNo)) {
                                t3->mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
                                t3->mWaitOrderProcessNo = 0;
                                sQuestManagerExt::getInstance()->removeWaitOrder(t3->mScheduleId);
                            }
                            pPersonalData->addProcessForHelper(pProcess);
                        } else {
                            pPersonalData->addProcessForHelper(pProcess);
                        }
                    }
                }
            }
        } else {
            cQuestPersonalData* pPersonalData = mpMyData;
            if (pPersonalData != nullptr) {
                if (pProcess != nullptr) {
                    if (pPersonalData->getQuestTask()->mTaskParam.checkTaskState(8u)) {
                        cQuestTask* t3 = pPersonalData->getQuestTask();
                        if (static_cast<unsigned int>(t3->mWaitOrderProcessNo) == static_cast<unsigned int>(pProcess->m_usProcessNo)) {
                            t3->mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
                            t3->mWaitOrderProcessNo = 0;
                            sQuestManagerExt::getInstance()->removeWaitOrder(t3->mScheduleId);
                        }
                        pPersonalData->addProcessForHelper(pProcess);
                    } else {
                        pPersonalData->addProcessForHelper(pProcess);
                    }
                }
            }
        }
    } else {
        cQuestPersonalData* pPersonalData = mpMyData;
        if (pPersonalData != nullptr) {
            if (pProcess != nullptr) {
                if (pPersonalData->getQuestTask()->mTaskParam.checkTaskState(8u)) {
                    cQuestTask* t3 = pPersonalData->getQuestTask();
                    if (static_cast<unsigned int>(t3->mWaitOrderProcessNo) == static_cast<unsigned int>(pProcess->m_usProcessNo)) {
                        t3->mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
                        t3->mWaitOrderProcessNo = 0;
                        sQuestManagerExt::getInstance()->removeWaitOrder(t3->mScheduleId);
                    }
                    pPersonalData->addProcessForHelper(pProcess);
                } else {
                    pPersonalData->addProcessForHelper(pProcess);
                }
            }
        }
    }
}

void cQuestTask::addProcessStateForParty(const CQuestProcessState* pProcess) {
    if (mpLeaderData == nullptr) {
        return;
    }
    mpLeaderData->addProcessForHelper(pProcess);
}

__attribute__((weak)) u32 cQuestTask::getBlockNo(u32 processNo) const {
    DDON_STUB("cQuestTask::getBlockNo")
    return {};
}

__attribute__((weak)) s32 cQuestTask::getPurpose() const {
    DDON_STUB("cQuestTask::getPurpose")
    return {};
}

__attribute__((weak)) s32 cQuestTask::getPurposeForParty() const {
    DDON_STUB("cQuestTask::getPurposeForParty")
    return {};
}

void cQuestTask::pushPurposeAuto(u32 purposeNo) {
    if (mTaskParam.checkTaskState(0u)) {
        if (mpLeaderData != nullptr) {
            mpLeaderData->pushPurpose(purposeNo);
        }
    } else {
        mpMyData->pushPurpose(purposeNo);
    }
}

__attribute__((weak)) void cQuestTask::popPurposeForParty() {
    DDON_STUB("cQuestTask::popPurposeForParty")
    /* stub */
}

void cQuestTask::resetPurposeForParty() {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->pushPurpose(0u);
        }
    } else {
        mpLeaderData->pushPurpose(0u);
    }
}

__attribute__((weak)) void cQuestTask::incrPurposeForParty() {
    DDON_STUB("cQuestTask::incrPurposeForParty")
    /* stub */
}

__attribute__((weak)) nQuest::cQuestDeliverRequestInfo* cQuestTask::getDeliverRequestInfo() const {
    DDON_STUB("cQuestTask::getDeliverRequestInfo")
    return nullptr;
}

__attribute__((weak)) nQuest::cQuestDeliverRequestInfo* cQuestTask::getDeliverRequestInfoMySelf() const {
    DDON_STUB("cQuestTask::getDeliverRequestInfoMySelf")
    return nullptr;
}

bool cQuestTask::isDeliverNpc(uControl* pCtrl) const {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return mpMyData->getDeliverProcess(pCtrl) != nullptr;
        } else {
            return false;
        }
    } else {
        return mpLeaderData->getDeliverProcess(pCtrl) != nullptr;
    }
}

s32 cQuestTask::getRequestDeliverProcessNo(uControl* pCtrl) const {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return static_cast<unsigned short>(mpMyData->getRequestDeliverProcessNo(pCtrl));
        } else {
            return -1;
        }
    } else {
        return static_cast<unsigned short>(mpLeaderData->getRequestDeliverProcessNo(pCtrl));
    }
}

s32 cQuestTask::getLastDecideDeliverBlockNo() const {
    // Approximate from the ELF
    cQuestPersonalData* j0;
    if (mpLeaderData == nullptr) {
        if (mpMyData == nullptr) {
            return -1;
        }
        j0 = mpMyData;
    } else {
        j0 = mpLeaderData;
    }
    return j0->getLastDecideDeliverBlockNo();
}

void cQuestTask::setLastDecideDeliverBlockNo(s32 blockNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->mLastDecideDeliverBlockNo = blockNo;
        }
    } else {
        mpLeaderData->mLastDecideDeliverBlockNo = blockNo;
    }
}

s32 cQuestTask::getCurrentDeliverBlockNo() const {
    // Approximate from the ELF
    cQuestPersonalData* j0;
    if (mpLeaderData == nullptr) {
        if (mpMyData == nullptr) {
            return -1;
        }
        j0 = mpMyData;
    } else {
        j0 = mpLeaderData;
    }
    return j0->getCurrentDeliverBlockNo();
}

void cQuestTask::setCurrentDeliverBlockNo(s32 blockNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->mCurrentDeliverBlockNo = blockNo;
        }
    } else {
        mpLeaderData->mCurrentDeliverBlockNo = blockNo;
    }
}

u32 cQuestTask::getDeliveryItemInfoNum() const {
    return mDeliveryItemArray.mLength;
}

u32 cQuestTask::getDeliveryItemId(u32 idx) const {
    return static_cast<cQuestTask::cDeliveryItemInfo*>(mDeliveryItemArray.mpArray[idx])->getItemId();
}

u32 cQuestTask::getDeliveryItemNum(u32 idx) const {
    return static_cast<cQuestTask::cDeliveryItemInfo*>(mDeliveryItemArray.mpArray[idx])->getItemNum();
}

bool cQuestTask::isDecideDeliverItem() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 704)) & 2) >> 1);
}

void cQuestTask::notifyDecideDeliverItem(u32 npcId) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) | 2;
    mDeliverDecideNpcId = npcId;
}

__attribute__((weak)) void cQuestTask::notifyFulfillDeliverItem(u32 npcId) {
    DDON_STUB("cQuestTask::notifyFulfillDeliverItem")
    /* stub */
}

void cQuestTask::notifyQuestTimer(u32 timerNo) {
    mTaskParam.endTimer(timerNo);
}

__attribute__((weak)) bool cQuestTask::isProgressWaitOrder() const {
    DDON_STUB("cQuestTask::isProgressWaitOrder")
    return {};
}

__attribute__((weak)) void cQuestTask::orderWaitOrder() {
    DDON_STUB("cQuestTask::orderWaitOrder")
    /* stub */
}

void cQuestTask::offProgressWaitOrder() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) & 254;
}

__attribute__((weak)) bool cQuestTask::isFinishedOrderWaitOrder() const {
    DDON_STUB("cQuestTask::isFinishedOrderWaitOrder")
    return {};
}

__attribute__((weak)) void cQuestTask::callbackStartWaitOrder(u32 processNo) {
    DDON_STUB("cQuestTask::callbackStartWaitOrder")
    /* stub */
}

void cQuestTask::onWaitOrder() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
}

void cQuestTask::offWaitOrder() {
    mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
    mWaitOrderProcessNo = 0;
    sQuestManagerExt::getInstance()->removeWaitOrder(mScheduleId);
}

__attribute__((weak)) bool cQuestTask::isFlag(u32 flagNo) const {
    DDON_STUB("cQuestTask::isFlag")
    return {};
}

bool cQuestTask::isMyFlag(u32 flagNo) const {
    // Approximate from the ELF
    u32 v0_0;
    MtObject* * v0_1;
    unsigned int i0_2;
    if (mpMyData != nullptr) {
        v0_0 = mpMyData->mQuestFlag.mLength;
        if (v0_0 == 0) {
            return false;
        } else {
            v0_1 = mpMyData->mQuestFlag.mpArray;
            i0_2 = 0;
        }
    } else {
        return false;
    }
    for (;;) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == flagNo) {
            return v0_1[i0_2] != nullptr;
        } else {
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cQuestTask::isFlagFsm(u32 flagNo) const {
    DDON_STUB("cQuestTask::isFlagFsm")
    return {};
}

__attribute__((weak)) bool cQuestTask::isLayoutFlag(u32 flagNo) const {
    DDON_STUB("cQuestTask::isLayoutFlag")
    return {};
}

__attribute__((weak)) void cQuestTask::onFlag(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestFlag);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestFlag);
    }
}

void cQuestTask::onFlagFsm(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestFlagFsm);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestFlagFsm);
    }
}

__attribute__((weak)) void cQuestTask::onLayoutFlag(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestLayoutFlag);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestLayoutFlag);
    }
}

void cQuestTask::onMyFlag(u32 flagNo) {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->onFlag(flagNo, mpMyData->mQuestFlag);
}

void cQuestTask::onMyLayoutFlag(u32 flagNo) {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->onFlag(flagNo, mpMyData->mQuestLayoutFlag);
}

__attribute__((weak)) void cQuestTask::offFlag(u32 flagNo) {
    DDON_STUB("cQuestTask::offFlag")
    /* stub */
}

__attribute__((weak)) void cQuestTask::offLayoutFlag(u32 flagNo) {
    DDON_STUB("cQuestTask::offLayoutFlag")
    /* stub */
}

__attribute__((weak)) void cQuestTask::offMyFlag(u32 flagNo) {
    DDON_STUB("cQuestTask::offMyFlag")
    /* stub */
}

__attribute__((weak)) void cQuestTask::offMyLayoutFlag(u32 flagNo) {
    DDON_STUB("cQuestTask::offMyLayoutFlag")
    /* stub */
}

void cQuestTask::deleteMyFlags() {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->deleteFlags();
}

void cQuestTask::deleteFlagFsm() {
    // Approximate from the ELF
    cQuestPersonalData* v0_8 = mpMyData;
    if (v0_8 != nullptr) {
        if (v0_8->mQuestFlagFsm.mLength != 0) {
            u32 v0_0 = v0_8->mQuestFlagFsm.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (v0_8->mQuestFlagFsm.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete v0_8->mQuestFlagFsm.mpArray[i0_3];
                    v1_0 = v0_8->mQuestFlagFsm.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v0_8->mQuestFlagFsm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mQuestFlagFsm.mpArray));
        }
        v0_8->mQuestFlagFsm.mpArray = nullptr;
        v0_8->mQuestFlagFsm.mBufsiz = 0;
        v0_8->mQuestFlagFsm.mLength = 0;
    }
    cQuestPersonalData* v4_8 = mpLeaderData;
    if (v4_8 != nullptr) {
        if (v4_8->mQuestFlagFsm.mLength != 0) {
            u32 v4_0 = v4_8->mQuestFlagFsm.mLength;
            unsigned int i4_3 = 0;
            u32 v5_0;
            for (;;) {
                if (v4_8->mQuestFlagFsm.mpArray[i4_3] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete v4_8->mQuestFlagFsm.mpArray[i4_3];
                    v5_0 = v4_8->mQuestFlagFsm.mLength;
                }
                if ((i4_3 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v4_8->mQuestFlagFsm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v4_8->mQuestFlagFsm.mpArray));
        }
        v4_8->mQuestFlagFsm.mpArray = nullptr;
        v4_8->mQuestFlagFsm.mBufsiz = 0;
        v4_8->mQuestFlagFsm.mLength = 0;
    }
}

__attribute__((weak)) void cQuestTask::move() {
    DDON_STUB("cQuestTask::move")
    /* stub */
}

__attribute__((weak)) void cQuestTask::moveProcess() {
    DDON_STUB("cQuestTask::moveProcess")
    /* stub */
}

bool cQuestTask::canProgress() const {
    // Approximate from the ELF
    bool t0 = mTaskParam.checkTaskState(0u);
    if ((*(!t0 ? (&mpMyData) : (&mpLeaderData))) != nullptr) {
        if ((*(!t0 ? (&mpMyData) : (&mpLeaderData)))->cQuestPersonalData::hasOrdered()) {
            nQuest::RET_DISABLE_ORDER_CONDITION_TYPE t1 = getEnableOrderList();
            return t1 == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
        }
    }
    return true;
}

bool cQuestTask::hasHint() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).hasHint();
}

__attribute__((weak)) void cQuestTask::buyHint() {
    DDON_STUB("cQuestTask::buyHint")
    /* stub */
}

__attribute__((weak)) bool cQuestTask::playsEvent() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 704)) & 32) >> 5);
}

__attribute__((weak)) void cQuestTask::setPlaysEvent(bool plays) {
    DDON_STUB("cQuestTask::setPlaysEvent")
    /* stub */
}

__attribute__((weak)) u32 cQuestTask::getPrtUniqueId() const {
    DDON_STUB("cQuestTask::getPrtUniqueId")
    return {};
}

void cQuestTask::setIsDistEnable(bool isEnable) {
    if (((mBoolMember.toArrayPtr()[0] >> BOOL_IS_DIST_ENABLE) & 1u) != static_cast<u32>(isEnable)) {
        if (isEnable) {
            mBoolMember.toArrayPtr()[0] |= 1u << BOOL_IS_DIST_ENABLE;
        } else {
            mBoolMember.toArrayPtr()[0] &= ~(1u << BOOL_IS_DIST_ENABLE);
        }
    }
}

bool cQuestTask::createTargetEnemyInfo() {
    // Approximate from the ELF
    cQuestPersonalData* v0_8 = mpMyData;
    if (v0_8 != nullptr) {
        u32 v0_9 = v0_8->mProcessList.mLength;
        if (v0_9 != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (v0_8->mProcessList.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                    static_cast<cQuestTask::cQuestProcess*>(v0_8->mProcessList.getBuffer()[static_cast<int>(i0_3)])->createTargetEnemyInfo();
                }
                if (v0_9 != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    cQuestPersonalData* v3_10 = mpLeaderData;
    if (v3_10 != nullptr) {
        u32 v3_9 = v3_10->mProcessList.mLength;
        if (v3_9 != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (v3_10->mProcessList.getBuffer()[static_cast<int>(i3_3)] != nullptr) {
                    static_cast<cQuestTask::cQuestProcess*>(v3_10->mProcessList.getBuffer()[static_cast<int>(i3_3)])->createTargetEnemyInfo();
                }
                if (v3_9 != (i3_3 + 1u)) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return true;
}

bool cQuestTask::progresses() const {
    return mProgressProcessNo != -1;
}

__attribute__((weak)) void cQuestTask::setCanProgressLeader(bool canProgress) {
    DDON_STUB("cQuestTask::setCanProgressLeader")
    /* stub */
}

void cQuestTask::resetCanProgressLeader() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 705) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 705)) & 252;
}

u32 cQuestTask::getKeyId() const {
    return mKeyId;
}

__attribute__((weak)) bool cQuestTask::canMove() const {
    DDON_STUB("cQuestTask::canMove")
    return {};
}

__attribute__((weak)) cQuestPersonalData* cQuestTask::getPersonalData(cQuestTask::PERSONAL_DATA_TYPE personalData) {
    if (personalData != PERSONAL_DATA_TYPE_LEADER) {
        if ((personalData == PERSONAL_DATA_TYPE_PARTY) && (mpLeaderData != nullptr)) {
            return mpLeaderData;
        }
        return mpMyData;
    } else {
        return mpLeaderData;
    }
}

__attribute__((weak)) void cQuestTask::requestCancel() {
    DDON_STUB("cQuestTask::requestCancel")
    /* stub */
}

void cQuestTask::resetQuestCancelParam() {
    mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_REQUEST_CANCEL);
}

__attribute__((weak)) void cQuestTask::callbackOrder() {
    DDON_STUB("cQuestTask::callbackOrder")
    /* stub */
}

__attribute__((weak)) void cQuestTask::callbackClear() {
    DDON_STUB("cQuestTask::callbackClear")
    /* stub */
}

__attribute__((weak)) void cQuestTask::callbackCancel(u32 errorCode) {
    DDON_STUB("cQuestTask::callbackCancel")
    /* stub */
}

__attribute__((weak)) void cQuestTask::callbackLeaderCancel() {
    DDON_STUB("cQuestTask::callbackLeaderCancel")
    /* stub */
}

__attribute__((weak)) void cQuestTask::loadResource() {
    DDON_STUB("cQuestTask::loadResource")
    /* stub */
}

__attribute__((weak)) void cQuestTask::resetLoginInfo() {
    DDON_STUB("cQuestTask::resetLoginInfo")
    /* stub */
}

__attribute__((weak)) void cQuestTask::notifyKilledTargetEnemySetGroup(u32 processNo, u32 flagNo, u32 stageNo, u32 groupNo) {
    DDON_STUB("cQuestTask::notifyKilledTargetEnemySetGroup")
    /* stub */
}

__attribute__((weak)) void cQuestTask::leaderQuestProgress(u16 processNo, u16 blockNo, u32 characterId) {
    DDON_STUB("cQuestTask::leaderQuestProgress")
    /* stub */
}

void cQuestTask::onCallClearAnnounce() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) | 16;
}

void cQuestTask::matchSayMessage() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 706) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 706)) | 1;
}

__attribute__((weak)) void cQuestTask::addOmTargetData(s32 stageNo, s32 groupNo, s32 setNo, u32 questId) {
    cQuestOmTargetData* pOmTarget = new (MtMemoryAllocator::getAllocator(cQuestOmTargetData::DTI)->memAlloc(sizeof(cQuestOmTargetData), 16u, cQuestOmTargetData::DTI.getID())) cQuestOmTargetData();
    if (pOmTarget != nullptr) {
        pOmTarget->mStageNo = stageNo;
        pOmTarget->mGrpNo = groupNo;
        pOmTarget->mSetNo = setNo;
        pOmTarget->mQuestId = questId;
        mOmTarget.add(pOmTarget);
    }
}

void cQuestTask::eraseOmTargetData(s32 stageNo, s32 groupNo, s32 setNo, u32 questId) {
    // Approximate from the ELF
    const u32 targetNum = mOmTarget.mLength;
    if (targetNum != 0) {
        MtObject* * v0_2 = mOmTarget.getBuffer();
        unsigned int i0_0 = 0;
        unsigned int i2_4;
        u32 v5_7;
        unsigned int v6_0;
        u32 v6_1;
        unsigned int v6_8;
        for (;;) {
            MtObject* v2_1 = v0_2[static_cast<int>(i0_0)];
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 8)) == static_cast<unsigned int>(stageNo)) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 12)) == static_cast<unsigned int>(groupNo)) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 16)) == static_cast<unsigned int>(setNo)) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 20)) == questId) {
                            i2_4 = 0;
                            for (;;) {
                                if (v2_1 == v0_2[i2_4]) {
                                    if (!mOmTarget.mAutoDelete) {
                                        v5_7 = targetNum;
                                    } else {
                                        if (v2_1 == nullptr) {
                                            v5_7 = targetNum;
                                        } else {
                                            delete v2_1;
                                            v5_7 = mOmTarget.mLength;
                                        }
                                    }
                                    if ((i2_4 + 1u) < v5_7) {
                                        v6_0 = i2_4 + 1u;
                                        v6_1 = v5_7;
                                        v6_8 = i2_4;
                                        for (;;) {
                                            mOmTarget.mpArray[v6_8] = mOmTarget.mpArray[v6_0];
                                            if (v6_1 != (v6_0 + 1u)) {
                                                v6_8 = v6_0;
                                                v6_0 = v6_0 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                    mOmTarget.mLength = v5_7 - 1u;
                                    break;
                                } else {
                                    if ((i2_4 + 1u) < targetNum) {
                                        i2_4 = i2_4 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            if (v2_1 != nullptr) {
                                delete v2_1;
                                return;
                            } else {
                                break;
                            }
                            break;
                        }
                    }
                }
            }
            if ((i0_0 + 1u) < targetNum) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
    }
}

bool cQuestTask::isTargetOm(s32 stageNo, s32 groupNo, s32 setNo) const {
    // Approximate from the ELF
    const u32 targetNum = mOmTarget.mLength;
    if (targetNum != 0) {
        s32 v0_1 = setNo;
        s32 v0_2 = groupNo;
        u32 i = 0;
        unsigned int v1_1;
        unsigned int v1_2;
        for (;;) {
            if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mStageNo == stageNo) {
                if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mGrpNo == v0_2) {
                    if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mSetNo == v0_1) {
                        u32 t0 = static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mQuestId;
                        if (t0 == nQuest::INVALID_QUEST_ID.nQuest::QUEST_ID::operator unsigned int()) {
                            return true;
                        }
                        v1_1 = setNo;
                    } else {
                        v1_1 = v0_1;
                    }
                } else {
                    v1_1 = v0_1;
                }
            } else {
                v1_1 = v0_1;
            }
            v1_2 = v0_2;
            if ((i + 1u) < targetNum) {
                v0_1 = v1_1;
                v0_2 = v1_2;
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cQuestTask::isTargetOm(s32 stageNo, s32 groupNo, s32 setNo, u32 questSeq) const {
    DDON_STUB("cQuestTask::isTargetOm")
    return {};
}

__attribute__((weak)) void cQuestTask::notifyNoticeInfo(nDDOUtility::cBitSet<64> noticeInfo, sQuestManagerExt::cTouchOmInfo* touchOmInfo, u32* pClearSetQuestAreaId) {
    DDON_STUB("cQuestTask::notifyNoticeInfo")
    /* stub */
}

u32 cQuestTask::getTargetEnemyGroupNum() const {
    return mEnemyGroupIdArray.mLength;
}

u32 cQuestTask::getTargetEnemyGroupId(u32 idx) const {
    if (idx < mEnemyGroupIdArray.mLength) {
        return static_cast<cQuestTask::cEnemyGroupInfo*>(mEnemyGroupIdArray.mpArray[idx])->getEnemyGroupId();
    } else {
        return 0;
    }
}

u32 cQuestTask::getTargetEnemyLevel(u32 idx) const {
    if (idx < mEnemyGroupIdArray.mLength) {
        if (mEnemyGroupIdArray.mpArray[idx] != nullptr) {
            return static_cast<cQuestTask::cEnemyGroupInfo*>(mEnemyGroupIdArray.mpArray[idx])->getEnemyLevel();
        }
    }
    return 0;
}

__attribute__((weak)) bool cQuestTask::createTargetEnemyInfo(u32 flagNo, nQuest::TargetEnemyInfoArray& targetEnemyInfo) {
    DDON_STUB("cQuestTask::createTargetEnemyInfo")
    return {};
}

__attribute__((weak)) void cQuestTask::pushLeaderQuestProgress(u32 characterId, u32 processNo, u32 blockNo) {
    DDON_STUB("cQuestTask::pushLeaderQuestProgress")
    /* stub */
}

__attribute__((weak)) void cQuestTask::removeLeaderQuestProgress(u32 processNo, u32 blockNo) {
    DDON_STUB("cQuestTask::removeLeaderQuestProgress")
    /* stub */
}

cQuestTask::cQuestTask(cQuestManagerBase* pParent, u32 questType, nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 keyId) {
    DDON_STUB("cQuestTask::cQuestTask")
    /* stub */
}

__attribute__((noinline)) cQuestTask::~cQuestTask() {
    DDON_STUB("cQuestTask::~cQuestTask")
    /* stub */
}

__attribute__((weak)) void cQuestTask::createProperty(MtPropertyList& s) {
}

inline cQuestTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::MyDTI cQuestTask::DTI("cQuestTask", &::MtObject::DTI, 776ul, 0u, 0u);

MtObject* cQuestTask::MyDTI::newInstance() const {
    return new (16u) cQuestTask;
}

const MtDTI& cQuestTask::cQuestOmTargetData::getDTI() const {
    return cQuestTask::cQuestOmTargetData::DTI;
}

inline cQuestTask::cQuestOmTargetData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cQuestOmTargetData::MyDTI cQuestTask::cQuestOmTargetData::DTI("cQuestTask::cQuestOmTargetData", &::MtObject::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* cQuestTask::cQuestOmTargetData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cQuestOmTargetData::DTI)->memAlloc(sizeof(cQuestOmTargetData), 16u, cQuestOmTargetData::DTI.getID())) cQuestOmTargetData;
}

const MtDTI& cQuestTask::cLayoutFlagInfo::getDTI() const {
    return cQuestTask::cLayoutFlagInfo::DTI;
}

cQuestTask::cLayoutFlagInfo::cLayoutFlagInfo(u32 flagNo, MtTypedArray<CDataQuestSetInfo>& setInfoList) {
    DDON_STUB("cQuestTask::cLayoutFlagInfo::cLayoutFlagInfo")
    /* stub */
}

cQuestTask::cLayoutFlagInfo::~cLayoutFlagInfo() {
    // Approximate from the ELF
    if (mSetInfoList.mLength != 0) {
        u32 v0_0 = mSetInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSetInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSetInfoList.mpArray[i0_3];
                v1_0 = mSetInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetInfoList.mpArray));
    }
    mSetInfoList.mpArray = nullptr;
    mSetInfoList.mBufsiz = 0;
    mSetInfoList.mLength = 0;
}

void cQuestTask::cLayoutFlagInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetInfoList", static_cast<MtObject*>(&mSetInfoList), 0u, 0u);
}

inline cQuestTask::cLayoutFlagInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLayoutFlagInfo::MyDTI cQuestTask::cLayoutFlagInfo::DTI("cQuestTask::cLayoutFlagInfo", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cQuestTask::cLayoutFlagInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLayoutFlagInfo;
}

const MtDTI& cQuestTask::cLayoutFlagInfo::cSetInfo::getDTI() const {
    return cQuestTask::cLayoutFlagInfo::cSetInfo::DTI;
}

cQuestTask::cLayoutFlagInfo::cSetInfo::~cSetInfo() {
}

void cQuestTask::cLayoutFlagInfo::cSetInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mGroupId", &mGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
}

inline cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI cQuestTask::cLayoutFlagInfo::cSetInfo::DTI("cQuestTask::cLayoutFlagInfo::cSetInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLayoutFlagInfo::cSetInfo;
}

const MtDTI& cQuestTask::cEnemyGroupInfo::getDTI() const {
    return cQuestTask::cEnemyGroupInfo::DTI;
}

cQuestTask::cEnemyGroupInfo::~cEnemyGroupInfo() {
}

void cQuestTask::cEnemyGroupInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyGroupId", &mEnemyGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyLevel", &mEnemyLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPartyRecommanded", &mIsPartyRecommanded, 0u, 0u);
}

inline cQuestTask::cEnemyGroupInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cEnemyGroupInfo::MyDTI cQuestTask::cEnemyGroupInfo::DTI("cQuestTask::cEnemyGroupInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cQuestTask::cEnemyGroupInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cEnemyGroupInfo;
}

const MtDTI& cQuestTask::cLeaderQuestProgress::getDTI() const {
    return cQuestTask::cLeaderQuestProgress::DTI;
}

cQuestTask::cLeaderQuestProgress::~cLeaderQuestProgress() {
}

inline cQuestTask::cLeaderQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLeaderQuestProgress::MyDTI cQuestTask::cLeaderQuestProgress::DTI("cQuestTask::cLeaderQuestProgress", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cQuestTask::cLeaderQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLeaderQuestProgress;
}

const MtDTI& cQuestTask::cDeliveryItemInfo::getDTI() const {
    return cQuestTask::cDeliveryItemInfo::DTI;
}

cQuestTask::cDeliveryItemInfo::~cDeliveryItemInfo() {
}

inline cQuestTask::cDeliveryItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cDeliveryItemInfo::MyDTI cQuestTask::cDeliveryItemInfo::DTI("cQuestTask::cDeliveryItemInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestTask::cDeliveryItemInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cDeliveryItemInfo;
}

const MtDTI& cQuestTask::cQuestProcess::getDTI() const {
    return cQuestTask::cQuestProcess::DTI;
}

void* cQuestTask::cQuestProcess::operator new(size_t sz, u32 align) {
    return cQuestTask::cQuestProcess::getAllocator()->memAlloc(sz, align, cQuestTask::cQuestProcess::DTI.getID());
}

__attribute__((weak)) const nQuest::cDeliverTargetInfo* cQuestTask::cQuestProcess::getDeliverTargetInfo() const {
    return mpDeliverTargetInfo;
}

__attribute__((weak)) void cQuestTask::cQuestProcess::notifyKilledTargetEnemySetGroup(u32 flagNo, u32 stageNo, u32 groupNo) {
    DDON_STUB("cQuestTask::cQuestProcess::notifyKilledTargetEnemySetGroup")
    /* stub */
}

void cQuestTask::cQuestProcess::notifyFulfillDeliverItem(u32 npcId) {
    if (mpDeliverTargetInfo == nullptr) {
        return;
    }
    if (mpDeliverTargetInfo->getMsgGroupSerial() == 0) {
        return;
    }
    cQuestTask* t0 = getQuestTask();
    t0->addTalkData(npcId, mpDeliverTargetInfo->getMsgGroupSerial());
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::removeKilledTargetEnemy(u32 flagNo, u32 stageNo, u32 groupNo) {
    DDON_STUB("cQuestTask::cQuestProcess::removeKilledTargetEnemy")
    return {};
}

void cQuestTask::cQuestProcess::resetProgressParam() {
    getQuestTask()->mProgressProcessNo = -1;
    mStatus = 0;
}

u32 cQuestTask::cQuestProcess::getPrtUniqueId() const {
    return mPrtUniqueId;
}

__attribute__((weak)) void cQuestTask::cQuestProcess::move() {
    DDON_STUB("cQuestTask::cQuestProcess::move")
    /* stub */
}

cQuestTask::cQuestProcess& cQuestTask::cQuestProcess::updateProcessState(const CQuestProcessState* pProcess) {
    setupProcessState(pProcess);
    return *this;
}

__attribute__((weak)) cQuestTask::cQuestProcess& cQuestTask::cQuestProcess::setupProcessState(const CQuestProcessState* pProcess) {
    DDON_STUB("cQuestTask::cQuestProcess::setupProcessState")
    __builtin_unreachable();
}

__attribute__((weak)) void cQuestTask::cQuestProcess::leaderQuestProgress(u32 characterId) {
    DDON_STUB("cQuestTask::cQuestProcess::leaderQuestProgress")
    /* stub */
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::createTargetEnemyInfo() {
    DDON_STUB("cQuestTask::cQuestProcess::createTargetEnemyInfo")
    return {};
}

__attribute__((weak)) void cQuestTask::cQuestProcess::moveQuestProgress() {
    DDON_STUB("cQuestTask::cQuestProcess::moveQuestProgress")
    /* stub */
}

void cQuestTask::cQuestProcess::moveError() {
    // Approximate from the ELF
    f32 t0 = getQuestTask()->mNextProgressTime;
    f32 t1 = sMain::getInstance()->mDeltaTime;
    getQuestTask()->mNextProgressTime = t0 - t1;
    if (0.0f >= (t0 - t1)) {
        getQuestTask()->mNextProgressTime = 0.0f;
        cQuestManagerBase* t2 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01);
        nQuest::CYCLE_CONTENTS_NOTICE_TYPE t4 = static_cast<cCycleQuestManagerBase*>(t2)->getNoticeType(getQuestTask()->getScheduleId());
        if (static_cast<unsigned int>(t4 - 1) > 4) {
            cQuestManagerBase* t5 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04);
            nQuest::CYCLE_CONTENTS_NOTICE_TYPE t7 = static_cast<cCycleQuestManagerBase*>(t5)->getNoticeType(getQuestTask()->getScheduleId());
            if (static_cast<unsigned int>(t7 - 1) > 4) {
                getQuestTask()->mErrorCode = 0;
                getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_ERROR);
                mStatus = 0;
            }
        }
    }
}

__attribute__((weak)) void cQuestTask::cQuestProcess::setupProcessStateBefore() {
    DDON_STUB("cQuestTask::cQuestProcess::setupProcessStateBefore")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::initCommand(const nQuest::cQuestCommand* pCommand) {
    DDON_STUB("cQuestTask::cQuestProcess::initCommand")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::finalCommand(const nQuest::cQuestCommand* pCommand) {
    DDON_STUB("cQuestTask::cQuestProcess::finalCommand")
    /* stub */
}

void cQuestTask::cQuestProcess::copyResultCommandList(const QuestCommandVec& resultCommandList) {
    // Approximate from the ELF
    if (resultCommandList.mLength != 0) {
        for (u32 i = 0;;) {
            nQuest::cQuestCommand* t0 = sQuestManagerExt::getInstance()->getQuestMemoryPool()->allocQuestCommand(mpParent);
            if (t0 != nullptr) {
                t0->copy(static_cast<const CDataQuestCommand*>(resultCommandList.mpArray[i]));
                u32 t1 = mResultCommandList.mLength;
                u32 t2 = mResultCommandList.mBufsiz;
                if (t1 < t2) {
                    mResultCommandList.mLength = t1 + 1u;
                    mResultCommandList.mpArray[t1] = static_cast<MtObject*>(t0);
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(mResultCommandList.mpArray), static_cast<size_t>(mResultCommandList.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultCommandList.mpArray));
                    mResultCommandList.mpArray = static_cast<MtObject* *>(t3);
                    mResultCommandList.mBufsiz = t2 + 32u;
                    u32 t4 = mResultCommandList.mLength;
                    mResultCommandList.mLength = t4 + 1u;
                    mResultCommandList.mpArray[t4] = static_cast<MtObject*>(t0);
                }
            }
            if (resultCommandList.mLength != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cQuestTask::cQuestProcess::copyCheckCommandList(const QuestCommandVecVec& checkCommandList) {
    DDON_STUB("cQuestTask::cQuestProcess::copyCheckCommandList")
    /* stub */
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::executeProcess() {
    DDON_STUB("cQuestTask::cQuestProcess::executeProcess")
    return {};
}

__attribute__((weak)) void cQuestTask::cQuestProcess::callbackProgress(u32 errorCode) {
    DDON_STUB("cQuestTask::cQuestProcess::callbackProgress")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::addMarkerAtTargetEnemyInfo(nQuest::TargetEnemyInfoArray& targetEnemeyInfoArray) {
    DDON_STUB("cQuestTask::cQuestProcess::addMarkerAtTargetEnemyInfo")
    /* stub */
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNewTalkNpcCore(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNewTalkNpcCore")
    return {};
}

__attribute__((weak)) void cQuestTask::cQuestProcess::addMarker() {
    DDON_STUB("cQuestTask::cQuestProcess::addMarker")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::executeResultCommand() {
    DDON_STUB("cQuestTask::cQuestProcess::executeResultCommand")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::addMarker(const nQuest::cQuestCommand* pCommand) const {
    DDON_STUB("cQuestTask::cQuestProcess::addMarker")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::addMarkerAtLayoutNpc(const nQuest::cQuestCommand* pCommand) const {
    DDON_STUB("cQuestTask::cQuestProcess::addMarkerAtLayoutNpc")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::addMarkerAtWarpPoint(const nQuest::cQuestCommand* pCommand) const {
    DDON_STUB("cQuestTask::cQuestProcess::addMarkerAtWarpPoint")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::updateDeliverItemInfo(u32 itemId, u32 itemNum) {
    DDON_STUB("cQuestTask::cQuestProcess::updateDeliverItemInfo")
    /* stub */
}

void cQuestTask::cQuestProcess::deleteCommandList(nQuest::QuestCommandGroupList& commandListVec) {
    // Approximate from the ELF
    const u32 cmdListNum = commandListVec.mLength;
    if (cmdListNum != 0) {
        unsigned int i0_8 = 0;
        unsigned int i1_8;
        MtObject* v3_3;
        for (;;) {
            MtObject* v1_3 = commandListVec.getBuffer()[static_cast<int>(i0_8)];
            u32 v1_9 = static_cast<nQuest::QuestCommandList*>(v1_3)->mLength;
            if (v1_9 != 0) {
                i1_8 = 0;
                for (;;) {
                    sQuestManagerExt::getInstance()->getQuestMemoryPool()->freeQuestCommand(static_cast<nQuest::cQuestCommand*>(static_cast<MtArray*>(v1_3)->getBuffer()[static_cast<int>(i1_8)]));
                    if (v1_9 != (i1_8 + 1u)) {
                        i1_8 += 1u;
                    } else {
                        break;
                    }
                }
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24)) != 0) {
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24)));
                }
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24) = 0;
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 8) = 0;
                v3_3 = commandListVec.getBuffer()[static_cast<int>(i0_8)];
            } else {
                v3_3 = v1_3;
            }
            if (v3_3 != nullptr) {
                delete v3_3;
                commandListVec.getBuffer()[static_cast<int>(i0_8)] = nullptr;
            }
            if (cmdListNum != (i0_8 + 1u)) {
                i0_8 += 1u;
            } else {
                break;
            }
        }
        if (commandListVec.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(commandListVec.mpArray));
        }
        commandListVec.mpArray = nullptr;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&commandListVec) + 8) = 0;
    }
}

cQuestTask::cQuestProcess::cQuestProcess(cQuestTask* pParent) {
    DDON_STUB("cQuestTask::cQuestProcess::cQuestProcess")
    /* stub */
}

cQuestTask::cQuestProcess::cQuestProcess(const cQuestTask::cQuestProcess& obj) {
    DDON_STUB("cQuestTask::cQuestProcess::cQuestProcess")
    /* stub */
}

__attribute__((noinline)) cQuestTask::cQuestProcess::~cQuestProcess() {
    DDON_STUB("cQuestTask::cQuestProcess::~cQuestProcess")
    /* stub */
}

__attribute__((weak)) void cQuestTask::cQuestProcess::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkTalkNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkTalkNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkDieEnemy(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo))) {
        return false;
    }
    if (setNo > -1) {
        return sSetManager::getInstance()->isKilledEnemy(static_cast<u32>(groupNo), static_cast<u32>(setNo));
    } else {
        return sSetManager::getInstance()->isKilledEnemyGroup(static_cast<u32>(groupNo));
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkSceHitIn(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkSceHitIn")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkHaveItem(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkHaveItem")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkDeliverItem(s32 itemId, s32 itemNum, s32 npcId, s32 msgNo) {
    DDON_STUB("cQuestTask::cQuestProcess::checkDeliverItem")
    return {};
}

bool cQuestTask::cQuestProcess::checkEmDieLight(s32 enemyId, s32 enemyLv, s32 enemyNum, s32 param04) {
    // Approximate from the ELF
    nQuest::QUEST_TYPE t0 = getQuestTask()->getQuestType();
    if (t0 == nQuest::QUEST_TYPE_PAWN) {
        cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN);
        cPawnQuestManager::cPawnQuestInfo* t3 = static_cast<cPawnQuestManager*>(t1)->getPawnQuestInfo(getQuestTask()->getScheduleId());
        if (t3 != nullptr) {
            t3->setEnemyInfo(static_cast<u32>(enemyId), static_cast<u32>(enemyLv), static_cast<u32>(enemyNum));
        }
        return mDieEmNum >= static_cast<unsigned int>(enemyNum);
    } else {
        if (t0 == nQuest::QUEST_TYPE_LIGHT) {
            cQuestManagerBase* t6 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT);
            cLightQuestManager::cLightQuestInfo* t8 = static_cast<cLightQuestManager*>(t6)->getLightQuestInfo(getQuestTask()->getScheduleId());
            if (t8 != nullptr) {
                t8->mEnemyGroupId = static_cast<u32>(enemyId);
                t8->mEnemyLevel = static_cast<u32>(enemyLv);
                t8->mNum = static_cast<u32>(enemyNum);
            }
            return mDieEmNum >= static_cast<unsigned int>(enemyNum);
        } else {
            return mDieEmNum >= static_cast<unsigned int>(enemyNum);
        }
    }
}

bool cQuestTask::cQuestProcess::checkQstFlagOn(s32 questId, s32 flagNo, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkQstFlagOff(s32 questId, s32 flagNo, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isFlag(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isFlag(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            bool t0 = pData->isFlag(static_cast<u32>(flagNo));
            return !t0;
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            bool t0 = pData->isFlag(static_cast<u32>(flagNo));
            return !t0;
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkPadding00(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPadding01(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPadding02(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkStageNo(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkEventEnd(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    // Approximate from the ELF
    bool b3_0;
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) && !getQuestTask()->isSoloQuest()) {
        b3_0 = false;
        return b3_0;
    }
    u32 v0_0;
    unsigned int i0_3;
    sEventManager* v0_11;
    u32 v2_0;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit()) {
            s32 t0 = sEventManager::getInstance()->mLastPlayEventNo;
            if (t0 == sEventManager::getInstance()->getEventID(stageNo, eventNo)) {
                if (nQuest::isContents(getQuestTask()->getQuestType())) {
                    if (getQuestTask()->getQuestType() != nQuest::QUEST_TYPE_END_CONTENTS) {
                        sQuestManagerExt* t1 = sQuestManagerExt::getInstance();
                        if (static_cast<cCycleQuestManagerBase*>(t1->getQuestManager(getQuestTask()->getQuestType()))->getRno0() == 2) {
                            b3_0 = false;
                            return b3_0;
                        } else {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo)) {
                                if (sEventManager::getInstance()->mEventPlay) {
                                    b3_0 = false;
                                    return b3_0;
                                } else {
                                    if (!getQuestTask()->playsEvent()) {
                                        if ((((stageNo == 101) && (eventNo == 0)) == false) && !nQuest::isContents(getQuestTask()->getQuestType())) {
                                            b3_0 = false;
                                            return b3_0;
                                        }
                                    }
                                    v0_11 = sEventManager::getInstance();
                                    if (v0_11->mFsmNpcList.mLength == 0) {
                                        v2_0 = v0_11->mFsmNpcList.mLength;
                                        goto region_1ae335;
                                    } else {
                                        v0_0 = v0_11->mFsmNpcList.mLength;
                                        i0_3 = 0;
                                    }
                                }
                            } else {
                                b3_0 = false;
                                return b3_0;
                            }
                        }
                    } else {
                        if (sEventManager::getInstance()->mEventPlay) {
                            b3_0 = false;
                            return b3_0;
                        } else {
                            if (!getQuestTask()->playsEvent()) {
                                if ((((stageNo == 101) && (eventNo == 0)) == false) && !nQuest::isContents(getQuestTask()->getQuestType())) {
                                    b3_0 = false;
                                    return b3_0;
                                }
                            }
                            v0_11 = sEventManager::getInstance();
                            if (v0_11->mFsmNpcList.mLength == 0) {
                                v2_0 = v0_11->mFsmNpcList.mLength;
                                goto region_1ae335;
                            } else {
                                v0_0 = v0_11->mFsmNpcList.mLength;
                                i0_3 = 0;
                            }
                        }
                    }
                } else {
                    if (sEventManager::getInstance()->mEventPlay) {
                        b3_0 = false;
                        return b3_0;
                    } else {
                        if (!getQuestTask()->playsEvent()) {
                            if ((((stageNo == 101) && (eventNo == 0)) == false) && !nQuest::isContents(getQuestTask()->getQuestType())) {
                                b3_0 = false;
                                return b3_0;
                            }
                        }
                        v0_11 = sEventManager::getInstance();
                        if (v0_11->mFsmNpcList.mLength == 0) {
                            v2_0 = v0_11->mFsmNpcList.mLength;
                            goto region_1ae335;
                        } else {
                            v0_0 = v0_11->mFsmNpcList.mLength;
                            i0_3 = 0;
                        }
                    }
                }
            } else {
                b3_0 = false;
                return b3_0;
            }
        } else {
            b3_0 = false;
            return b3_0;
        }
    } else {
        b3_0 = false;
        return b3_0;
    }
    u32 v1_0;
    for (;;) {
        if (v0_11->mFsmNpcList.mpArray[i0_3] == nullptr) {
            v1_0 = v0_0;
        } else {
            delete v0_11->mFsmNpcList.mpArray[i0_3];
            v1_0 = v0_11->mFsmNpcList.mLength;
        }
        if ((i0_3 + 1u) < v1_0) {
            v0_0 = v1_0;
            i0_3 += 1u;
        } else {
            v2_0 = v1_0;
            break;
        }
    }
    region_1ae335:;
    if (v0_11->mFsmNpcList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_11->mFsmNpcList.mpArray));
    }
    v0_11->mFsmNpcList.mpArray = nullptr;
    v0_11->mFsmNpcList.mBufsiz = 0;
    v0_11->mFsmNpcList.mLength = 0;
    b3_0 = true;
    return b3_0;
}

bool cQuestTask::cQuestProcess::checkPrt(s32 stageNo, s32 x, s32 y, s32 z) {
    // Approximate from the ELF
    if (mPrtUniqueId == 0) {
        mPrtUniqueId = nLayout::createUniqueIDQuestProcess(getQuestTask()->getQuestIdU32(), mCurrentBlockNo, stageNo, *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 182));
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (sQuestManagerExt::getInstance()->getPRTMgr()->getAdvanceFlag() && (sQuestManagerExt::getInstance()->getPRTMgr()->mAdvancePRTOMType != 1)) {
            cPRTManager* t0 = sQuestManagerExt::getInstance()->getPRTMgr();
            const u32 advancePrtUniqueId = nLayout::createUniqueIDQuestProcess(t0->mAdvancePRT.questNo, t0->mAdvancePRT.blockNo, t0->mAdvancePRT.stageNo, t0->mAdvancePRT.processNo);
            return mPrtUniqueId == advancePrtUniqueId;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkClearcount(s32 minCount, s32 maxCount, s32 param03, s32 param04) {
    // Approximate from the ELF
    const s32 clearNum = getQuestTask()->getClearNum();
    return (maxCount >= clearNum) && (clearNum >= minCount);
}

bool cQuestTask::cQuestProcess::checkSceFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkSceFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkTouchActToNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkTouchActToNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkOrderDecide(s32 npcId, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsEndCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isClear();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isClear();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsInterruptCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isInterrupt();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isInterrupt();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsFailedCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isFailed();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isFailed();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsEndResult(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkNpcTalkAndOrderUi(s32 stageNo, s32 npcId, s32 noOrderGroupSerial, s32 param04) {
    // Approximate from the ELF
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(static_cast<u32>(npcId));
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
        pTalkData->mNoOrderGroupSerial = static_cast<u32>(noOrderGroupSerial);
        if (checkTalkNpc(stageNo, npcId, s32(), s32())) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo))) {
                return false;
            }
            sQuestManagerExt* t1 = sQuestManagerExt::getInstance();
            bool t2 = t1->isOrderUIDecide(getQuestTask()->getScheduleId());
            if (t2) {
                pTalkData->mIsDispOrderUI = false;
                return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        if (checkTalkNpc(stageNo, npcId, s32(), s32())) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo))) {
                return false;
            }
            sQuestManagerExt* t1 = sQuestManagerExt::getInstance();
            bool t2 = t1->isOrderUIDecide(getQuestTask()->getScheduleId());
            if (t2) {
                return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNpcTouchAndOrderUi(s32 stageNo, s32 npcId, s32 noOrderGroupSerial, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNpcTouchAndOrderUi")
    return {};
}

bool cQuestTask::cQuestProcess::checkStageNoNotEq(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkWarlevel(s32 warLevel, s32 param02, s32 param03, s32 param04) {
    if (mIsFirst) {
        const cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01);
        const bool sameWarLevel = *reinterpret_cast<const s32*>(reinterpret_cast<const char*>(t1) + 0xe8) == warLevel;
        return sameWarLevel;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTalkNpcWithoutMarker(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    if (sGame::getInstance()->mStageNo == stageNo) {
        if (npcId == sTalkManager::getInstance()->getNpcId()) {
            sTalkManager* t1 = sTalkManager::getInstance();
            bool t2 = t1->isQuestTalkExited(getQuestTask()->getScheduleId());
            return t2;
        }
    }
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkHaveMoney(s32 gold, s32 type, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkHaveMoney")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkSetQuestClearNum(s32 clearNum, s32 areaId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkSetQuestClearNum")
    return {};
}

bool cQuestTask::cQuestProcess::checkMakeCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPlayEmotion(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsEndTimer(s32 timerNo, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->getTaskParam().getTimer(static_cast<u32>(timerNo)) == 0;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsEnemyFound(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsEnemyFound")
    return {};
}

bool cQuestTask::cQuestProcess::checkRandomEq(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotEq(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomLess(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotGreater(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomGreater(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotLess(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
        }
    }
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkClearcount02(s32 div, s32 value, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkClearcount02")
    return {};
}

bool cQuestTask::cQuestProcess::checkIngameTimeRangeEq(s32 minTime, s32 maxTime, s32 param03, s32 param04) {
    // Approximate from the ELF
    s32 hour = sGame::getInstance()->getGameHour();
    if (maxTime < minTime) {
        return (hour >= minTime) || (hour < maxTime);
    } else {
        return (hour >= minTime) && (hour < maxTime);
    }
}

bool cQuestTask::cQuestProcess::checkIngameTimeRangeNotEq(s32 minTime, s32 maxTime, s32 param03, s32 param04) {
    // Approximate from the ELF
    s32 hour = sGame::getInstance()->getGameHour();
    if (maxTime < minTime) {
        return ((hour >= minTime) || (hour < maxTime)) == false;
    } else {
        return ((hour >= minTime) && (hour < maxTime)) == false;
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkPlHp(s32 hpRate, s32 type, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkPlHp")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkEmHpNotLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    DDON_STUB("cQuestTask::cQuestProcess::checkEmHpNotLess")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkEmHpLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    DDON_STUB("cQuestTask::cQuestProcess::checkEmHpLess")
    return {};
}

bool cQuestTask::cQuestProcess::checkWeatherEq(s32 weatherId, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return weatherId == static_cast<int>(sGame::getInstance()->getWeatherID());
}

bool cQuestTask::cQuestProcess::checkWeatherNotEq(s32 weatherId, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return weatherId != static_cast<int>(sGame::getInstance()->getWeatherID());
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkPlJobEq(s32 jobId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkPlJobEq")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkPlJobNotEq(s32 jobId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkPlJobNotEq")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkPlSexEq(s32 sex, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkPlSexEq")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkPlSexNotEq(s32 sex, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkPlSexNotEq")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkSceHitOut(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkSceHitOut")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkWaitOrder(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkWaitOrder")
    return {};
}

bool cQuestTask::cQuestProcess::checkOmSetTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    // Approximate from the ELF
    if (getQuestTask()->mpTouchOmInfo != nullptr) {
        const u32 t0 = getQuestTask()->mpTouchOmInfo->getLayoutId().mLayoutID;
        u32 t1 = getQuestTask()->mpTouchOmInfo->getSetNo();
        if (t0 == static_cast<unsigned int>(static_cast<s32>(static_cast<unsigned int>(groupNo) * 1024) | (stageNo & 1023))) {
            if (setNo == static_cast<int>(t1)) {
                return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 664)) & 8) >> 3);
            }
        }
        return false;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkOmReleaseTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    // Approximate from the ELF
    if (getQuestTask()->mpTouchOmInfo != nullptr) {
        const u32 t0 = getQuestTask()->mpTouchOmInfo->getLayoutId().mLayoutID;
        u32 t1 = getQuestTask()->mpTouchOmInfo->getSetNo();
        if (t0 == static_cast<unsigned int>(static_cast<s32>(static_cast<unsigned int>(groupNo) * 1024) | (stageNo & 1023))) {
            if (setNo == static_cast<int>(t1)) {
                return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 664)) & 16) >> 4);
            }
        }
        return false;
    } else {
        return false;
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkJobLevelNotLess(s32 checkType, s32 level, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkJobLevelNotLess")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkJobLevelLess(s32 checkType, s32 level, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkJobLevelLess")
    return {};
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOnFromFsm(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isFlagFsm(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isFlagFsm(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkSceHitInWithoutMarker(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkSceHitInWithoutMarker")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkSceHitOutWithoutMarker(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkSceHitOutWithoutMarker")
    return {};
}

bool cQuestTask::cQuestProcess::checkKeyItemPoint(s32 idx, s32 num, s32 param03, s32 param04) {
    // Approximate from the ELF
    return getQuestTask()->getTaskParam().getKeyItemPoint(static_cast<u32>(idx)) >= static_cast<unsigned int>(num);
}

bool cQuestTask::cQuestProcess::checkIsNotEndTimer(s32 timerNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<unsigned int>(getQuestTask()->getTaskParam().getTimer(static_cast<u32>(timerNo)) + 1) > 1;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsMainQuestClear(s32 questId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    return sQuestManagerExt::getInstance()->isClearedMainQuest(nQuest::QUEST_ID(static_cast<u32>(questId)));
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkDogmaOrb(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkDogmaOrb")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsEnemyFoundForOrder(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsEnemyFoundForOrder")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTutorialFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsTutorialFlagOn")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkQuestOmSetTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkQuestOmSetTouch")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkQuestOmReleaseTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkQuestOmReleaseTouch")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNewTalkNpc(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNewTalkNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkNewTalkNpcWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTutorialQuestClear(s32 questId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    return sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(static_cast<u32>(questId)));
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsMainQuestOrder(s32 questId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsMainQuestOrder")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTutorialQuestOrder(s32 questId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsTutorialQuestOrder")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsTouchPawnDungeonOm(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsOpenDoorOmQuestSet(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsOpenDoorOmQuestSet")
    return {};
}

bool cQuestTask::cQuestProcess::checkEmDieForRandomDungeon(s32 stageNo, s32 enemyId, s32 enemyNum, s32 param04) {
    // Approximate from the ELF
    u32 t0 = sQuestManagerExt::getInstance()->getKilledEnemyNum(static_cast<u32>(stageNo), static_cast<u32>(enemyId));
    u32 t1 = mDieEmNum;
    mDieEmNum = t1 + t0;
    return (t1 + t0) >= static_cast<unsigned int>(enemyNum);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNpcHpNotLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNpcHpNotLess")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNpcHpLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNpcHpLess")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsEventBoardAccepted(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsEventBoardAccepted")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkWorldManageQuestFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkWorldManageQuestFlagOn")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkWorldManageQuestFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId !=
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest() && mIsLeaderOnly) {
            return false;
        }
    }
    
    sQuestManagerExt::getInstance()->csLock();
    cQuestTask* pTask = sQuestManagerExt::getInstance()
        ->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING)
        ->getQuestTask(nQuest::QUEST_ID(static_cast<u32>(questId)));
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    
    cQuestPersonalData* pData;
    if (getQuestTask()->isSoloQuest()) {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
    } else {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    if (pData != nullptr) {
        return !pData->isFlag(static_cast<u32>(flagNo));
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTouchEventBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) & 4) >> 2);
}

bool cQuestTask::cQuestProcess::checkOpenEntryRaidBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) & 8) >> 3);
}

bool cQuestTask::cQuestProcess::checkOepnEntryFortDefense(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) & 16) >> 4);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkDiePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkDiePlayer")
    return {};
}

bool cQuestTask::cQuestProcess::checkPartyNumNotLessWtihoutPawn(s32 partyMemberNum, s32 param02, s32 param03, s32 param04) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) >= partyMemberNum;
}

bool cQuestTask::cQuestProcess::checkPartyNumNotLessWithPawn(s32 partyMemberNum, s32 param02, s32 param03, s32 param04) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true) >= partyMemberNum;
}

bool cQuestTask::cQuestProcess::checkLostMainPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkSpTalkNpc(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 1);
}

bool cQuestTask::cQuestProcess::checkOepnJobMaster(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) & 32) >> 5);
}

bool cQuestTask::cQuestProcess::checkTouchRimStone(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) & 64) >> 6);
}

bool cQuestTask::cQuestProcess::checkGetAchievement(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 665)) >> 7);
}

bool cQuestTask::cQuestProcess::checkDummyNotProgress(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkDieRaidBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (!sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
        u32 num = sEnemyManager::getInstance()->getUnitNum();
        if (num != 0) {
            sEnemyManager* v0_0 = sEnemyManager::getInstance();
            u32 v0_1 = num;
            for (unsigned int i0_3 = 1;;) {
                if ((i0_3 - 1u) < v0_1) {
                    MtObject* t0 = v0_0->mRefArray.getBuffer()[static_cast<int>(i0_3 - 1u)];
                    if (t0 != nullptr) {
                        if (static_cast<uCharacter*>(t0)->isRaidBoss()) {
                            if (static_cast<uDDOModel*>(t0)->isDead()) {
                                return true;
                            } else {
                                break;
                            }
                        } else {
                            if (i0_3 >= num) {
                                break;
                            } else {
                                v0_0 = sEnemyManager::getInstance();
                                v0_1 = sEnemyManager::getInstance()->getUnitNum();
                                i0_3 += 1u;
                            }
                        }
                    } else {
                        if (i0_3 >= num) {
                            break;
                        } else {
                            v0_0 = sEnemyManager::getInstance();
                            v0_1 = sEnemyManager::getInstance()->getUnitNum();
                            i0_3 += 1u;
                        }
                    }
                } else {
                    if (i0_3 >= num) {
                        break;
                    } else {
                        v0_0 = sEnemyManager::getInstance();
                        v0_1 = sEnemyManager::getInstance()->getUnitNum();
                        i0_3 += 1u;
                    }
                }
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkCycleTimerZero(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isCycleContentsTimerZero();
}

bool cQuestTask::cQuestProcess::checkCycleTimer(s32 timeSec, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->getCycleContentsPlayTime() >= static_cast<float>(timeSec);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkQuestNpcTalkAndOrderUi(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    u32 chkQuestId = static_cast<u32>(questId);
    if (nQuest::QUEST_ID(chkQuestId) == nQuest::INVALID_QUEST_ID) {
        chkQuestId = getQuestTask()->getQuestIdU32();
    }
    
    const bool isTalkNpc = checkNewTalkNpc(stageNo, groupNo, setNo, questId);
    const u32 uniqueId = nLayout::createUniqueIDQuestSet(chkQuestId, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
    uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
    if (pCtrl == nullptr) {
        return false;
    }
    
    const u32 npcId = static_cast<u32>(pCtrl->getNpcId());
    if (npcId == 0) {
        return false;
    }
    
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(npcId);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
    }
    
    if (!isTalkNpc) {
        return false;
    }
    
    const bool isUIDecide = sQuestManagerExt::getInstance()->isOrderUIDecide(getQuestTask()->getScheduleId());
    if (!isUIDecide) {
        return false;
    }
    
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = false;
    }
    return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkQuestNpcTouchAndOrderUi(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkQuestNpcTouchAndOrderUi")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsFoundRaidBoss(s32 stageNo, s32 groupNo, s32 setNo, s32 enemyId) {
    return false;
}

bool cQuestTask::cQuestProcess::checkQuestOmSetTouchWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkQuestOmSetTouch(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkQuestOmReleaseTouchWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkQuestOmReleaseTouch(stageNo, groupNo, setNo, param04);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkTutorialTalkNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkTutorialTalkNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsLogin(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 704)) & 8) >> 3);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsPlayEndFirstSeasonEndCredit(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEndCreditGUI();
    } else {
        return false;
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroup(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroup")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEmSetGrpNoMarker(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

bool cQuestTask::cQuestProcess::checkIsLeftCycleTimer(s32 timeSec, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isLeftCycleTimer(static_cast<float>(timeSec));
}

bool cQuestTask::cQuestProcess::checkOmEndText(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    // Approximate from the ELF
    if (sQuestManagerExt::getInstance()->isEndTextOm(static_cast<u32>(stageNo), static_cast<u32>(groupNo), setNo)) {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 4) >> 2);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkQuestOmEndText(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    u32 t1 = t0->getQuestSeq(getQuestTask()->getQuestId());
    if (t0->isEndTextOm(static_cast<u32>(stageNo), static_cast<u32>(groupNo), setNo, t1)) {
        unsigned char t2 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666);
        return static_cast<bool>(static_cast<unsigned long>(t2 & 4) >> 2);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkOpenAreaMaster(s32 areaId, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if ((areaId != 0) && (areaId != static_cast<int>(sQuestManagerExt::getInstance()->getAreaId()))) {
        return false;
    }
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 16) >> 4);
}

bool cQuestTask::cQuestProcess::checkHaveItemAllBag(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    // Approximate from the ELF
    updateDeliverItemInfo(static_cast<u32>(itemId), static_cast<u32>(itemNum));
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_LIGHT) {
        cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT);
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(t0)->getLightQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->mItemId = static_cast<u32>(itemId);
            pInfo->mNum = static_cast<u32>(itemNum);
            getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_PRE_WAIT_DELIVER);
            u32 totalHaveNum = sItemManager::getInstance()->getItemNumAllBag(sItemManager::STORAGE_FILLTER_TYPE_DELIVER, static_cast<u32>(itemId));
            return totalHaveNum >= static_cast<unsigned int>(itemNum);
        } else {
            getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_PRE_WAIT_DELIVER);
            u32 totalHaveNum = sItemManager::getInstance()->getItemNumAllBag(sItemManager::STORAGE_FILLTER_TYPE_DELIVER, static_cast<u32>(itemId));
            return totalHaveNum >= static_cast<unsigned int>(itemNum);
        }
    } else {
        u32 totalHaveNum = sItemManager::getInstance()->getItemNumAllBag(sItemManager::STORAGE_FILLTER_TYPE_DELIVER, static_cast<u32>(itemId));
        return totalHaveNum >= static_cast<unsigned int>(itemNum);
    }
}

bool cQuestTask::cQuestProcess::checkOpenNewspaper(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 32) >> 5);
}

bool cQuestTask::cQuestProcess::checkOpenQuestBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 64) >> 6);
}

bool cQuestTask::cQuestProcess::checkStageNoWithoutMarker(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTalkQuestNpcUnitMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkTouchQuestNpcUnitMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkTouchQuestNpcUnitMarker")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsExistSecondPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsOrderJobTutorialQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt::getInstance()->csLock();
    u32 t0 = sQuestManagerExt::getInstance()->getJobTutorialQuestOrderNum();
    if (t0 == 1) {
        sQuestManagerExt::getInstance()->csUnlock();
        sQuestManagerExt* t2 = sQuestManagerExt::getInstance();
        bool t3 = t2->isOrderJobTutorialQuest(getQuestTask()->getQuestId());
        return t3;
    } else {
        if (t0 == 0) {
            sQuestManagerExt::getInstance()->csUnlock();
            return true;
        } else {
            sQuestManagerExt::getInstance()->csUnlock();
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsOpenWarehouse(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 64) >> 6);
}

bool cQuestTask::cQuestProcess::checkIsMyquestLayoutFlagOn(s32 FlagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isLayoutFlag(static_cast<u32>(FlagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isLayoutFlag(static_cast<u32>(FlagNo));
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsMyquestLayoutFlagOff(s32 FlagNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            bool t0 = pData->isLayoutFlag(static_cast<u32>(FlagNo));
            return !t0;
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            bool t0 = pData->isLayoutFlag(static_cast<u32>(FlagNo));
            return !t0;
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsOpenWarehouseReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) >> 7);
}

bool cQuestTask::cQuestProcess::checkIsOrderLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) >> 7);
}

bool cQuestTask::cQuestProcess::checkIsOrderWorldQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 1);
}

bool cQuestTask::cQuestProcess::checkIsLostMainPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 2) >> 1);
}

bool cQuestTask::cQuestProcess::checkIsFullOrderQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isBlankMyOrder();
}

bool cQuestTask::cQuestProcess::checkIsBadStatus(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        return sPlayerManager::getInstance()->getMyPlayer()->getOcdCtrlPtr()->mOcdActiveBit[1] != 0;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkCheckAreaRank(s32 AreaId, s32 AreaRank, s32 param03, s32 param04) {
    // Approximate from the ELF
    return sQuestManagerExt::getInstance()->getAreaMasterRank(static_cast<u32>(AreaId)) >= static_cast<unsigned int>(AreaRank);
}

bool cQuestTask::cQuestProcess::checkPadding133(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkEnablePartyWarp(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sGame::getInstance()->getPartyWarpLimit() != 0;
}

bool cQuestTask::cQuestProcess::checkIsHugeble(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 4) >> 2);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsDownEnemy(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsDownEnemy")
    return {};
}

bool cQuestTask::cQuestProcess::checkOpenAreaMasterSupplies(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 8) >> 3);
}

bool cQuestTask::cQuestProcess::checkOpenEntryBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 16) >> 4);
}

bool cQuestTask::cQuestProcess::checkNoticeInterruptContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 32) >> 5);
}

bool cQuestTask::cQuestProcess::checkOpenRetrySelect(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 667)) & 64) >> 6);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsPlWeakening(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsPlWeakening")
    return {};
}

bool cQuestTask::cQuestProcess::checkNoticePartyInvite(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(getQuestTask()) + 664)) >> 31);
}

bool cQuestTask::cQuestProcess::checkIsKilledAreaBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 1u);
}

bool cQuestTask::cQuestProcess::checkIsPartyReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 2) >> 1);
}

bool cQuestTask::cQuestProcess::checkIsFullBag(s32 param01, s32 param02, s32 param03, s32 param04) {
    sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    u32 i = 1;
    if (pItemBag != nullptr) {
        do {
            u32 max = pItemBag->getSlotMaxNum(static_cast<sItemManager::cItemBag::ITEM_CATEGORY>(i));
            u32 use = pItemBag->getItemBagNum(static_cast<sItemManager::cItemBag::ITEM_CATEGORY>(i));
            if (use >= max) {
                return true;
            }
            i += 1u;
        } while (i <= 8u);
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkOpenCraftExam(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 4) >> 2);
}

bool cQuestTask::cQuestProcess::checkLevelUpCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 8) >> 3);
}

bool cQuestTask::cQuestProcess::checkIsClearLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 16) >> 4);
}

bool cQuestTask::cQuestProcess::checkOpenJobMasterReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 668)) & 32) >> 5);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkTouchActQuestNpc(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkTouchActQuestNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsLeaderAndJoinPawn(s32 pawnNum, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPawnMemberNum(true) < pawnNum) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId;
    }
}

bool cQuestTask::cQuestProcess::checkIsAcceptLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) >> 7);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsReleaseWarpPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsReleaseWarpPoint")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsSetPlayerSkill(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 666)) & 8) >> 3);
}

bool cQuestTask::cQuestProcess::checkIsOrderMyQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->isOrder();
}

bool cQuestTask::cQuestProcess::checkIsNotOrderMyQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !getQuestTask()->isOrder();
}

bool cQuestTask::cQuestProcess::checkHasMypawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[61] == sNetworkExt::NET_STAT_REQ) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength != 0;
    }
}

bool cQuestTask::cQuestProcess::checkIsFavoriteWarpPoint(s32 warpPointId, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isFavoriteWarpPoint(static_cast<u32>(warpPointId));
}

bool cQuestTask::cQuestProcess::checkCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroupGmMain(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroupGmSub(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkHasUsedKey(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkHasUsedKey")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsCycleFlagOffPeriod(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundGmMain(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundGmSub(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsLoginBugFixedOnly(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsLoginBugFixedOnly")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsSearchClan(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 1);
}

bool cQuestTask::cQuestProcess::checkIsOpenAreaListUi(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 2) >> 1);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsReleaseWarpPointAnyone(s32 warpPointId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsReleaseWarpPointAnyone")
    return {};
}

bool cQuestTask::cQuestProcess::checkDevidePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isSucceededDevide();
}

bool cQuestTask::cQuestProcess::checkNowPhase(s32 phaseId, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        cQuestPhaseManager* pPhaseMgr = sQuestManagerExt::getInstance()->getQuestPhaseMgr();
        if (pPhaseMgr != nullptr) {
            if (phaseId > -1) {
                return pPhaseMgr->mPhaseId == static_cast<unsigned int>(phaseId);
            }
        }
        return false;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsReleasePortal(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 8) >> 3);
}

bool cQuestTask::cQuestProcess::checkIsGetAppraiseItem(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 16) >> 4);
}

bool cQuestTask::cQuestProcess::checkIsSetPartnerPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sGame::getInstance()->mPartnerPawnId != 0;
}

bool cQuestTask::cQuestProcess::checkIsPresentPartnerPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 4) >> 2);
}

bool cQuestTask::cQuestProcess::checkIsReleaseMyRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isEnableMyRoom();
}

bool cQuestTask::cQuestProcess::checkIsExistDividePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return sQuestManagerExt::getInstance()->isExistDividePlayer();
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkNotDividePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isSucceededDevide();
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsGatherPartyInStage(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsGatherPartyInStage")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsFinishedEnemyDivideAction(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isFinishedEnemyDivideAction();
}

bool cQuestTask::cQuestProcess::checkIsOpenDoorOmQuestSetNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkIsOpenDoorOmQuestSet(stageNo, groupNo, setNo, questId);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsFinishedEventOrderNum(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsFinishedEventOrderNum")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsPresentPartnerPawnNoMarker(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 4) >> 2);
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenLayout(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    u32 uId = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
    if (uId != 0) {
        return sOmManager::getInstance()->isDoneGimmick(uId);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenQuest(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    u32 qSeq = t0->getQuestSeq(getQuestTask()->getQuestId());
    if (qSeq != 0) {
        u32 uId = nLayout::createUniqueIDQuestSetSeq(qSeq, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
        if (uId != 0) {
            return sOmManager::getInstance()->isDoneGimmick(uId);
        } else {
            return false;
        }
    } else {
        u32 t1 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
        if (t1 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t1);
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsHoldingPeriodCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isHoldingAnyCycleContents();
}

bool cQuestTask::cQuestProcess::checkIsNotHoldingPeriodCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isHoldingAnyCycleContents();
}

bool cQuestTask::cQuestProcess::checkIsResetInstanceArea(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isResetInstanceArea();
}

bool cQuestTask::cQuestProcess::checkCheckMoonAge(s32 moonAgeStart, s32 moonAgeEnd, s32 param03, s32 param04) {
    // Approximate from the ELF
    s32 moonAge = sGame::getInstance()->getMoonAge();
    if (moonAgeStart == moonAgeEnd) {
        return moonAgeStart == moonAge;
    } else {
        if (moonAgeEnd < moonAgeStart) {
            if (moonAgeStart <= 30) {
                if (moonAgeEnd <= 30) {
                    return (moonAgeEnd >= moonAge) || (moonAge >= moonAgeStart);
                }
            }
            return false;
        } else {
            return (moonAgeEnd >= moonAge) && (moonAge >= moonAgeStart);
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsOrderPawnQuest(s32 orderGroupSerial, s32 noOrderGroupSerial, s32 param03, s32 param04) {
    // Approximate from the ELF
    getQuestTask()->addTalkData(7100u, 0u);
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(7100u);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
        pTalkData->mNoOrderGroupSerial = static_cast<u32>(noOrderGroupSerial);
    }
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 32) >> 5);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTakePictures(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsTakePictures")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsStageForMainQuest(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsReleasePawnExpedition(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit()) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isClanBaseArea(static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo())) {
                    return sClanKyoten::getInstance()->isReleasePawnExpedition();
                }
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkOpenPpMode(s32 param01, s32 param02, s32 param03, s32 param04) {
    cPlayPointInfo* playPointInfo = sGame::getInstance()->getPlayPointInfo();
    if (playPointInfo != nullptr) {
        cPlayPointInfo::cPlayPoint* playPoint = playPointInfo->getMyPlayPoint();
        if (playPoint != nullptr) {
            return playPoint->mExpMode == 2;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkPpNotLess(s32 point, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    cPlayPointInfo* playPointInfo = sGame::getInstance()->getPlayPointInfo();
    if (playPointInfo != nullptr) {
        cPlayPointInfo::cPlayPoint* playPoint = playPointInfo->getMyPlayPoint();
        if (playPoint != nullptr) {
            return playPoint->mPlayPoint >= static_cast<unsigned int>(point);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkOpenPpShop(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) & 64) >> 6);
}

bool cQuestTask::cQuestProcess::checkTouchClanBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 669)) >> 7);
}

bool cQuestTask::cQuestProcess::checkIsOneOffGather(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 670)) & 1);
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenLayoutNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    u32 t0 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
    if (t0 != 0) {
        return sOmManager::getInstance()->isDoneGimmick(t0);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenQuestNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    u32 t1 = t0->getQuestSeq(getQuestTask()->getQuestId());
    if (t1 != 0) {
        u32 t2 = nLayout::createUniqueIDQuestSetSeq(t1, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
        if (t2 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t2);
        } else {
            return false;
        }
    } else {
        u32 t3 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
        if (t3 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t3);
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkKeyItemPointEq(s32 idx, s32 num, s32 param03, s32 param04) {
    // Approximate from the ELF
    return num == static_cast<int>(getQuestTask()->getTaskParam().getKeyItemPoint(static_cast<u32>(idx)));
}

bool cQuestTask::cQuestProcess::checkIsEmotion(s32 actNo, s32 param02, s32 param03, s32 param04) {
    static const u32 ACT_NO[1] = {
        352,
    };
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        const unsigned int t0 = ACT_NO[actNo];
        u32 t1 = nHumanActUtility::getActionNo(*pPl);
        return t0 == t1;
    } else {
        return false;
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsEquipColor(s32 color, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsEquipColor")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsEquip(s32 itemId, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsEquip")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTakePicturesNpc(s32 stageNo, s32 npcId01, s32 npcId02, s32 npcId03) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsTakePicturesNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkSayMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->addCheckSayMessage(getQuestTask()->getQuestId(), static_cast<u32>(param01));
    return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(getQuestTask()) + 706)) & 1);
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkIsTakePicturesWithoutPawn(s32 stageNo, s32 x, s32 y, s32 z) {
    DDON_STUB("cQuestTask::cQuestProcess::checkIsTakePicturesWithoutPawn")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsLinkageEnemyFlag(s32 stageNo, s32 groupNo, s32 setNo, s32 flagNo) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsLinkageEnemyFlagOff(s32 stageNo, s32 groupNo, s32 setNo, s32 flagNo) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsReleaseSecretRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultLotOn(s32 stageNo, s32 lotNo, s32 param03, s32 param04) {
    MtString error;
    error.format("LOT\xe7\xab\x8b\xe3\x81\xa6\xe3\x82\x8b\xe3\x82\xb3\xe3\x83\x9e\xe3\x83\xb3\xe3\x83\x89\xe3\x81\x8c\xe6\x9d\xa5\xe3\x81\xa6\xe3\x81\xbe\xe3\x81\x99\xe3\x80\x82"
                 "\xe3\x82\xaf\xe3\x82\xa8\xe3\x82\xb9\xe3\x83\x88\xe7\x8f\xad\xe3\x81\xab\xe9\x80\xa3\xe7\xb5\xa1\xe3\x82\x92\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x8f\xe3\x81\xa0\xe3\x81\x95\xe3\x81\x84\xe3\x80\x82"
                 "QUEST_ID:%d\n",
                 static_cast<s32>(getQuestTask()->getQuestIdU32()));
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultLotOff(s32 stageNo, s32 lotNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultLotOff")
    return {};
}

bool cQuestTask::cQuestProcess::resultHandItem(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultSetAnnounce(s32 announceType, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultSetAnnounce")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultUpdateAnnounce(s32 type, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultUpdateAnnounce")
    return {};
}

bool cQuestTask::cQuestProcess::resultChangeMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultMyQstFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->onFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultGlobalFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstTalkChg(s32 npcId, s32 msgNo, s32 param03, s32 param04) {
    getQuestTask()->addTalkData(static_cast<u32>(npcId), static_cast<u32>(msgNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstTalkDel(s32 npcId, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->removeTalkData(static_cast<u32>(npcId));
    return true;
}

bool cQuestTask::cQuestProcess::resultStageJump(s32 stageNo, s32 startPos, s32 param03, s32 param04) {
    if (stageNo == 160) {
        sGame::getInstance()->jumpCharEdit(2u, 201u, 0u, 1u);
    } else {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(stageNo, static_cast<u32>(startPos), 0u, false);
        }
    }
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultEventExec(s32 stageNo, s32 eventNo, s32 jumpStageNo, s32 jumpStartPosNo) {
    // Approximate from the ELF
    sEventManager* t0 = sEventManager::getInstance();
    cEventParam* pParam = t0->getEventParam(t0->getEventID(stageNo, eventNo));
    if (pParam != nullptr) {
        if (pParam->mType != 1) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo)) {
                    if (jumpStageNo > 0) {
                        sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
                    } else {
                        sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
                    }
                    getQuestTask()->setPlaysEvent(true);
                }
            }
        } else {
            if (jumpStageNo > 0) {
                sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
            } else {
                sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
            }
            getQuestTask()->setPlaysEvent(true);
        }
    } else {
        if (jumpStageNo > 0) {
            sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
        } else {
            sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
        }
        getQuestTask()->setPlaysEvent(true);
    }
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultCallMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultCallMessage")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultPrt(s32 stageNo, s32 x, s32 y, s32 z) {
    DDON_STUB("cQuestTask::cQuestProcess::resultPrt")
    return {};
}

bool cQuestTask::cQuestProcess::resultQstLayoutFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->onLayoutFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstLayoutFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->offLayoutFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstSceFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstDogmaOrb(s32 orbNum, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultGotoMainPwanEdit(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultAddFsmNpcList(s32 npcId, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    sEventManager::getInstance()->addFsmNpcId(static_cast<u32>(npcId));
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultEndCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->reqCycleContentsPlayEnd();
    if (static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getRno0() != 0) {
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->setRoutineEnd();
    }
    if (static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->getRno0() != 0) {
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->setRoutineEnd();
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultAddCycleTimer(s32 sec, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddMarkerAtItem(s32 stageNo, s32 x, s32 y, s32 z) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddMarkerAtDest(s32 stageNo, s32 x, s32 y, s32 z) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddResultPoint(s32 tableIndex, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pCycleMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pCycleMgr != nullptr) {
        pCycleMgr->addExtraPoint(static_cast<u32>(tableIndex));
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultPushImteToPlBag(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    sItemManager::getInstance()->reqKeyItemGetAnnounce(static_cast<u32>(itemId));
    return true;
}

bool cQuestTask::cQuestProcess::resultStartTimer(s32 timerNo, s32 sec, s32 param03, s32 param04) {
    getQuestTask()->getTaskParam().setTimer(static_cast<u32>(timerNo), sec);
    return true;
}

bool cQuestTask::cQuestProcess::resultSetRandom(s32 randomNo, s32 minValue, s32 maxValue, s32 resultValue) {
    getQuestTask()->getTaskParam().setRandom(static_cast<u32>(randomNo), resultValue);
    return true;
}

bool cQuestTask::cQuestProcess::resultResetRandom(s32 randomNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->getTaskParam().resetRandom(static_cast<u32>(randomNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmRequest(s32 type, s32 bgmId, s32 param03, s32 param04) {
    if (getQuestTask()->getQuestType() != nQuest::QUEST_TYPE_MAIN) {
        if (nQuest::isCycleContents(getQuestTask()->getQuestType())) {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 1);
        } else {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 0);
        }
    } else {
        sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 1);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmStop(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->requestRestoreBgm(sEventManager::getInstance()->mReqEventNo > -1);
    return true;
}

bool cQuestTask::cQuestProcess::resultSetWaypoint(s32 npcId, s32 waypointNo0, s32 waypointNo1, s32 waypointNo2) {
    sQuestManagerExt::getInstance()->setWaypointGoto(static_cast<u32>(npcId), waypointNo0, waypointNo1, waypointNo2);
    return true;
}

bool cQuestTask::cQuestProcess::resultForceTalkQuest(s32 npcId, s32 groupSerial, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultTutorialDialog(s32 guideNo, s32 param02, s32 param03, s32 param04) {
    sTutorialGuide::getInstance()->openGuide(static_cast<u32>(guideNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultAddKeyItemPoint(s32 keyItemIdx, s32 pointNum, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultDontSaveProcess(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultInterruptCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQuestEvaluationPoint(s32 point, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultCheckOrderCondition(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOn")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOff")
    return {};
}

bool cQuestTask::cQuestProcess::resultPlayEndingForFirstSeason(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(151, 0u, 0u, false);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultAddCyclePurpose(s32 announceNo, s32 type, s32 param03, s32 param04) {
    static s32 announceTypeTbl[4] = {
        3,
        -1,
        7,
        5,
    };
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pMgr != nullptr) {
        pMgr->addCyclePurposeNo(static_cast<u32>(announceNo));
        if (type != 1) {
            sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], announceNo, false, 1);
        }
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultRemoveCyclePurpose(s32 announceNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pMgr != nullptr) {
        pMgr->removeCyclePurposeNo(static_cast<u32>(announceNo));
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultUpdateAnnounceDirect(s32 announceNo, s32 type, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultUpdateAnnounceDirect")
    return {};
}

bool cQuestTask::cQuestProcess::resultSetCheckPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultReturnCheckPoint(s32 processNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mProcessNo) == static_cast<unsigned int>(processNo)) {
        mIsReturnCheckPoint = true;
        sQuestManagerExt::getInstance()->requestRestoreBgm(false);
    }
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultCallGeneralAnnounce(s32 type, s32 msgNo, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultCallGeneralAnnounce")
    return {};
}

bool cQuestTask::cQuestProcess::resultTutorialEnemyInvincibleOff(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 3u, false, true, false);
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultSetDiePlayerReturnPos(s32 stageNo, s32 startPos, s32 outSceNo, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultSetDiePlayerReturnPos")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultWorldManageQuestFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultWorldManageQuestFlagOn")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultWorldManageQuestFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultWorldManageQuestFlagOff")
    return {};
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultReturnCheckPointEx(s32 processNo, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultReturnCheckPointEx")
    return {};
}

bool cQuestTask::cQuestProcess::resultResetCheckPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultResetDiePlayerReturnPos(s32 stageNo, s32 startPos, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->resetBarricade(getQuestTask()->getScheduleId());
    return true;
}

bool cQuestTask::cQuestProcess::resultSetBarricade(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultResetBarricade(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultTutorialEnemyInvincibleOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 3u, true, true, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultResetTutorialFlag(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt::getInstance()->csLock();
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sFlag::getInstance()) + 868) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sFlag::getInstance()) + 860) = 0;
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultStartContentsTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqStartQuestTime::DTI);
        if (pReq != nullptr) {
            pReq->setFromClass(static_cast<MtObject*>(this));
        }
        return true;
    } else {
        return true;
    }
}

bool cQuestTask::cQuestProcess::resultMyQstFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->offFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultPlayCameraEvent(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->addFSMCamEvFromName(static_cast<u32>(stageNo), eventNo);
    }
    return false;
}

bool cQuestTask::cQuestProcess::resultEndEndQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->clearEndContents();
    return true;
}

bool cQuestTask::cQuestProcess::resultReturnAnnounce(s32 param01, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->popPurposeForParty();
    return true;
}

bool cQuestTask::cQuestProcess::resultAddEndContentsPurpose(s32 announceNo, s32 type, s32 param03, s32 param04) {
    static s32 announceTypeTbl[4] = {
        3,
        -1,
        7,
        5,
    };
    if (sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS) != nullptr) {
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->addEndContentsPurposeNo(static_cast<u32>(announceNo));
        if (type != 1) {
            sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], announceNo, false, 1);
        }
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultRemoveEndContentsPurpose(s32 announceNo, s32 param02, s32 param03, s32 param04) {
    if (sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS) != nullptr) {
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->removeEndContentsPurposeNo(static_cast<u32>(announceNo));
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultStopCycleTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultRestartCycleTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddAreaPoint(s32 AreaId, s32 AddPoint, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultLayoutFlagRandomOn(s32 FlanNo1, s32 FlanNo2, s32 FlanNo3, s32 ResultNo) {
    getQuestTask()->onLayoutFlag(static_cast<u32>(ResultNo));
    return false;
}

bool cQuestTask::cQuestProcess::resultSetDeliverInfo(s32 stageNo, s32 npcId, s32 groupSerial, s32 param04) {
    if (mpDeliverTargetInfo != nullptr) {
        delete mpDeliverTargetInfo;
        mpDeliverTargetInfo = nullptr;
    }
    mpDeliverTargetInfo = new (16u) nQuest::cDeliverTargetInfo(static_cast<u32>(stageNo), static_cast<u32>(npcId), static_cast<u32>(groupSerial));
    return true;
}

bool cQuestTask::cQuestProcess::resultSetDeliverInfoQuest(s32 stageNo, s32 groupNo, s32 setNo, s32 groupSerial) {
    if (mpDeliverTargetInfo != nullptr) {
        delete mpDeliverTargetInfo;
        mpDeliverTargetInfo = nullptr;
    }
    mpDeliverTargetInfo = new (16u) nQuest::cDeliverTargetInfo(static_cast<u32>(stageNo), static_cast<u32>(groupNo), static_cast<u32>(setNo), static_cast<u32>(groupSerial));
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmRequestFix(s32 type, s32 bgmId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->requestOverWriteBgmFix(type, bgmId);
    return false;
}

bool cQuestTask::cQuestProcess::resultEventExecCont(s32 stageNo, s32 eventNo, s32 jumpStageNo, s32 jumpStartPosNo) {
    sEventManager::getInstance()->mIsContinuation = true;
    resultEventExec(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
    return false;
}

bool cQuestTask::cQuestProcess::resultPlPadOff(s32 param01, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        cpKeyCommand* pKeyCommand = static_cast<cpKeyCommand*>(pPl->mComponentMgr.getRootComponent()->find(cpKeyCommand::DTI, true, true));
        if (pKeyCommand != nullptr) {
            pKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_SYS);
        }
        sFlag::getInstance()->setFlag(4u, 11u, true, true, false);
        return false;
    } else {
        sFlag::getInstance()->setFlag(4u, 11u, true, true, false);
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultPlPadOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        cpKeyCommand* pKeyCommand = static_cast<cpKeyCommand*>(pPl->mComponentMgr.getRootComponent()->find(cpKeyCommand::DTI, true, true));
        if (pKeyCommand != nullptr) {
            pKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_SYS);
        }
        sFlag::getInstance()->setFlag(4u, 11u, false, true, false);
        return false;
    } else {
        sFlag::getInstance()->setFlag(4u, 11u, false, true, false);
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultEnableGetSetQuestList(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->forceGetSetQuestList();
    return false;
}

bool cQuestTask::cQuestProcess::resultStartMissionAnnounce(s32 param01, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cQuestTask* t1 = getQuestTask();
    t0->callQuestAnnounce(t1, 6, t1->getPurposeForParty(), false, 1);
    return true;
}

bool cQuestTask::cQuestProcess::resultStageAnnounce(s32 type, s32 num, s32 param03, s32 param04) {
    static s32 announceTypeTbl[2] = {
        9,
        10,
    };
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cQuestTask* t1 = getQuestTask();
    int t2 = announceTypeTbl[type];
    t0->callQuestAnnounce(t1, t2, t1->getPurposeForParty(), false, num);
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultReleaseAnnounce(s32 id, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultReleaseAnnounce")
    return {};
}

bool cQuestTask::cQuestProcess::resultButtonGuideFlagOn(s32 buttonGuideNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    switch (static_cast<unsigned int>(buttonGuideNo)) {
        case 0:
        {
            sFlag::getInstance()->setFlag(4u, 15u, true, true, false);
            return true;
        }
        case 1:
        {
            sFlag::getInstance()->setFlag(4u, 16u, true, true, false);
            return true;
        }
        case 2:
        {
            sFlag::getInstance()->setFlag(4u, 17u, true, true, false);
            return true;
        }
        case 3:
        {
            sFlag::getInstance()->setFlag(4u, 18u, true, true, false);
            return true;
        }
        default:
        {
            return true;
        }
    }
}

bool cQuestTask::cQuestProcess::resultButtonGuideFlagOff(s32 buttonGuideNo, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    switch (static_cast<unsigned int>(buttonGuideNo)) {
        case 0:
        {
            sFlag::getInstance()->setFlag(4u, 15u, false, true, false);
            return true;
        }
        case 1:
        {
            sFlag::getInstance()->setFlag(4u, 16u, false, true, false);
            return true;
        }
        case 2:
        {
            sFlag::getInstance()->setFlag(4u, 17u, false, true, false);
            return true;
        }
        case 3:
        {
            sFlag::getInstance()->setFlag(4u, 18u, false, true, false);
            return true;
        }
        default:
        {
            return true;
        }
    }
}

bool cQuestTask::cQuestProcess::resultAreaJumpFadeContinue(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 19u, true, true, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultExeEventAfterStageJump(s32 stageNo, s32 eventNo, s32 startPos, s32 param04) {
    sEventManager::getInstance()->requestEventJumpStage(stageNo, eventNo, startPos);
    getQuestTask()->setPlaysEvent(true);
    return true;
}

bool cQuestTask::cQuestProcess::resultExeEventAfterStageJumpContinue(s32 stageNo, s32 eventNo, s32 startPos, s32 param04) {
    sEventManager::getInstance()->mIsContinuation = true;
    sEventManager::getInstance()->requestEventJumpStage(stageNo, eventNo, startPos);
    getQuestTask()->setPlaysEvent(true);
    return true;
}

bool cQuestTask::cQuestProcess::resultPlayMessage(s32 groupNo, s32 waitTime, s32 param03, s32 param04) {
    // Approximate from the ELF
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cTalkMsgData* pMsgData = t0->getQuestMessageData(getQuestTask()->getQuestId());
    if (pMsgData != nullptr) {
        sTalkManager* t1 = sTalkManager::getInstance();
        u32 t2 = getQuestTask()->getQuestIdU32();
        u32 t3 = pMsgData->getDispTime();
        t1->callQuestEventMsg(1u, t2, static_cast<u32>(groupNo), static_cast<float>(t3), static_cast<float>(waitTime));
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultStopMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    sTalkManager::getInstance()->stopQuestEventMsg();
    return true;
}

bool cQuestTask::cQuestProcess::resultDecideDivideArea(s32 stageNo, s32 startPosNo, s32 param03, s32 param04) {
    cQuestPhaseState::setWarpPlayerStageNoStartPos(sQuestManagerExt::getInstance()->getQuestPhaseMgr()->getQuestPhaseState(), static_cast<u32>(stageNo), static_cast<u32>(startPosNo));
    return false;
}

bool cQuestTask::cQuestProcess::resultShiftPhase(s32 phaseId, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultReleaseMyRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqMyRoomRelease();
    return true;
}

bool cQuestTask::cQuestProcess::resultDivideSuccess(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultDivideFailed(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultSetProgressBonus(s32 rewardRank, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultSetProgressBonus")
    return {};
}

bool cQuestTask::cQuestProcess::resultRefreshOmKeyDisp(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultSwitchPawnQuestTalk(s32 type, s32 param02, s32 param03, s32 param04) {
    // Approximate from the ELF
    static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->switchTalk(static_cast<signed char>(type));
    return false;
}

bool cQuestTask::cQuestProcess::resultLinkageEnemyFlagOn(s32 stageNo, s32 groupNo, s32 setNo, s32 flagId) {
    return false;
}

bool cQuestTask::cQuestProcess::resultLinkageEnemyFlagOff(s32 stageNo, s32 groupNo, s32 setNo, s32 flagId) {
    return false;
}

inline cQuestTask::cQuestProcess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cQuestProcess::MyDTI cQuestTask::cQuestProcess::DTI("cQuestTask::cQuestProcess", &::MtObject::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* cQuestTask::cQuestProcess::MyDTI::newInstance() const {
    DDON_STUB("cQuestTask::cQuestProcess::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cQuestPersonalData::cQuestFlag>::~MtTypedArray();

template MtTypedArray<cQuestPersonalData::cQuestPurpose>::~MtTypedArray();

template MtTypedArray<cQuestTask::cDeliveryItemInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cEnemyGroupInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLayoutFlagInfo::cSetInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLayoutFlagInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLeaderQuestProgress>::~MtTypedArray();

template MtTypedArray<cQuestTask::cQuestOmTargetData>::~MtTypedArray();

template MtTypedArray<cQuestTask::cQuestProcess>::~MtTypedArray();

template MtTypedArray<nQuest::QuestCommandList>::~MtTypedArray();

template MtTypedArray<nQuest::TargetEnemyInfoArray>::~MtTypedArray();

template MtTypedArray<nQuest::cTalkData>::~MtTypedArray();

