// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIChargesHUD.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIChargesHUD::getDTI() const {
    return uGUIChargesHUD::DTI;
}

void* uGUIChargesHUD::operator new(size_t sz, u32 align) {
    return uGUIChargesHUD::getAllocator()->memAlloc(sz, align, uGUIChargesHUD::DTI.getID());
}

uGUIChargesHUD::uGUIChargesHUD() : uGUIBase(0u, false), mpGUIRes(static_cast<rGUI*>(nullptr)) {
    mIsUseEffect = false;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIChargesHUD"), 0u, false);
}

uGUIChargesHUD::~uGUIChargesHUD() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIChargesHUD::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHARGES_GUI"), 129u, 1413424957l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIChargesHUD::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    cGUIInstance* t0 = getInstance(2u, false);
    if (t0 != nullptr) {
        mRefCharges[0].setup(static_cast<uGUIBase*>(this), t0, 0u);
        cGUIInstance* t1 = ManageDuplicate(t0, t0->getParent());
        setInstanceExecuteTree(t1, true);
        mRefCharges[1].setup(static_cast<uGUIBase*>(this), t1, 0u);
        mRefCharges[0].addData(0u, 128u, static_cast<MT_CTSTR>(nullptr));
    } else {
        mRefCharges[0].setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(nullptr), 0u);
        setInstanceExecuteTree(static_cast<cGUIInstance*>(nullptr), true);
        mRefCharges[1].setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(nullptr), 0u);
        mRefCharges[0].addData(0u, 128u, static_cast<MT_CTSTR>(nullptr));
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChargesHUD::updateInit);
}

void uGUIChargesHUD::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIChargesHUD::draw(cDraw* pDraw) {
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 1u) != 0) {
        return;
    }
    uGUIBase::draw(pDraw);
}

void uGUIChargesHUD::sync() {
    mRefCharges[1].update();
    if (mIsUseEffect) {
        const bool isCourceVisible = mRefCharges[1].mpInstance == nullptr || (mRefCharges[1].mpInstance->mAttr & 1) == 0;
        mRefCharges[0].setNullVisible(isCourceVisible);
    }
}

void uGUIChargesHUD::addData(u32 charges, u32 disp_flag, MT_CTSTR edit) {
    mRefCharges[1].addData(charges, disp_flag, edit);
    mRefCharges[1].mSizeWFix = mRefCharges[1].mDefaultSize;
    (&mRefCharges[1])->update();
    if (!mIsUseEffect) {
        replacePriority(11u);
    }
    mIsUseEffect = true;
}

void uGUIChargesHUD::addAttribute(u32 attr, u32 disp_flag) {
    mRefCharges[1].addAttribute(attr, disp_flag);
    mRefCharges[1].mSizeWFix = mRefCharges[1].mDefaultSize;
    (&mRefCharges[1])->update();
    if (!mIsUseEffect) {
        replacePriority(11u);
    }
    mIsUseEffect = true;
}

void uGUIChargesHUD::deleteData() {
    mRefCharges[1].deleteData();
    if (mIsUseEffect) {
        replacePriority(7u);
        if (mRefCharges[0].mpObjNull != nullptr) {
            mRefCharges[0].mpObjNull->setVisible(true);
        }
    }
    mIsUseEffect = false;
}

void uGUIChargesHUD::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChargesHUD::updateWait);
}

void uGUIChargesHUD::updateWait() {
    (&mRefCharges[0])->update();
}

inline uGUIChargesHUD::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChargesHUD::MyDTI uGUIChargesHUD::DTI("uGUIChargesHUD", &::uGUIBase::DTI, 2960ul, 0u, 0u);

MtObject* uGUIChargesHUD::MyDTI::newInstance() const {
    return new (16u) uGUIChargesHUD;
}

