// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIClanExecutor.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cMenuBaseClan.h"
#include "cNetGameServer.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIPopTopSel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIClanExecutor::getDTI() const {
    return cGUIClanExecutor::DTI;
}

void* cGUIClanExecutor::operator new(size_t sz, u32 align) {
    return cGUIClanExecutor::getAllocator()->memAlloc(sz, align, cGUIClanExecutor::DTI.getID());
}

cGUIClanExecutor::cGUIClanExecutor() {
    mArc = sArchiveManager::INVALID_TICKET;
    mProc = PR_NONE;
    mOldProc = PR_NONE;
    mpUnitTopSel = nullptr;
    mFlags = 0;
    mIsEnd = true;
    mIsInit = true;
    mIsScoutEntryCancel = false;
}

cGUIClanExecutor::~cGUIClanExecutor() {
    if ((sUnit::mpInstance) != nullptr) {
        if (mpUnitTopSel != nullptr) {
            mpUnitTopSel->kill();
            mpUnitTopSel = nullptr;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    if (sArchiveManager::getInstance() == nullptr) {
        return;
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArc == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArc);
    mArc = t0;
}

void cGUIClanExecutor::createProperty(MtPropertyList& s) {
    this->cUIObject::createProperty(s);
}

__attribute__((weak)) void cGUIClanExecutor::update() {
    DDON_STUB("cGUIClanExecutor::update")
    /* stub */
}

void cGUIClanExecutor::updateUnitPtr() {
    if (mpUnitTopSel == nullptr) {
        return;
    }
    if (mpUnitTopSel->cUnit::isEnable()) {
        return;
    }
    mpUnitTopSel = nullptr;
}

void cGUIClanExecutor::start(u32 flags) {
    mFlags = flags;
    mOldProc = mProc;
    mProc = PR_INIT;
    mIsInit = true;
    if ((sUnit::mpInstance) != nullptr) {
        if (mpUnitTopSel != nullptr) {
            mpUnitTopSel->kill();
            mpUnitTopSel = nullptr;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    if (sArchiveManager::getInstance() == nullptr) {
        return;
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArc == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArc);
    mArc = t0;
}

inline cGUIClanExecutor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIClanExecutor::MyDTI cGUIClanExecutor::DTI("cGUIClanExecutor", &::cUIObject::DTI, 40ul, 0u, 0u);

MtObject* cGUIClanExecutor::MyDTI::newInstance() const {
    return new (16u) cGUIClanExecutor;
}

