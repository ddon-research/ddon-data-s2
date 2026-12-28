// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpUIOnHead.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cGUIUtility.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sOmManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uDDOModel.h"
#include "uGUIGaugeNpc.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpUIOnHead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpUIOnHead::MyDTI cpUIOnHead::DTI("cpUIOnHead", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpUIOnHead::MyDTI::newInstance() const {
    return new (16u) cpUIOnHead;
}

void* cpUIOnHead::operator new(size_t sz, u32 align) {
    return cpUIOnHead::getAllocator()->memAlloc(sz, align, cpUIOnHead::DTI.getID());
}

cpUIOnHead::cpUIOnHead() {
    mIsCreateGUI = false;
    mpGUI = nullptr;
    mpModel = nullptr;
}

cpUIOnHead::~cpUIOnHead() {
}

void cpUIOnHead::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
    mIsCreateGUI = true;
}

void cpUIOnHead::kill() {
    if (mpGUI == nullptr) {
        return;
    }
    mpGUI->kill();
    mpGUI = nullptr;
}

void cpUIOnHead::move() {
    if (mIsCreateGUI) {
        setupGUI(false);
    }
    if (mpGUI == nullptr && mpModel != nullptr && mpModel->isOmModel()) {
        cOmComponent& omComp = static_cast<uOmModel*>(mpModel)->mOmComp;
        cOmControl* pOmCtrl = omComp.mpOmControl;
        if (omComp.isOnFlag(2)) {
            if (sOmManager::getInstance()->isClosedByCtrl(pOmCtrl)) {
                setupGUI(true);
            }
        }
    }
}

void cpUIOnHead::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpGUI == nullptr) {
        return;
    }
    if (mpGUI->isEnable()) {
        return;
    }
    mpGUI = nullptr;
}

void cpUIOnHead::setupOmUI(MT_CTSTR title) {
    if (mpGUI != nullptr) {
        mpGUI->kill();
        mpGUI = nullptr;
        uGUIGaugeNpc* t0 = new (16u) uGUIGaugeNpc;
        if ((mpGUI = t0) != nullptr) {
            t0->setUnit(mpModel);
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpGUI), sUnitExt::GPT_UI_SUB);
            if (mpGUI != nullptr) {
                if (title != nullptr) {
                    mpGUI->setTitleName(title);
                } else {
                    mpGUI->setTitleName("");
                }
                mpGUI->setMode(uGUIGaugeNpcBase::MODE_OM);
            }
        }
    } else {
        uGUIGaugeNpc* t0 = new (16u) uGUIGaugeNpc;
        if ((mpGUI = t0) != nullptr) {
            t0->setUnit(mpModel);
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpGUI), sUnitExt::GPT_UI_SUB);
            if (mpGUI != nullptr) {
                if (title != nullptr) {
                    mpGUI->setTitleName(title);
                } else {
                    mpGUI->setTitleName("");
                }
                mpGUI->setMode(uGUIGaugeNpcBase::MODE_OM);
            }
        }
    }
}

const MtDTI& cpUIOnHead::getDTI() const {
    return cpUIOnHead::DTI;
}

