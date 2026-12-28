// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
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
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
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

extern const MtVector2 elf_pick_offset_25b1458 __asm__("_ZL11pick_offset") __attribute__((visibility("hidden")));

static const MtVector2 pick_offset(-4.0f, -4.0f);

inline uGUIPointer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPointer::MyDTI uGUIPointer::DTI("uGUIPointer", &::uGUIBase::DTI, 3200ul, 0u, 0u);

MtObject* uGUIPointer::MyDTI::newInstance() const {
    return new (16u) uGUIPointer;
}

void* uGUIPointer::operator new(size_t sz, u32 align) {
    return uGUIPointer::getAllocator()->memAlloc(sz, align, uGUIPointer::DTI.getID());
}

uGUIPointer::uGUIPointer() : uGUIBase(0u, false), mpGUIRes(nullptr), mPrioGrp(13u), mpInstNullPointer(nullptr), mpInstNullGuide(nullptr), mpInstNullItemIcon(nullptr), mpInstNullSkillIcon(nullptr), mpInstNullPopCmd(nullptr), mpInstAnimFinger(nullptr), mpInstAnimGuide(nullptr), mpObjMsgGuide(nullptr), mpObjMsgGuideButton(nullptr), mpObjTexGuideBaseLeft(nullptr), mpObjTexGuideBaseCenter(nullptr), mpObjTexGuideBaseRight(nullptr), mBasePos(MtVector2::Zero), mOffset(MtVector2::Zero), mHideTimer(0.0f), mRequestUnitPrioGrp(11u), mRequestPos(MtVector2::Zero), mRequestPosPrev(MtVector2::Zero), mPopCmdTarget(MtVector2::Zero), mRequestPrio(11u), mRequestHidePrio(11u), mPopCmdPrio(11u), mPopTargetPrio(11u), mRequestIconPrio(11u), mDrawIconFlag(DRAW_ICON_NONE), mRequestGuidePrio(11u), mIsDrawGuide(false), mIsForceDrawGuide(false), mGuideKeyCustom(nKeyCustom::KEY_CUSTOM_NOTHING), mUpdateGuideKeyCustom(nKeyCustom::KEY_CUSTOM_NOTHING), mGuideMsgHeight(0.0f), mGuideMsgHeightDefault(0.0f), mGuideMsgHeightHigh(0.0f) {
    mIsCatch = false;
    orBaseF(BASEF_AAM);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPointer"), 0u, false);
}

uGUIPointer::~uGUIPointer() {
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

void uGUIPointer::kill() {
    this->uGUIBase::kill();
}

void uGUIPointer::move() {
    this->uGUIBase::move();
}

void uGUIPointer::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUIPointer::setup() {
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
    } else {
        mGuideMsgHeightDefault = 0.0f;
    }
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
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPointer::updateInit);
}

void uGUIPointer::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPointer::updateWait);
}

void uGUIPointer::updateWait() {
    if (!isDraw()) {
        return;
    }
    const f32 delta_time = getDeltaTime();
    if (mPos.update(delta_time)) {
        const MtVector2& pos = mPos.getPosVec2();
        cGUIUtility::setPos(mpInstNullPointer, MtVector4(pos.x, pos.y, 0.0f, 0.0f));
    }
    if (mHideTimer != 0.0f) {
        mHideTimer -= delta_time;
        if (mHideTimer <= 0.0f) {
            mHideTimer = 0.0f;
            setDraw(false);
            mBasePos = MtVector2::Zero;
            if (!mIsCatch) {
                mOffset = MtVector2::Zero;
            }
            mPos.setPos(MtVector2::Zero);
        }
    }
    if (cGUIUtility::isVisible(mpInstNullItemIcon)) {
        mIcon.update();
    }
    if (cGUIUtility::isVisible(mpInstNullSkillIcon)) {
        mSkillIcon.update();
    }
}

void uGUIPointer::setPointerPos(const MtVector2& pos, s32 frame) {
    if (pos == MtVector2::Zero) {
        return;
    }
    mBasePos = pos;
    const MtVector2 move_pos = mBasePos + mOffset;
    if (frame == 0 || !isDraw()) {
        mPos.setPos(move_pos);
        cGUIUtility::setPos(mpInstNullPointer, MtVector4(move_pos, 0.0f, 0.0f));
    } else {
        const MtVector2 target = mPos.getTargetPosVec2();
        const f32 length_sq = (move_pos - target).lengthSq();
        if (length_sq > 0.0f) {
            if (length_sq > 90000.0f) {
                mPos.start(move_pos, 4.0f);
            } else {
                if (static_cast<f32>(frame) > 0.0f) {
                    mPos.start(move_pos, static_cast<f32>(frame));
                } else {
                    mPos.mPos = move_pos;
                    mPos.mTimer = 0.0f;
                }
            }
        }
    }
    if (mIsDrawGuide) {
        cGUIUtility::setPos(mpInstNullGuide, MtVector4(move_pos, 0.0f, 0.0f));
    }
    mHideTimer = 0.0f;
    setDraw(true);
}

void uGUIPointer::hideReq(u32 uPrio) {
    if (uPrio < mRequestHidePrio) {
        mRequestHidePrio = uPrio;
    }
}

void uGUIPointer::pickItem(cItemParam* pParam, u32 uPrio) {
    mIcon.uGUIBase::cReferenceUIIconItem::setIconFromParam(pParam);
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullItemIcon), true);
    mIsCatch = true;
    mOffset.x = elf_pick_offset_25b1458.x;
    mOffset.y = elf_pick_offset_25b1458.y;
    setPointerPos(mBasePos, 4);
    mRequestIconPrio = uPrio;
    mDrawIconFlag = 1;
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

void uGUIPointer::pickSkill(u32 skill_id, u32 type, u32 lv, u32 uPrio) {
    mSkillIcon.mType = static_cast<cReferenceUIIconSkill::TYPE>(type);
    mSkillIcon.setImage(skill_id);
    mSkillIcon.setLevel(lv);
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullSkillIcon), true);
    mOffset.x = elf_pick_offset_25b1458.x;
    mOffset.y = elf_pick_offset_25b1458.y;
    setPointerPos(mBasePos, 4);
    mRequestIconPrio = uPrio;
    mDrawIconFlag = 2;
}

void uGUIPointer::setGuide(MT_CTSTR msg, u32 uPrio, nKeyCustom::KB_CUSTOM keyCustom) {
    mGuideMsg = msg;
    mGuideKeyCustom = keyCustom;
    setObjectMessage(mpObjMsgGuide, msg, 0, false);
    const f32 base_size = mpObjMsgGuide ? mpObjMsgGuide->getMessageWidth() : 0.0f;
    if (keyCustom != nKeyCustom::KEY_CUSTOM_NOTHING) {
        const f32 icon_size = 16.0f;
        const f32 size = base_size + icon_size;
        setGuideSize(size);
        cGUIUtility::setPosX(mpObjMsgGuide, icon_size * 0.5f);
        nGUIExt::StringKeyCustomIconTag icon_tag;
        cGUIUtility::getKeyIconTag(icon_tag, keyCustom, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
        setObjectMessage(mpObjMsgGuideButton, icon_tag.ptr(), 0, false);
        cGUIUtility::setPosX(mpObjMsgGuideButton, (icon_size - base_size) * 0.5f);
    } else {
        setGuideSize(base_size);
        cGUIUtility::setPosX(mpObjMsgGuide, 0.0f);
        setObjectMessage(mpObjMsgGuideButton, "", 0, false);
    }
    const MtVector2 pos = mBasePos + mOffset;
    cGUIUtility::setPos(mpInstNullGuide, MtVector4(pos.x, pos.y, 0.0f, 0.0f));
    cGUIUtility::setPosY(mpInstAnimGuide, mGuideMsgHeight);
    setInstanceVisible(mpInstAnimGuide, true);
    mRequestGuidePrio = uPrio;
    mIsDrawGuide = true;
}

void uGUIPointer::setGuideMsg(MT_CTSTR msg, u32 height_type, nKeyCustom::KB_CUSTOM keyCustom, bool isForceDraw) {
    mUpdateGuideMsg = msg;
    mUpdateGuideKeyCustom = keyCustom;
    mGuideMsgHeight = height_type == 0 ? mGuideMsgHeightDefault : mGuideMsgHeightHigh;
    mIsForceDrawGuide = isForceDraw;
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

void uGUIPointer::updateGuideMsg(u32 uPrio) {
    if (!mIsDrawGuide || mUpdateGuideMsg != mGuideMsg) {
        setGuide(mUpdateGuideMsg.ptr(), uPrio, mUpdateGuideKeyCustom);
    }
}

void uGUIPointer::setPosRequest(const MtVector2& pos, u32 uPrio, u32 uUnitPrioGrp, const MtVector2& popTarget) {
    setPopTarget(popTarget, uPrio);
    if (mRequestPrio >= uPrio) {
        mRequestPos = pos;
        mRequestPrio = uPrio;
        mRequestUnitPrioGrp = uUnitPrioGrp;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse() && mIsCatch) {
        MtPoint req_pos;
        sMouse::TYPE MouseType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
        req_pos = sMouse::getInstance()->getPosition(MouseType);
        mRequestPos = MtVector2(req_pos.x, req_pos.y);
    }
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

const MtDTI& uGUIPointer::getDTI() const {
    return uGUIPointer::DTI;
}

