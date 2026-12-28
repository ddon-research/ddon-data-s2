// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMouseOverCursor.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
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

inline uGUIMouseOverCursor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMouseOverCursor::MyDTI uGUIMouseOverCursor::DTI("uGUIMouseOverCursor", &::uGUIBase::DTI, 2368ul, 0u, 0u);

inline uGUIMouseOverCursor::cMOC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMouseOverCursor::cMOC::MyDTI uGUIMouseOverCursor::cMOC::DTI("uGUIMouseOverCursor::cMOC", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* uGUIMouseOverCursor::MyDTI::newInstance() const {
    return new (16u) uGUIMouseOverCursor;
}

void* uGUIMouseOverCursor::operator new(size_t sz, u32 align) {
    return uGUIMouseOverCursor::getAllocator()->memAlloc(sz, align, uGUIMouseOverCursor::DTI.getID());
}

MtObject* uGUIMouseOverCursor::cMOC::MyDTI::newInstance() const {
    return new (16u) uGUIMouseOverCursor::cMOC;
}

uGUIMouseOverCursor::uGUIMouseOverCursor() : uGUIBase(0u, false) {
    mpObjDupli[0][8] = nullptr;
    mpObjDupli[0][7] = nullptr;
    mpObjDupli[0][6] = nullptr;
    mpObjDupli[0][5] = nullptr;
    mpObjDupli[0][4] = nullptr;
    mpObjDupli[0][3] = nullptr;
    mpObjDupli[0][2] = nullptr;
    mpObjDupli[0][1] = nullptr;
    mpObjDupli[0][0] = nullptr;
    mpInstDupli[0] = nullptr;
    mpGUIRes = nullptr;
    mMOC.mAutoDelete = true;
    mMOC.mpArray = nullptr;
    mMOC.mBufsiz = 0u;
    mMOC.mLength = 0u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIMouseOverCursor"), 0u, false);
}

uGUIMouseOverCursor::~uGUIMouseOverCursor() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mMOC.mLength != 0) {
        u32 v0_0 = mMOC.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMOC.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMOC.mpArray[i0_3];
                v1_0 = mMOC.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMOC.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMOC.mpArray));
    }
    mMOC.mpArray = nullptr;
    mMOC.mBufsiz = 0;
    mMOC.mLength = 0;
}

bool uGUIMouseOverCursor::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CR_MOUSEOVER_GUI"), 129u, 1410154527l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIMouseOverCursor::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0x13u), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(2u, false)), true);
    cGUIInstance* pInst = getInstance(4u, false);
    if (pInst != nullptr) {
        pInst->setVisible(false);
        for (u32 i = 0; i < DUPLI_MAX; i++) {
            mpInstDupli[i] = static_cast<cGUIInstAnimation*>(ManageDuplicate(pInst, pInst->getParent()));
            if (mpInstDupli[i] != nullptr) {
                mpInstDupli[i]->setVisible(false);
                mpInstDupli[i]->setExecute(true);
                u32 tblObjId[CELL_MAX] = {3u, 4u, 5u, 9u, 11u, 10u, 6u, 7u, 8u};
                for (u32 j = 0; j < CELL_MAX; j++) {
                    mpObjDupli[i][j] = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstDupli[i], tblObjId[j]));
                }
            }
        }
    }
    setNextFunc(&uGUIMouseOverCursor::updateInit);
}

void uGUIMouseOverCursor::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMouseOverCursor::updateWait);
}

void uGUIMouseOverCursor::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mMOC.mLength != 0) {
        u32 v0_0 = mMOC.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMOC.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMOC.mpArray[i0_3];
                v1_0 = mMOC.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMOC.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMOC.mpArray));
    }
    mMOC.mpArray = nullptr;
    mMOC.mBufsiz = 0;
    mMOC.mLength = 0;
}

void uGUIMouseOverCursor::move() {
    this->uGUIBase::move();
}

void uGUIMouseOverCursor::draw(cDraw* pDraw) {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
        return;
    }
    this->uGUIBase::draw(pDraw);
}

void uGUIMouseOverCursor::reqMouseOverCursor(MtRect rect, u32 uType) {
    if (uType == 0) {
        return;
    }
    for (u32 i = 0; i < mMOC.length(); i++) {
        if (rect == mMOC[i]->mRect) {
            mMOC[i]->setFadeStartCnt(0.0f);
            return;
        }
    }
    if (mMOC.length() >= DUPLI_MAX) {
        return;
    }
    u32 uIdx = mMOC.length();
    cMOC* pMOC = new (16u) cMOC();
    if (pMOC == nullptr) {
        return;
    }
    mMOC.add(pMOC);
    pMOC->mpInst = mpInstDupli[uIdx];
    for (u32 i = 0; i < CELL_MAX; i++) {
        pMOC->mpObjTbl[i] = mpObjDupli[uIdx][i];
    }
    pMOC->setAlpha(255);
    pMOC->setRect(rect);
    pMOC->setFadeStartCnt(0.0f);
}

void uGUIMouseOverCursor::cMOC::setAlpha(u8 uAlpha) {
    if (mpInst == nullptr) {
        return;
    }
    mAlphaU8 = uAlpha;
    for (u32 i = 0; i < 9; i++) {
        if (mpObjTbl[i] != nullptr) {
            mpObjTbl[i]->setAlpha(mAlphaU8, 0);
            mpObjTbl[i]->setAlpha(mAlphaU8, 1);
            mpObjTbl[i]->setAlpha(mAlphaU8, 2);
            mpObjTbl[i]->setAlpha(mAlphaU8, 3);
        }
    }
    if (mAlphaU8 != 0) {
        mpInst->setVisible(true);
    } else {
        mpInst->setVisible(false);
    }
}

void uGUIMouseOverCursor::cMOC::setRect(MtRect rect) {
    if (mpInst == nullptr) {
        return;
    }
    for (u32 i = 0; i < 9; i++) {
        if (mpObjTbl[i] == nullptr) {
            return;
        }
    }
    mRect = rect;
    mpInst->setPositionX(rect.l);
    mpInst->setPositionY(rect.t);
    f32 fW = rect.r - rect.l;
    f32 fH = rect.b - rect.t;
    f32 fPosX = mpObjTbl[0]->getPosition().x + fW;
    f32 fPosY = mpObjTbl[0]->getPosition().y + fH;
    mpObjTbl[1]->setSize(MtFloat2(fW, mpObjTbl[1]->getSize().y));
    mpObjTbl[2]->setPositionX(fPosX);
    mpObjTbl[3]->setSize(MtFloat2(mpObjTbl[3]->getSize().x, fH));
    mpObjTbl[4]->setSize(MtFloat2(fW, fH));
    mpObjTbl[5]->setPositionX(fPosX);
    mpObjTbl[5]->setSize(MtFloat2(mpObjTbl[5]->getSize().x, fH));
    mpObjTbl[6]->setPositionY(fPosY);
    mpObjTbl[7]->setSize(MtFloat2(fW, mpObjTbl[7]->getSize().y));
    mpObjTbl[7]->setPositionY(fPosY);
    mpObjTbl[8]->setPositionX(fPosX);
    mpObjTbl[8]->setPositionY(fPosY);
}

void uGUIMouseOverCursor::beginMouseOverCursor() {
    for (s32 i = 0; i < static_cast<s32>(mMOC.length()); i++) {
        mMOC[i]->mFadeStartCnt += getDeltaTime();
        if (mMOC[i]->mFadeStartCnt > 0.0f) {
            mMOC[i]->setAlpha(0);
            mMOC.erase(i);
            i--;
        } else {
            mMOC[i]->setAlpha(255);
        }
    }
}

void uGUIMouseOverCursor::updateWait() {
}

const MtDTI& uGUIMouseOverCursor::getDTI() const {
    return uGUIMouseOverCursor::DTI;
}

const MtDTI& uGUIMouseOverCursor::cMOC::getDTI() const {
    return uGUIMouseOverCursor::cMOC::DTI;
}

template MtTypedArray<uGUIMouseOverCursor::cMOC>::~MtTypedArray();

