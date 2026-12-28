// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sMenu.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cMenuBase.h"
#include "cMenuBaseClan.h"
#include "cMenuEntryBoard.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMenu::MyDTI sMenu::DTI("sMenu", &::cSystem::DTI, 0x149D0ul, 0u, 0u);

sMenu* sMenu::mpInstance;

MtObject* sMenu::MyDTI::newInstance() const {
    return new (16u) sMenu;
}

void* sMenu::operator new(size_t sz, u32 align) {
    return sMenu::getAllocator()->memAlloc(sz, align, sMenu::DTI.getID());
}

__attribute__((noinline)) sMenu::~sMenu() {
    DDON_STUB("sMenu::~sMenu")
    /* stub */
}

MtUI* sMenu::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sMenu::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sMenu::move() {
    for (s32 i = mMenuArray.length() - 1; i >= 0; i--) {
        if (!mMenuArray[i]->getNowMove()) {
            mMenuArray[i]->exitMenu();
        } else if (sMain::getInstance()->isPause()) {
            updateMenu(mMenuArray[i]);
        } else {
            mMenuArray[i]->setNowMove(false);
        }
    }
}

void sMenu::updateMenu(cMenuBase* pMenu) {
    pMenu->updatePtr();
    pMenu->mNowMoveFlag = true;
}

void sMenu::reset() {
}

bool sMenu::isMaskMenu(const nMenu::MENU_PARTS* pParts, u32 index) {
    if (pParts != nullptr) {
        return isMaskMenu(pParts[index]);
    }
    return false;
}

bool sMenu::isMaskMenu(const nMenu::MENU_PARTS& Parts) {
    return checkMask(Parts.attr);
}

bool sMenu::checkMask(u32 attr) {
    bool isMask;
    bool isLeader = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader();
    bool isNotLeader = !isLeader;
    bool isNotExistPawn = !sContextManager::getInstance()->isExistPartyPawn(1, 0, false);
    isMask = (attr & 0x1) != 0;
    if ((attr & 0x100) != 0 && isNotLeader) {
        isMask = true;
    }
    if ((attr & 0x8000) != 0 && isNotExistPawn) {
        isMask = true;
    }
    return isMask;
}

void sMenu::entryMenu(cMenuBase* pMenu) {
    if (mMenuArray.MtArray::find(pMenu) < 0) {
        mMenuArray.add(pMenu);
    }
    pMenu->setNowMove(true);
}

void sMenu::eraseMenu(cMenuBase* pMenu) {
    mMenuArray.erase(pMenu);
    pMenu->setNowMove(false);
}

bool sMenu::checkMoveMenu(cMenuBase* pMenu, bool checkNowMove) {
    if (mMenuArray.find(pMenu) >= 0) {
        if (checkNowMove && !pMenu->getNowMove()) {
            return false;
        }
        return true;
    }
    return false;
}

bool sMenu::isReadyWait() {
    if (checkMoveMenu(&getInstance()->mReadyCheck, false)) {
        if (getInstance()->mReadyCheck.isReadyWait()) {
            return true;
        }
    }
    if (checkMoveMenu(&getInstance()->mJoinPartyFlow, false)) {
        return true;
    }
    return false;
}

bool sMenu::isChangeServer() {
    if (mMenuArray.MtArray::find(&sMenu::getInstance()->mMenuServerList) >= 0 && sMenu::getInstance()->mMenuServerList.isChangeServer()) {
        return true;
    }
    return false;
}

const MtDTI& sMenu::getDTI() const {
    return sMenu::DTI;
}

template MtTypedArray<cMenuBase>::~MtTypedArray();

