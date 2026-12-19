// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "uGUIPointer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nGUIItem.h"
#include "../../generated/shared/nKeyCustom.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPointer::getDTI() const {
    return uGUIPointer::DTI;
}

void* uGUIPointer::operator new(size_t sz, u32 align) {
    return uGUIPointer::getAllocator()->memAlloc(sz, align, uGUIPointer::DTI.getID());
}

__attribute__((noinline)) uGUIPointer::~uGUIPointer() {
    // Approximate from the ELF
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPointer::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POINTER_GUI"), 129u, 1417529718l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPointer::setup() {
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(mPrioGrp), true);
    setPlay(true);
    mpInstNullPointer = static_cast<cGUIInstNull*>(getInstance(18u, false));
    mpInstNullGuide = static_cast<cGUIInstNull*>(getInstance(17u, false));
    mpInstNullItemIcon = static_cast<cGUIInstNull*>(getInstance(16u, false));
    mpInstNullSkillIcon = static_cast<cGUIInstNull*>(getInstance(14u, false));
    mpInstNullPopCmd = static_cast<cGUIInstNull*>(getInstance(19u, false));
    mpInstAnimFinger = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    cGUIInstance* t0 = getInstance(10u, false);
    mpInstAnimGuide = static_cast<cGUIInstAnimation*>(t0);
    mpObjMsgGuide = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 3u));
    mpObjMsgGuideButton = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimGuide), 4u));
    mpObjTexGuideBaseLeft = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimGuide), 13u));
    mpObjTexGuideBaseCenter = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimGuide), 14u));
    mpObjTexGuideBaseRight = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimGuide), 5u));
    if (mpInstNullGuide != nullptr) {
        mGuideMsgHeightDefault = mpInstNullGuide->mPosition.y;
        mGuideMsgHeightHigh = static_cast<float>(getVariableInitParamS32FromId(1u));
        cGUIInstance* t1 = getInstance(6u, false);
        cGUIInstance* t2 = getInstance(7u, false);
        mIcon.uGUIBase::cReferenceUIIconItem::setup(static_cast<uGUIBase*>(this), t1, t2, getInstance(9u, false));
        mIcon.setAutoDispName(false, false);
        cGUIInstance* t3 = getInstance(11u, false);
        cGUIInstance* t4 = getInstance(12u, false);
        mSkillIcon.setup(static_cast<uGUIBase*>(this), t3, t4, getInstance(13u, false));
        mSkillIcon.setLevelVisible(false);
        if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
            if (mHideTimer == 0.0f) {
                mHideTimer = 1.0f;
            }
        }
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimGuide), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullItemIcon), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullSkillIcon), false);
    } else {
        mGuideMsgHeightDefault = 0.0f;
        mGuideMsgHeightHigh = static_cast<float>(getVariableInitParamS32FromId(1u));
        cGUIInstance* t1 = getInstance(6u, false);
        cGUIInstance* t2 = getInstance(7u, false);
        mIcon.uGUIBase::cReferenceUIIconItem::setup(static_cast<uGUIBase*>(this), t1, t2, getInstance(9u, false));
        mIcon.setAutoDispName(false, false);
        cGUIInstance* t3 = getInstance(11u, false);
        cGUIInstance* t4 = getInstance(12u, false);
        mSkillIcon.setup(static_cast<uGUIBase*>(this), t3, t4, getInstance(13u, false));
        mSkillIcon.setLevelVisible(false);
        if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
            if (mHideTimer == 0.0f) {
                mHideTimer = 1.0f;
            }
        }
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimGuide), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullItemIcon), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullSkillIcon), false);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPointer::updateInit);
}

void uGUIPointer::kill() {
    this->uGUIBase::kill();
}

void uGUIPointer::move() {
    this->uGUIBase::move();
}

void uGUIPointer::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUIPointer::setPointerPos(const MtVector2& pos, s32 frame) {
    DDON_STUB("uGUIPointer::setPointerPos")
    /* stub */
}

void uGUIPointer::hideReq(u32 uPrio) {
    if (uPrio < mRequestHidePrio) {
        mRequestHidePrio = uPrio;
    }
}

__attribute__((weak)) void uGUIPointer::pickItem(cItemParam* pParam, u32 uPrio) {
    DDON_STUB("uGUIPointer::pickItem")
    /* stub */
}

void uGUIPointer::releaseItem() {
    mOffset = MtVector2::Zero;
    setPointerPos(mBasePos, 2);
    mIsCatch = false;
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullItemIcon), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullSkillIcon), false);
    mRequestIconPrio = 11;
    mDrawIconFlag = 0;
}

__attribute__((weak)) void uGUIPointer::pickSkill(u32 skill_id, u32 type, u32 lv, u32 uPrio) {
    DDON_STUB("uGUIPointer::pickSkill")
    /* stub */
}

__attribute__((weak)) void uGUIPointer::setGuide(MT_CTSTR msg, u32 uPrio, nKeyCustom::KB_CUSTOM keyCustom) {
    DDON_STUB("uGUIPointer::setGuide")
    /* stub */
}

__attribute__((weak)) void uGUIPointer::setGuideMsg(MT_CTSTR msg, u32 height_type, nKeyCustom::KB_CUSTOM keyCustom, bool isForceDraw) {
    DDON_STUB("uGUIPointer::setGuideMsg")
    /* stub */
}

void uGUIPointer::hideGuide() {
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimGuide), false);
    mRequestGuidePrio = 11;
    mIsDrawGuide = false;
}

void uGUIPointer::clearGuideMsg() {
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimGuide), false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgGuide), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgGuideButton), "", 0u, false);
    mRequestGuidePrio = 11;
    if (mUpdateGuideMsg.value != nullptr) {
        if ("" != mUpdateGuideMsg.ptr()) {
            if (sceAtomicAdd32Relaxed(&mUpdateGuideMsg.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUpdateGuideMsg.value));
            }
            mUpdateGuideMsg.value = nullptr;
        }
    }
    if (mGuideMsg.value != nullptr) {
        if ("" != mGuideMsg.ptr()) {
            if (sceAtomicAdd32Relaxed(&mGuideMsg.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mGuideMsg.value));
            }
            mGuideMsg.value = nullptr;
        }
    }
    mUpdateGuideKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mIsDrawGuide = false;
    mIsForceDrawGuide = false;
}

__attribute__((weak)) void uGUIPointer::updateGuideMsg(u32 uPrio) {
    DDON_STUB("uGUIPointer::updateGuideMsg")
    /* stub */
}

__attribute__((weak)) void uGUIPointer::setPosRequest(const MtVector2& pos, u32 uPrio, u32 uUnitPrioGrp, const MtVector2& popTarget) {
    DDON_STUB("uGUIPointer::setPosRequest")
    /* stub */
}

void uGUIPointer::setPopTarget(const MtVector2& popTarget, u32 uPrio) {
    if (mPopTargetPrio >= uPrio) {
        if (mPopCmdPrio < uPrio) {
            mPopCmdTarget.x = popTarget.x;
            mPopCmdTarget.y = popTarget.y;
            mPopTargetPrio = uPrio;
        }
    }
}

void uGUIPointer::setPopCmdPrio(u32 uPrio) {
    mPopTargetPrio = 11;
    mPopCmdPrio = uPrio;
    mPopCmdTarget = MtVector2::Zero;
}

bool uGUIPointer::isEnablePosPopCmd() {
    return mPopTargetPrio != 11;
}

__attribute__((weak)) void uGUIPointer::setupPosFromReq() {
    DDON_STUB("uGUIPointer::setupPosFromReq")
    /* stub */
}

void uGUIPointer::adjustScale() {
    // Approximate from the ELF
    if (mpInstNullPointer == nullptr) {
        return;
    }
    if (mpInstNullPopCmd == nullptr) {
        return;
    }
    if (mpInstNullGuide == nullptr) {
        return;
    }
    f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullPointer;
    if (t0 != nullptr) {
        t0->setScaleX(fScaleRate);
        t0->setScaleY(fScaleRate);
        t0->setScaleZ(fScaleRate);
        cGUIInstNull* t1 = mpInstNullPopCmd;
        if (t1 != nullptr) {
            t1->setScaleX(fScaleRate);
            t1->setScaleY(fScaleRate);
            t1->setScaleZ(fScaleRate);
            cGUIInstNull* t2 = mpInstNullGuide;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullGuide;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        }
    } else {
        cGUIInstNull* t1 = mpInstNullPopCmd;
        if (t1 != nullptr) {
            t1->setScaleX(fScaleRate);
            t1->setScaleY(fScaleRate);
            t1->setScaleZ(fScaleRate);
            cGUIInstNull* t2 = mpInstNullGuide;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullGuide;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        }
    }
}

bool uGUIPointer::isForceSamplerLinear(cGUIObject* pObj) const {
    // Approximate from the ELF
    if (!this->uGUIBase::isForceSamplerLinear(pObj)) {
        if (mpInstNullPointer != nullptr) {
            if (mpInstNullPointer->mScale.x > 1.0f) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

void uGUIPointer::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPointer::updateWait);
}

__attribute__((weak)) void uGUIPointer::updateWait() {
    DDON_STUB("uGUIPointer::updateWait")
    /* stub */
}

inline uGUIPointer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPointer::MyDTI uGUIPointer::DTI("uGUIPointer", &::uGUIBase::DTI, 3200ul, 0u, 0u);

MtObject* uGUIPointer::MyDTI::newInstance() const {
    return new (16u) uGUIPointer;
}

