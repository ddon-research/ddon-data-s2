// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIMousePointer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sApp.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIMousePointer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMousePointer::MyDTI uGUIMousePointer::DTI("uGUIMousePointer", &::uGUIBase::DTI, 2288ul, 0u, 0u);

MtObject* uGUIMousePointer::MyDTI::newInstance() const {
    return new (16u) uGUIMousePointer;
}

void* uGUIMousePointer::operator new(size_t sz, u32 align) {
    return uGUIMousePointer::getAllocator()->memAlloc(sz, align, uGUIMousePointer::DTI.getID());
}

uGUIMousePointer::uGUIMousePointer() : uGUIBase(0u, false) {
    mpInstAnim = nullptr;
    mpGUIRes = nullptr;
    mAlpha = 1.0f;
    mRemainingTime = 0.0f;
    mRemainingTimeMax = 10.0f;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIMousePointer"), 0u, false);
}

uGUIMousePointer::~uGUIMousePointer() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIMousePointer::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MOUSE_GUI"), 129u, 1417150317l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIMousePointer::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(19u), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(3u, false)), true);
    mpInstAnim = static_cast<cGUIInstAnimation*>(getInstance(2u, false));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMousePointer::updateInit);
}

void uGUIMousePointer::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMousePointer::updateWait);
}

void uGUIMousePointer::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMousePointer::move() {
    this->uGUIBase::move();
}

void uGUIMousePointer::draw(cDraw* pDraw) {
    const f32 pos_x = mPos.x;
    const f32 pos_y = mPos.y;
    MtSize screen_size = sRender::getInstance()->getScreenSize();
    if (pos_x < 0.0f || pos_x > screen_size.w || pos_y < 0.0f || pos_y > screen_size.h) {
        return;
    }
    uGUIBase::draw(pDraw);
}

void uGUIMousePointer::setAnmType(u32 uAnmType) {
    switch (uAnmType - 1u) {
        case 0:
        {
            setSequenceId(mpInstAnim, 0xF4240u, false);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        case 1:
        {
            setSequenceId(mpInstAnim, 0xF4241u, false);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        case 2:
        {
            setSequenceId(mpInstAnim, 0xF4242u, false);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        case 3:
        {
            setSequenceId(mpInstAnim, 0xF4243u, false);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        case 4:
        {
            setSequenceId(mpInstAnim, 0xF4244u, false);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
            if ((t1 & 18439u) == 18434) {
                if (((t1 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        default:
        {
            setSequenceId(mpInstAnim, 1u, false);
            if (uAnmType == 6) {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            } else {
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
                if ((t1 & 18439u) == 18434) {
                    if (((t1 | 16384u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            }
            break;
        }
    }
}

void uGUIMousePointer::updateWait() {
    cGUIInstNull* pInstNull = getInstNull();
    if (pInstNull) {
        mAlpha += static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isEnable() ? 0.2f : -0.2f;
        if (mAlpha < 0.0f) {
            mAlpha = 0.0f;
        } else if (mAlpha > 1.0f) {
            mAlpha = 1.0f;
        }
        pInstNull->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
    }
    const bool is_draw = checkDraw();
    setDraw(is_draw);
}

const MtDTI& uGUIMousePointer::getDTI() const {
    return uGUIMousePointer::DTI;
}

