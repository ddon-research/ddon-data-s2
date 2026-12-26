// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sClanKyoten.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtPropertyList.h"
#include "cNetGameServer.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void sClanKyoten::initShop() {
}

void sClanKyoten::finalShop() {
}

void sClanKyoten::moveShop() {
}

void sClanKyoten::initShopKyoten() {
}

void sClanKyoten::finalShopKyoten() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanShopGetFunctionItemListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanShopGetBuffItemListPacket();
}

void sClanKyoten::createShopProperty(MtPropertyList& s) {
}

