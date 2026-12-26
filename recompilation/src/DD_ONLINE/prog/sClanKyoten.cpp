// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sClanKyoten.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cNetGameServer.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIClanEmblem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sClanKyoten::getDTI() const {
    return sClanKyoten::DTI;
}

void* sClanKyoten::operator new(size_t sz, u32 align) {
    return sClanKyoten::getAllocator()->memAlloc(sz, align, sClanKyoten::DTI.getID());
}

sClanKyoten::sClanKyoten() {
    sClanKyoten::mpInstance = this;
    mbOpenLot[5] = false;
    mbOpenLot[3] = false;
    mbOpenLot[4] = false;
    mbClanK = false;
    mbOpenLot[0] = false;
    mbOpenLot[1] = false;
    mbOpenLot[2] = false;
    initPawn();
    initShop();
}

sClanKyoten::~sClanKyoten() {
}

void sClanKyoten::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mbClanK", &mbClanK, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "１Ｆ解放", &mbOpenLot[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "１Ｆ踊り場解放", &mbOpenLot[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "２Ｆ解放", &mbOpenLot[3], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "クランフラッグ解放", &mbOpenLot[4], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ポーン隊解放", &mbOpenLot[5], 0u, 0u);
    createPawnProperty(s);
    createShopProperty(s);
}

void sClanKyoten::reset() {
}

void sClanKyoten::final() {
    finalPawn();
    finalShop();
}

void sClanKyoten::move() {
    if (!mbClanK) {
        return;
    }
    movePawn();
    moveShop();
}

void sClanKyoten::initLobby() {
}

void sClanKyoten::finalLobby() {
}

void sClanKyoten::initKyoten(bool isClanK) {
    mbClanK = isClanK;
    if (isClanK) {
        sOmManager::getInstance()->mCETC.setup();
        sUnit::getInstance()->addBottom(LINE_18, new (16u) uGUIClanEmblem, sUnitExt::GPT_UI_SUB);
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanBaseInfoValid()) {
        memset(mbOpenLot, 0, sizeof(mbOpenLot));
        const CClanFunctionInfo& finfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanFunctionInfo();
        const u32 fnum = finfo.m_ReleaseIdList.length();
        for (u32 fcnt = 0; fcnt < fnum; fcnt++) {
            const CDataCommonU32* pgrp = finfo.m_ReleaseIdList[fcnt];
            if (pgrp != nullptr) {
                switch (pgrp->m_unvalue) {
                case 1:
                    mbOpenLot[1] = true;
                    break;
                case 2:
                    mbOpenLot[2] = true;
                    break;
                case 3:
                    mbOpenLot[3] = true;
                    break;
                case 4:
                    mbOpenLot[4] = true;
                    break;
                case 5:
                    mbOpenLot[5] = true;
                    break;
                }
            }
        }
        initPawnKyoten();
        initShopKyoten();
    }
}

void sClanKyoten::finalKyoten() {
    sOmManager::getInstance()->mCETC.release();
    finalPawnKyoten();
    finalShopKyoten();
}

bool sClanKyoten::isEnableReleaseTalk() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsClanBaseRelease) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanMember(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId())) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader()) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_bCanClanBaseRelease;
            }
        }
    }
    return false;
}

void sClanKyoten::clrOpenLot() {
    mbOpenLot[4] = false;
    mbOpenLot[5] = false;
    mbOpenLot[0] = false;
    mbOpenLot[1] = false;
    mbOpenLot[2] = false;
    mbOpenLot[3] = false;
}

inline sClanKyoten::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sClanKyoten::MyDTI sClanKyoten::DTI("sClanKyoten", &::cSystem::DTI, 1464ul, 0u, 0u);

sClanKyoten* sClanKyoten::mpInstance;

MtObject* sClanKyoten::MyDTI::newInstance() const {
    return new (16u) sClanKyoten;
}

