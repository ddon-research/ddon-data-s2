// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cOcdInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cOcdBase.h"
#include "cOcdCustomReqInfo.h"
#include "../../generated/shared/nAction.h"
#include "nObjCollision.h"
#include "nObjCondition.h"
#include "sObjCondition.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOcdInfo::getDTI() const {
    return cOcdInfo::DTI;
}

void* cOcdInfo::operator new(size_t sz, u32 align) {
    return cOcdInfo::getAllocator()->memAlloc(sz, align, cOcdInfo::DTI.getID());
}

cOcdInfo::cOcdInfo() : mOcdActParam(-1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, 1, 0) {
    init();
    setDtiPtr(nullptr);
}

cOcdInfo::cOcdInfo(const MtDTI* pDTI, const cOcdActParam& param) : mOcdActParam(-1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, -1, nAction::PRIO_NML_HIGHEST, 1, 0) {
    init();
    setDtiPtr(pDTI);
    mOcdActParam = param;
}

cOcdInfo::~cOcdInfo() {
    if (mpObjCondition == nullptr) {
        return;
    }
    delete mpObjCondition;
    mpObjCondition = nullptr;
}

void cOcdInfo::createProperty(MtPropertyList& s) {
}

void cOcdInfo::setup() {
}

bool cOcdInfo::isActive() const {
    return mOcdMode == nObjCondition::OCD_MODE_ACTIVE;
}

void cOcdInfo::reqChangeOcdMode(nObjCondition::OCD_REQ_MODE mode, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    if (mode == nObjCondition::OCD_REQ_INIT) {
        if (mpModel && mpModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_OCD_INIT, invThroughType)) {
            return;
        }
        if ((mOcdUID & 0xf000) == 0x1000) {
            if (mpModel && mpModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_OCD_INIT_BAD, invThroughType)) {
                return;
            }
        }
    }
    mOcdModeReq = mode;
    mOcdModeReqCheatCheck = ~mode;
}

bool cOcdInfo::isReqestAbleCustom(s32 priority) const {
    return mOcdCustomReq.mPriority < priority;
}

void cOcdInfo::setCustomReqest(const cOcdCustomReqInfo& reqInfo, s32 priority) {
    mOcdCustomReq.copy(reqInfo);
    mOcdCustomReq.mPriority = priority;
    mOcdCustomReq.mIsRequest = true;
}

bool cOcdInfo::isCustomRequest() const {
    return mOcdCustomReq.mIsRequest;
}

const cOcdCustomReqInfo& cOcdInfo::getCustomRequest() const {
    return mOcdCustomReq;
}

void cOcdInfo::clearCustomReqInfo() {
    mOcdCustomReq.clear();
}

nObjCondition::OCD_MODE cOcdInfo::getOcdMode() const {
    return mOcdMode;
}

void cOcdInfo::setOcdMode(nObjCondition::OCD_MODE mode) {
    mOcdMode = mode;
    mOcdModeCheatCheck = static_cast<u32>(~mode);
}

nObjCondition::OCD_REQ_MODE cOcdInfo::getOcdModeReq() const {
    return mOcdModeReq;
}

nObjCondition::OCD_MODE_REQ_RESULT cOcdInfo::getOcdReqResult() const {
    return mOcdReqResult;
}

void cOcdInfo::setOcdReqResult(nObjCondition::OCD_MODE_REQ_RESULT mode) {
    mOcdReqResult = mode;
    mOcdReqResultCheatCheck = static_cast<u32>(~mode);
}

void cOcdInfo::checkCheckOcd() {
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (static_cast<unsigned int>(mOcdMode) != static_cast<unsigned int>(~getOcdModeCheatCheck())) {
        if (mOcdUID == 12295) {
            sObjCondition::getInstance()->mCntCheatOcdAlter_Gold = sObjCondition::getInstance()->mCntCheatOcdAlter_Gold + 1u;
        } else {
            if ((mpModel->mUnitId & 208u) != 0) {
                sObjCondition::getInstance()->mCntCheatOcdAlter_PL = sObjCondition::getInstance()->mCntCheatOcdAlter_PL + 1u;
            } else {
                sObjCondition::getInstance()->mCntCheatOcdAlter_EM = sObjCondition::getInstance()->mCntCheatOcdAlter_EM + 1u;
            }
        }
    }
    if (static_cast<unsigned int>(mOcdModeReq) != static_cast<unsigned int>(~getOcdModeReqCheatCheck())) {
        if (mOcdUID == 12295) {
            sObjCondition::getInstance()->mCntCheatOcdAlter_Gold = sObjCondition::getInstance()->mCntCheatOcdAlter_Gold + 1u;
        } else {
            if ((mpModel->mUnitId & 208u) != 0) {
                sObjCondition::getInstance()->mCntCheatOcdAlter_PL = sObjCondition::getInstance()->mCntCheatOcdAlter_PL + 1u;
            } else {
                sObjCondition::getInstance()->mCntCheatOcdAlter_EM = sObjCondition::getInstance()->mCntCheatOcdAlter_EM + 1u;
            }
        }
    }
    if (static_cast<unsigned int>(mOcdReqResult) != static_cast<unsigned int>(~getOcdReqResultCheatCheck())) {
        if (mOcdUID == 12295) {
            sObjCondition::getInstance()->mCntCheatOcdAlter_Gold = sObjCondition::getInstance()->mCntCheatOcdAlter_Gold + 1u;
        } else {
            if ((mpModel->mUnitId & 208u) != 0) {
                sObjCondition::getInstance()->mCntCheatOcdAlter_PL = sObjCondition::getInstance()->mCntCheatOcdAlter_PL + 1u;
            } else {
                sObjCondition::getInstance()->mCntCheatOcdAlter_EM = sObjCondition::getInstance()->mCntCheatOcdAlter_EM + 1u;
            }
        }
    }
    if (mpObjCondition == nullptr) {
        return;
    }
    mpObjCondition->checkCheatOcd();
}

void cOcdInfo::reportCheatOcd() {
    if (mOcdUID == 12295) {
        sObjCondition::getInstance()->mCntCheatOcdAlter_Gold = sObjCondition::getInstance()->mCntCheatOcdAlter_Gold + 1u;
    } else {
        if ((mpModel->mUnitId & 208u) != 0) {
            sObjCondition::getInstance()->mCntCheatOcdAlter_PL = sObjCondition::getInstance()->mCntCheatOcdAlter_PL + 1u;
        } else {
            sObjCondition::getInstance()->mCntCheatOcdAlter_EM = sObjCondition::getInstance()->mCntCheatOcdAlter_EM + 1u;
        }
    }
}

void cOcdInfo::turnOffChengeRequest() {
    mOcdModeReq = nObjCondition::OCD_REQ_NONE;
    mOcdModeReqCheatCheck = 0xFFFFFFFF;
}

void cOcdInfo::turnOffReqResult() {
    mOcdReqResult = nObjCondition::OCD_RESULT_NONE;
    mOcdReqResultCheatCheck = 0xFFFFFFFF;
}

void cOcdInfo::setStatusParamRes(const cOcdStatusParamRes& data) {
    mpObjCondition->setStatusParamRes(data);
}

void cOcdInfo::setImuuneParamRes(const cOcdImmuneParamRes& data) {
    mpObjCondition->setImuuneParamRes(data);
}

inline cOcdInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdInfo::MyDTI cOcdInfo::DTI("cOcdInfo", &::MtObject::DTI, 152ul, 0u, 0u);

MtObject* cOcdInfo::MyDTI::newInstance() const {
    return new (16u) cOcdInfo;
}

