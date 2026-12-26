// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "cActList.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContext.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetBase.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cRemoteProcedure.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpLayout.h"
#include "cpRootComponent.h"
#include "cpTransparencyCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sWorldOffset.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uControl::getDTI() const {
    return uControl::DTI;
}

uControl::uControl() {
    mpNetRpc = nullptr;
    mpModel = nullptr;
    mpContext = nullptr;
    mpContextInst = nullptr;
    mIsCommunicate = true;
    mIsUpdateAction = false;
    mSendActIntervalTimer = 0.0f;
    mIsSaveSendAct = false;
    mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_NOTHING;
    mBossCondSendInterval = 0.0f;
    mBattleBgmReqNo = static_cast<u32>(-1);
    mIsAdvantageBgm = false;
    mIsBloodEnemy = false;
    mNamedParamsId = 0u;
    mIsArcLoadEnd = false;
    mIsArcLoadRequest = false;
    mSetPos.x = 0.0f;
    mSetPos.y = 0.0f;
    mSetPos.z = 0.0f;
    mSetDir = 0.0f;
    mCorePointSendInterval = 0.0f;
    mUnitMove = true;
    mUnitDraw = true;
    mLoadPriority = 0u;
    mPriorityNo = static_cast<u32>(-1);
    mIsFadeOut = false;
    mFadeTimer = 0.0f;
    mIsSelfDeleteContextInst = false;
    mAfterEnemyGroupNum = 0u;
    memset(mAfterEnemyStatusGroup, 0, sizeof(mAfterEnemyStatusGroup));
    memset(mAfterEnemyStatusSubGroup, 0, sizeof(mAfterEnemyStatusSubGroup));
    mAfterEnemyBitCtrlCollision = 0u;
    mAfterEnemyCtrlRegionSelectNo = 0u;
    mAfterEnemyBitCtrlParts = 0u;
    mAfterEnemyBitCtrlWorkRate = 0u;
    mAfterEnemyBitCtrlScale = 0u;
    mAfterEnemyBitCtrlMontage = 0u;
    mAfterEnemyBitCtrlSyncBit = 0u;
    mDisableDispTimer = 0.0f;
    mForceDispTimer = 0.0f;
}

uControl::~uControl() {
    if (mpModel != nullptr) {
        mpModel->kill();
        mpModel = nullptr;
    }
    if (mpContext == nullptr) {
        return;
    }
    delete mpContext;
    mpContext = nullptr;
}

void uControl::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "RPC", reinterpret_cast<MtObject* *>(&mpNetRpc), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "管理モデル", reinterpret_cast<MtObject* *>(&mpModel), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "キャラ情報コンテキスト", reinterpret_cast<MtObject* *>(&mpContext), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "インスタンス情報コンテキスト", reinterpret_cast<MtObject* *>(&mpContextInst), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "uControl::isMaster", reinterpret_cast<MT_MFUNC>(&::uControl::isMaster), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "通信するか？", &mIsCommunicate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUpdateAction", &mIsUpdateAction, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSaveSendAct", &mIsSaveSendAct, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSendActIntervalTimer", &mSendActIntervalTimer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcePeriodic", reinterpret_cast<s32*>(&mForcePeriodic), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBossCondSendInterval", &mBossCondSendInterval, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "座標", reinterpret_cast<MT_MFUNC>(&::uControl::getNetPos), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "レイアウト情報", static_cast<MtObject*>(&mLayout), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorePointSendInterval", &mCorePointSendInterval, 0u, 0u);
}

__attribute__((weak)) uControl* uControl::createControl(u8 ctrlType, u32 gitk, u32 uniqId) {
    DDON_STUB("uControl::createControl")
    return nullptr;
}

void uControl::sendMasterParam() {
    if (!mIsCommunicate) {
        return;
    }
    if (!cContextInterface::getMasterChangeFlag(mContextInterface.mpContextInstance)) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (cContextInterface::getMasterChangeFlag(mContextInterface.mpContextInstance)) {
            sGame* t0 = sGame::getInstance();
            if (t0->isMySelfPartyMemberIndex(cContextInterface::getMasterIndex(mContextInterface.mpContextInstance))) {
                mpNetRpc->sendNetAction(nNetMsgData::nCtrl::NET_MSG_ID_MASTER_PARAM, nNetMsg::MSG_PRIO_MAX, nNetMsg::MSG_ADR_OTHER, 0u);
            }
        } else {
            if (getObjModel() != nullptr) {
                if (getObjModel()->isMaster()) {
                    mpNetRpc->sendNetAction(nNetMsgData::nCtrl::NET_MSG_ID_MASTER_PARAM, nNetMsg::MSG_PRIO_MAX, nNetMsg::MSG_ADR_OTHER, 0u);
                }
            }
        }
    }
}

bool uControl::initialize(u32 gitk, u32 uniqId) {
    mpNetRpc = nNetBase::cNetBase::createNetRpc(0x30u);
    if (mpNetRpc == nullptr) {
        return false;
    }
    mpNetRpc->setOwner(this);
    
    cContextInterface& context = mContextInterface;
    u32 rpcID = cContextInterface::getRPCID(context.mpContextInstance);
    rpcID = rpcID != 0u ? rpcID : uniqId + 0xbb8u;
    if (sRemoteProcedure::getInstance()->getObject(rpcID) != nullptr) {
        return false;
    }
    
    *reinterpret_cast<RPC_ID*>(reinterpret_cast<char*>(mpNetRpc) + 0x64) = rpcID;
    mpNetRpc->cRemoteProcedure::setup(rpcID, MtString());
    
    mpContext = static_cast<cContextCharacter*>(sContextManager::getInstance()->createContext(0u));
    if (mpContext == nullptr) {
        return false;
    }
    context.mpContextCharacter = mpContext;
    return true;
}

void uControl::setup() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    callbackChangeVisibleTrueToFalse();
}

void uControl::move() {
    // Approximate from the ELF
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            if (cContextInterface::getMasterChangeFlag(mContextInterface.mpContextInstance)) {
                bool t0 = mpModel->isMaster();
                sGame* t1 = sGame::getInstance();
                bool t2 = t1->isMySelfPartyMemberIndex(cContextInterface::getMasterIndex(mContextInterface.mpContextInstance));
                if (t0) {
                    if (!t2) {
                        mpModel->setMaster(false);
                    }
                } else {
                    if (t2) {
                        mpModel->setMaster(true);
                        mIsSaveSendAct = false;
                        mSendActIntervalTimer = 0.0f;
                        mBossCondSendInterval = 0.0f;
                    }
                }
            }
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEventPlay()) {
                uDDOModel* v1_0 = mpModel;
                unsigned int v1_1;
                if (mUnitMove) {
                    v1_1 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_0) + 16)) | 1024u;
                } else {
                    v1_1 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_0) + 16)) & 0xFFFFFBFFu;
                }
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_0) + 16) = v1_1;
                uDDOModel* v2_0 = mpModel;
                u32 v2_1;
                if (mUnitDraw) {
                    v2_1 = v2_0->mDDOModelFlag | 1u;
                } else {
                    v2_1 = v2_0->mDDOModelFlag & 0xFFFFFFFEu;
                }
                v2_0->mDDOModelFlag = v2_1;
            }
        } else {
            mpModel = nullptr;
        }
    }
    mIsArcLoadEnd = false;
    if (mIsArcLoadRequest) {
        if (mArcLoadMgr.moveArcTag()) {
            mIsArcLoadEnd = true;
        }
    }
    if (mDisableDispTimer > 0.0f) {
        mDisableDispTimer = mDisableDispTimer - sMain::getInstance()->mDeltaTime;
    }
    if (mForceDispTimer > 0.0f) {
        mForceDispTimer = mForceDispTimer - sMain::getInstance()->mDeltaTime;
    }
}

void uControl::moveAfter() {
    if (!mIsCommunicate) {
        return;
    }
    sendNetMessage();
}

void uControl::sync() {
}

void uControl::kill() {
    uDDOModel* t1 = mpModel;
    if (t1 != nullptr) {
        if (t1->isEnable()) {
            t1->kill();
            t1 = mpModel;
        }
        t1->mpCtrl = nullptr;
        t1->mContextInterface.mpContextInstance = t1->getContextInst();
        t1->mContextInterface.mpContextCharacter = t1->getContext();
    }
    mpModel = nullptr;
    
    u32 t2 = *reinterpret_cast<u32*>(reinterpret_cast<char*>(this) + 0x10);
    if ((t2 & (UATTR_FIX << 10)) == 0 && ((t2 & 7u) - 1u) <= 1u) {
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(this) + 0x10) = (t2 & ~7u) | BEFLAG_PRE_DELETE;
    }
    
    cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).returnTicket();
    *reinterpret_cast<s32*>(reinterpret_cast<char*>(&cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance)) + 0xc) = 0;
    cContextInterface::setPlayerLoadStatus(mContextInterface.mpContextInstance, 0);
    
    if (mpContext != nullptr) {
        delete mpContext;
        mpContext = nullptr;
    }
    if (mIsSelfDeleteContextInst) {
        sContextManager::getInstance()->removeContext(static_cast<cContext*>(static_cast<void*>(mpContextInst)));
        if (mpContextInst != nullptr) {
            delete static_cast<cContext*>(static_cast<void*>(mpContextInst));
            mpContextInst = nullptr;
        }
    }
    
    mArcLoadMgr.releaseArc();
    mIsArcLoadEnd = false;
    mIsArcLoadRequest = false;
    
    if (mpNetRpc != nullptr) {
        delete mpNetRpc;
        mpNetRpc = nullptr;
    }
}

void uControl::updatePtr() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void uControl::connectModel(uDDOModel* pModel) {
    // Approximate from the ELF
    if (pModel != nullptr) {
        for (;;) {
            if (!pModel->isEnable()) {
                break;
            } else {
                uDDOModel* t0 = mpModel;
                if (t0 != nullptr) {
                    if (!t0->isEnable()) {
                        mpModel = pModel;
                        pModel->mpCtrl = this;
                        pModel->mContextInterface.mpContextInstance = pModel->getContextInst();
                        pModel->mContextInterface.mpContextCharacter = pModel->getContext();
                        break;
                    } else {
                        t0->mpCtrl = nullptr;
                        t0->mContextInterface.mpContextInstance = t0->getContextInst();
                        t0->mContextInterface.mpContextCharacter = t0->getContext();
                        mpModel = nullptr;
                    }
                } else {
                    mpModel = pModel;
                    pModel->mpCtrl = this;
                    pModel->mContextInterface.mpContextInstance = pModel->getContextInst();
                    pModel->mContextInterface.mpContextCharacter = pModel->getContext();
                    break;
                }
            }
        }
    }
}

void uControl::disconnectModel(bool IsKillModel) {
    uDDOModel* t0 = mpModel;
    if (t0 != nullptr) {
        if (t0->isEnable()) {
            if (!!IsKillModel) {
                t0->kill();
                uDDOModel* t1 = mpModel;
                t1->mpCtrl = nullptr;
                t1->mContextInterface.mpContextInstance = t1->getContextInst();
                t1->mContextInterface.mpContextCharacter = t1->getContext();
            } else {
                t0->mpCtrl = nullptr;
                t0->mContextInterface.mpContextInstance = t0->getContextInst();
                t0->mContextInterface.mpContextCharacter = t0->getContext();
            }
        } else {
            t0->mpCtrl = nullptr;
            t0->mContextInterface.mpContextInstance = t0->getContextInst();
            t0->mContextInterface.mpContextCharacter = t0->getContext();
        }
    }
    mpModel = nullptr;
}

bool uControl::isMaster() {
    // Approximate from the ELF
    if (cContextInterface::getMasterChangeFlag(mContextInterface.mpContextInstance)) {
        sGame* t0 = sGame::getInstance();
        if (!t0->isMySelfPartyMemberIndex(cContextInterface::getMasterIndex(mContextInterface.mpContextInstance))) {
            return false;
        } else {
            return true;
        }
    } else {
        if (getObjModel() != nullptr) {
            return getObjModel()->isMaster();
        } else {
            return false;
        }
    }
}

void uControl::resetContextInterface() {
    mContextInterface.mpContextCharacter = nullptr;
    mContextInterface.mpContextInstance = nullptr;
}

void uControl::releaseContextInst() {
    mpContextInst = nullptr;
    mContextInterface.mpContextInstance = nullptr;
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        mpModel->mContextInterface.mpContextInstance = nullptr;
    }
}

void uControl::updateBossCondSendInterval() {
    mBossCondSendInterval = 90.0f;
}

__attribute__((weak)) void uControl::sendNetMessage() {
    DDON_STUB("uControl::sendNetMessage")
    /* stub */
}

s32 uControl::getNpcId() {
    return mNpcId;
}

MtVector3 uControl::getNetPos() {
    return cContextInterface::getNetPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uControl::setNetPos(MtVector3& Pos) {
    cContextInterface::setNetPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, Pos);
}

f32 uControl::getNetDir() {
    return cContextInterface::getNetDir(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uControl::setNetDir(f32 Dir) {
    cContextInterface::setNetDir(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, Dir);
}

MtVector3 uControl::getSetPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mSetPos);
}

void uControl::setSetPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mSetPos = frame56;
}

bool uControl::fadeUnit() {
    if (mpModel != nullptr) {
        if (1.1920929e-7f > mpModel->mTransparency) {
            mIsFadeOut = false;
            return true;
        } else {
            cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true);
            if (t0 != nullptr) {
                mFadeTimer = mFadeTimer - sMain::getInstance()->mDeltaTime;
                if (0.0f > mFadeTimer) {
                    mIsFadeOut = false;
                    mFadeTimer = 0.0f;
                    return true;
                } else {
                    cpTransparencyCtrl* pTransCtrl = static_cast<cpTransparencyCtrl*>(t0);
                    if (!pTransCtrl->mIsActive) {
                        pTransCtrl->startChangeTrp(0.0f, 30.0f);
                    }
                    return false;
                }
            } else {
                mIsFadeOut = false;
                return true;
            }
        }
    } else {
        mIsFadeOut = false;
        return true;
    }
}

void uControl::setFadeOut() {
    mFadeTimer = 30.0f;
    mIsFadeOut = true;
}

void uControl::updateArcLoad() {
    mIsArcLoadEnd = false;
    if (!mIsArcLoadRequest) {
        return;
    }
    if (!mArcLoadMgr.moveArcTag()) {
        return;
    }
    mIsArcLoadEnd = true;
}

bool uControl::startArcLoad(u32 AddTag) {
    mArcLoadMgr.setupArcLoad();
    mArcLoadMgr.setArcTagEx(AddTag);
    mArcLoadMgr.startArcLoad();
    mIsArcLoadRequest = true;
    return true;
}

void uControl::setupArcLoad() {
    mArcLoadMgr.setupArcLoad();
}

bool uControl::startArcLoad() {
    mArcLoadMgr.startArcLoad();
    mIsArcLoadRequest = true;
    return true;
}

void uControl::addArcTag(u32 AddTag) {
    mArcLoadMgr.setArcTagEx(AddTag);
}

bool uControl::isArcLoadFinish() {
    return mIsArcLoadEnd;
}

void uControl::releaseArchive() {
    mArcLoadMgr.releaseArc();
    mIsArcLoadEnd = false;
    mIsArcLoadRequest = false;
}

inline uControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uControl::MyDTI uControl::DTI("uControl", &::cUnit::DTI, 648ul, 0u, 0u);

MtObject* uControl::MyDTI::newInstance() const {
    return new (16u) uControl;
}

