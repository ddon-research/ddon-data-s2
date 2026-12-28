// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpMotionSe.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rSoundAreaInfo.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rStageInfo.h"
#include "rStageJoint.h"
#include "res_ptr.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uSoundMotionSe.h"
#include "uStageJoint.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpMotionSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionSe::MyDTI cpMotionSe::DTI("cpMotionSe", &::cpComponent::DTI, 480ul, 0u, 0u);

MtObject* cpMotionSe::MyDTI::newInstance() const {
    return new (16u) cpMotionSe;
}

void* cpMotionSe::operator new(size_t sz, u32 align) {
    return cpMotionSe::getAllocator()->memAlloc(sz, align, cpMotionSe::DTI.getID());
}

cpMotionSe::cpMotionSe() {
    mpChatVoice = nullptr;
    mNowX = -1;
    mNowZ = -1;
    mpModel = nullptr;
}

cpMotionSe::~cpMotionSe() {
    if (mpChatVoice == nullptr) {
        return;
    }
    mpChatVoice->release();
    mpChatVoice = nullptr;
}

void cpMotionSe::setup() {
    this->cpComponent::setup();
    MtObject* t0 = getOwner();
    if (t0 != nullptr) {
        if (t0->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
            if (pModel != nullptr) {
                pModel->updateMotion.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpMotionSe::updateMotion, "");
            }
        }
    }
    mMotionSe.mpTarModel = static_cast<uModel*>(t0);
}

void cpMotionSe::updateMotion() {
    mMotionSe.uSoundMotionSe::move();
}

void cpMotionSe::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpMotionSe::move() {
    if (!mActive) {
        return;
    }
    calcPartsArea();
}

void cpMotionSe::calcPartsArea() {
    if (!(mpModel->getDTI() == uHuman::DTI) && !(mpModel->getDTI() == uEnemy::DTI)) {
        return;
    }
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isSplitSbc(mpModel->getPos())) {
        return;
    }
    s32 mOldX = mNowX;
    s32 mOldZ = mNowZ;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isLestaniaStage() ||
        static_cast<aStage*>(sArea::getInstance()->getArea(2))->isCustomStage() ||
        static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage()) {
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isLestaniaStage()) {
            uStageJointCtrl* pStageJointCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageJointCtrl();
            if (pStageJointCtrl != nullptr) {
                MtVector3 targetPos = sWorldOffset::getInstance()->getRealPos(mpModel->getPos());
                if (pStageJointCtrl->calcJointArea(targetPos, mNowX, mNowZ)) {
                    if (mOldX != mNowX || mOldZ != mNowZ) {
                        rStageInfo* pStageInfo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo();
                        if (pStageInfo != nullptr) {
                            rSoundAreaInfo* pSndAreaInfo = pStageInfo->getSoundAreaInfo();
                            setAttributeRequestAll(pSndAreaInfo, true);
                        }
                        s8 areaNo = pStageJointCtrl->getJointArea()->getParam()->getAreaData(mNowZ, mNowX);
                        rSoundAreaInfo* pSndAreaInfo = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfo(areaNo);
                        setAttributeRequestAll(pSndAreaInfo, false);
                    }
                }
            }
        } else if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isCustomStage()) {
            uStagePartsCtrl* pStageCustomCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
            if (pStageCustomCtrl != nullptr) {
                MtVector3 targetPos = sWorldOffset::getInstance()->getRealPos(mpModel->getPos());
                if (pStageCustomCtrl->calcPartsArea(targetPos, mNowX, mNowZ)) {
                    if (mOldX != mNowX || mOldZ != mNowZ) {
                        rStageInfo* pStageInfo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo();
                        if (pStageInfo != nullptr) {
                            rSoundAreaInfo* pSndAreaInfo = pStageInfo->getSoundAreaInfo();
                            setAttributeRequestAll(pSndAreaInfo, true);
                        }
                        s8 areaNo = pStageCustomCtrl->getAreaNo(mNowZ);
                        rSoundAreaInfo* pSndAreaInfo = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfo(areaNo);
                        setAttributeRequestAll(pSndAreaInfo, false);
                    }
                }
            }
        }
    } else if (mNowX != 0 || mNowZ != 0) {
        rStageInfo* pStageInfo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo();
        if (pStageInfo != nullptr) {
            rSoundAreaInfo* pSndAreaInfo = pStageInfo->getSoundAreaInfo();
            setAttributeRequestAll(pSndAreaInfo, true);
        }
        mNowZ = 0;
        mNowX = 0;
    }
}

void cpMotionSe::setMotionSe(rSoundMotionSe* pMotionSe) {
    mMotionSe.setMotionSe(pMotionSe);
}

void cpMotionSe::setRequest(rSoundRequest* pReq, u32 type) {
    mMotionSe.setRequest(pReq, type);
}

rSoundRequest* cpMotionSe::getRequest(u32 type) {
    return mMotionSe.getRequest(type);
}

rSoundStreamRequest* cpMotionSe::getStreamRequest() {
    return mMotionSe.getStreamRequest();
}

void cpMotionSe::setAttributeSe(rSoundAttributeSe* pAttributeSe) {
    mMotionSe.setAttributeSe(pAttributeSe);
}

rSoundStreamRequest* cpMotionSe::getChatStreamRequest() {
    return mpChatVoice;
}

void cpMotionSe::setMotType(u8 type) {
    mMotionSe.mMotType = type;
}

void cpMotionSe::setMotionSeVoice(u32 sex, u32 voiceType) {
    cResource* pRes = static_cast<sSoundExt*>(sSound::getInstance())->loadPlVoiceSRQResource(sex, voiceType);
    if (pRes == nullptr) {
        return;
    }
    mMotionSe.setRequest(static_cast<rSoundRequest*>(pRes), 1u);
    pRes->release();
}

void cpMotionSe::setMotionSeVoicePawn(u32 sex, u32 voiceType, u32 personality) {
    cResource* pRes = static_cast<sSoundExt*>(sSound::getInstance())->loadPawnVoiceSRQResource(sex, voiceType, personality);
    if (pRes == nullptr) {
        return;
    }
    mMotionSe.setRequest(static_cast<rSoundRequest*>(pRes), 1u);
    pRes->release();
}

void cpMotionSe::setChatVoice(u32 sex, u32 voiceType) {
    if (mpChatVoice != nullptr) {
        mpChatVoice->release();
        mpChatVoice = nullptr;
        rSoundStreamRequest* pRes = static_cast<sSoundExt*>(sSound::getInstance())->loadChatVoiceStreamResource(sex, voiceType);
        if (pRes != nullptr) {
            pRes->addRef();
            mpChatVoice = pRes;
            pRes->release();
        }
    } else {
        rSoundStreamRequest* pRes = static_cast<sSoundExt*>(sSound::getInstance())->loadChatVoiceStreamResource(sex, voiceType);
        if (pRes != nullptr) {
            pRes->addRef();
            mpChatVoice = pRes;
            pRes->release();
        }
    }
}

void cpMotionSe::requestMotionSe(u16 id) {
    mMotionSe.requestMotionSebyWork(id, static_cast<u8>(1));
}

void cpMotionSe::setMotionSeCallFlag(u32 Index, bool Flag) {
    mMotionSe.setMotionSeCallFlag(Index, Flag);
}

const MtDTI& cpMotionSe::getDTI() const {
    return cpMotionSe::DTI;
}

void cpMotionSe::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

