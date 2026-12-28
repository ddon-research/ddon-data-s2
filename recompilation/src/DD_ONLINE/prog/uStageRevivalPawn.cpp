// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uStageRevivalPawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpMotionSe.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUIMessage.h"
#include "rStageInfo.h"
#include "res_ptr.h"
#include "../../XFramework/sArea.h"
#include "sChat.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUISystemMsg.h"
#include "uHuman.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uStageRevivalPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageRevivalPawn::MyDTI uStageRevivalPawn::DTI("uStageRevivalPawn", &::cUnit::DTI, 336ul, 0u, 0u);

MtObject* uStageRevivalPawn::MyDTI::newInstance() const {
    return new (16u) uStageRevivalPawn;
}

void* uStageRevivalPawn::operator new(size_t sz, u32 align) {
    return uStageRevivalPawn::getAllocator()->memAlloc(sz, align, uStageRevivalPawn::DTI.getID());
}

uStageRevivalPawn::uStageRevivalPawn() {
    mRno0 = 0;
    mRno1 = 0;
    mIndex = 0;
    mLostPawnNum = 0;
    mReqRevivalNpcId.NpcId = 0xFFFFFFFF;
    mRevivingNpcId.NpcId = 0xFFFFFFFF;
    mMesTimer = 0.0f;
    mWaitTimer = 0.0f;
    mIsMyPawnInfo = false;
    mNoLostPawn = false;
    mIsBattlePawn = false;
    mIsEnemyLifeArea = false;
    mIsThinkBattle = false;
    mIsLostPawnInfo = false;
    mRevivalNpcId.NpcId = 0xFFFFFFFF;
    mpGUISystemMsg = nullptr;
    mpCtrlNpc = nullptr;
    mpRevHandle[10] = nullptr;
    mpRevHandle[9] = nullptr;
    mpRevHandle[8] = nullptr;
    mpRevHandle[7] = nullptr;
    mpRevHandle[6] = nullptr;
    mpRevHandle[5] = nullptr;
    mpRevHandle[4] = nullptr;
    mpRevHandle[3] = nullptr;
    mpRevHandle[2] = nullptr;
    mpRevHandle[1] = nullptr;
    mpRevHandle[0] = nullptr;
    mpHandle = nullptr;
}

uStageRevivalPawn::~uStageRevivalPawn() {
}

void uStageRevivalPawn::setup() {
    this->cUnit::setup();
    mRno0 = 0;
    mRno1 = 0;
    mKillNpc[10] = 0;
    mKillNpc[8] = 0;
    mKillNpc[9] = 0;
    mKillNpc[4] = 0;
    mKillNpc[5] = 0;
    mKillNpc[6] = 0;
    mKillNpc[7] = 0;
    mLostPawnNum = 0;
    mKillNpc[0] = 0;
    mKillNpc[1] = 0;
    mKillNpc[2] = 0;
    mKillNpc[3] = 0;
    mMyPawnID[9] = 0;
    mMyPawnID[7] = 0;
    mMyPawnID[8] = 0;
    mMyPawnID[5] = 0;
    mMyPawnID[6] = 0;
    mMyPawnID[3] = 0;
    mMyPawnID[4] = 0;
    mMyPawnID[1] = 0;
    mMyPawnID[2] = 0;
    mPawnID[10] = 0;
    mMyPawnID[0] = 0;
    mPawnID[8] = 0;
    mPawnID[9] = 0;
    mPawnID[6] = 0;
    mPawnID[7] = 0;
    mPawnID[4] = 0;
    mPawnID[5] = 0;
    mPawnID[2] = 0;
    mPawnID[3] = 0;
    mPawnID[0] = 0;
    mPawnID[1] = 0;
    mNoLostPawn = false;
    mIsRevive[8] = false;
    mIsRevive[9] = false;
    mIsRevive[10] = false;
    mIsBattlePawn = false;
    mIsEnemyLifeArea = false;
    mIsThinkBattle = false;
    mIsLostPawnInfo = false;
    mIsMyPawnInfo = false;
    mIsRevive[0] = false;
    mIsRevive[1] = false;
    mIsRevive[2] = false;
    mIsRevive[3] = false;
    mIsRevive[4] = false;
    mIsRevive[5] = false;
    mIsRevive[6] = false;
    mIsRevive[7] = false;
    mReqRevivalNpcId.NpcId = 0xFFFFFFFF;
    mRevivingNpcId.NpcId = 0xFFFFFFFF;
    mRevivalNpcId.NpcId = 0xFFFFFFFF;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLostPawnList();
}

void uStageRevivalPawn::move() {
    if (mRno0 == 0) {
        unsigned int i0_9 = 9000;
        sControlManager* v1_0;
        unsigned int i1_3;
        MtObject* v2_10;
        sControlManager* v4_0;
        for (;;) {
            if (sControlManager::getInstance()->mRefArray.mLength == 0) {
                return;
            } else {
                v1_0 = sControlManager::getInstance();
                i1_3 = 0;
                for (;;) {
                    v2_10 = v1_0->mRefArray.mpArray[static_cast<int>(i1_3)];
                    if (v2_10 == nullptr) {
                        v4_0 = v1_0;
                    } else {
                        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(v2_10);
                        if (pCtrlNpc->mCtrlType != 16) {
                            v4_0 = v1_0;
                        } else {
                            if (i0_9 == static_cast<unsigned int>(static_cast<uControl*>(v2_10)->getNpcId())) {
                                break;
                            }
                            v4_0 = sControlManager::getInstance();
                        }
                    }
                    if ((i1_3 + 1u) >= v4_0->mRefArray.mLength) {
                        return;
                    } else {
                        v1_0 = v4_0;
                        i1_3 += 1u;
                    }
                }
                uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(v2_10);
                pCtrlNpc->mIsForceDispOff = true;
                if ((i0_9 + 1u) <= 9010u) {
                    i0_9 += 1u;
                } else {
                    break;
                }
            }
        }
        mRno0 = 1;
    }
    if (!mNoLostPawn) {
        if (mIsMyPawnInfo) {
            if (mIsLostPawnInfo) {
                watchLostPawnNpc();
                moveRevivalLostPawn();
                if (mpGUISystemMsg != nullptr) {
                    mMesTimer = mMesTimer - sMain::getInstance()->mDeltaTime;
                    if (0.0f > mMesTimer) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                    }
                }
            } else {
                getLostPawnInfo();
            }
            return;
        } else {
            cNetGameServer* v6_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            if (v6_0->mStatus[61] != sNetworkExt::NET_STAT_REQ) {
                if (v6_0->mStatus[61] == sNetworkExt::NET_STAT_ERROR) {
                    mLostPawnNum = 0;
                    mNoLostPawn = true;
                    return;
                } else {
                    if (v6_0->mMyPawnList.mLength != 0) {
                        MtObject* * v6_1 = v6_0->mMyPawnList.mpArray;
                        for (unsigned int i6_2 = 0;;) {
                            mMyPawnID[(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[static_cast<int>(i6_2)]) + 12)) - 1u] = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[static_cast<int>(i6_2)]) + 8);
                            if ((i6_2 + 1u) < v6_0->mMyPawnList.mLength) {
                                i6_2 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            } else {
                return;
            }
        }
    } else {
        return;
    }
    mIsMyPawnInfo = true;
}

void uStageRevivalPawn::getLostPawnInfo() {
    cNetGameServer* pServer = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    const sNetworkExt::NET_STAT status = pServer->mStatus[76];
    if (status == static_cast<sNetworkExt::NET_STAT>(1)) {
        return;
    }
    if (status == static_cast<sNetworkExt::NET_STAT>(4)) {
        mLostPawnNum = 0u;
        mNoLostPawn = true;
        return;
    }
    
    mLostPawnNum = pServer->mLostPawnList.length();
    if (mLostPawnNum == 0u) {
        mNoLostPawn = true;
        return;
    }
    if (mLostPawnNum >= 10u) {
        mLostPawnNum = 10u;
    }
    for (u32 i = 0u; i < mLostPawnNum; ++i) {
        mPawnID[i] = static_cast<cPawnListParam*>(pServer->mLostPawnList.mpArray[static_cast<s32>(i)])->m_nPawnId;
        for (u32 j = 0u; j < sControlManager::getInstance()->getUnitNum(); ++j) {
            uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(j);
            if (pCtrl != nullptr && pCtrl->isNpc() && pCtrl->getNpcId() == static_cast<s32>(i + 9000u)) {
                static_cast<uControlNpc*>(pCtrl)->setForceDispOff(false);
                break;
            }
        }
    }
    for (u32 j = 0u; j < sControlManager::getInstance()->getUnitNum(); ++j) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(j);
        if (pCtrl != nullptr && pCtrl->isNpc() && pCtrl->getNpcId() == 9010) {
            static_cast<uControlNpc*>(pCtrl)->setForceDispOff(false);
            break;
        }
    }
    mIsLostPawnInfo = true;
    if (mpHandle == nullptr) {
        rEffectProvider* pEpv = static_cast<aStage*>(sArea::getInstance()->getArea(2u))->getStageInfo()->getEpv();
        if (pEpv != nullptr) {
            sEffectExt::EfcParam efcParam;
            mpHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 3, 0, efcParam, nullptr);
        }
    }
}

__attribute__((weak)) void uStageRevivalPawn::watchLostPawnNpc() {
    DDON_STUB("uStageRevivalPawn::watchLostPawnNpc")
    /* stub */
}

void uStageRevivalPawn::moveRevivalLostPawn() {
    switch (mRno1) {
        case 0:
        {
            u32 t0 = mReqRevivalNpcId.NpcId;
            if (t0 != 0xFFFFFFFFu) {
                mRevivingNpcId.NpcId = t0;
                mReqRevivalNpcId.NpcId = 0xFFFFFFFF;
                mIndex = t0 - 9000u;
                if (t0 == mRevivalNpcId.NpcId) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->lostPawnRevive(mPawnID[t0 - 9000u]);
                    mRno1 = 1;
                } else {
                    mRno1 = 2;
                }
            }
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[77] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[77] == sNetworkExt::NET_STAT_SUCCESS) {
                    mRno1 = 2;
                } else {
                    mRno1 = 3;
                }
            }
            break;
        }
        case 2:
        {
            if (mKillNpc[mIndex] == 0) {
                mWaitTimer = 0.0f;
                if (mIndex == 10) {
                    mKillNpc[mIndex] = 3;
                } else {
                    mKillNpc[mIndex] = 1;
                }
            }
            mIsRevive[mIndex] = true;
            mRevivingNpcId.NpcId = 0xFFFFFFFF;
            mRno1 = 0;
            break;
        }
        case 3:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                mRno1 = 0;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uStageRevivalPawn::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpHandle, 2u);
        mpHandle = nullptr;
    }
    for (u32 i = 0; i != 11; i = i + 1u) {
        if (mpRevHandle[i] != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpRevHandle[i], 2u);
            mpRevHandle[i] = nullptr;
        }
    }
    cNetGameServer* v3_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v3_8->mLostPawnList.mLength != 0) {
        u32 v3_0 = v3_8->mLostPawnList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (v3_8->mLostPawnList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete v3_8->mLostPawnList.mpArray[i3_3];
                v4_0 = v3_8->mLostPawnList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v3_8->mLostPawnList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v3_8->mLostPawnList.mpArray));
    }
    v3_8->mLostPawnList.mpArray = nullptr;
    v3_8->mLostPawnList.mBufsiz = 0;
    v3_8->mLostPawnList.mLength = 0;
}

void uStageRevivalPawn::updatePtr() {
    u32 i = 0;
    sEffect* v0_5 = sEffect::getInstance();
    sEffect* v2_5;
    for (;;) {
        if (mpRevHandle[i] != nullptr) {
            if (static_cast<sEffectExt*>(v0_5)->isInvalidHandle(mpRevHandle[i])) {
                mpRevHandle[i]->mpOwner = nullptr;
                mpRevHandle[i] = nullptr;
            }
        }
        v2_5 = sEffect::getInstance();
        if ((i + 1u) != 11) {
            i = i + 1u;
            v0_5 = v2_5;
        } else {
            break;
        }
    }
    if (mpHandle != nullptr) {
        if (static_cast<sEffectExt*>(v2_5)->isInvalidHandle(mpHandle)) {
            mpHandle->mpOwner = nullptr;
            mpHandle = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
}

void uStageRevivalPawn::createProperty(MtPropertyList& s) {
}

bool uStageRevivalPawn::isReviveFinish() {
    if (mRno1 == 0) {
        if (mKillNpc[mIndex] != 0) {
            if (mKillNpc[mIndex] != 7) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

const MtDTI& uStageRevivalPawn::getDTI() const {
    return uStageRevivalPawn::DTI;
}

