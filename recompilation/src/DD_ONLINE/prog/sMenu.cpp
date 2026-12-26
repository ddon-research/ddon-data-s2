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

const MtDTI& sMenu::getDTI() const {
    return sMenu::DTI;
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
    // Approximate from the ELF
    if (static_cast<int>(mMenuArray.mLength - 1u) > -1) {
        for (s32 i = static_cast<int>(mMenuArray.mLength - 1u);;) {
            MtObject* t0 = mMenuArray.getBuffer()[i];
            if (static_cast<cMenuBase*>(t0)->mNowMoveFlag) {
                if (sMain::getInstance()->mSkip == 0) {
                    if (sMain::getInstance()->mPause) {
                        static_cast<cMenuBase*>(t0)->updatePtr();
                        static_cast<cMenuBase*>(t0)->mNowMoveFlag = true;
                    } else {
                        static_cast<cMenuBase*>(t0)->mNowMoveFlag = false;
                    }
                } else {
                    static_cast<cMenuBase*>(t0)->mNowMoveFlag = false;
                }
            } else {
                static_cast<cMenuBase*>(t0)->exitMenu();
            }
            if ((i - 1) > -1) {
                i = i - 1;
            } else {
                break;
            }
        }
    }
}

void sMenu::reset() {
}

bool sMenu::isMaskMenu(const nMenu::MENU_PARTS* pParts, u32 index) {
    // Approximate from the ELF
    if (pParts != nullptr) {
        const u32 t0 = pParts[index].attr;
        bool t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader();
        bool t2 = sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(1), 0u, false);
        if (((t0 >> 8) & 1u) != 0) {
            if (!t1) {
                if (((t0 >> 8) & 128u) != 0) {
                    if (!t2) {
                    }
                }
                return true;
            }
        }
        if (((t0 >> 8) & 128u) != 0) {
            if (!t2) {
                return true;
            }
        }
        return static_cast<bool>(t0 & 1u);
    } else {
        return false;
    }
}

bool sMenu::isMaskMenu(const nMenu::MENU_PARTS& Parts) {
    // Approximate from the ELF
    const u32 t0 = Parts.attr;
    bool t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader();
    bool t2 = sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(1), 0u, false);
    if (((t0 >> 8) & 1u) != 0) {
        if (!t1) {
            if (((t0 >> 8) & 128u) != 0) {
                if (!t2) {
                }
            }
            return true;
        }
    }
    if (((t0 >> 8) & 128u) != 0) {
        if (!t2) {
            return true;
        }
    }
    return static_cast<bool>(t0 & 1u);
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

__attribute__((weak)) bool sMenu::isReadyWait() {
    DDON_STUB("sMenu::isReadyWait")
    return {};
}

bool sMenu::isChangeServer() {
    if (mMenuArray.MtArray::find(&sMenu::getInstance()->mMenuServerList) >= 0 && sMenu::getInstance()->mMenuServerList.isChangeServer()) {
        return true;
    }
    return false;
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

void sMenu::updateMenu(cMenuBase* pMenu) {
    pMenu->updatePtr();
    pMenu->mNowMoveFlag = true;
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

inline sMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMenu::MyDTI sMenu::DTI("sMenu", &::cSystem::DTI, 0x149D0ul, 0u, 0u);

sMenu* sMenu::mpInstance;

MtObject* sMenu::MyDTI::newInstance() const {
    return new (16u) sMenu;
}

template MtTypedArray<cMenuBase>::~MtTypedArray();

