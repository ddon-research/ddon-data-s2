// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIServerUIBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/ServerUI.h"
#include "cNetGameServer.h"
#include "cServerUIClientControl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIServerUIBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUIBase::MyDTI uGUIServerUIBase::DTI("uGUIServerUIBase", &::uGUIBase::DTI, 2400ul, 0u, 1u);

MtObject* uGUIServerUIBase::MyDTI::newInstance() const {
    return nullptr;
}

uGUIServerUIBase::uGUIServerUIBase(u32 initFlags, bool isChatSubMenu) : uGUIBase(initFlags, isChatSubMenu), mServerUIId(0), mServerUIType(0), mArgNum1(0), mIsEnableServerUI(false), mpServerUIControl(nullptr), mIsRequestCommand(false) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
}

uGUIServerUIBase::~uGUIServerUIBase() {
    mCommandList.deleteAll(true);
    for (u32 i = 0; i < mElementList.length(); i++) {
        mElementList[i]->m_List.deleteAll(true);
    }
    mElementList.deleteAll(true);
}

bool uGUIServerUIBase::setupBase() {
    this->uGUIBase::setup();
    return mIsEndLoadResource;
}

void uGUIServerUIBase::end() {
    mIsEnableServerUI = false;
    this->uGUIBase::end();
}

bool uGUIServerUIBase::isEnableServerUI() {
    if (mIsRequestCommand) {
        return false;
    } else {
        return mIsEnableServerUI;
    }
}

void uGUIServerUIBase::enableControl() {
    mIsEnableServerUI = true;
}

void uGUIServerUIBase::disableControl() {
    mIsEnableServerUI = false;
}

void uGUIServerUIBase::initServerUI(cServerUIClientControl* pControl, nUserSession::CPacket_S2C_OPEN_UI_NTC* packet) {
    if (packet == nullptr) {
        end();
        return;
    }
    mServerUIId = packet->Id();
    mServerUIType = packet->Type();
    mTitleJP = packet->TitleJP();
    mTitleEN = packet->TitleEN();
    mArgNum1 = packet->ArgNum1();
    UIListCommandVec* cmd = &packet->Commands();
    for (u32 i = 0; i < cmd->length(); i++) {
        CDataUIListCommand* pCommand = (*cmd)[i];
        if (pCommand != nullptr) {
            mCommandList.add(new (16u) CDataUIListCommand(*pCommand));
        }
    }
    UIListElementVec* emt = &packet->Elements();
    for (u32 i = 0; i < emt->length(); i++) {
        CDataUIListElement* pElement = (*emt)[i];
        if (pElement != nullptr) {
            CDataUIListElement* pCreate = new (16u) CDataUIListElement(*pElement);
            mElementList.add(pCreate);
            pCreate->m_List.clear(true);
            MtTypedArray<CDataUIListElementChild>* cld = &pCreate->m_List;
            for (u32 j = 0; j < pElement->m_List.length(); j++) {
                CDataUIListElementChild* pChild = pElement->m_List[j];
                if (pChild != nullptr) {
                    CDataUIListElementChild* child = new (16u) CDataUIListElementChild(*pChild);
                    cld->add(child);
                }
            }
        }
    }
}

CDataUIListCommand* uGUIServerUIBase::getCommnadInfo(u32 commnadId) {
    if (mCommandList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mCommandList.getBuffer()[static_cast<int>(i)]) + 8)) == commnadId) {
                return static_cast<CDataUIListCommand*>(mCommandList.getBuffer()[static_cast<int>(i)]);
            }
            i += 1u;
        } while (i < mCommandList.mLength);
    }
    return nullptr;
}

bool uGUIServerUIBase::startRequest(u32 serverUICommand) {
    if (mpServerUIControl != nullptr) {
        if ((mpServerUIControl->mState == 0) && !mIsRequestCommand) {
            mIsRequestCommand = true;
            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIServerUIBase::requestUICommand);
                mServerCommandStatusRsv = 502;
                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIServerUIBase::callbackUICommand);
                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
            } else {
                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIServerUIBase::requestUICommand);
                mServerCommandStatus = 502;
                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIServerUIBase::callbackUICommand);
                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                mServerRno = 0;
                mServerResult = 0;
            }
            return true;
        }
        return false;
    } else {
        if (mIsRequestCommand) {
            return false;
        } else {
            mIsRequestCommand = true;
            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIServerUIBase::requestUICommand);
                mServerCommandStatusRsv = 502;
                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIServerUIBase::callbackUICommand);
                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
            } else {
                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIServerUIBase::requestUICommand);
                mServerCommandStatus = 502;
                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIServerUIBase::callbackUICommand);
                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                mServerRno = 0;
                mServerResult = 0;
            }
            return true;
        }
    }
}

bool uGUIServerUIBase::requestUICommand() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqServerUICommand(mServerUIId, mCommandInfo.mCommandId, mCommandInfo.mArgNum1, mCommandInfo.mArgNum2);
    return true;
}

void uGUIServerUIBase::callbackUICommand() {
    if (mpServerUIControl != nullptr) {
        if (mCommandInfo.mEndType != 3) {
            if (mCommandInfo.mEndType == 2) {
                mpServerUIControl->closeServerUIAll();
            } else {
                if (mCommandInfo.mEndType == 1) {
                    mpServerUIControl->closeServerUI(this);
                }
            }
        } else {
            mpServerUIControl->closeServerUIChild();
        }
    }
    mIsRequestCommand = false;
}

const MtDTI& uGUIServerUIBase::getDTI() const {
    return uGUIServerUIBase::DTI;
}

