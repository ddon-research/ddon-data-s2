// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICharaEditPartsWrap.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cEditParam.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterEdit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "rSndPitchLimit.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacterEdit.h"
#include "uGUIBase.h"
#include "uGUICharacterEdit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUICharaEditPartsWrap::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap;
}

MtObject* uGUICharaEditPartsWrap::cDupliObjectBase::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cDupliObjectBase;
}

MtObject* uGUICharaEditPartsWrap::cPartsBase::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsBase;
}

void* uGUICharaEditPartsWrap::cPartsBase::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsBase::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsBase::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsDupliBase::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsDupliBase;
}

MtObject* uGUICharaEditPartsWrap::cPartsSlider::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsSlider;
}

void* uGUICharaEditPartsWrap::cPartsSlider::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsSlider::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsSlider::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsPulldown::MyDTI::newInstance() const {
    return new (16u) cPartsPulldown;
}

void* uGUICharaEditPartsWrap::cPartsPulldown::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsPulldown::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsPulldown::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsImage::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsImage;
}

void* uGUICharaEditPartsWrap::cPartsImage::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsImage::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsImage::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsImage::cObject::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsImage::cObject;
}

void* uGUICharaEditPartsWrap::cPartsImage::cObject::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsImage::cObject::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsImage::cObject::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsColor::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsColor;
}

void* uGUICharaEditPartsWrap::cPartsColor::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsColor::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsColor::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsColor::cObject::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsColor::cObject;
}

void* uGUICharaEditPartsWrap::cPartsColor::cObject::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsColor::cObject::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsColor::cObject::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsColorEye::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsColorEye;
}

void* uGUICharaEditPartsWrap::cPartsColorEye::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsColorEye::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsColorEye::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsColorHairAll::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsColorHairAll;
}

void* uGUICharaEditPartsWrap::cPartsColorHairAll::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsColorHairAll::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsColorHairAll::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsHList::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsHList;
}

MtObject* uGUICharaEditPartsWrap::cPartsMask::MyDTI::newInstance() const {
    return new (16u) cPartsMask;
}

void* uGUICharaEditPartsWrap::cPartsMask::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsMask::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsMask::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsRadioButton::MyDTI::newInstance() const {
    return new (16u) cPartsRadioButton;
}

void* uGUICharaEditPartsWrap::cPartsRadioButton::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsRadioButton::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsRadioButton::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsRadioSlider::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsRadioSlider;
}

void* uGUICharaEditPartsWrap::cPartsRadioSlider::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsRadioSlider::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsRadioSlider::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cPartsMyName::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cPartsMyName;
}

void* uGUICharaEditPartsWrap::cPartsMyName::operator new(size_t sz, u32 align) {
    return uGUICharaEditPartsWrap::cPartsMyName::getAllocator()->memAlloc(sz, align, uGUICharaEditPartsWrap::cPartsMyName::DTI.getID());
}

MtObject* uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::MyDTI::newInstance() const {
    return new (16u) uGUICharaEditPartsWrap::cReferenceUIEditSliderExt;
}

MtObject* uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::MyDTI::newInstance() const {
    return new (16u) cReferenceUIRadioButtonExt;
}

void uGUICharaEditPartsWrap::setup() {
    this->uGUIBase::setup();
}

void uGUICharaEditPartsWrap::move() {
    this->uGUIBase::move();
}

void uGUICharaEditPartsWrap::kill() {
    this->uGUIBase::kill();
}

void uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr(s32 n, bool bInit) {
    if (mIsSliderLock) {
        setObjectMessage(mpMsgNum, "", 0, false);
        return;
    }
    switch (mEditType) {
    case nCharacterEdit::EDIT_TYPE_HEIGHT: {
        if (mpCharacterEdit == nullptr) {
            return;
        }
        cEditValue* pValue = mpCharacterEdit->getEditValueParameter(nCharacterEdit::EDIT_TYPE_HEIGHT, mpCharacterEdit->getEditParam());
        if (pValue == nullptr) {
            return;
        }
        f32 strVal = rCharacterEdit::fromSliderEx(getSliderPos(), mMinVal, mMaxVal, static_cast<u32>(mDiv));
        MtString str;
        str.format("%.1f", strVal);
        setObjectMessage(mpMsgNum, str, 0, false);
        break;
    }
    case nCharacterEdit::EDIT_TYPE_VOICE: {
        u32 pitch = n;
        if (pitch >= VOICE_PITCH_MAX) {
            pitch = VOICE_PITCH_MAX;
        }
        u32 gmdId = VOICE_PITCH_START + pitch;
        uGUICharacterEdit* pOwnerUI = static_cast<uGUICharacterEdit*>(mpUnit);
        if (pOwnerUI == nullptr) {
            return;
        }
        setObjectMessage(mpMsgNum, pOwnerUI->getGMDMsg(gmdId, 0), 0, false);
        break;
    }
    default:
        cReferenceUIEditSlider::setMsgNumStr(n, bInit);
        break;
    }
}

void uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setOwner(uGUICharaEditPartsWrap::cPartsBase* pParts, uGUICharacterEdit* pGuiCharaEdit, uCharacterEdit* pCharacterEdit) {
    mpOwnerParts = pParts;
    mpGUICharacterEdit = pGuiCharaEdit;
    mpCharacterEdit = pCharacterEdit;
}

void uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setValRange(f32 minVal, f32 maxVal) {
    mMinVal = minVal;
    mMaxVal = maxVal;
}

uGUICharaEditPartsWrap::cPartsBase::cPartsBase() : mPos(MtVector2::Zero), mNowPos(MtVector2::Zero) {
    mEditType.fill(0);
    mpOrgNull = nullptr;
    mFocus = false;
    mOldFocus = false;
    mIsClose = false;
    mChildArray.setAutoDelete(true);
    mVisibleSizeY = 4;
    mAddRetIdx = 0.0f;
    mpGuiCharacterEdit = nullptr;
    mpCharacterEdit = nullptr;
    mExitTyep = 0;
    mpBottunCtrl_PrSub = nullptr;
}

void uGUICharaEditPartsWrap::cPartsDupliBase::deleteInstance(uGUICharacterEdit* pUnit) {
    if (pUnit != nullptr) {
        pUnit->_deleteDuplicateInstance(&mArray);
    }
    cPartsBase::deleteInstance(pUnit);
}

void uGUICharaEditPartsWrap::cPartsBase::deleteInstance(uGUICharacterEdit* pUnit) {
    if (mInst.mpUnit == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48)) == 0) {
        return;
    }
    mInst.mpUnit->deleteDuplicateInstance(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48)));
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 56) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = 0;
}

__attribute__((noinline)) uGUICharaEditPartsWrap::cPartsSlider::~cPartsSlider() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsSlider::~cPartsSlider")
    /* stub */
}

uGUICharaEditPartsWrap::cPartsMask::~cPartsMask() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsMask::~cPartsMask")
    /* stub */
}

__attribute__((noinline)) uGUICharaEditPartsWrap::cPartsRadioButton::~cPartsRadioButton() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsRadioButton::~cPartsRadioButton")
    /* stub */
}

__attribute__((noinline)) uGUICharaEditPartsWrap::cPartsRadioSlider::~cPartsRadioSlider() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsRadioSlider::~cPartsRadioSlider")
    /* stub */
}

uGUICharaEditPartsWrap::cPartsBase::~cPartsBase() {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpBottunCtrl_PrSub != nullptr) {
            mpGuiCharacterEdit->deleteControl(mpBottunCtrl_PrSub);
        }
    }
}

void uGUICharaEditPartsWrap::cPartsBase::update() {
    mOldFocus = mFocus;
    f32 delta = mpGuiCharacterEdit != nullptr ? mpGuiCharacterEdit->getDeltaTime() : 1.0f;
    mMovePos.update(delta);
    mInst.setRefPositionY(mMovePos.getPosVec2().y);
    if (getDTI().getID() == cPartsImage::DTI.getID() ||
        getDTI().getID() == cPartsColor::DTI.getID() ||
        getDTI().getID() == cPartsColorEye::DTI.getID() ||
        getDTI().getID() == cPartsColorHairAll::DTI.getID() ||
        getDTI().getID() == cPartsRadioSlider::DTI.getID()) {
        if (mpGuiCharacterEdit != nullptr && isFocus()) {
            mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_SELECTING, false);
        }
    }
    if (getDTI().getID() == cPartsSlider::DTI.getID()) {
        if (mpGuiCharacterEdit != nullptr && isFocus()) {
            mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, false);
        }
    }
}

void uGUICharaEditPartsWrap::cPartsBase::setOrgInst(cGUIInstNull* pNull) {
    mpOrgNull = pNull;
    if (pNull == nullptr) {
        return;
    }
    pNull->setVisible(false);
}

void uGUICharaEditPartsWrap::cPartsBase::setOwner(uGUICharacterEdit* pOwner, uCharacterEdit* pEdit) {
    mpGuiCharacterEdit = pOwner;
    mpCharacterEdit = pEdit;
}

uGUICharaEditPartsWrap::cPartsBase* uGUICharaEditPartsWrap::cPartsBase::getChildParts(u32 i) const {
    if (i < mChildArray.mLength) {
        return static_cast<cPartsBase*>(mChildArray.mpArray[i]);
    } else {
        return static_cast<cPartsBase*>(*mChildArray.mpArray);
    }
}

u32 uGUICharaEditPartsWrap::cPartsBase::getEditActiveTypeNum() const {
    u32 count = 0;
    const u32 typeNum = getEditTypeNum();
    for (u32 i = 0; i < typeNum; i++) {
        if (static_cast<s32>(getEditType(i)) != 0) {
            count++;
        }
    }
    return count;
}

void uGUICharaEditPartsWrap::cPartsBase::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 length = mChildArray.mLength;
    if (length != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (length != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsBase::callbackEditDefault() {
    u32 length = mChildArray.mLength;
    if (length != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (length != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsBase::moveInputPartsAlways() {
    if (mpBottunCtrl_PrSub == nullptr) {
        return;
    }
    mpBottunCtrl_PrSub->execute();
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsDecide(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(90u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsMouseClick(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(90u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsMouseW(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_WHEEL_BACK) {
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(96u);
            }
        }
    } else {
        if (msg->reason == nGUIExt::MOUSE_WHEEL_FORWARD) {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(95u);
                }
            }
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsMouseOver(cControl::Message* msg) {
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsCancel(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(91u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsMoveH(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(92u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsBase::evCtrlPartsMoveV(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(93u);
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsBase::moveEventParts(u32 inputEvent) {
    switch (inputEvent - 89u) {
        case 0:
        {
            evInputPartsOpen();
            break;
        }
        case 1:
        {
            evInputPartsDecide();
            sSound* t0 = sSound::getInstance();
            static_cast<sSoundExt*>(t0)->requestSe(mpGuiCharacterEdit->getSoundRes(), 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            break;
        }
        case 2:
        {
            evInputPartsClose();
            sSound* t1 = sSound::getInstance();
            static_cast<sSoundExt*>(t1)->requestSe(mpGuiCharacterEdit->getSoundRes(), 3u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            break;
        }
        case 3:
        {
            evInputPartsMoveH();
            sSound* t2 = sSound::getInstance();
            if (mpGuiCharacterEdit != nullptr) {
                static_cast<sSoundExt*>(t2)->requestSe(mpGuiCharacterEdit->getSoundRes(), 1u, reinterpret_cast<uintptr>(mpGuiCharacterEdit), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            } else {
                static_cast<sSoundExt*>(t2)->requestSe(static_cast<rSoundRequest*>(nullptr), 1u, 0ul, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            break;
        }
        case 4:
        {
            evInputPartsMoveV();
            sSound* t2 = sSound::getInstance();
            if (mpGuiCharacterEdit != nullptr) {
                static_cast<sSoundExt*>(t2)->requestSe(mpGuiCharacterEdit->getSoundRes(), 1u, reinterpret_cast<uintptr>(mpGuiCharacterEdit), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            } else {
                static_cast<sSoundExt*>(t2)->requestSe(static_cast<rSoundRequest*>(nullptr), 1u, 0ul, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            break;
        }
        case 5:
        {
            evInputPartsMouseOver();
            sSound* t2 = sSound::getInstance();
            if (mpGuiCharacterEdit != nullptr) {
                static_cast<sSoundExt*>(t2)->requestSe(mpGuiCharacterEdit->getSoundRes(), 1u, reinterpret_cast<uintptr>(mpGuiCharacterEdit), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            } else {
                static_cast<sSoundExt*>(t2)->requestSe(static_cast<rSoundRequest*>(nullptr), 1u, 0ul, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICharaEditPartsWrap::cPartsBase::evInputPartsDecide() {
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, false);
}

void uGUICharaEditPartsWrap::cPartsBase::evInputPartsClose() {
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    mpGuiCharacterEdit->evCloseSubChild();
}

void uGUICharaEditPartsWrap::cPartsBase::setPos(const MtVector2& pos, bool instantly) {
    if (!(mPos == pos)) {
        mPos = pos;
        if (instantly) {
            mMovePos.setPos(pos);
        }
        mMovePos.start(pos, 4.0f);
    }
}

void uGUICharaEditPartsWrap::cPartsBase::evClose(bool isClose) {
    s32 i = 0;
    if (static_cast<int>(mChildArray.mLength) > 0) {
        do {
            static_cast<cPartsBase*>(mChildArray.getBuffer()[i])->evClose(isClose);
            i += 1;
        } while (i < static_cast<int>(mChildArray.mLength));
    }
}

uGUICharaEditPartsWrap::cPartsImage::cPartsImage() {
    mSelect = 0;
    mSelectOld = 0;
    mpCtrlMat = nullptr;
    mIsFirstFrame = true;
}

uGUICharaEditPartsWrap::cPartsImage::~cPartsImage() {
    if (mpGuiCharacterEdit != nullptr && mpGuiCharacterEdit->isEnable()) {
        mpGuiCharacterEdit->deleteControl(mpCtrlMat);
    }
}

void uGUICharaEditPartsWrap::cPartsImage::update() {
    if (mpCtrlMat == nullptr) {
        return;
    }
    if (mFocus) {
        if (mOldFocus) {
            mRefScrBar.update();
            const s32 vX = mpCtrlMat->getVisibleTopPosX();
            const s32 vY = mpCtrlMat->getVisibleTopPosY();
            s32 idx = mpCtrlMat->getCurrentPos();
            if (idx < static_cast<s32>(mArray.size())) {
                if (!mIsFirstFrame) {
                    mpUnit->setPointerPosReq(mArray[idx]->getPointerPos(nullptr));
                }
                for (s32 i = 0; i < static_cast<s32>(mArray.size()); i++) {
                    cPartsImage::cObject* pObj = static_cast<cPartsImage::cObject*>(mArray[i]);
                    if (pObj != nullptr) {
                        s32 lY = i / mpCtrlMat->getColumn();
                        pObj->mInst.setRefPositionY(lY * mOffset.y - mRefScrBar.getSliderPos());
                        pObj->setFocus(i == idx);
                        pObj->update();
                    }
                }
                mIsFirstFrame = false;
            }
        }
    } else {
        for (s32 i = 0; i < static_cast<s32>(mArray.size()); i++) {
            cPartsImage::cObject* pObj = static_cast<cPartsImage::cObject*>(mArray[i]);
            if (pObj != nullptr) {
                pObj->setFocus(false);
                pObj->update();
            }
        }
    }
    cPartsBase::update();
}

void uGUICharaEditPartsWrap::cPartsImage::setSelect(s32 idx) {
    mSelectOld = mSelect;
    mSelect = idx;
    if (static_cast<int>(mArray.size()) > 0) {
        u32 v0_0 = mArray.size();
        s32 i = 0;
        u32 v1_0;
        for (;;) {
            cObject* pObj = static_cast<cObject*>(mArray.getBuffer()[i]);
            if (pObj == nullptr) {
                v1_0 = v0_0;
            } else {
                pObj->setSelect(idx == i);
                v1_0 = mArray.size();
            }
            if ((i + 1) < static_cast<int>(v1_0)) {
                v0_0 = v1_0;
                i = i + 1;
            } else {
                break;
            }
        }
    }
}

f32 uGUICharaEditPartsWrap::cPartsImage::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    switch (ev) {
    case nCharacterEdit::PARTS_EVENT_SELECTING: {
        const s32 localIdx = (mpCtrlMat != nullptr) ? mpCtrlMat->getCurrentPos() : 0;
        if (localIdx < static_cast<s32>(mArray.size()) && !mArray[localIdx]->isEnableUID()) {
            return static_cast<f32>(mArray[localIdx]->mUID);
        }
        return static_cast<f32>(localIdx);
    }
    case nCharacterEdit::PARTS_EVENT_DECIDE:
    case nCharacterEdit::PARTS_EVENT_CANCEL:
        if (mSelect < static_cast<s32>(mArray.size()) && !mArray[mSelect]->isEnableUID()) {
            return static_cast<f32>(mArray[mSelect]->mUID);
        }
        return static_cast<f32>(mSelect);
    default:
        break;
    }
    return 0.0f;
}

s32 uGUICharaEditPartsWrap::cPartsImage::findDecidedIndex(s32 editParam) {
    if (mArray.mLength != 0) {
        u32 i = 0;
        do {
            cObject* pObj = static_cast<cObject*>(mArray.getBuffer()[static_cast<int>(i)]);
            if (pObj != nullptr) {
                if (pObj->mImageIdx == editParam) {
                    return static_cast<s32>(i);
                }
            }
            i += 1u;
        } while (i < mArray.mLength);
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsImage::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsImage::setToDecidedPoint() {
    if (mpCharacterEdit == nullptr || mpGuiCharacterEdit == nullptr) {
        return;
    }
    cEditParam* pEditParam = mpCharacterEdit->getEditParam();
    if (pEditParam == nullptr) {
        return;
    }
    s32 param = mpCharacterEdit->getEditParameter(static_cast<nCharacterEdit::EDIT_TYPE>(mEditType[0]), pEditParam);
    s32 offset = mpGuiCharacterEdit->getEditImageOffset(static_cast<nCharacterEdit::EDIT_TYPE>(mEditType[0]), param);
    s32 index = findDecidedIndex(param + offset);
    if (mpCtrlMat != nullptr) {
        mpCtrlMat->setCurrentPos(index, false);
        mRefScrBar.setSliderPos(mpCtrlMat->getVisibleTopPosY() * mOffset.y);
        setSelect(index);
    }
}

void uGUICharaEditPartsWrap::cPartsImage::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsImage::moveInputParts() {
    if (mpCtrlMat != nullptr) {
        mpCtrlMat->execute();
    }
    mRefScrBar.execute(false);
    if (mRefScrBar.isDrag()) {
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(97u);
            }
        }
    } else {
        const s32 dir = mRefScrBar.getWheelMoveDir();
        if (dir > -1) {
            if (dir > 0) {
                if (mpGuiCharacterEdit != nullptr) {
                    if (mpGuiCharacterEdit->mInputEventId == 0) {
                        mpGuiCharacterEdit->setInputEventWrap(96u);
                    }
                }
            }
        } else {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(95u);
                }
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsImage::moveEventParts(u32 inputEvent) {
    this->uGUICharaEditPartsWrap::cPartsBase::moveEventParts(inputEvent);
    if (inputEvent != 95) {
        if (inputEvent == 96) {
            if (mpCtrlMat != nullptr) {
                mpCtrlMat->addVisibleTopPos(-1);
                evInputPartsMoveV();
            }
        }
    } else {
        if (mpCtrlMat != nullptr) {
            mpCtrlMat->addVisibleTopPos(1);
            evInputPartsMoveV();
        }
    }
}

u32 uGUICharaEditPartsWrap::cPartsImage::evCtrlPartsCancel(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(105u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsImage::evCtrlPartsMouseOver(cControl::Message* msg) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
        if (mpCtrlMat != nullptr) {
            mpCtrlMat->setCurrentPos(msg->mouse_hit_id, false);
        }
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(94u);
            }
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsOpen() {
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsDecide() {
    if (mpCtrlMat == nullptr) {
        return;
    }
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    u32 matPos = mpCtrlMat->getCurrentPos();
    setSelect(matPos);
    mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, false);
    if (mSelect != mSelectOld) {
        if (mpGuiCharacterEdit != nullptr) {
            mpGuiCharacterEdit->reqestUndoRedo(static_cast<nCharacterEdit::EDIT_TYPE>(getEditType(0)));
        }
    }
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsClose() {
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    if (mpGuiCharacterEdit->mpOpenParts == nullptr) {
        return;
    }
    mFocus = false;
    mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_CANCEL, false);
    mpGuiCharacterEdit->mpOpenParts->mIsClose = true;
    mpGuiCharacterEdit->mpOpenParts->evClose(true);
    mpGuiCharacterEdit->releaseOpenParts();
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsMoveH() {
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsMoveV() {
    s32 t0 = mpCtrlMat->getVisibleTopPosY();
    mRefScrBar.setSliderPos(mOffset.y * static_cast<float>(t0));
}

void uGUICharaEditPartsWrap::cPartsImage::evInputPartsMouseOver() {
}

uGUICharaEditPartsWrap::cPartsImage::cObject::cObject() {
    mImageIdx = 0;
    mObjectFlag = 0;
    mpObjMouseOver = nullptr;
    mpObjMsg = nullptr;
    mpInstCheck = nullptr;
    mpInstImage = nullptr;
}

void uGUICharaEditPartsWrap::cPartsImage::cObject::deleteInstance() {
    if (mInst.mpUnit == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40)) == 0) {
        return;
    }
    mInst.mpUnit->deleteDuplicateInstance(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40)));
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40) = 0;
}

void uGUICharaEditPartsWrap::cPartsImage::cObject::setFocus(bool b) {
    mFocus = b;
    if ((mObjectFlag & 1u) != 0) {
        if (mpInstImage != nullptr) {
            mpInstImage->setSequenceId(static_cast<u32>((b <= false) ? 1000036 : 1000035));
            if (mpInstImage != nullptr) {
                mpInstImage->setCurrentFrame(static_cast<float>(mImageIdx), true);
            }
        }
    } else {
        if (mpInstImage != nullptr) {
            mpInstImage->setSequenceId(static_cast<u32>((b * 3) + 1));
            if (mpInstImage != nullptr) {
                mpInstImage->setCurrentFrame(static_cast<float>(mImageIdx), true);
            }
        }
    }
}

void uGUICharaEditPartsWrap::cDupliObjectBase::setFocus(bool b) {
    mFocus = b;
}

void uGUICharaEditPartsWrap::cPartsImage::cObject::setImage(s32 idx) {
    mImageIdx = idx;
    if (mpInstImage == nullptr) {
        return;
    }
    mpInstImage->setCurrentFrame(static_cast<float>(idx), true);
}

MtVector2 uGUICharaEditPartsWrap::cPartsImage::cObject::getPointerPos(uGUIBase* pBase) {
    if (mInst.mpUnit != nullptr) {
        return uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstImage), MtVector3::Zero);
    } else {
        return MtVector2::Zero;
    }
}

void uGUICharaEditPartsWrap::cPartsImage::cObject::setSelect(bool b) {
    if (mpInstCheck == nullptr) {
        return;
    }
    mpInstCheck->setVisible(b);
}

void uGUICharaEditPartsWrap::cPartsImage::cObject::update() {
}

uGUICharaEditPartsWrap::cPartsColor::cPartsColor() {
    mSelect = 0;
    mSelectOld = 0;
    mpCtrlMat = nullptr;
    mVisibleSizeY = 5;
}

uGUICharaEditPartsWrap::cPartsColor::~cPartsColor() {
    if (mpGuiCharacterEdit != nullptr && mpGuiCharacterEdit->isEnable()) {
        if (mpCtrlMat != nullptr) {
            mpGuiCharacterEdit->deleteControl(mpCtrlMat);
        }
    }
}

void uGUICharaEditPartsWrap::cPartsColor::update() {
    if (mpCtrlMat == nullptr) {
        return;
    }
    if (mFocus) {
        if (mOldFocus) {
            mRefScrBar.update();
            const s32 vX = mpCtrlMat->getVisibleTopPosX();
            const s32 vY = mpCtrlMat->getVisibleTopPosY();
            s32 idx = mpCtrlMat->getCurrentPos();
            if (idx < static_cast<s32>(mArray.size())) {
                mpUnit->setPointerPosReq(mArray[idx]->getPointerPos(nullptr));
                for (s32 i = 0; i < static_cast<s32>(mArray.size()); i++) {
                    cObject* pObj = static_cast<cObject*>(mArray[i]);
                    if (pObj != nullptr) {
                        s32 lY = i / mpCtrlMat->getColumn();
                        pObj->mInst.setRefPositionY(lY * mOffset.y - mRefScrBar.getSliderPos());
                        pObj->setFocus(i == idx);
                        pObj->setImage(i);
                        pObj->update();
                    }
                }
            }
        }
    } else {
        for (s32 i = 0; i < static_cast<s32>(mArray.size()); i++) {
            cObject* pObj = static_cast<cObject*>(mArray[i]);
            if (pObj != nullptr) {
                pObj->setFocus(false);
                pObj->setImage(i);
                pObj->update();
            }
        }
    }
    cPartsBase::update();
}

void uGUICharaEditPartsWrap::cPartsColor::setSelect(s32 idx) {
    mSelectOld = mSelect;
    mSelect = idx;
    if (static_cast<int>(mArray.size()) > 0) {
        u32 v0_0 = mArray.size();
        int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            cObject* pObj = static_cast<cObject*>(mArray.getBuffer()[i0_3]);
            if (pObj == nullptr) {
                v1_0 = v0_0;
            } else {
                pObj->setSelect(idx == i0_3);
                v1_0 = mArray.size();
            }
            if ((i0_3 + 1) < static_cast<int>(v1_0)) {
                v0_0 = v1_0;
                i0_3 = i0_3 + 1;
            } else {
                break;
            }
        }
        if (static_cast<int>(v1_0) > 0) {
            u32 v3_0 = v1_0;
            int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                cObject* pObj = static_cast<cObject*>(mArray.getBuffer()[i3_3]);
                if (pObj == nullptr) {
                    v4_0 = v3_0;
                } else {
                    if (pObj->mpInstImage == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        pObj->mpInstImage->setCurrentFrame(static_cast<float>(i3_3), true);
                        v4_0 = mArray.size();
                    }
                }
                if ((i3_3 + 1) < static_cast<int>(v4_0)) {
                    v3_0 = v4_0;
                    i3_3 = i3_3 + 1;
                } else {
                    break;
                }
            }
        }
    }
}

f32 uGUICharaEditPartsWrap::cPartsColor::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    switch (ev) {
    case nCharacterEdit::PARTS_EVENT_SELECTING: {
        const s32 localIdx = (mpCtrlMat != nullptr) ? mpCtrlMat->getCurrentPos() : 0;
        if (localIdx < static_cast<s32>(mArray.size()) && !mArray[localIdx]->isEnableUID()) {
            return static_cast<f32>(mArray[localIdx]->mUID);
        }
        return static_cast<f32>(localIdx);
    }
    case nCharacterEdit::PARTS_EVENT_DECIDE:
    case nCharacterEdit::PARTS_EVENT_CANCEL:
        return getSelectCore();
    default:
        break;
    }
    return 0.0f;
}

void uGUICharaEditPartsWrap::cPartsColor::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsColor::setToDecidedPoint() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    cEditParam* pEditParam = mpCharacterEdit->getEditParam();
    if (pEditParam == nullptr) {
        return;
    }
    nCharacterEdit::EDIT_TYPE editType = getDecidePointType();
    s32 param = mpCharacterEdit->getEditParameter(editType, pEditParam);
    if (mpCtrlMat != nullptr) {
        mpCtrlMat->setCurrentPos(param, false);
        mRefScrBar.setSliderPos(mpCtrlMat->getVisibleTopPosY() * mOffset.y);
        setSelect(param);
    }
}

void uGUICharaEditPartsWrap::cPartsColor::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsColor::moveInputParts() {
    if (mpCtrlMat != nullptr) {
        mpCtrlMat->execute();
    }
    mRefScrBar.execute(false);
    if (mRefScrBar.isDrag()) {
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(97u);
            }
        }
    } else {
        const s32 dir = mRefScrBar.getWheelMoveDir();
        if (dir > -1) {
            if (dir > 0) {
                if (mpGuiCharacterEdit != nullptr) {
                    if (mpGuiCharacterEdit->mInputEventId == 0) {
                        mpGuiCharacterEdit->setInputEventWrap(96u);
                    }
                }
            }
        } else {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(95u);
                }
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsColor::moveEventParts(u32 inputEvent) {
    this->uGUICharaEditPartsWrap::cPartsBase::moveEventParts(inputEvent);
    if (inputEvent != 95) {
        if (inputEvent == 96) {
            if (mpCtrlMat != nullptr) {
                mpCtrlMat->addVisibleTopPos(-1);
                evInputPartsMoveV();
            }
        }
    } else {
        if (mpCtrlMat != nullptr) {
            mpCtrlMat->addVisibleTopPos(1);
            evInputPartsMoveV();
        }
    }
}

u32 uGUICharaEditPartsWrap::cPartsColor::evCtrlPartsCancel(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->mInputEventId == 0) {
            mpGuiCharacterEdit->setInputEventWrap(105u);
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsColor::evCtrlPartsMouseOver(cControl::Message* msg) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
        if (mpCtrlMat != nullptr) {
            mpCtrlMat->setCurrentPos(msg->mouse_hit_id, false);
        }
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(94u);
            }
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsColor::evInputPartsOpen() {
    setToDecidedPoint();
}

void uGUICharaEditPartsWrap::cPartsColor::evInputPartsDecide() {
    if (mpCtrlMat == nullptr) {
        return;
    }
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    u32 matPos = mpCtrlMat->getCurrentPos();
    setSelect(matPos);
    mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, false);
    if (mSelect != mSelectOld) {
        if (mpGuiCharacterEdit != nullptr) {
            mpGuiCharacterEdit->reqestUndoRedo(static_cast<nCharacterEdit::EDIT_TYPE>(getEditType(0)));
        }
    }
}

void uGUICharaEditPartsWrap::cPartsColor::evInputPartsClose() {
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    if (mpGuiCharacterEdit->mpOpenParts == nullptr) {
        return;
    }
    mFocus = false;
    mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_CANCEL, false);
    mpGuiCharacterEdit->mpOpenParts->mIsClose = true;
    mpGuiCharacterEdit->mpOpenParts->evClose(true);
    mpGuiCharacterEdit->releaseOpenParts();
}

void uGUICharaEditPartsWrap::cPartsColor::evInputPartsMoveV() {
    s32 t0 = mpCtrlMat->getVisibleTopPosY();
    mRefScrBar.setSliderPos(mOffset.y * static_cast<float>(t0));
}

nCharacterEdit::EDIT_TYPE uGUICharaEditPartsWrap::cPartsColor::getDecidePointType() const {
    return static_cast<nCharacterEdit::EDIT_TYPE>(mEditType.elems[0]);
}

uGUICharaEditPartsWrap::cPartsColor::cObject::cObject() {
    mpObjMouseOver = nullptr;
    mpInstCheck = nullptr;
    mpInstImage = nullptr;
    mpTex = nullptr;
}

void uGUICharaEditPartsWrap::cPartsColor::cObject::deleteInstance() {
    if (mInst.mpUnit == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40)) == 0) {
        return;
    }
    mInst.mpUnit->deleteDuplicateInstance(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40)));
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40) = 0;
}

void uGUICharaEditPartsWrap::cPartsColor::cObject::setFocus(bool b) {
    mFocus = b;
    if (mpInstImage != nullptr) {
        mpInstImage->setSequenceId(static_cast<u32>(!b ? 6 : 4));
    }
    if (mpTex == nullptr) {
        return;
    }
    mpTex->setColor(mColor, 0u);
    mpTex->setColor(mColor, 1u);
    mpTex->setColor(mColor, 2u);
    mpTex->setColor(mColor, 3u);
}

MtVector2 uGUICharaEditPartsWrap::cPartsColor::cObject::getPointerPos(uGUIBase* pBase) {
    if (mInst.mpUnit != nullptr) {
        return uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstImage), MtVector3::Zero);
    } else {
        return MtVector2::Zero;
    }
}

void uGUICharaEditPartsWrap::cPartsColor::cObject::setSelect(bool b) {
    if (mpInstCheck == nullptr) {
        return;
    }
    mpInstCheck->setVisible(b);
}

void uGUICharaEditPartsWrap::cPartsColor::cObject::update() {
}

uGUICharaEditPartsWrap::cPartsColorEye::cPartsColorEye() {
    mLeftEyeDef = 0;
    mRightEyeDef = 0;
    mIsLeftEdit = false;
    mIsRightEdit = false;
}

void uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen() {
    setToDecidedPoint();
    if (mpCharacterEdit == nullptr) {
        return;
    }
    cEditParam* pEditParam = mpCharacterEdit->getEditParam();
    if (pEditParam == nullptr) {
        return;
    }
    if (mIsLeftEdit) {
        mLeftEyeDef = mpCharacterEdit->getEditParameter(nCharacterEdit::EDIT_TYPE_EYE_COLOR_L, pEditParam);
    }
    if (!mIsRightEdit) {
        return;
    }
    mRightEyeDef = mpCharacterEdit->getEditParameter(nCharacterEdit::EDIT_TYPE_EYE_COLOR_R, pEditParam);
}

void uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsDecide() {
    this->uGUICharaEditPartsWrap::cPartsColor::evInputPartsDecide();
    if (mIsLeftEdit) {
        mLeftEyeDef = mSelect;
    }
    if (!mIsRightEdit) {
        return;
    }
    mRightEyeDef = mSelect;
}

void uGUICharaEditPartsWrap::cPartsColorEye::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
    if (mIsLeftEdit) {
        mLeftEyeDef = mSelect;
    }
    if (mIsRightEdit) {
        mRightEyeDef = mSelect;
    }
}

void uGUICharaEditPartsWrap::cPartsColorEye::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
    if (mIsLeftEdit) {
        mLeftEyeDef = mSelect;
    }
    if (mIsRightEdit) {
        mRightEyeDef = mSelect;
    }
}

f32 uGUICharaEditPartsWrap::cPartsColorEye::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    switch (ev) {
    case nCharacterEdit::PARTS_EVENT_SELECTING: {
        const s32 localIdx = (mpCtrlMat != nullptr) ? mpCtrlMat->getCurrentPos() : 0;
        if (localIdx < static_cast<s32>(mArray.size()) && !mArray[localIdx]->isEnableUID()) {
            return static_cast<f32>(mArray[localIdx]->mUID);
        }
        return static_cast<f32>(localIdx);
    }
    case nCharacterEdit::PARTS_EVENT_DECIDE:
        if (mSelect < static_cast<s32>(mArray.size()) && !mArray[mSelect]->isEnableUID()) {
            return static_cast<f32>(mArray[mSelect]->mUID);
        }
        return static_cast<f32>(mSelect);
    case nCharacterEdit::PARTS_EVENT_CANCEL:
        switch (idx) {
        case 0:
            return static_cast<f32>(mLeftEyeDef);
        case 1:
            return static_cast<f32>(mRightEyeDef);
        default:
            break;
        }
        break;
    default:
        break;
    }
    return 0.0f;
}

nCharacterEdit::EDIT_TYPE uGUICharaEditPartsWrap::cPartsColorEye::getDecidePointType() const {
    if (mIsLeftEdit) {
        if (mIsRightEdit) {
            return static_cast<nCharacterEdit::EDIT_TYPE>(mEditType.elems[1]);
        }
    }
    return static_cast<nCharacterEdit::EDIT_TYPE>(mEditType.elems[0]);
}

uGUICharaEditPartsWrap::cPartsColorHairAll::cPartsColorHairAll() {
    for (u32 i = 0; i < nCharacterEdit::EDIT_HAIR_COLOR_NUM; i++) {
        mEditValueDefault[i] = 0.0f;
    }
}

f32 uGUICharaEditPartsWrap::cPartsColorHairAll::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    s32 v3_0;
    s32 v4_1;
    float v5_3;
    if (ev != nCharacterEdit::PARTS_EVENT_DECIDE) {
        if (ev != nCharacterEdit::PARTS_EVENT_SELECTING) {
            if (ev == nCharacterEdit::PARTS_EVENT_CANCEL) {
                return mEditValueDefault[idx];
            } else {
                v5_3 = 0.0f;
                return v5_3;
            }
        } else {
            s32 v1_0;
            if (mpCtrlMat == nullptr) {
                v1_0 = 0;
            } else {
                v1_0 = mpCtrlMat->getCurrentPos();
            }
            if (v1_0 >= static_cast<int>(mArray.mLength)) {
                return static_cast<float>(v1_0);
            }
            if (static_cast<cDupliObjectBase*>(mArray.getBuffer()[v1_0])->isEnableUID()) {
                return static_cast<float>(v1_0);
            } else {
                v4_1 = static_cast<cDupliObjectBase*>(mArray.getBuffer()[v1_0])->mUID;
                goto region_a1bc26;
            }
        }
    } else {
        v3_0 = mSelect;
        if (v3_0 < static_cast<int>(mArray.mLength)) {
            if (!static_cast<cDupliObjectBase*>(mArray.getBuffer()[v3_0])->isEnableUID()) {
                v4_1 = static_cast<cDupliObjectBase*>(mArray.getBuffer()[v3_0])->mUID;
                goto region_a1bc26;
            }
        }
    }
    v4_1 = v3_0;
    region_a1bc26:;
    v5_3 = static_cast<float>(v4_1);
    return v5_3;
}

void uGUICharaEditPartsWrap::cPartsColorHairAll::evInputPartsDecide() {
    this->uGUICharaEditPartsWrap::cPartsColor::evInputPartsDecide();
    if (mSelect < static_cast<int>(mArray.mLength)) {
        if (static_cast<cDupliObjectBase*>(mArray.getBuffer()[mSelect])->isEnableUID()) {
            mEditValueDefault[0] = static_cast<float>(static_cast<int>(static_cast<float>(mSelect)));
        } else {
            mEditValueDefault[0] = static_cast<float>(static_cast<int>(static_cast<float>(static_cast<cDupliObjectBase*>(mArray.getBuffer()[mSelect])->mUID)));
        }
    } else {
        mEditValueDefault[0] = static_cast<float>(static_cast<int>(static_cast<float>(mSelect)));
    }
    mEditValueDefault[1] = mEditValueDefault[0];
    mEditValueDefault[2] = mEditValueDefault[1];
}

void uGUICharaEditPartsWrap::cPartsColorHairAll::evInputPartsOpen() {
    setToDecidedPoint();
    uCharacterEdit* t0 = mpCharacterEdit;
    mEditValueDefault[0] = static_cast<float>(static_cast<int>(t0->getEditValue(nCharacterEdit::EDIT_TYPE_HAIR_COLOR, t0->getEditParam())));
    uCharacterEdit* t1 = mpCharacterEdit;
    mEditValueDefault[1] = static_cast<float>(static_cast<int>(t1->getEditValue(nCharacterEdit::EDIT_TYPE_EYEBLOW_COLOR, t1->getEditParam())));
    uCharacterEdit* t2 = mpCharacterEdit;
    mEditValueDefault[2] = static_cast<float>(static_cast<int>(t2->getEditValue(nCharacterEdit::EDIT_TYPE_BEARD_COLOR, t2->getEditParam())));
}

void uGUICharaEditPartsWrap::cPartsColorHairAll::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
    if (mpCharacterEdit != nullptr) {
        mEditValueDefault[0] = mpCharacterEdit->getEditValue(nCharacterEdit::EDIT_TYPE_HAIR_COLOR, undoData.mpEditParam);
        mEditValueDefault[1] = mpCharacterEdit->getEditValue(nCharacterEdit::EDIT_TYPE_EYEBLOW_COLOR, undoData.mpEditParam);
        mEditValueDefault[0] = mpCharacterEdit->getEditValue(nCharacterEdit::EDIT_TYPE_BEARD_COLOR, undoData.mpEditParam);
    }
}

void uGUICharaEditPartsWrap::cPartsColorHairAll::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    setToDecidedPoint();
    uCharacterEdit* t0 = mpCharacterEdit;
    if (t0 != nullptr) {
        mEditValueDefault[0] = t0->getEditValue(nCharacterEdit::EDIT_TYPE_HAIR_COLOR, t0->getEditParam());
        uCharacterEdit* t1 = mpCharacterEdit;
        mEditValueDefault[1] = t1->getEditValue(nCharacterEdit::EDIT_TYPE_EYEBLOW_COLOR, t1->getEditParam());
        uCharacterEdit* t2 = mpCharacterEdit;
        mEditValueDefault[0] = t2->getEditValue(nCharacterEdit::EDIT_TYPE_BEARD_COLOR, t2->getEditParam());
    }
}

void uGUICharaEditPartsWrap::cPartsMask::update() {
    cPartsBase::update();
    s32 sizeU = cGUIUtility::getSize(mpTexTop).y;
    mMoveSize.update(sMain::getInstance()->getDeltaTime());
    cGUIUtility::setSizeY(mpTexCenter, mMoveSize.getPos());
    cGUIUtility::setPosY(mpTexTop, 0.0f);
    cGUIUtility::setPosY(mpTexCenter, sizeU);
    cGUIUtility::setPosY(mpTexBottom, sizeU + mMoveSize.getPos());
}

void uGUICharaEditPartsWrap::cPartsMask::setMaskSizeY(s32 n) {
    s32 sizeU = cGUIUtility::getSize(mpTexTop).y;
    s32 sizeD = cGUIUtility::getSize(mpTexBottom).y;
    s32 size = n - sizeU - sizeD;
    if (size < 0) {
        size = 0;
    }
    mMoveSize.start(size, 2.0f);
    mMaskSize = size;
}

void uGUICharaEditPartsWrap::cPartsMask::evClose(bool isClose) {
    cPartsBase::evClose(isClose);
    mMoveSize.setPos(0.0f);
}

void uGUICharaEditPartsWrap::cPartsMask::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsMask::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsMask::moveInputParts() {
    if (mpGuiCharacterEdit && mpGuiCharacterEdit->mpOpenParts && mChildArray.length()) {
        callChildInputParts(0, false);
    }
}

void uGUICharaEditPartsWrap::cPartsMask::moveEventParts(u32 inputEvent) {
    if (mpGuiCharacterEdit && mChildArray.length()) {
        cPartsBase* t0 = mChildArray[0];
        if (t0) {
            t0->moveEventParts(inputEvent);
        }
    }
}

MtVector2 uGUICharaEditPartsWrap::cPartsHList::getPointerPos(uGUIBase* pBase) {
    if (pBase != nullptr) {
        return uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstance), MtVector3::Zero);
    } else {
        return MtVector2::Zero;
    }
}

MtVector2 uGUICharaEditPartsWrap::cPartsBase::getPointerPos(uGUIBase* pBase) {
    return MtVector2::Zero;
}

void uGUICharaEditPartsWrap::cPartsRadioButton::update() {
    mRefRadioButton.uGUIBase::cReferenceUIRadioButton::setFocus(mFocus);
    if (mFocus) {
        if (mOldFocus) {
            (&mRefRadioButton)->update();
        }
        this->uGUICharaEditPartsWrap::cPartsBase::update();
        return;
    }
    if (mRefRadioButton.mArray.mLength == 0) {
        this->uGUICharaEditPartsWrap::cPartsBase::update();
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<uGUIBase::cReferenceUIRadioButton::cObject*>(mRefRadioButton.mArray.getBuffer()[static_cast<int>(i3)])->setFocus(false);
        i3 += 1u;
    } while (i3 < mRefRadioButton.mArray.mLength);
    this->uGUICharaEditPartsWrap::cPartsBase::update();
}

s32 uGUICharaEditPartsWrap::cPartsRadioButton::getNextY() {
    if (mRefRadioButton.mpCtrl != nullptr) {
        if (mRefRadioButton.mpCtrl->getItemNum() != 0) {
            return static_cast<int>(mRefRadioButton.mNextOffset.y * static_cast<float>(mRefRadioButton.mpCtrl->getItemNum() - 1));
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsRadioButton::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    uCharacterEdit* t0 = mpCharacterEdit;
    if (t0 != nullptr) {
        s32 t1 = getEditType(0);
        s32 t2 = t0->getEditParameter(static_cast<nCharacterEdit::EDIT_TYPE>(t1), mpCharacterEdit->getEditParam());
        mRefRadioButton.setSelect(static_cast<int>(static_cast<float>(t2) - mAddRetIdx), true);
    } else {
        mRefRadioButton.setSelect(0, true);
    }
}

void uGUICharaEditPartsWrap::cPartsRadioButton::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    uCharacterEdit* t0 = mpCharacterEdit;
    if (t0 != nullptr) {
        s32 t1 = getEditType(0);
        s32 t2 = t0->getEditParameter(static_cast<nCharacterEdit::EDIT_TYPE>(t1), mpCharacterEdit->getEditParam());
        mRefRadioButton.setSelect(static_cast<int>(static_cast<float>(t2) - mAddRetIdx), true);
    } else {
        mRefRadioButton.setSelect(0, true);
    }
}

void uGUICharaEditPartsWrap::cPartsRadioButton::moveInputParts() {
    mRefRadioButton.uGUIBase::cReferenceUIRadioButton::execute();
}

void uGUICharaEditPartsWrap::cPartsRadioButton::moveEventParts(u32 inputEvent) {
    this->uGUICharaEditPartsWrap::cPartsBase::moveEventParts(inputEvent);
}

void uGUICharaEditPartsWrap::cPartsRadioButton::evInputPartsDecide() {
    if (mRefRadioButton.mpCtrl != nullptr) {
        mRefRadioButton.setSelect(mRefRadioButton.mpCtrl->getCurrentPos(), true);
    } else {
        mRefRadioButton.setSelect(0, true);
    }
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_DECIDE, true);
}

uGUICharaEditPartsWrap::cPartsMyName::cPartsMyName() {
    mNameInputRno = NAME_INPUT_SELECT;
    mEdit = nGUIExt::CHARA_EDIT_NONE;
    mpBottonCtrl = nullptr;
    mpCtrlV = nullptr;
    mpAnim = nullptr;
    mpCheckMarks.elems[1] = nullptr;
    mpCheckMarks.elems[0] = nullptr;
    mpMsgNameCheck = nullptr;
}

uGUICharaEditPartsWrap::cPartsMyName::~cPartsMyName() {
    if (mpGuiCharacterEdit != nullptr) {
        mpGuiCharacterEdit->resetNameInput();
    }
    if (mpGuiCharacterEdit != nullptr && mpGuiCharacterEdit->isEnable()) {
        if (mpCtrlV != nullptr) {
            mpGuiCharacterEdit->deleteControl(mpCtrlV);
        }
        if (mpBottonCtrl != nullptr) {
            mpGuiCharacterEdit->deleteControl(mpBottonCtrl);
        }
    }
}

void uGUICharaEditPartsWrap::cPartsMyName::update() {
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    
    mTextFirst.update();
    mTextLast.update();
    
    if (mpGuiCharacterEdit != nullptr) {
        mpGuiCharacterEdit->resetNameInput();
    }
    
    switch (mNameInputRno) {
    case NAME_INPUT_SELECT:
        mTextFirst.setFocus(false);
        mTextLast.setFocus(false);
    
        checkNameInvalid();
    
        if (mpCtrlV != nullptr) {
            mpCtrlV->setFocus(isFocus());
    
            switch (mpCtrlV->getCurrentPos()) {
            case 0:
                mTextFirst.setFocus(true);
                break;
            case 1:
                mTextLast.setFocus(true);
                break;
            default:
                break;
            }
        }
    
        if (isFocus()) {
            mpUnit->setPointerPosReq(getPointerPos(mpUnit));
        }
        break;
    case NAME_INPUT_NAME:
        {
            if (mpGuiCharacterEdit != nullptr) {
                mpGuiCharacterEdit->notifyNameInput();
            }
            MtString str;
            if (mTextFirst.isFocus()) {
                if (!mTextFirst.isEndKeyboard()) {
                    return;
                }
                cGUIUtility::convertEditNameString(str, mTextFirst.getMessage());
                mTextFirst.setMessage(str);
                mpGuiCharacterEdit->notifyInputName(nCharacterEdit::EDIT_NAME_FIRST);
                mNameInputRno = NAME_INPUT_SELECT;
            }
            if (mTextLast.isFocus()) {
                if (!mTextLast.isEndKeyboard()) {
                    return;
                }
                cGUIUtility::convertEditNameString(str, mTextLast.getMessage());
                mTextLast.setMessage(str);
                mpGuiCharacterEdit->notifyInputName(nCharacterEdit::EDIT_NAME_LAST);
                mNameInputRno = NAME_INPUT_SELECT;
            }
        }
        break;
    default:
        break;
    }
    
    cPartsBase::update();
}

__attribute__((weak)) void uGUICharaEditPartsWrap::cPartsMyName::checkNameInvalid() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsMyName::checkNameInvalid")
    /* stub */
}

MtVector2 uGUICharaEditPartsWrap::cPartsMyName::getPointerPos(uGUIBase* pBase) {
    switch (mpCtrlV->getCurrentPos()) {
    case 0:
        return mTextFirst.getPointerPos();
    case 1:
        return mTextLast.getPointerPos();
    default:
        break;
    }
    return MtVector2::Zero;
}

void uGUICharaEditPartsWrap::cPartsMyName::callbackApplyUndoRedo(cUndoData& undoData) {
}

void uGUICharaEditPartsWrap::cPartsMyName::callbackEditDefault() {
}

void uGUICharaEditPartsWrap::cPartsMyName::moveInputParts() {
    mTextFirst.execute();
    mTextLast.execute();
    cVerticalList* v1_4 = mpCtrlV;
    cControl* v2_4;
    if (mNameInputRno != NAME_INPUT_NAME) {
        if (v1_4 == nullptr) {
            return;
        } else {
            v1_4->mCtrlF = v1_4->mCtrlF & 0xFFFFFFF7u;
            v2_4 = v1_4;
        }
    } else {
        if (v1_4 != nullptr) {
            v1_4->mCtrlF = v1_4->mCtrlF | 8u;
            v1_4->execute();
        }
        if (mpBottonCtrl == nullptr) {
            return;
        } else {
            v2_4 = mpBottonCtrl;
        }
    }
    v2_4->execute();
}

void uGUICharaEditPartsWrap::cPartsMyName::moveEventParts(u32 inputEvent) {
    if (inputEvent == 107) {
        evInputNameInputCancel();
    } else {
        this->uGUICharaEditPartsWrap::cPartsBase::moveEventParts(inputEvent);
    }
}

u32 uGUICharaEditPartsWrap::cPartsMyName::evCtrlPartsMouseClick(cControl::Message* msg) {
    if (mNameInputRno == NAME_INPUT_NAME) {
        if (!mTextFirst.isEndKeyboard()) {
            if (msg->mouse_hit_id == 0) {
                if (!mTextLast.isEndKeyboard()) {
                    if (msg->mouse_hit_id == 1) {
                        if (mpGuiCharacterEdit != nullptr) {
                            if (mpGuiCharacterEdit->mInputEventId == 0) {
                                mpGuiCharacterEdit->setInputEventWrap(90u);
                            }
                        }
                    } else {
                        if (mpGuiCharacterEdit != nullptr) {
                            if (mpGuiCharacterEdit->mInputEventId == 0) {
                                mpGuiCharacterEdit->setInputEventWrap(107u);
                            }
                        }
                    }
                } else {
                    if (mpGuiCharacterEdit != nullptr) {
                        if (mpGuiCharacterEdit->mInputEventId == 0) {
                            mpGuiCharacterEdit->setInputEventWrap(90u);
                        }
                    }
                }
            } else {
                if (mpGuiCharacterEdit != nullptr) {
                    if (mpGuiCharacterEdit->mInputEventId == 0) {
                        mpGuiCharacterEdit->setInputEventWrap(107u);
                    }
                }
            }
        } else {
            if (!mTextLast.isEndKeyboard()) {
                if (msg->mouse_hit_id == 1) {
                    if (mpGuiCharacterEdit != nullptr) {
                        if (mpGuiCharacterEdit->mInputEventId == 0) {
                            mpGuiCharacterEdit->setInputEventWrap(90u);
                        }
                    }
                } else {
                    if (mpGuiCharacterEdit != nullptr) {
                        if (mpGuiCharacterEdit->mInputEventId == 0) {
                            mpGuiCharacterEdit->setInputEventWrap(107u);
                        }
                    }
                }
            } else {
                if (mpGuiCharacterEdit != nullptr) {
                    if (mpGuiCharacterEdit->mInputEventId == 0) {
                        mpGuiCharacterEdit->setInputEventWrap(90u);
                    }
                }
            }
        }
    } else {
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(90u);
            }
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsMyName::evInputPartsOpen() {
    mTextFirst.uGUIBase::cReferenceUITextBox::setFocus(false);
    if (static_cast<unsigned int>(strlen(mTextFirst.mMsg.ptr())) != 0) {
        mpGuiCharacterEdit->mNameInputed[0] = true;
    }
    mTextLast.uGUIBase::cReferenceUITextBox::setFocus(false);
    if (static_cast<unsigned int>(strlen(mTextLast.mMsg.ptr())) != 0) {
        mpGuiCharacterEdit->mNameInputed[1] = true;
    }
    mNameInputRno = NAME_INPUT_SELECT;
}

void uGUICharaEditPartsWrap::cPartsMyName::evInputPartsDecide() {
    if (mpCtrlV != nullptr) {
        if (mpCtrlV->getCurrentPos() == 1) {
            mTextFirst.uGUIBase::cReferenceUITextBox::setFocus(false);
            mTextLast.uGUIBase::cReferenceUITextBox::setFocus(true);
            mNameInputRno = NAME_INPUT_NAME;
            mTextLast.wakeupKeyboard(1, mTextLast.mMsg.ptr());
        } else {
            if (mpCtrlV->getCurrentPos() == 0) {
                mTextFirst.uGUIBase::cReferenceUITextBox::setFocus(true);
                mTextLast.uGUIBase::cReferenceUITextBox::setFocus(false);
                mNameInputRno = NAME_INPUT_NAME;
                mTextFirst.wakeupKeyboard(1, mTextFirst.mMsg.ptr());
            }
        }
    } else {
        mTextFirst.uGUIBase::cReferenceUITextBox::setFocus(true);
        mTextLast.uGUIBase::cReferenceUITextBox::setFocus(false);
        mNameInputRno = NAME_INPUT_NAME;
        mTextFirst.wakeupKeyboard(1, mTextFirst.mMsg.ptr());
    }
}

void uGUICharaEditPartsWrap::cPartsMyName::evInputPartsClose() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    cPartsBase::evInputPartsClose();
    mTextFirst.closeKeyboard(true);
    mTextLast.closeKeyboard(true);
    MtString str;
    cGUIUtility::convertEditNameString(str, mTextFirst.mMsg.ptr());
    mTextFirst.setMessage(str.ptr());
    cGUIUtility::convertEditNameString(str, mTextLast.mMsg.ptr());
    mTextLast.setMessage(str.ptr());
    uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
    if (pEdit != nullptr) {
        pEdit->setFirstName(mTextFirst.mMsg.ptr());
        pEdit->setLastName(mTextLast.mMsg.ptr());
    }
    checkNameInvalid();
}

void uGUICharaEditPartsWrap::cPartsMyName::evInputNameInputCancel() {
    mTextFirst.closeKeyboard(true);
    mTextLast.closeKeyboard(true);
    MtString str;
    cGUIUtility::convertEditNameString(str, mTextFirst.mMsg.ptr());
    mTextFirst.setMessage(str.ptr());
    cGUIUtility::convertEditNameString(str, mTextLast.mMsg.ptr());
    mTextLast.setMessage(str.ptr());
    uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
    if (pEdit != nullptr) {
        pEdit->setFirstName(mTextFirst.mMsg.ptr());
        pEdit->setLastName(mTextLast.mMsg.ptr());
    }
    checkNameInvalid();
}

uGUICharaEditPartsWrap::cPartsSlider::cPartsSlider() {
    mSavePointerPos = 0;
}

void uGUICharaEditPartsWrap::cPartsSlider::update() {
    if (mFocus && mOldFocus) {
        (&mRefSlider)->setFocus(true);
        mpUnit->setPointerPosReq((&mRefSlider)->getPointerPos());
    } else {
        (&mRefSlider)->setFocus(false);
    }
    if (mFocus && !mOldFocus) {
        mSavePointerPos = mRefSlider.getSliderPos();
    }
    mRefSlider.setDecidePos(mRefSlider.getSliderPos());
    cPartsBase::update();
}

f32 uGUICharaEditPartsWrap::cPartsSlider::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    return rCharacterEdit::fromSlider(static_cast<u32>(mRefSlider.getSliderPos()), mRefSlider.getValMin(), mRefSlider.getValMax(), static_cast<unsigned int>(static_cast<long>(mRefSlider.mDiv)));
}

void uGUICharaEditPartsWrap::cPartsSlider::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpGuiCharacterEdit != nullptr) {
        s32 t0 = getEditType(0);
        mRefSlider.setSliderPos(mpGuiCharacterEdit->getSliderPosFromVal(static_cast<nCharacterEdit::EDIT_TYPE>(t0), static_cast<u32>(static_cast<int>(mRefSlider.mDiv))), false);
    }
}

void uGUICharaEditPartsWrap::cPartsSlider::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpGuiCharacterEdit != nullptr) {
        s32 t0 = getEditType(0);
        mRefSlider.setSliderPos(mpGuiCharacterEdit->getSliderPosFromVal(static_cast<nCharacterEdit::EDIT_TYPE>(t0), static_cast<u32>(static_cast<int>(mRefSlider.mDiv))), false);
    }
}

void uGUICharaEditPartsWrap::cPartsSlider::moveInputParts() {
    if (!mFocus) {
        return;
    }
    if (!mOldFocus) {
        return;
    }
    mRefSlider.execute(true);
}

void uGUICharaEditPartsWrap::cPartsSlider::moveInputPartsAlways() {
    mRefSlider.executeMouse();
    if (mpBottunCtrl_PrSub == nullptr) {
        return;
    }
    mpBottunCtrl_PrSub->execute();
}

void uGUICharaEditPartsWrap::cPartsSlider::evInputPartsOpen() {
    mSavePointerPos = static_cast<u32>(mRefSlider.getSliderPos());
}

void uGUICharaEditPartsWrap::cPartsSlider::evInputPartsDecide() {
    cPartsBase::evInputPartsDecide();
    u32 hPos = mRefSlider.getSliderPos();
    if (hPos != mSavePointerPos) {
        if (mpGuiCharacterEdit != nullptr) {
            mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, true);
            mSavePointerPos = hPos;
        }
    }
}

void uGUICharaEditPartsWrap::cPartsSlider::evInputPartsClose() {
    cPartsBase::evInputPartsClose();
    u32 hPos = mRefSlider.getSliderPos();
    if (hPos != mSavePointerPos) {
        if (mpGuiCharacterEdit != nullptr) {
            mpGuiCharacterEdit->evParts(this, nCharacterEdit::PARTS_EVENT_DECIDE, true);
            mSavePointerPos = hPos;
        }
    }
}

void uGUICharaEditPartsWrap::cPartsSlider::evChangeFocus(nCharacterEdit::DIR dir, bool in) {
    if (in) {
        return;
    }
    u32 hPos = mRefSlider.getSliderPos();
    if (hPos == mSavePointerPos) {
        return;
    }
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_DECIDE, true);
    mSavePointerPos = hPos;
}

uGUICharaEditPartsWrap::cPartsRadioSlider::cPartsRadioSlider() {
    mpInstLock = nullptr;
    mIdx = 0;
    mChargeType = nCharacterEdit::EDIT_CHARGE_NONE;
    mUID = 0;
    mSavePointerPos = 0;
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::update() {
    uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
    if (pEdit == nullptr) {
        return;
    }
    if (pEdit->mpCharacterEdit != nullptr) {
        mRefRadioButton.setSelect(0, pEdit->mVoiceIndex == mIdx);
        pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = mRefSlider.getSliderPos();
    }
    if (mFocus) {
        if (mOldFocus) {
            (&mRefSlider)->setFocus(true);
            (&mRefRadioButton)->setFocus(true);
            (&mRefRadioButton)->update();
        } else {
            (&mRefRadioButton)->setFocus(false);
            (&mRefSlider)->setFocus(false);
        }
    } else {
        (&mRefRadioButton)->setFocus(false);
        (&mRefSlider)->setFocus(false);
    }
    if (mFocus) {
        if (!mOldFocus) {
            mSavePointerPos = static_cast<u32>(mRefSlider.getSliderPos());
        }
    }
    mRefSlider.setVisibleTexPointAll(false);
    mChargeIcon.uGUIBase::cReferenceUIChargesInfo::update();
    this->uGUICharaEditPartsWrap::cPartsBase::update();
}

f32 uGUICharaEditPartsWrap::cPartsRadioSlider::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
    if (pEdit != nullptr) {
        if (pEdit->mpCharacterEdit != nullptr) {
            switch (ev) {
                case nCharacterEdit::PARTS_EVENT_DECIDE:
                {
                    if (idx == 1) {
                        pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = mRefSlider.getSliderPos();
                        if (mRefSlider.isSliderLock()) {
                            pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = 1;
                            rSndPitchLimit* t0 = pEdit->getSndPitchLimit();
                            if (t0 != nullptr) {
                                sSound* t1 = sSound::getInstance();
                                u32 t2 = mUID;
                                cSndPitchLimitData* t3 = static_cast<sSoundExt*>(t1)->getSndPitchLimit(t0, t2, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t3 != nullptr) {
                                    s32 t4 = t3->getLimitUpper();
                                    s32 t5 = t3->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    mpGuiCharacterEdit->mVoiceSavePitch = ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                    return ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                } else {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                }
                            } else {
                                mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                return 0.0f;
                            }
                        } else {
                            s32 t6 = mRefSlider.getSliderPos();
                            rSndPitchLimit* t7 = pEdit->getSndPitchLimit();
                            if (t7 != nullptr) {
                                sSound* t8 = sSound::getInstance();
                                u32 t9 = mUID;
                                cSndPitchLimitData* t10 = static_cast<sSoundExt*>(t8)->getSndPitchLimit(t7, t9, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t10 != nullptr) {
                                    s32 t11 = t10->getLimitUpper();
                                    s32 t12 = t10->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    mpGuiCharacterEdit->mVoiceSavePitch = ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                    return ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                } else {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                }
                            } else {
                                mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                return 0.0f;
                            }
                        }
                    } else {
                        if (idx == 0) {
                            if (ev != nCharacterEdit::PARTS_EVENT_SELECTING) {
                                if (ev == nCharacterEdit::PARTS_EVENT_TOP) {
                                    return static_cast<float>(mUID);
                                } else {
                                    if (mRefRadioButton.isSelectForbit()) {
                                        return static_cast<float>(mUID);
                                    } else {
                                        pEdit->mVoiceIndex = mIdx;
                                        u32 t14 = mUID;
                                        pEdit->mVoiceSaveIdx = static_cast<s32>(t14);
                                        return static_cast<float>(t14);
                                    }
                                }
                            } else {
                                return static_cast<float>(mUID);
                            }
                        } else {
                            return 0.0f;
                        }
                    }
                    break;
                }
                case nCharacterEdit::PARTS_EVENT_CANCEL:
                {
                    if (idx == 1) {
                        return pEdit->mVoiceSavePitch;
                    } else {
                        if (idx == 0) {
                            return static_cast<float>(pEdit->mVoiceSaveIdx);
                        } else {
                            return 0.0f;
                        }
                    }
                    break;
                }
                case nCharacterEdit::PARTS_EVENT_SELECTING:
                {
                    if (idx == 1) {
                        pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = mRefSlider.getSliderPos();
                        if (mRefSlider.isSliderLock()) {
                            pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = 1;
                            rSndPitchLimit* t0 = pEdit->getSndPitchLimit();
                            if (t0 != nullptr) {
                                sSound* t1 = sSound::getInstance();
                                u32 t2 = mUID;
                                cSndPitchLimitData* t3 = static_cast<sSoundExt*>(t1)->getSndPitchLimit(t0, t2, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t3 != nullptr) {
                                    s32 t4 = t3->getLimitUpper();
                                    s32 t5 = t3->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                        return ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                    } else {
                                        return ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                    }
                                } else {
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                        return 0.0f;
                                    } else {
                                        return 0.0f;
                                    }
                                }
                            } else {
                                if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                } else {
                                    return 0.0f;
                                }
                            }
                        } else {
                            s32 t6 = mRefSlider.getSliderPos();
                            rSndPitchLimit* t7 = pEdit->getSndPitchLimit();
                            if (t7 != nullptr) {
                                sSound* t8 = sSound::getInstance();
                                u32 t9 = mUID;
                                cSndPitchLimitData* t10 = static_cast<sSoundExt*>(t8)->getSndPitchLimit(t7, t9, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t10 != nullptr) {
                                    s32 t11 = t10->getLimitUpper();
                                    s32 t12 = t10->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                        return ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                    } else {
                                        return ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                    }
                                } else {
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                        return 0.0f;
                                    } else {
                                        return 0.0f;
                                    }
                                }
                            } else {
                                if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                } else {
                                    return 0.0f;
                                }
                            }
                        }
                    } else {
                        if (idx == 0) {
                            return static_cast<float>(mUID);
                        } else {
                            return 0.0f;
                        }
                    }
                    break;
                }
                case nCharacterEdit::PARTS_EVENT_TOP:
                {
                    if (idx == 1) {
                        pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = mRefSlider.getSliderPos();
                        if (mRefSlider.isSliderLock()) {
                            pEdit->mVoicePitches.elems[static_cast<unsigned int>((static_cast<unsigned int>(mIdx) <= 31) ? mIdx : 0)] = 1;
                            rSndPitchLimit* t0 = pEdit->getSndPitchLimit();
                            if (t0 != nullptr) {
                                sSound* t1 = sSound::getInstance();
                                u32 t2 = mUID;
                                cSndPitchLimitData* t3 = static_cast<sSoundExt*>(t1)->getSndPitchLimit(t0, t2, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t3 != nullptr) {
                                    s32 t4 = t3->getLimitUpper();
                                    s32 t5 = t3->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                        return ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                    } else {
                                        return ((1.0f / t13) * static_cast<float>(t4 - t5)) + static_cast<float>(t5);
                                    }
                                } else {
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                        return 0.0f;
                                    } else {
                                        return 0.0f;
                                    }
                                }
                            } else {
                                if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                } else {
                                    return 0.0f;
                                }
                            }
                        } else {
                            s32 t6 = mRefSlider.getSliderPos();
                            rSndPitchLimit* t7 = pEdit->getSndPitchLimit();
                            if (t7 != nullptr) {
                                sSound* t8 = sSound::getInstance();
                                u32 t9 = mUID;
                                cSndPitchLimitData* t10 = static_cast<sSoundExt*>(t8)->getSndPitchLimit(t7, t9, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                                if (t10 != nullptr) {
                                    s32 t11 = t10->getLimitUpper();
                                    s32 t12 = t10->getLimitDowner();
                                    f32 t13 = mRefSlider.mDiv;
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                        return ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                    } else {
                                        return ((static_cast<float>(t6) / t13) * static_cast<float>(t11 - t12)) + static_cast<float>(t12);
                                    }
                                } else {
                                    if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                        mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                        return 0.0f;
                                    } else {
                                        return 0.0f;
                                    }
                                }
                            } else {
                                if (ev == nCharacterEdit::PARTS_EVENT_DECIDE) {
                                    mpGuiCharacterEdit->mVoiceSavePitch = 0.0f;
                                    return 0.0f;
                                } else {
                                    return 0.0f;
                                }
                            }
                        }
                    } else {
                        if (idx == 0) {
                            if (ev != nCharacterEdit::PARTS_EVENT_SELECTING) {
                                return static_cast<float>(mUID);
                            } else {
                                return static_cast<float>(mUID);
                            }
                        } else {
                            return 0.0f;
                        }
                    }
                    break;
                }
                default:
                {
                    return 0.0f;
                }
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::callbackApplyUndoRedo(cUndoData& undoData) {
    cPartsBase::callbackApplyUndoRedo(undoData);
    if (mpGuiCharacterEdit != nullptr) {
        mRefSlider.setSliderPos(mpGuiCharacterEdit->mVoicePitches[mIdx], false);
        if (undoData.mpEditParam != nullptr && undoData.mpEditParam->mVoice == mUID) {
            mpGuiCharacterEdit->mVoiceIndex = mIdx;
            mpGuiCharacterEdit->mVoiceSaveIdx = undoData.mpEditParam->mVoice;
            mRefRadioButton.setSelect(mIdx, true);
            uGUIBase::cVerticalList* pCtrlV = mpGuiCharacterEdit->getVControl(uGUICharacterEdit::PR_SUB);
            if (pCtrlV != nullptr) {
                pCtrlV->setCurrentPos(mIdx, false);
            }
            if (mRefSlider.isSliderLock()) {
                f32 pitch = 0.0f;
                uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
                rSndPitchLimit* pPitchRes = pEdit != nullptr ? pEdit->getSndPitchLimit() : nullptr;
                if (pPitchRes != nullptr) {
                    cSndPitchLimitData* pData = static_cast<sSoundExt*>(sSound::getInstance())->getSndPitchLimit(pPitchRes, mUID, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                    if (pData != nullptr) {
                        f32 value = static_cast<f32>(pData->getLimitUpper() - pData->getLimitDowner());
                        f32 v = 1.0f / mRefSlider.mDiv;
                        pitch = value * v + static_cast<f32>(pData->getLimitDowner());
                    }
                }
                mpGuiCharacterEdit->mVoiceSavePitch = pitch;
            } else {
                s32 pitchPos = mRefSlider.getSliderPos();
                f32 pitch = 0.0f;
                uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
                rSndPitchLimit* pPitchRes = pEdit != nullptr ? pEdit->getSndPitchLimit() : nullptr;
                if (pPitchRes != nullptr) {
                    cSndPitchLimitData* pData = static_cast<sSoundExt*>(sSound::getInstance())->getSndPitchLimit(pPitchRes, mUID, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
                    if (pData != nullptr) {
                        f32 value = static_cast<f32>(pData->getLimitUpper() - pData->getLimitDowner());
                        f32 v = static_cast<f32>(pitchPos) / mRefSlider.mDiv;
                        pitch = value * v + static_cast<f32>(pData->getLimitDowner());
                    }
                }
                mpGuiCharacterEdit->mVoiceSavePitch = pitch;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::callbackEditDefault() {
    cPartsBase::callbackEditDefault();
    if (mpGuiCharacterEdit == nullptr || mpCharacterEdit == nullptr) {
        return;
    }
    
    mRefSlider.setSliderPos(mpGuiCharacterEdit->mVoicePitches[mIdx], false);
    
    cEditParam* pEditParam = mpCharacterEdit->getEditParam();
    if (pEditParam == nullptr || pEditParam->mVoice != mUID) {
        return;
    }
    
    mpGuiCharacterEdit->mVoiceIndex = mIdx;
    mpGuiCharacterEdit->mVoiceSaveIdx = pEditParam->mVoice;
    mRefRadioButton.setSelect(mIdx, true);
    uGUIBase::cVerticalList* pCtrlV = mpGuiCharacterEdit->getVControl(uGUICharacterEdit::PR_SUB);
    if (pCtrlV != nullptr) {
        pCtrlV->setCurrentPos(mIdx, false);
    }
    
    if (mRefSlider.isSliderLock()) {
        f32 pitch = 0.0f;
        uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
        rSndPitchLimit* pPitchRes = pEdit != nullptr ? pEdit->getSndPitchLimit() : nullptr;
        if (pPitchRes != nullptr) {
            cSndPitchLimitData* pData = static_cast<sSoundExt*>(sSound::getInstance())->getSndPitchLimit(pPitchRes, mUID, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
            if (pData != nullptr) {
                f32 value = static_cast<f32>(pData->getLimitUpper() - pData->getLimitDowner());
                f32 v = 1.0f / mRefSlider.mDiv;
                pitch = value * v + static_cast<f32>(pData->getLimitDowner());
            }
        }
        mpGuiCharacterEdit->mVoiceSavePitch = pitch;
    } else {
        s32 pitchPos = mRefSlider.getSliderPos();
        f32 pitch = 0.0f;
        uGUICharacterEdit* pEdit = mpGuiCharacterEdit;
        rSndPitchLimit* pPitchRes = pEdit != nullptr ? pEdit->getSndPitchLimit() : nullptr;
        if (pPitchRes != nullptr) {
            cSndPitchLimitData* pData = static_cast<sSoundExt*>(sSound::getInstance())->getSndPitchLimit(pPitchRes, mUID, pEdit->mpCharacterEdit->getEditParam()->mBodyType);
            if (pData != nullptr) {
                f32 value = static_cast<f32>(pData->getLimitUpper() - pData->getLimitDowner());
                f32 v = static_cast<f32>(pitchPos) / mRefSlider.mDiv;
                pitch = value * v + static_cast<f32>(pData->getLimitDowner());
            }
        }
        mpGuiCharacterEdit->mVoiceSavePitch = pitch;
    }
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::moveInputParts() {
    mRefSlider.execute(false);
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::evInputPartsDecide() {
    if (mRefRadioButton.mIsSelectForbit) {
        return;
    }
    if (mpGuiCharacterEdit != nullptr) {
        mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_DECIDE, false);
        uGUICharacterEdit* t0 = mpGuiCharacterEdit;
        mSavePointerPos = static_cast<u32>(mRefSlider.getSliderPos());
        if (t0 != nullptr) {
            t0->reqestUndoRedo(static_cast<nCharacterEdit::EDIT_TYPE>(getEditType(0)));
        }
    } else {
        mSavePointerPos = static_cast<u32>(mRefSlider.getSliderPos());
    }
}

u32 uGUICharaEditPartsWrap::cPartsRadioSlider::evCtrlPartsDecide(cControl::Message* msg) {
    if (mRefRadioButton.mIsSelectForbit) {
        if (mChargeType == nCharacterEdit::EDIT_CHARGE_YET) {
            if (mpGuiCharacterEdit != nullptr) {
                if (!mpGuiCharacterEdit->isOffline()) {
                    if (mpGuiCharacterEdit != nullptr) {
                        if (mpGuiCharacterEdit->mInputEventId == 0) {
                            mpGuiCharacterEdit->setInputEventWrap(108u);
                        }
                    }
                }
            }
        }
    } else {
        if (mpGuiCharacterEdit != nullptr) {
            if (mpGuiCharacterEdit->mInputEventId == 0) {
                mpGuiCharacterEdit->setInputEventWrap(90u);
            }
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::evInputPartsOpen() {
    if (mRefSlider.mIsSliderLock) {
        return;
    }
    mSavePointerPos = static_cast<u32>(mRefSlider.getSliderPos());
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::evInputPartsClose() {
    if (mpGuiCharacterEdit != nullptr) {
        mpGuiCharacterEdit->evCloseSubChild();
    }
    if (mRefSlider.mIsSliderLock) {
        return;
    }
    u32 hPos = mRefSlider.getSliderPos();
    if (hPos == mSavePointerPos) {
        return;
    }
    if (mpGuiCharacterEdit == nullptr) {
        return;
    }
    mpGuiCharacterEdit->evParts(static_cast<cPartsBase*>(this), nCharacterEdit::PARTS_EVENT_DECIDE, true);
    mSavePointerPos = hPos;
}

void uGUICharaEditPartsWrap::cPartsRadioSlider::evChangeFocus(nCharacterEdit::DIR dir, bool in) {
    if (in) {
        return;
    }
    if (mRefSlider.mIsSliderLock) {
        return;
    }
    u32 hPos = mRefSlider.getSliderPos();
    if (hPos == mSavePointerPos) {
        return;
    }
    mSavePointerPos = hPos;
    uGUICharacterEdit* t0 = mpGuiCharacterEdit;
    if (t0 == nullptr) {
        return;
    }
    t0->reqestUndoRedo(static_cast<nCharacterEdit::EDIT_TYPE>(getEditType(0)));
}

uGUICharaEditPartsWrap::cPartsPulldown::~cPartsPulldown() {
    if (mpGuiCharacterEdit != nullptr && mpGuiCharacterEdit->isEnable()) {
        mpGuiCharacterEdit->deleteControl(mpCtrlButton);
    }
}

void uGUICharaEditPartsWrap::cPartsPulldown::update() {
    mRefPulldown.execute();
    mRefPulldown.moveEvent();
    mRefPulldown.uGUIBase::cReferenceUIPullDown::update();
    this->uGUICharaEditPartsWrap::cPartsBase::update();
}

void uGUICharaEditPartsWrap::cPartsPulldown::callbackApplyUndoRedo(cUndoData& undoData) {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackApplyUndoRedo(undoData);
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICharaEditPartsWrap::cPartsPulldown::callbackEditDefault() {
    u32 v0_8 = mChildArray.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cPartsBase*>(mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUICharaEditPartsWrap::cPartsPulldown::moveInputParts() {
    DDON_STUB("uGUICharaEditPartsWrap::cPartsPulldown::moveInputParts")
    /* stub */
}

void uGUICharaEditPartsWrap::cPartsPulldown::moveInputPartsAlways() {
    if (mpBottunCtrl_PrSub == nullptr) {
        return;
    }
    mpBottunCtrl_PrSub->execute();
}

void uGUICharaEditPartsWrap::cPartsPulldown::moveEventParts(u32 inputEvent) {
    switch (inputEvent) {
    case uGUICharacterEdit::INPUTEVENT_PARTS_OPEN_PULLDOWN:
        mRefPulldown.setFocus(true);
        mRefPulldown.wakeup();
        mIsClose = false;
        evClose(false);
        if (mpGuiCharacterEdit != nullptr) {
            mpGuiCharacterEdit->mpOpenParts = this;
        }
        callChildEventParts(0, false, uGUICharacterEdit::INPUTEVENT_PARTS_OPEN);
        break;
    case uGUICharacterEdit::INPUTEVENT_PARTS_CLOSE_PULLDOWN:
        evInputPartsClosePullDown();
        callChildEventParts(0, false, uGUICharacterEdit::INPUTEVENT_PARTS_CLOSE);
        break;
    case uGUICharacterEdit::INPUTEVENT_PARTS_EXIT_PULLDOWN:
        cPartsBase::moveEventParts(uGUICharacterEdit::INPUTEVENT_PARTS_CLOSE);
        break;
    default:
        if (mpGuiCharacterEdit == nullptr || !mpGuiCharacterEdit->isOpenParts()) {
            cPartsBase::moveEventParts(inputEvent);
            return;
        }
        callChildEventParts(0, false, inputEvent);
        break;
    }
}

u32 uGUICharaEditPartsWrap::cPartsPulldown::evCtrlPartsDecide(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->isOpenParts()) {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(105u);
                }
            }
        } else {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(104u);
                }
            }
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsPulldown::evCtrlPartsCancel(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (!mpGuiCharacterEdit->isOpenParts()) {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(106u);
                }
            }
        }
    }
    return 0;
}

u32 uGUICharaEditPartsWrap::cPartsPulldown::evCtrlPartsMouseClick(cControl::Message* msg) {
    if (mpGuiCharacterEdit != nullptr) {
        if (mpGuiCharacterEdit->isOpenParts()) {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(105u);
                }
            }
        } else {
            if (mpGuiCharacterEdit != nullptr) {
                if (mpGuiCharacterEdit->mInputEventId == 0) {
                    mpGuiCharacterEdit->setInputEventWrap(104u);
                }
            }
        }
    }
    return 0;
}

void uGUICharaEditPartsWrap::cPartsPulldown::setFocus(bool b) {
    if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
        mFocus = b;
        mRefPulldown.uGUIBase::cReferenceUIPullDown::setFocus(b);
    }
}

void uGUICharaEditPartsWrap::cPartsBase::setFocus(bool b) {
    mFocus = b;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsBase::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsBase::DTI;
}

s32 uGUICharaEditPartsWrap::cPartsBase::getNextY() {
    return 0;
}

cControl* uGUICharaEditPartsWrap::cPartsBase::getCtrl() {
    return nullptr;
}

bool uGUICharaEditPartsWrap::cPartsBase::isFocus() {
    return mFocus;
}

bool uGUICharaEditPartsWrap::cPartsBase::isOldFocus() {
    return mOldFocus;
}

cGUIInstance* uGUICharaEditPartsWrap::cPartsBase::getParentInstance() {
    return mInst.getInsDupli();
}

bool uGUICharaEditPartsWrap::cPartsBase::isCanFocus() {
    return true;
}

f32 uGUICharaEditPartsWrap::cPartsBase::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    return 0.0f;
}

void uGUICharaEditPartsWrap::cPartsBase::setEditType(s32 idx, s32 n) {
    mEditType.elems[(static_cast<unsigned int>(idx) <= 5) ? static_cast<unsigned int>(idx) : 0u] = n;
}

s32 uGUICharaEditPartsWrap::cPartsBase::getEditType(s32 idx) const {
    return mEditType.elems[(static_cast<unsigned int>(idx) <= 5) ? static_cast<unsigned int>(idx) : 0u];
}

u32 uGUICharaEditPartsWrap::cPartsBase::getEditTypeNum() const {
    return 6;
}

bool uGUICharaEditPartsWrap::cPartsBase::isForceRegisterRedoUndo() {
    return false;
}

const MtDTI& uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::getDTI() const {
    return uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::DTI;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsPulldown::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsPulldown::DTI;
}

MtVector2 uGUICharaEditPartsWrap::cPartsPulldown::getPointerPos(uGUIBase* pBase) {
    return (&mRefPulldown)->getPointerPos();
}

const MtDTI& uGUICharaEditPartsWrap::cPartsHList::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsHList::DTI;
}

void uGUICharaEditPartsWrap::cPartsHList::setFocus(bool b) {
    mFocus = b;
    if (mpUnit == nullptr) {
        return;
    }
    cGUIInstAnimation* t0 = mpInstance;
    mpUnit->setSequenceId(t0, 1u, false);
    mpUnit->setSequenceId(t0, static_cast<u32>(!b ? 6 : 4), false);
}

const MtDTI& uGUICharaEditPartsWrap::cPartsMask::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsMask::DTI;
}

MtVector2 uGUICharaEditPartsWrap::cPartsMask::getPointerPos(uGUIBase* pBase) {
    if (pBase != nullptr) {
        return uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstMask), MtVector3::Zero);
    } else {
        return MtVector2::Zero;
    }
}

cGUIInstance* uGUICharaEditPartsWrap::cPartsMask::getParentInstance() {
    return mpInstMask;
}

bool uGUICharaEditPartsWrap::cPartsMask::isCanFocus() {
    return false;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsRadioButton::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsRadioButton::DTI;
}

void uGUICharaEditPartsWrap::cPartsRadioButton::deleteInstance(uGUICharacterEdit* pUnit) {
    mRefRadioButton.deleteInstance();
    if (mInst.mpUnit == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48)) == 0) {
        return;
    }
    mInst.mpUnit->deleteDuplicateInstance(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48)));
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 56) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = 0;
}

cControl* uGUICharaEditPartsWrap::cPartsRadioButton::getCtrl() {
    return mRefRadioButton.getCtrl();
}

f32 uGUICharaEditPartsWrap::cPartsRadioButton::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    return static_cast<f32>(mRefRadioButton.getSelectIndex()) + mAddRetIdx;
}

const MtDTI& uGUICharaEditPartsWrap::getDTI() const {
    return uGUICharaEditPartsWrap::DTI;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsDupliBase::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsDupliBase::DTI;
}

s32 uGUICharaEditPartsWrap::cPartsDupliBase::getNextY() {
    return static_cast<int>(mOffset.y * static_cast<float>(mVisibleSizeY));
}

const MtDTI& uGUICharaEditPartsWrap::cPartsImage::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsImage::DTI;
}

cControl* uGUICharaEditPartsWrap::cPartsImage::getCtrl() {
    return mpCtrlMat;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsImage::cObject::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsImage::cObject::DTI;
}

bool uGUICharaEditPartsWrap::cDupliObjectBase::isFocus() {
    return mFocus;
}

s32 uGUICharaEditPartsWrap::cDupliObjectBase::getSelect() {
    return 0;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsColor::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsColor::DTI;
}

cControl* uGUICharaEditPartsWrap::cPartsColor::getCtrl() {
    return mpCtrlMat;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsColor::cObject::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsColor::cObject::DTI;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsColorEye::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsColorEye::DTI;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsColorHairAll::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsColorHairAll::DTI;
}

const MtDTI& uGUICharaEditPartsWrap::cPartsMyName::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsMyName::DTI;
}

cControl* uGUICharaEditPartsWrap::cPartsMyName::getCtrl() {
    return mpCtrlV;
}

f32 uGUICharaEditPartsWrap::cPartsMyName::getSelectIdx(u32 idx, nCharacterEdit::PARTS_EVENT ev) {
    if (mpCtrlV != nullptr) {
        return static_cast<float>(mpCtrlV->mCurrentPos);
    } else {
        return 0.0f;
    }
}

const MtDTI& uGUICharaEditPartsWrap::cPartsSlider::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsSlider::DTI;
}

MtVector2 uGUICharaEditPartsWrap::cPartsSlider::getPointerPos(uGUIBase* pBase) {
    return (&mRefSlider)->getPointerPos();
}

const MtDTI& uGUICharaEditPartsWrap::cPartsRadioSlider::getDTI() const {
    return uGUICharaEditPartsWrap::cPartsRadioSlider::DTI;
}

MtVector2 uGUICharaEditPartsWrap::cPartsRadioSlider::getPointerPos(uGUIBase* pBase) {
    return (&mRefRadioButton)->getPointerPos();
}

const MtDTI& uGUICharaEditPartsWrap::cDupliObjectBase::getDTI() const {
    return uGUICharaEditPartsWrap::cDupliObjectBase::DTI;
}

MtVector2 uGUICharaEditPartsWrap::cDupliObjectBase::getPointerPos(uGUIBase* pBase) {
    return MtVector2::Zero;
}

const MtDTI& uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::getDTI() const {
    return uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::DTI;
}

inline uGUICharaEditPartsWrap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::MyDTI uGUICharaEditPartsWrap::DTI("uGUICharaEditPartsWrap", &::uGUIBase::DTI, 2256ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cDupliObjectBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cDupliObjectBase::MyDTI uGUICharaEditPartsWrap::cDupliObjectBase::DTI("uGUICharaEditPartsWrap::cDupliObjectBase", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsBase::MyDTI uGUICharaEditPartsWrap::cPartsBase::DTI("uGUICharaEditPartsWrap::cPartsBase", &::uGUIBase::cSupportBase::DTI, 224ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsDupliBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsDupliBase::MyDTI uGUICharaEditPartsWrap::cPartsDupliBase::DTI("uGUICharaEditPartsWrap::cPartsDupliBase", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 280ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsSlider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsSlider::MyDTI uGUICharaEditPartsWrap::cPartsSlider::DTI("uGUICharaEditPartsWrap::cPartsSlider", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 576ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsPulldown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsPulldown::MyDTI uGUICharaEditPartsWrap::cPartsPulldown::DTI("uGUICharaEditPartsWrap::cPartsPulldown", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 1792ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsImage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsImage::MyDTI uGUICharaEditPartsWrap::cPartsImage::DTI("uGUICharaEditPartsWrap::cPartsImage", &::uGUICharaEditPartsWrap::cPartsDupliBase::DTI, 472ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsImage::cObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsImage::cObject::MyDTI uGUICharaEditPartsWrap::cPartsImage::cObject::DTI("uGUICharaEditPartsWrap::cPartsImage::cObject", &::uGUICharaEditPartsWrap::cDupliObjectBase::DTI, 104ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsColor::MyDTI uGUICharaEditPartsWrap::cPartsColor::DTI("uGUICharaEditPartsWrap::cPartsColor", &::uGUICharaEditPartsWrap::cPartsDupliBase::DTI, 464ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsColor::cObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsColor::cObject::MyDTI uGUICharaEditPartsWrap::cPartsColor::cObject::DTI("uGUICharaEditPartsWrap::cPartsColor::cObject", &::uGUICharaEditPartsWrap::cDupliObjectBase::DTI, 96ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsColorEye::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsColorEye::MyDTI uGUICharaEditPartsWrap::cPartsColorEye::DTI("uGUICharaEditPartsWrap::cPartsColorEye", &::uGUICharaEditPartsWrap::cPartsColor::DTI, 480ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsColorHairAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsColorHairAll::MyDTI uGUICharaEditPartsWrap::cPartsColorHairAll::DTI("uGUICharaEditPartsWrap::cPartsColorHairAll", &::uGUICharaEditPartsWrap::cPartsColor::DTI, 480ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsHList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsHList::MyDTI uGUICharaEditPartsWrap::cPartsHList::DTI("uGUICharaEditPartsWrap::cPartsHList", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 232ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsMask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsMask::MyDTI uGUICharaEditPartsWrap::cPartsMask::DTI("uGUICharaEditPartsWrap::cPartsMask", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 296ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsRadioButton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsRadioButton::MyDTI uGUICharaEditPartsWrap::cPartsRadioButton::DTI("uGUICharaEditPartsWrap::cPartsRadioButton", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 472ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsRadioSlider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsRadioSlider::MyDTI uGUICharaEditPartsWrap::cPartsRadioSlider::DTI("uGUICharaEditPartsWrap::cPartsRadioSlider", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 1184ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cPartsMyName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cPartsMyName::MyDTI uGUICharaEditPartsWrap::cPartsMyName::DTI("uGUICharaEditPartsWrap::cPartsMyName", &::uGUICharaEditPartsWrap::cPartsBase::DTI, 1000ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::MyDTI uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::DTI("uGUICharaEditPartsWrap::cReferenceUIEditSliderExt", &::uGUIBase::cReferenceUIEditSlider::DTI, 344ul, 0u, 0u);

inline uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::MyDTI uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt::DTI("uGUICharaEditPartsWrap::cReferenceUIRadioButtonExt", &::uGUIBase::cReferenceUIRadioButton::DTI, 248ul, 0u, 0u);

template MtTypedArray<uGUICharaEditPartsWrap::cDupliObjectBase>::~MtTypedArray();

