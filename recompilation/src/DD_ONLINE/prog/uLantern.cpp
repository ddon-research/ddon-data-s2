// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uLantern.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpEquip.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "../../XFramework/uShadow.h"
#include "uShadowExt.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLanternParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLanternParam::MyDTI cLanternParam::DTI("cLanternParam", &::MtObject::DTI, 80ul, 0u, 0u);

inline uLantern::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLantern::MyDTI uLantern::DTI("uLantern", &::uModel::DTI, 8080ul, 0u, 0u);

MtObject* cLanternParam::MyDTI::newInstance() const {
    return new (16u) cLanternParam;
}

cLanternParam::~cLanternParam() {
}

MtObject* uLantern::MyDTI::newInstance() const {
    return new (16u) uLantern(nullptr);
}

void* uLantern::operator new(size_t sz, u32 align) {
    return uLantern::getAllocator()->memAlloc(sz, align, uLantern::DTI.getID());
}

uLantern::uLantern(uDDOModel* owner) {
    mpEfcParent = nullptr;
    mpEfcHandle = nullptr;
    mpShadow = nullptr;
    mpLight = nullptr;
    mpOwner = owner;
}

uLantern::~uLantern() {
}

void uLantern::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
}

void uLantern::setup() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner == sPlayerManager::getInstance()->mpMyPlayer) {
        setPointLight();
    }
    setEffect();
}

void uLantern::setPointLight() {
    if (mpLight != nullptr) {
        mpLight->kill();
        mpLight = nullptr;
    }
    if (mpShadow != nullptr) {
        mpShadow->kill();
        mpShadow = nullptr;
    }
    if (mpOwner == nullptr) {
        return;
    }
    mpLight = new (16u) uLanternLight();
    if (mpLight != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_LIGHT), mpLight, static_cast<u64>(0));
        mpLight->setGroup(115u);
        mpLight->setShadowAtten(MtFloat2(0.9f, 0.0f));
        mpLight->setPriority(140u);
        mpLight->setParent(mpOwner, -1);
        mpLight->setPos(MtVector3(-35.0f, 120.0f, 65.0f));
        mpShadow = new (16u) uPointShadowExt();
        if (mpShadow != nullptr) {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_FILTER), mpShadow, sUnitExt::GPT_FILTER);
            mpShadow->setTargetLight(mpLight);
            mpShadow->setTargetLightEnable(true);
            mpShadow->setShadowMapType(uShadow::SHADOW_VARIANCE_MAP);
            mpShadow->setMapSize(256u);
            mpShadow->setVSMBlurType(uShadow::VSM_BLUR_BOX_5x5);
            mpShadow->setMappedToLight(true);
            if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && !sGame::getInstance()->isEnableLobbyLanternShadow()) {
                mpShadow->setMove(false);
                mpShadow->setDraw(false);
            }
        }
    }
    updateParameter();
}

void uLantern::setEffect() {
    uDDOModel* pParent = mpOwner;
    if (pParent != nullptr) {
        if (pParent->isKindOf(uHuman::DTI)) {
            uHuman* pHuman = static_cast<uHuman*>(mpOwner);
            if (pHuman->mpEquip != nullptr && pHuman->mpEquip->getLantern() != nullptr) {
                pParent = reinterpret_cast<uDDOModel*>(pHuman->mpEquip->getLantern());
            }
        }
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0u);
        if (pEpv != nullptr) {
            sEffectExt::EfcParam param;
            param.setParent(pParent, 0);
            mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 8, 0, param, pParent);
            mpEfcParent = pParent;
        }
    }
}

void uLantern::move() {
    this->uModel::move();
    updateParameter();
    updateEffect();
}

void uLantern::updateParameter() {
    if (mpOwner != nullptr) {
        u32 tblIndex;
        const cLanternParam* pParam = getParameter();
        if (pParam != nullptr) {
            if (mpLight != nullptr) {
                mpLight->setColor(pParam->getLightColor());
                mpLight->setAttenuation(pParam->getLightAttenuationStart(), pParam->getLightAttenuationEnd());
                mpLight->setPos(pParam->getLightOffset());
            }
            if (mpShadow != nullptr) {
                mpShadow->setLightPosOffset(pParam->getShadowLightOffset());
            }
        }
        bool flag = true;
        if (sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6)) {
            flag = sUnit::getInstance()->isGroupDraw(mpOwner);
        }
        if (mpLight != nullptr) {
            mpLight->setDraw(flag);
        }
        if (mpShadow != nullptr) {
            mpShadow->setDraw(flag);
        }
    } else {
        kill();
    }
}

void uLantern::updateEffect() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpEfcParent != nullptr) {
        if (!mpEfcParent->isEnable()) {
            mpEfcParent = nullptr;
        }
        return;
    }
    if (mpOwner->isKindOf(uHuman::DTI)) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        if (pHuman->mpEquip != nullptr && pHuman->mpEquip->getLantern() != nullptr && pHuman->mpEquip->getLantern()->isEnable()) {
            setEffect();
        }
    }
}

void uLantern::kill() {
    if (mpLight != nullptr) {
        mpLight->kill();
        mpLight = nullptr;
    }
    if (mpShadow != nullptr) {
        mpShadow->kill();
        mpShadow = nullptr;
    }
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uLantern::updatePtr() {
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpLight != nullptr) {
        if (!mpLight->isEnable()) {
            mpLight = nullptr;
        }
    }
    if (mpShadow != nullptr) {
        if (!mpShadow->isEnable()) {
            mpShadow = nullptr;
        }
    }
    if (mpEfcHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
            mpEfcHandle->mpOwner = nullptr;
            mpEfcHandle = nullptr;
        }
    }
}

void uLantern::setEnablePointShadow(bool f) {
}

const MtDTI& cLanternParam::getDTI() const {
    return cLanternParam::DTI;
}

const MtDTI& uLantern::getDTI() const {
    return uLantern::DTI;
}

