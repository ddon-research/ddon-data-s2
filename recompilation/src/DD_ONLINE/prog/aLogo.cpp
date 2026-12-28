// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "aLogo.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "aBase.h"
#include "aTitle.h"
#include "../../XFramework/cArea.h"
#include "cAreaExt.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUICapLogo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline aLogo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aLogo::MyDTI aLogo::DTI("aLogo", &::cAreaExt::DTI, 64ul, 0u, 0u);

MtObject* aLogo::MyDTI::newInstance() const {
    return new (16u) aLogo;
}

aLogo::~aLogo() {
}

const MtDTI& aLogo::getParentType() {
    return aBase::DTI;
}

MT_CTSTR aLogo::getShaderSegment() {
    return "root";
}

bool aLogo::load() {
    bool t0 = this->cArea::load();
    if (this->cArea::mRno0 == 1) {
        if (t0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                this->cArea::mRno0 = 0;
                return true;
            }
        }
    } else {
        if (this->cArea::mRno0 == 0) {
            TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
            mArcTicket = t1;
            sArchiveManager* t2 = sArchiveManager::getInstance();
            t2->addTagEx(t1, rArchiveListArray::convTagId("uGUICapLogo"));
            sArchiveManager::getInstance()->attestationTicket(mArcTicket);
            this->cArea::mRno0 = 1;
            return false;
        }
    }
    return false;
}

void aLogo::init() {
    if (sCamera::getInstance() == nullptr) {
        return;
    }
    sCamera::getInstance()->mBGColor.rgba = 0xFF000000;
}

void aLogo::move() {
    if (this->cArea::mRno0 != 2) {
        if (this->cArea::mRno0 == 1) {
            if (mpGUILogo != nullptr) {
                if (mpGUILogo->mResult == uGUIBase::RESULT_EXIT) {
                    mpGUILogo->kill();
                    mpGUILogo = nullptr;
                    this->cArea::mRno = 2;
                }
            } else {
                this->cArea::mRno = 2;
            }
        } else {
            if (this->cArea::mRno0 == 0) {
                uGUICapLogo* t0 = new (16u) uGUICapLogo;
                if ((mpGUILogo = t0) != nullptr) {
                    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                }
                this->cArea::mRno = 1;
            }
        }
    } else {
        sArea::getInstance()->jump(aTitle::DTI);
    }
}

void aLogo::final() {
    this->cAreaExt::final();
    if (mpGUILogo != nullptr) {
        mpGUILogo->kill();
        mpGUILogo = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
    }
}

const MtDTI& aLogo::getDTI() const {
    return aLogo::DTI;
}

