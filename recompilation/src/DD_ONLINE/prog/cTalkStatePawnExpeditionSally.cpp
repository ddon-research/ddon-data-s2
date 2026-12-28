// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePawnExpeditionSally.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cComponentManager.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sClanKyoten.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sTalkManager.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIPawnExpedition.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePawnExpeditionSally::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawnExpeditionSally::MyDTI cTalkStatePawnExpeditionSally::DTI("cTalkStatePawnExpeditionSally", &::cTalkState::DTI, 56ul, 0u, 0u);

MtObject* cTalkStatePawnExpeditionSally::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawnExpeditionSally;
}

void* cTalkStatePawnExpeditionSally::operator new(size_t sz, u32 align) {
    return cTalkStatePawnExpeditionSally::getAllocator()->memAlloc(sz, align, cTalkStatePawnExpeditionSally::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawnExpeditionSally::getState() const {
    return nTalk::TALK_STATE_PAWN_EXPEDITION_SALLY;
}

void cTalkStatePawnExpeditionSally::initialize() {
    this->cTalkState::initialize();
}

void cTalkStatePawnExpeditionSally::finalize() {
    this->cTalkState::finalize();
}

void cTalkStatePawnExpeditionSally::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            routineCreate();
            break;
        }
        case 1:
        {
            routineCheck();
            break;
        }
        case 2:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                mpGUIPawnExpedition = static_cast<uGUIPawnExpedition*>(sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIPawnExpedition::DTI)));
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
            }
            break;
        }
        case 3:
        {
            routineSally();
            break;
        }
        case 4:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                cpActionRequest* t1 = mpActionRequest;
                if (t1 != nullptr) {
                    t1->mRequestActionReq = 376;
                    t1->mIsArgument = true;
                    t1->mUparam0 = 1;
                    t1->mUparam1 = 25;
                    t1->mFparam2 = 0.0f;
                    t1->mFparam3 = 0.0f;
                    t1->mFparam0 = 0.0f;
                    t1->mFparam1 = 0.0f;
                    t1->mUparam2 = 0;
                    t1->mUparam3 = 0;
                    setRno0(static_cast<u8>(5), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(5), static_cast<u8>(0));
                }
            }
            break;
        }
        case 5:
        {
            uControl* t2 = (sTalkManager::mpInstance)->sTalkManager::getTalkTarget()->getCtrl();
            if (t2 != nullptr) {
                if (t2->mCtrlType == 16) {
                    if (t2->getObjModel() != nullptr) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2->getObjModel()) + 10924) = 1;
                    }
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 705) = 1;
                    setRno0(static_cast<u8>(6), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(6), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
            break;
        }
        case 6:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                talkEnd();
            }
            break;
        }
        case 7:
        {
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStatePawnExpeditionSally::routineCreate() {
    reqPawnParty();
    mpMsgData = nullptr;
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    uControl* pCtrl = sTalkManager::getInstance()->getTalkTarget()->getCtrl();
    if (pCtrl != nullptr && pCtrl->getCtrlType() == 16) {
        if (static_cast<uControlNpc*>(pCtrl)->getUnitType() == 18 || static_cast<uControlNpc*>(pCtrl)->getUnitType() == 19) {
            mpMsgData = sNpcManager::getInstance()->getPawnTalkMsgData(sTalkManager::getInstance()->getTalkTarget());
        }
    }
    uDDOModel* pModel = sTalkManager::getInstance()->getTalkTarget();
    uNpc* pNpc = static_cast<uNpc*>(pModel->cast(uNpc::DTI));
    if (pNpc != nullptr) {
        mpActionRequest = static_cast<cpActionRequest*>(pNpc->getRootComponent()->find(cpActionRequest::DTI, true, true));
        mpActionManager = static_cast<cpActionManager*>(pNpc->getRootComponent()->find(cpActionManager::DTI, true, true));
    }
    mMyPawnState = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanPawnSallyState();
    setRno0(R0_CHECK, 0);
}

void cTalkStatePawnExpeditionSally::routineCheck() {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[555] == sNetworkExt::NET_STAT_ERROR) {
        setRno0(static_cast<u8>(7), static_cast<u8>(0));
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[555] == sNetworkExt::NET_STAT_SUCCESS) {
            if ((sClanKyoten::mpInstance)->sClanKyoten::isReleasePawnExpedition()) {
                if (mMyPawnState != 0) {
                    if (sTalkManager::getInstance()->getTalkComponent() != nullptr) {
                        createWindowText(69u);
                    }
                    setRno0(static_cast<u8>(6), static_cast<u8>(0));
                } else {
                    u8 t0 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyInfoPacket()->m_ucSallyCount;
                    cpTalk* t1 = sTalkManager::getInstance()->getTalkComponent();
                    if (t0 != 0) {
                        if (t1 != nullptr) {
                            createWindowText(70u);
                            setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        } else {
                            setRno0(static_cast<u8>(6), static_cast<u8>(0));
                        }
                    } else {
                        if (t1 != nullptr) {
                            createWindowText(71u);
                            setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        } else {
                            setRno0(static_cast<u8>(6), static_cast<u8>(0));
                        }
                    }
                }
            } else {
                if (sTalkManager::getInstance()->getTalkComponent() != nullptr) {
                    createWindowText(68u);
                }
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
        }
    }
}

void cTalkStatePawnExpeditionSally::routineSally() {
    if (!(sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
        return;
    }
    if (mpGUIPawnExpedition != nullptr) {
        mIsSally = mpGUIPawnExpedition->isSally();
    }
    sTalkManager::getInstance()->deleteGUISingleton();
    mpGUIPawnExpedition = nullptr;
    if (mIsSally) {
        if (sTalkManager::getInstance()->getTalkComponent() != nullptr) {
            createWindowText(72u);
            if (mpActionRequest != nullptr) {
                mpActionRequest->mRequestActionReq = 376;
                mpActionRequest->mIsArgument = true;
                mpActionRequest->mUparam0 = 8;
                mpActionRequest->mFparam3 = 0.0f;
                mpActionRequest->mFparam1 = 0.0f;
                mpActionRequest->mFparam2 = 0.0f;
                mpActionRequest->mUparam3 = 0;
                mpActionRequest->mFparam0 = 0.0f;
                mpActionRequest->mUparam1 = 0;
                mpActionRequest->mUparam2 = 0;
            }
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
        } else {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(6), static_cast<u8>(0));
    }
}

void cTalkStatePawnExpeditionSally::updateUnitPtr() {
    this->cTalkState::updateUnitPtr();
    if (mpGUIPawnExpedition == nullptr) {
        return;
    }
    if (mpGUIPawnExpedition->isEnable()) {
        return;
    }
    mpGUIPawnExpedition = nullptr;
}

void cTalkStatePawnExpeditionSally::createWindowText(u32 groupType) {
    if (mpMsgData == nullptr) {
        return;
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    mpMsgData->setDispGrpNoFromGrpType(groupType, false, true);
    sTalkManager::getInstance()->clearSelectData();
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    sGUI* t0 = sGUI::getInstance();
    MtString::STRING* t1 = pTalkCp->mName.value;
    static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
    sTalkManager::getInstance()->setNpcWindowText(*mpMsgData);
}

cTalkStatePawnExpeditionSally::cTalkStatePawnExpeditionSally() {
    mIsSally = false;
    mpMsgData = nullptr;
    mpActionRequest = nullptr;
    mpActionManager = nullptr;
    mpGUIPawnExpedition = nullptr;
    mMyPawnState = 0;
}

cTalkStatePawnExpeditionSally::~cTalkStatePawnExpeditionSally() {
}

void cTalkStatePawnExpeditionSally::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePawnExpeditionSally::getDTI() const {
    return cTalkStatePawnExpeditionSally::DTI;
}

