// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cCameraGameTemplate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nCameraGame.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cCamExParamTemplate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamTemplate::DTI)->memFree(p_addr);
}

MtObject* cCamImpTemplate::MyDTI::newInstance() const {
    return new (16u) cCamImpTemplate;
}

cCamImpTemplate::~cCamImpTemplate() {
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

void cCamImpTemplate::createProperty(MtPropertyList& s) {
}

void cCamImpTemplate::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamTemplate = static_cast<const cCamExParamTemplate*>(getParam());
    mIndex = 0;
    mFrame = 0.0f;
    mExtendFrame = 0.0f;
    mpImple = nullptr;
    if (mpParamTemplate->getTemplateParamNum() != 0) {
        const nCameraGame::cTemplateParam* pTempParam = mpParamTemplate->getTemplateParam(0);
        const cCamExParam* param = getExParam(pTempParam->mIndex);
        if (param != nullptr) {
            setTemplateParam();
            mpImple = param->createCamImpInstance(mpC);
            mpImple->init(mpOwner, cameraPos, targetPos, angX, angY, true);
            mpImple->setEndInterporate(mpParamTemplate);
            moveSub(cameraPos, targetPos, angX, angY);
            return;
        }
    }
    mIsActEnd = true;
}

void cCamImpTemplate::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (mIsFinal) {
        return;
    }
    if (mpImple == nullptr) {
        return;
    }
    bool isEnd = false;
    const nCameraGame::cTemplateParam* pTempParam = mpParamTemplate->getTemplateParam(mIndex);
    if (pTempParam->mChFlag & nCameraGame::cTemplateParam::CH_ANIM_END) {
        if (mpImple->isActEnd()) {
            if (!static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_PAUSE)) {
                mExtendFrame += sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL);
            }
            if (mExtendFrame >= static_cast<sCameraExt*>(sCamera::getInstance())->getExtendAnimationTime()) {
                isEnd = true;
            }
        }
    }
    if (pTempParam->mChFlag & nCameraGame::cTemplateParam::CH_TIME) {
        if (mFrame >= pTempParam->mFrame + static_cast<sCameraExt*>(sCamera::getInstance())->getExtendAnimationTime()) {
            isEnd = true;
        }
    }
    if (pTempParam->mChFlag & nCameraGame::cTemplateParam::CH_NEXT) {
        if (static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_NEXT)) {
            static_cast<sCameraExt*>(sCamera::getInstance())->gcfOff(sCameraExt::GCF_NEXT);
            isEnd = true;
        }
    }
    if (isEnd) {
        mIndex++;
        if (mpParamTemplate->getTemplateParamNum() > mIndex) {
            mpImple->final(true);
            if (mpImple != nullptr) {
                delete mpImple;
                mpImple = nullptr;
            }
            const cCamExParam* param = getExParam(mpParamTemplate->getTemplateParam(mIndex)->mIndex);
            if (param == nullptr) {
                mIsActEnd = true;
                return;
            }
            mpImple = param->createCamImpInstance(mpC);
            setTemplateParam();
            MtVector3 cameraPos = mpC->getCameraPos();
            MtVector3 targetPos = mpC->getTargetPos();
            mpImple->init(mpOwner, cameraPos, targetPos, angX, angY, true);
            mpImple->setEndInterporate(mpParamTemplate);
            mpC->setCameraPos(cameraPos);
            mpC->setTargetPos(targetPos);
            mFrame = 0.0f;
            mExtendFrame = 0.0f;
            static_cast<sCameraExt*>(sCamera::getInstance())->setExtendAnimationTime(0.0f);
        } else {
            mIsFinal = true;
            if (mpImple->isEndWithAnm()) {
                mpImple->final(true);
                if (mpImple != nullptr) {
                    delete mpImple;
                    mpImple = nullptr;
                }
                mIsActEnd = true;
                return;
            }
        }
    }
    mpImple->ctrl(idealCam, idealTar, angX, angY);
}

void cCamImpTemplate::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    // workaround
    constexpr size_t t1 = 0xdbc;
    bool stop = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<sCameraExt*>(sCamera::getInstance())) + t1) & (1u << sCameraExt::GCF_PAUSE)) != 0;
    if (mpImple != nullptr) {
        mpImple->move(idealCam, idealTar, angX, angY);
    }
    if (stop) {
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<sCameraExt*>(sCamera::getInstance())) + t1) &= ~(1u << sCameraExt::GCF_PAUSE);
    } else {
        mFrame += sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL);
    }
}

void cCamImpTemplate::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->interporate(cameraPos, targetPos);
}

void cCamImpTemplate::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->adjust(cameraPos, targetPos, idealCam, idealTar);
}

void cCamImpTemplate::finalSub() {
    mpC->mpTemplateParam = nullptr;
    if (mpImple == nullptr) {
        return;
    }
    mpImple->final(true);
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

MtObject* cCamExParamTemplate::MyDTI::newInstance() const {
    return new (16u) cCamExParamTemplate;
}

void* cCamExParamTemplate::operator new(size_t sz, u32 align) {
    return cCamExParamTemplate::getAllocator()->memAlloc(sz, align, cCamExParamTemplate::DTI.getID());
}

void cCamExParamTemplate::copy(const cCamExParam* pParam) {
    cCamExParam::copy(pParam);
    const cCamExParamTemplate* pParamTemplate = static_cast<const cCamExParamTemplate*>(pParam);
    mTemplateParamArray.deleteAll(true);
    for (u32 i = 0; i < pParamTemplate->mTemplateParamArray.mLength; ++i) {
        const nCameraGame::cTemplateParam* pInfo = static_cast<const nCameraGame::cTemplateParam*>(pParamTemplate->mTemplateParamArray[i]);
        nCameraGame::cTemplateParam* pNew = new (16) nCameraGame::cTemplateParam();
        *pNew = *pInfo;
        mTemplateParamArray.add(pNew);
    }
}

void cCamExParamTemplate::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTemplateParamArray", static_cast<MtObject*>(&mTemplateParamArray), 0u, 0u);
}

const MtDTI& cCamExParamTemplate::getDTI() const {
    return cCamExParamTemplate::DTI;
}

cCamImpBase* cCamExParamTemplate::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpTemplate* t1 = new (16) cCamImpTemplate();
    constexpr size_t t2 = 0x20;
    constexpr size_t t3 = 0x8;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(t1) + t2) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(t1) + t3) = pCamera;
    return t1;
}

const MtDTI& cCamImpTemplate::getDTI() const {
    return cCamImpTemplate::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpTemplate::getType() const {
    return nCameraGame::TYPE_TEMPLATE;
}

inline cCamImpTemplate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpTemplate::MyDTI cCamImpTemplate::DTI("cCamImpTemplate", &::cCamImpBase::DTI, 208ul, 0u, 0u);

inline cCamExParamTemplate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamTemplate::MyDTI cCamExParamTemplate::DTI("cCamExParamTemplate", &::cCamExParam::DTI, 512ul, 0u, 0u);

