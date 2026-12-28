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

inline cGUIObjSoundReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjSoundReq::MyDTI cGUIObjSoundReq::DTI("cGUIObjSoundReq", &::cGUIObjNull::DTI, 256ul, 0u, 0u);

MtObject* cGUIObjSoundReq::MyDTI::newInstance() const {
    return new (16u) cGUIObjSoundReq;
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

static auto ddon_emit_0x0198a580 __attribute__((used)) = &cGUIObjSoundReq::getReqType;

static auto ddon_emit_0x0198a590 __attribute__((used)) = &cGUIObjSoundReq::setReqType;

static auto ddon_emit_0x0198a5a0 __attribute__((used)) = &cGUIObjSoundReq::getReqNo;

static auto ddon_emit_0x0198a5b0 __attribute__((used)) = &cGUIObjSoundReq::setReqNo;

static auto ddon_emit_0x0198a5c0 __attribute__((used)) = &cGUIObjSoundReq::getResourceId;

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

void cGUIObjSoundReq::play(f32 delta) {
    if (mReqType == mReqTypeOld && mReqNo == mReqNoOld) {
        return;
    }
    if (sGUI::getInstance() == nullptr || sSound::getInstance() == nullptr) {
        return;
    }
    mReqTypeOld = mReqType;
    mReqNoOld = mReqNo;
    if (mReqType < 0 && mpSndReq == nullptr) {
        return;
    }
    if (mReqNo < 0) {
        return;
    }
    if (mReqType >= 0 && mpSndReq == nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mReqType, mReqNo);
    } else if (mpSndReq != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSndReq, mReqNo, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    }
}

const MtDTI& cGUIObjSoundReq::getDTI() const {
    return cGUIObjSoundReq::DTI;
}

bool cGUIObjSoundReq::isDrawableStatic() const {
    return false;
}

