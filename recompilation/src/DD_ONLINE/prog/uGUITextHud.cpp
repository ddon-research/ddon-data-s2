// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUITextHud.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUITextHud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITextHud::MyDTI uGUITextHud::DTI("uGUITextHud", &::uGUIBase::DTI, 2384ul, 0u, 0u);

MtObject* uGUITextHud::MyDTI::newInstance() const {
    return new (16u) uGUITextHud;
}

void* uGUITextHud::operator new(size_t sz, u32 align) {
    return uGUITextHud::getAllocator()->memAlloc(sz, align, uGUITextHud::DTI.getID());
}

uGUITextHud::uGUITextHud() : uGUIBase(0u, false), mpGUIRes(nullptr), mBaseObjs(), mpINST_msg_text(nullptr), mpOBJ_msg_text_m_text(nullptr), mHudMsgId(0xffffffffu), mOptionHudMsgId(0xffffffffu), mOptionKeyCustom(nKeyCustom::KEY_CUSTOM_NOTHING), mOptionIsIgnoreModifier(false), mRequestHudMsgId(0xffffffffu), mRequestOptionHudMsgId(0xffffffffu), mRequestOptionKeyCustom(nKeyCustom::KEY_CUSTOM_NOTHING), mRequestOptionIsIgnoreModifier(false) {
    for (u32 i = 0; i < BASE_OBJ_ROW_NUM; i++) {
        mBaseObjs[i].fill(nullptr);
    }
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUITextHud"), 0u, false);
}

uGUITextHud::~uGUITextHud() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUITextHud::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TEXT_HUD_GUI"), 129u, 1447330477l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUITextHud::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mBaseObjs.elems[0].elems[0] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 23u));
    mBaseObjs.elems[0].elems[1] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 21u));
    mBaseObjs.elems[0].elems[2] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 26u));
    mBaseObjs.elems[1].elems[0] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 24u));
    mBaseObjs.elems[1].elems[1] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 18u));
    mBaseObjs.elems[1].elems[2] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 27u));
    mBaseObjs.elems[2].elems[0] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 25u));
    mBaseObjs.elems[2].elems[1] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 22u));
    mBaseObjs.elems[2].elems[2] = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 28u));
    mpINST_msg_text = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mpOBJ_msg_text_m_text = static_cast<cGUIObjMessage*>(getObjectFromId(3u, 2u));
    if (mpINST_msg_text != nullptr) {
        mpINST_msg_text->setVisible(false);
        if (mpINST_msg_text != nullptr) {
            mpINST_msg_text->setExecute(false);
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITextHud::updateMain);
}

void uGUITextHud::updateMain() {
    bool t0 = updateMessage();
    if (mpINST_msg_text != nullptr) {
        mpINST_msg_text->setVisible(t0);
        if (mpINST_msg_text != nullptr) {
            mpINST_msg_text->setExecute(t0);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u);
            if ((t1 & 18439u) == 18434) {
                if (((!t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u)) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        } else {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u);
            if ((t1 & 18439u) == 18434) {
                if (((!t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u)) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    } else {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u);
        if ((t1 & 18439u) == 18434) {
            if (((!t0 ? (t1 & 0xFFFFF7FFu) : (t1 | 2048u)) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
    }
}

void uGUITextHud::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUITextHud::setMessage(u32 hudMsgId, u32 optionHudMsgId) {
    mRequestHudMsgId = hudMsgId;
    mRequestOptionHudMsgId = optionHudMsgId;
    mRequestOptionKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mRequestOptionIsIgnoreModifier = false;
}

void uGUITextHud::setMessage(u32 hudMsgId, nKeyCustom::KB_CUSTOM keyCustom, bool isIgnoreModifier) {
    mRequestHudMsgId = hudMsgId;
    mRequestOptionHudMsgId = 0xFFFFFFFF;
    mRequestOptionKeyCustom = keyCustom;
    mRequestOptionIsIgnoreModifier = isIgnoreModifier;
}

void uGUITextHud::erase() {
    mRequestHudMsgId = 0xFFFFFFFF;
    mRequestOptionHudMsgId = 0xFFFFFFFF;
    mRequestOptionKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mRequestOptionIsIgnoreModifier = false;
}

__attribute__((weak)) bool uGUITextHud::updateMessage() {
    DDON_STUB("uGUITextHud::updateMessage")
    return {};
}

const MtDTI& uGUITextHud::getDTI() const {
    return uGUITextHud::DTI;
}

