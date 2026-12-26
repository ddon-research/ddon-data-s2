// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIObjSoundReq.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIObjSoundReq::getDTI() const {
    return cGUIObjSoundReq::DTI;
}

cGUIObjSoundReq::~cGUIObjSoundReq() {
    DDON_STUB("cGUIObjSoundReq::~cGUIObjSoundReq")
    /* stub */
}

void cGUIObjSoundReq::createProperty(MtPropertyList& s) {
    this->cGUIObjNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "ReqType", reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::getReqType), reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::setReqType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "ReqNo", reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::getReqNo), reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::setReqNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Resource", reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::getResourceId), reinterpret_cast<MT_MFUNC>(&::cGUIObjSoundReq::setResourceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIObjSoundReq::isDrawableStatic() const {
    return false;
}

void cGUIObjSoundReq::play(f32 delta) {
    // Approximate from the ELF
    s32 v0_1 = mReqType;
    s32 v4_1;
    if (v0_1 == mReqTypeOld) {
        s32 v0_0 = mReqNo;
        if (v0_0 == mReqNoOld) {
            return;
        } else {
            if ((sGUI::mpInstance) == nullptr) {
                return;
            }
            if ((sSound::mpInstance) != nullptr) {
                v4_1 = v0_0;
            } else {
                return;
            }
        }
    } else {
        if ((sGUI::mpInstance) == nullptr) {
            return;
        } else {
            if ((sSound::mpInstance) == nullptr) {
                return;
            }
            v4_1 = mReqNo;
        }
    }
    mReqTypeOld = v0_1;
    mReqNoOld = v4_1;
    if (v0_1 <= -1) {
        if (mpSndReq == nullptr) {
            return;
        }
    }
    rSoundRequest* v6_0;
    if (v4_1 > -1) {
        v6_0 = mpSndReq;
        if (v0_1 > -1) {
            if (v6_0 == nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(static_cast<u32>(v0_1), static_cast<u32>(v4_1));
                return;
            }
        } else {
            if (v6_0 == nullptr) {
                return;
            }
        }
    } else {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(v6_0, static_cast<u32>(v4_1), reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

static auto ddon_emit_0x0198a580 __attribute__((used)) = &cGUIObjSoundReq::getReqType;

static auto ddon_emit_0x0198a590 __attribute__((used)) = &cGUIObjSoundReq::setReqType;

static auto ddon_emit_0x0198a5a0 __attribute__((used)) = &cGUIObjSoundReq::getReqNo;

static auto ddon_emit_0x0198a5b0 __attribute__((used)) = &cGUIObjSoundReq::setReqNo;

void cGUIObjSoundReq::setResourceId(u32 uId) {
    if (getResource() == nullptr) {
        return;
    }
    if (mResourceId == uId) {
        return;
    }
    nGUI::GENERALRESOURCE* pGeneral = getResource()->getGeneralResourceFromId(uId);
    if (pGeneral == nullptr) {
        return;
    }
    mResourceId = uId;
    if (mpSndReq != nullptr) {
        mpSndReq->release();
        mpSndReq = nullptr;
    }
    mpSndReq = static_cast<rSoundRequest*>(pGeneral->pResource);
}

static auto ddon_emit_0x0198a5c0 __attribute__((used)) = &cGUIObjSoundReq::getResourceId;

inline cGUIObjSoundReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjSoundReq::MyDTI cGUIObjSoundReq::DTI("cGUIObjSoundReq", &::cGUIObjNull::DTI, 256ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIObjSoundReq::MyDTI::newInstance() const {
    DDON_STUB("cGUIObjSoundReq::MyDTI::newInstance")
    return nullptr;
}

