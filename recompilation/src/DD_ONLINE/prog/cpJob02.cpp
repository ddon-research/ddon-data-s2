// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cpJob02.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cCharParamEnemy.h"
#include "cContext.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cOcdBase.h"
#include "cOcdCustomReqInfo.h"
#include "../../XFramework/cResource.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpHeadCtrl.h"
#include "cpHmHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uShlBakuensen.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHuman { extern const cActList HumanJob02BaseActList[53]; }
namespace nHuman { extern const cActList HumanJob02CustomActList[59]; }

nKeyCommand::stKeyCommand Job02BaseActCommand[34] = {
    {8242, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8237, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8238, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8241, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8239, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8240, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8231, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8232, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8203, 4294967295, 10, 1, 1, 2, 0, 3, 4, 1, 47, 0, 255, false},
    {8204, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 47, 0, 255, false},
    {8201, 4294967295, 15, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8228, 8227, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8227, 8226, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8226, 8225, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8225, 8192, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8196, 8195, 0, 0, 0, 1, 0, 65535, 65535, 0, 0, 2, 255, true},
    {8195, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 8220, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 8197, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8220, 8213, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8220, 8214, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8197, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8211, 4294967295, 12, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {8212, 4294967295, 12, 1, 0, 2, 0, 1, 2, 1, 0, 0, 255, false},
    {8221, 8213, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8221, 8214, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8199, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8224, 8223, 0, 0, 0, 32, 0, 65535, 65535, 0, 0, 2, 255, true},
    {8223, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {195, 4294967295, 24, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job02CustomSkillCommand[62] = {
    {4294967295, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 4, 69, 0, 11, false},
    {4294967295, 4294967295, 3, 1, 0, 32, 0, 65535, 65535, 4, 69, 0, 11, false},
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, false},
    {4099, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4101, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4106, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4107, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 5, false},
    {4112, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4112, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4111, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4111, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4110, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4110, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4116, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 7, false},
    {4113, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4120, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 67, 0, 8, false},
    {4119, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 8, false},
    {4122, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 9, false},
    {4125, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 10, false},
    {4130, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 69, 0, 11, false},
    {4128, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 11, false},
    {4131, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 12, false},
    {4131, 8201, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 12, false},
    {4132, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 1, 70, 0, 12, false},
    {4136, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 13, false},
    {4137, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 71, 0, 13, false},
    {4154, 4151, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4141, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4154, 4151, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4141, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4141, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4142, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4142, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4142, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4143, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4143, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4143, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4144, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4144, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4144, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4145, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4145, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4145, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4146, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4147, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4148, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4149, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4150, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4146, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4147, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4148, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4149, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4150, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4146, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4147, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4148, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4149, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4150, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4140, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 72, 0, 14, false},
    {4139, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job02FuncCommandTbl[2] = {
    {13, 3, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(10), 11},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::MyDTI cpJob02::DTI("cpJob02", &::cpJobBase::DTI, 400ul, 0u, 0u);

inline cpJob02::cPullUpInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::cPullUpInfo::MyDTI cpJob02::cPullUpInfo::DTI("cpJob02::cPullUpInfo", &::MtObject::DTI, 128ul, 0u, 0u);

inline cpJob02::cKaenKoromoInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::cKaenKoromoInfo::MyDTI cpJob02::cKaenKoromoInfo::DTI("cpJob02::cKaenKoromoInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cpJob02::MyDTI::newInstance() const {
    return new (16u) cpJob02;
}

void* cpJob02::operator new(size_t sz, u32 align) {
    return cpJob02::getAllocator()->memAlloc(sz, align, cpJob02::DTI.getID());
}

MtObject* cpJob02::cPullUpInfo::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(cpJob02::cPullUpInfo::DTI)->memAlloc(sizeof(cpJob02::cPullUpInfo), 16u, cpJob02::cPullUpInfo::DTI.getID());
    // workaround
    cpJob02::cPullUpInfo* t2 = new (t1) cpJob02::cPullUpInfo(*static_cast<cpJob02::cPullUpInfo*>(t1));
    t2->mCheckPhase = 0;
    t2->mInfoArray.elems[0].mIsEnable = false;
    t2->mInfoArray.elems[1].mIsEnable = false;
    t2->mInfoArray.elems[2].mIsEnable = false;
    return t2;
}

MtObject* cpJob02::cKaenKoromoInfo::MyDTI::newInstance() const {
    return new (16u) cpJob02::cKaenKoromoInfo;
}

void cpJob02::cKaenKoromoInfo::setup(uHuman& human, f32 time, u32 skillLv) {
    mTimer = time;
    mExecPhase = eExecSetup;
    if (human.getOcdCtrlPtr()->isOcdActive(0x1005)) {
        human.getOcdCtrlPtr()->reqOcdCure(0x1005);
    }
    u32 adjustIndex = 101 + skillLv;
    mDamageTimer = mDamageInterval = human.getJobAdjustParam(adjustIndex);
    adjustIndex = 99;
    if (skillLv > 5) {
        adjustIndex = 100;
    }
    const HP_DATATYPE maxHP = human.getContextInterface().getHpMax(0);
    mDamage = static_cast<HP_DATATYPE>(static_cast<double>(maxHP) * human.getJobAdjustParam(adjustIndex));
    cContextInterface& pCon = human.getContextInterface();
    pCon.addCustomWork(0x100);
    pCon.setFJobWork0(mTimer);
    cOcdCustomReqInfo reqInfo;
    reqInfo.mActiveTime = time;
    if (human.getOcdCtrlPtr()->isOcdActive(0x2001)) {
        cOcdStatusParam* pOcdParam = human.getOcdCtrlPtr()->getStatusParam(0x2001);
        if (pOcdParam != nullptr) {
            if (pOcdParam->getActiveTime() < reqInfo.mActiveTime) {
                pOcdParam->setActiveTime(reqInfo.mActiveTime);
                pOcdParam->setActiveTimeMax(reqInfo.mActiveTime);
            }
        }
    } else {
        human.getOcdCtrlPtr()->reqOcdApplyCustom(0x2001, reqInfo, nObjCondition::OCD_REASON_HIT, 60.0f, 0);
    }
}

void cpJob02::cKaenKoromoInfo::clear(uHuman& human) {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&human) + 9024) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&human) + 9024)) | 1;
    mTimer = 0.0f;
    cContextInterface::subCustomWork(human.mContextInterface.mpContextInstance, human.mContextInterface.mpContextCharacter, static_cast<u16>(256));
    if (human.getOcdCtrlPtr()->isRecoverEnd()) {
        human.getOcdCtrlPtr()->cancelOcdReqest(8193u);
        human.getOcdCtrlPtr()->reqOcdCure(8193u);
    } else {
        nObjCondition::stOcdActiveData frame42;
        frame42.mActiveLv = 0;
        frame42.mImmuneLv = 0;
        cContextInterface::setOcdActiveData(human.mContextInterface.mpContextInstance, human.mContextInterface.mpContextCharacter, 8193u, frame42, false);
    }
    mExecPhase = eExecNone;
}

void cpJob02::cKaenKoromoInfo::update(uHuman& human) {
    cContextInterface& pCon = human.getContextInterface();
    bool isKaenkoromo = pCon.isCustomWork(nHuman::CUSTOM_WORK_ACTIVE_KAENKOROMO);
    if (isKaenkoromo) {
        switch (mExecPhase) {
            case eExecSetup:
                mExecPhase = eExecUpdate;
                break;
            case eExecUpdate:
            {
                human.requestOutline(sEffectExt::OUTLINE_REINFORCEMENT);
                f32 timer = pCon.getFJobWork0();
                nHumanActUtility::reqOnSyncFlag(&human, 0x2000000000000);
                if (human.isMaster()) {
                    timer -= sMain::getInstance()->getDeltaTime();
                    pCon.setFJobWork0(timer);
                    if (timer <= 0.0f || human.isDead() ||
                        human.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_WET) ||
                        human.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_STONE) ||
                        human.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_GOLD) ||
                        human.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)) {
                        clear(human);
                    }
                }
                if (mDamageTimer <= 0.0f) {
                    rSoundRequest* pRes = human.getCstmMotionSe(nHuman::CUSTOM_SKILL_ID_11);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 101, &human, human.getWorldMatrix(2).pos());
                    human.getHpDamageCtrlPtr()->addDamage(mDamage, false, 0);
                    mDamageTimer = mDamageInterval;
                }
                mDamageTimer -= sMain::getInstance()->getDeltaTime();
                break;
            }
        }
    }
}

cpJob02::cpJob02() : mpWire(nullptr), mIsBakuensenSet(false), mIsWireHit(false), mWireHitPos(MtVector3::Zero), mIsAvoid_CS03(false), mIsLockOnMode(false), mLookAtPos(MtVector3::Zero), mCheckPhase(0), mCustom06WaitTime(0.0f), mSeocndJumpCount(0) {
    mCS12CounterType = static_cast<cpJob02::eCS12CounterType>(0);
    mIsCaounterWait = false;
    mCs10HitPos = MtVector3::Zero;
    mIsCs10HitCamera = false;
    mAirCountCS14 = 0;
    mAirCountCS13 = 0;
    mCs10HitCameraTimer = 0.0f;
    mpShlBakuensen = nullptr;
    mAirKamaeNaoshiCnt = 0;
}

cpJob02::~cpJob02() {
}

void cpJob02::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpWire != nullptr) {
        if (!mpWire->isEnable()) {
            mpWire = nullptr;
        }
    }
    if (mpShlBakuensen == nullptr) {
        return;
    }
    if (mpShlBakuensen->isEnable()) {
        return;
    }
    mpShlBakuensen = nullptr;
}

void cpJob02::reset() {
    this->cpJobBase::reset();
    if (mpWire == nullptr) {
        return;
    }
    mpWire->kill();
    mpWire = nullptr;
}

void cpJob02::setup() {
    this->cpJobBase::setup();
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJob02::compMoveAfter, "");
}

void cpJob02::compMoveAfter() {
    if (mCheckPhase == 0) {
        if (mPullUpInfo.mInfoArray.elems[0].mIsEnable) {
            mCheckPhase = 1;
        }
    }
    if ((mpHuman->mObjStatus & 1ul) == 0) {
        return;
    }
    mAirKamaeNaoshiCnt = 0;
}

void cpJob02::kill() {
    if (mpWire == nullptr) {
        return;
    }
    mpWire->kill();
    mpWire = nullptr;
}

void cpJob02::init() {
    if (sArea::getInstance() != nullptr && !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        clearKaenKoromo();
    }
    cContextInterface& pCon = mpHuman->getContextInterface();
    if (pCon.isCustomWork(256)) {
        nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(0x1020, mpHuman->getJob());
        nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(skillID);
        setupKaenKoromo(pCon.getFJobWork0(), skillLv);
        cpShlShotCtrl::cShlShotReqInfo shellinfo;
        shellinfo.mShotGroup = 3;
        shellinfo.mShotIndex = 0;
        shellinfo.mpTarget = mpHuman;
        shellinfo.mPos = mpHuman->getWorldPos();
        shellinfo.mDirection = mpHuman->getQuat().getDirection();
        shellinfo.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
        mpHuman->getShlShotCtrlPtr()->requestShotShell(shellinfo, false);
    }
}

void cpJob02::clearKaenKoromo() {
    mKaenkoromoInfo.clear(*mpHuman);
}

void cpJob02::setupKaenKoromo(f32 time, u32 skillLv) {
    mKaenkoromoInfo.setup(*mpHuman, time, skillLv);
    uHuman* t0 = mpHuman;
    nHumanActUtility::reqSetSynchronizeEffect(t0, t0->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_11), 0x2000000000000ul, 1u, 0, 0, -1, MtVector3::Zero);
}

void cpJob02::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWireHitPos.x = offset.x + mWireHitPos.x;
    mWireHitPos.y = offset.y + mWireHitPos.y;
    mWireHitPos.z = offset.z + mWireHitPos.z;
    mLookAtPos.x = offset.x + mLookAtPos.x;
    mLookAtPos.y = offset.y + mLookAtPos.y;
    mLookAtPos.z = offset.z + mLookAtPos.z;
}

void cpJob02::before() {
    this->cpJobBase::before();
    if ((mpHuman->mObjStatus & 2ul) != 0) {
        return;
    }
    mSeocndJumpCount = 0;
    mAirCountCS13 = 0;
    mAirCountCS14 = 0;
}

void cpJob02::update() {
    this->cpJobBase::update();
    mKaenkoromoInfo.update(*mpHuman);
    updateLookAtPos();
    updateLockOnMode();
    uHuman* t0 = mpHuman;
    if (mCustom06WaitTime > 0.0f) {
        mCustom06WaitTime = mCustom06WaitTime - t0->mDeltaTime;
        if (0.0f > mCustom06WaitTime) {
            mCustom06WaitTime = 0.0f;
        }
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    if (!mIsCs10HitCamera) {
        return;
    }
    mCs10HitCameraTimer = mCs10HitCameraTimer - mpHuman->mDeltaTime;
    if (0.0f >= mCs10HitCameraTimer) {
        mIsCs10HitCamera = false;
        mCs10HitCameraTimer = 0.0f;
        if (sGame::getInstance()->mCharData.mCharData.mOption.mIsCamDrama) {
            mpHuman->mCameraExPos.x = mCs10HitPos.x;
            mpHuman->mCameraExPos.y = mCs10HitPos.y;
            mpHuman->mCameraExPos.z = mCs10HitPos.z;
            mpHuman->mCameraExPos.pad_ = 0.0f;
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(103u, static_cast<const uDDOModel*>(mpHuman), false);
        }
    }
}

void cpJob02::updateLookAtPos() {
    f32 range = getWireLookAtLength();
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    MtVector3 offset = pCamera->getTargetPos() - pCamera->getCameraPos();
    offset.setLength(range);
    mLookAtPos = pCamera->getTargetPos() + offset;
}

void cpJob02::updateLockOnMode() {
    if (!mpHuman->isMyPlayer()) {
        return;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        return;
    }
    const u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
    bool isLockModeForceOff = false;
    switch (ActNo) {
    case nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK:
    case nHuman::ACT_STAMINA_REFRESH_FROM_DASH:
    case nHuman::ACT_CATAPULT:
    case nHuman::ACT_JOB_02_WIRE_THROW:
    case nHuman::ACT_JOB_02_WIRE_THROW_AIR:
    case nHuman::ACT_JOB_02_WIRE_JUMP:
    case nHuman::ACT_JOB_02_WIRE_JUMP_AIR:
    case nHuman::ACT_JOB_02_WIRE_JUMPHIT_KICK:
        isLockModeForceOff = true;
        break;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
        isLockModeForceOff = true;
    }
    const u64 checkstatus = 0xa034;
    if (mpHuman->isObjStatus(checkstatus)) {
        isLockModeForceOff = true;
    }
    if (mpHuman->isItemMode()) {
        isLockModeForceOff = true;
    }
    if (mpHuman->isNowEmotion()) {
        isLockModeForceOff = true;
    }
    if (mpHuman->isBringOM()) {
        isLockModeForceOff = true;
    }
    if (!mIsLockOnMode && isLockModeForceOff) {
        return;
    }
    if (!mIsLockOnMode) {
        if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            mIsLockOnMode = true;
            mpHuman->mpHeadCtrl->onFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            mpHuman->mpHeadCtrl->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_WIRE, nDDOModel::TYPE_COMMON);
        }
    }
    if (mIsLockOnMode) {
        if (!mpHuman->getInputPtr()->mBtnInfo.on.subWeapon || isLockModeForceOff) {
            mIsLockOnMode = false;
            mpHuman->mpHeadCtrl->offFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            mpHuman->getLockOnTargetMgrPtr()->endAll();
        } else {
            if (!mpHuman->isObjStatus(0x508a37c)) {
                mpHuman->mpHeadCtrl->onFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            } else {
                mpHuman->mpHeadCtrl->offFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            }
            mpHuman->mpHeadCtrl->setTargetPos(mLookAtPos);
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(100, mpHuman, false);
            const f32 angle = getWireLockAngle(false);
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            const f32 lockrange = (mLookAtPos - pCamera->getCameraPos()).length();
            getLockonTarget(lockrange, angle);
            mpHuman->mpHmHeadCtrl->requestThrough();
        }
    }
}

void cpJob02::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob02CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob02BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job02", "RES_ID_M0002_CO_LMT", 768u);
    setJobMotion("job02", "RES_ID_M0002_AT_LMT", 1024u);
    setJobMotionParam("job02", "RES_ID_M0002_CO_MOTPARAM", 768u);
    setJobMotionParam("job02", "RES_ID_M0002_AT_MOTPARAM", 1024u);
    setJobParam("job02", "RES_ID_JOB02PARAM_AJP");
    setJumpParam("job02", "RES_ID_JOB02JMPPARAM_JMP");
    setCollision("job02", "RES_ID_JOB02_ATK_COL", 1u);
    setShlParam("job02", "RES_ID_JOB02_SHL");
    setEpvData("job02", "RES_ID_P_PL0002_EPV");
    setJobSe("job02", "RES_ID_JOB_02_SRQR");
    setStaminaParam("job02", "RES_ID_JOB02_SDT");
    createWireModel("job02");
    if (mpHuman->isMaster()) {
        setCameraParam("job02", "RES_ID_PL02_CPL");
    }
    if (mpHuman->mpKeyCommand == nullptr) {
        return;
    }
    mpHuman->mpKeyCommand->setCommandTbl(1, Job02BaseActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(0, Job02CustomSkillCommand);
    mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job02FuncCommandTbl;
}

void cpJob02::createWireModel(MT_CTSTR jobTag) {
    if (mpWire != nullptr) {
        return;
    }
    cResource* pRes = sArchiveManager::getInstance()->createRes(jobTag, "RES_ID_WP313000_MOD", 1, false);
    if (pRes == nullptr) {
        return;
    }
    mpWire = static_cast<uJobEquip*>(sUnitManager::newDDOModel(uJobEquip::DTI, nullptr).mpUnit);
    if (mpWire != nullptr) {
        mpWire->setModel(static_cast<rModel*>(pRes));
        mpHuman->addSpecialEquipArray(mpWire);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(mpHuman->getMoveLine())), mpWire, sUnitExt::GPT_PLAYER_SUB1);
        mpWire->setParent(mpHuman, 14);
        mpWire->setPos(MtVector3(-11.0f, 1.0f, -1.0f));
        mpWire->setAngle(0.15707965f);
        mpWire->setPartsDisp(true, 1);
        mpWire->setPartsDisp(false, 2);
    }
    pRes->release();
}

void cpJob02::setupJobDataSafeArea() {
    createWireModel("job02safe");
}

void cpJob02::callbackCatch(cHitInfo* pHitInfo) {
}

void cpJob02::callbackCatch_Shl(cShlNotifyInfo* pInfo) {
    const cAttackParam* pAtkParam = *reinterpret_cast<const cAttackParam* const*>(reinterpret_cast<const char*>(pInfo) + 0x8);
    uDDOModel* pDfdModel = *reinterpret_cast<uDDOModel* const*>(reinterpret_cast<const char*>(pInfo) + 0x18);
    MtVector3 hitPos = *reinterpret_cast<const MtVector3*>(reinterpret_cast<const char*>(pInfo) + 0x30);
    callbackCatch_sub(pAtkParam, pDfdModel, hitPos);
}

__attribute__((weak)) void cpJob02::callbackCatch_sub(const cAttackParam* pAttackParam, uDDOModel* pDfdModel, const MtVector3& hitPos) {
    DDON_STUB("cpJob02::callbackCatch_sub")
    /* stub */
}

void cpJob02::callbackDamage(cHitInfo* pHitInfo) {
}

void cpJob02::callbackAttack(cHitInfo* pHitInfo) {
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (!mIsCs10HitCamera) {
                if (mpHuman->getActMgrPtr()->getActionNo() == 4126) {
                    mCs10HitPos.x = pHitInfo->mHitPos.x;
                    mCs10HitPos.y = pHitInfo->mHitPos.y;
                    mCs10HitPos.z = pHitInfo->mHitPos.z;
                    mCs10HitPos.pad_ = 0.0f;
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPlayer) {
                            u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                            if ((actNo - 8192u) <= 2u) {
                                nDDOUtility::requestOnTutorialFlg(6);
                            }
                            if ((actNo - 8195u) <= 1u) {
                                nDDOUtility::requestOnTutorialFlg(7);
                            }
                            if ((actNo - 8199u) <= 1u) {
                                nDDOUtility::requestOnTutorialFlg(8);
                            }
                        }
                    }
                } else {
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPlayer) {
                            u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                            if ((actNo - 8192u) <= 2u) {
                                nDDOUtility::requestOnTutorialFlg(6);
                            }
                            if ((actNo - 8195u) <= 1u) {
                                nDDOUtility::requestOnTutorialFlg(7);
                            }
                            if ((actNo - 8199u) <= 1u) {
                                nDDOUtility::requestOnTutorialFlg(8);
                            }
                        }
                    }
                }
            } else {
                uHuman* t1 = mpHuman;
                if (t1->isMaster()) {
                    if (t1->uDDOModel::mIsPlayer) {
                        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                        if ((actNo - 8192u) <= 2u) {
                            nDDOUtility::requestOnTutorialFlg(6);
                        }
                        if ((actNo - 8195u) <= 1u) {
                            nDDOUtility::requestOnTutorialFlg(7);
                        }
                        if ((actNo - 8199u) <= 1u) {
                            nDDOUtility::requestOnTutorialFlg(8);
                        }
                    }
                }
            }
        } else {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                    if ((actNo - 8192u) <= 2u) {
                        nDDOUtility::requestOnTutorialFlg(6);
                    }
                    if ((actNo - 8195u) <= 1u) {
                        nDDOUtility::requestOnTutorialFlg(7);
                    }
                    if ((actNo - 8199u) <= 1u) {
                        nDDOUtility::requestOnTutorialFlg(8);
                    }
                }
            }
        }
    } else {
        uHuman* t1 = mpHuman;
        if (t1->isMaster()) {
            if (t1->uDDOModel::mIsPlayer) {
                u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                if ((actNo - 8192u) <= 2u) {
                    nDDOUtility::requestOnTutorialFlg(6);
                }
                if ((actNo - 8195u) <= 1u) {
                    nDDOUtility::requestOnTutorialFlg(7);
                }
                if ((actNo - 8199u) <= 1u) {
                    nDDOUtility::requestOnTutorialFlg(8);
                }
            }
        }
    }
}

void cpJob02::callbackAttackTest(cHitInfo* pHitInfo) {
    if (mpHuman != nullptr) {
        uDDOModel* pDfdModel = pHitInfo->mpDfdModel;
        const cAttackParam* pAtkParam = pHitInfo->mpAtkNode->getAttackParam();
        MtVector3 hitPos(pHitInfo->mHitPos);
        callbackCatch_sub(pAtkParam, pDfdModel, hitPos);
    }
}

void cpJob02::callbackDamageTest(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    checkCs03AvoidFlg();
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_02_BASE_EVASION_00) {
            nDDOUtility::requestOnTutorialFlg(66);
        }
    }
}

void cpJob02::callbackCaughtTest(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr->getActionNo() != 4101) {
        return;
    }
    mIsAvoid_CS03 = true;
}

bool cpJob02::checkCndEnableDelayCombo() const {
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8225u, nHuman::JOB_ID_02);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176)) != 0;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void cpJob02::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (!mpHuman->checkCanCounter(HitInfo)) {
        return;
    }
    if (HitInfo.mCommonInfo.mpAttackParam->mRangeType2 == 2) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    bool isSuccess = false;
    if (mIsCaounterWait) {
        if (mpHuman->isMaster()) {
            uDDOModel* pAtkModel = HitInfo.mCommonInfo.mpAtkModel;
            if (pAtkModel != nullptr && pAtkModel->isEnable() && !pAtkModel->isDead()) {
                bool isCanUse = false;
                if (pAtkModel->isEnemy()) {
                    uEnemy* pEm = static_cast<uEnemy*>(pAtkModel);
                    if (!pEm->isAnimal()) {
                        isCanUse = true;
                    }
                } else if (pAtkModel->isHumanEnemy()) {
                    isCanUse = true;
                }
                if (isCanUse) {
                    mpHuman->setClimbEnemy(HitInfo.mCommonInfo.mpAtkModel);
                    mpHuman->setClimbEnemyUId(HitInfo.mCommonInfo.mpAtkModel->getUnitParam());
                    cContextInterface& pInterface = mpHuman->getContextInterface();
                    pInterface.setClimbEnemyUId(mpHuman->getClimbEnemyUId());
                    bool isBigEnemy = false;
                    if (pAtkModel->isEnemy()) {
                        uEnemy* pEm = static_cast<uEnemy*>(pAtkModel);
                        cCharParamEnemy* pEmCharPram = pEm->getCharaParamEnemyObj();
                        if (pEmCharPram != nullptr && (pEmCharPram->mEnemyBodySizeSe == 2 || pEmCharPram->mEnemyBodySizeSe == 3)) {
                            isBigEnemy = true;
                            cpObjCollisionBase* pObjColl = pEm->getObjCollisionPtr();
                            MtVector3 serchPos = mpHuman->getWorldMatrix(0).pos();
                            MtVector3 resultHitPos, resultHitNormal;
                            const cHitGeom* pGeom = pObjColl->findClosest(serchPos, 8, resultHitPos, resultHitNormal);
                            if (pGeom != nullptr) {
                                s32 jntNo = pGeom->mpSrcGeom->mJnt0;
                                MtVector3 pos, normal;
                                calcHitPos(pGeom, serchPos, &pos, &normal);
                                MtMatrix invmat = pEm->getWorldMatrix(jntNo);
                                invmat = invmat.inverse();
                                pos = pos.transformCoord(invmat);
                                mpHuman->setClimbJointNo(jntNo);
                                mpHuman->setClimbJointOffset(pos);
                                pInterface.setClimbEnemyJointNo(jntNo);
                                pInterface.setClimbEnemyJointOffset(mpHuman->getClimbJointOffset());
                            }
                        }
                    }
                    if (!isBigEnemy) {
                        mCS12CounterType = eCS12CounterSmall;
                    } else {
                        mCS12CounterType = eCS12CounterLarge;
                    }
                }
            }
        }
        mpHuman->clearHitEffectFlag(HitInfo);
        mpHuman->clearHitSEFlag(HitInfo);
        mpHuman->clearHitStop(HitInfo);
        mpHuman->clearPhysAttack(HitInfo);
        mpHuman->clearMgcAttack(HitInfo);
        mpHuman->clearShrinkDamage(HitInfo);
        mpHuman->clearBlowDamage(HitInfo);
        mpHuman->clearDownDamage(HitInfo);
        mpHuman->setAnyFlag(HitInfo, 0x18000);
    }
}

bool cpJob02::calcHitPos(const cHitGeom* pGeom, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal) {
    bool ret = false;
    MtVector3 HitCenterPos;
    MtVector3 normal;
    MtVector3 hit_pos;
    const MtCapsule* pCap = pGeom->getCapsule();
    f32 radius = 0.0f;
    if (pCap != nullptr) {
        const MtVector3 n = (pCap->p1 - pCap->p0).normalizeFast();
        const MtVector3 Dir = pos - pCap->p0;
        const f32 ip = n.innerProduct(Dir);
        radius = pCap->r;
        if (ip >= 0.0f && ip < (pCap->p1 - pCap->p0).length()) {
            HitCenterPos = pCap->p0 + n * ip;
        } else if (ip < 0.0f) {
            HitCenterPos = pCap->p0;
        } else {
            HitCenterPos = pCap->p1;
        }
    } else {
        const MtSphere* pSphere = pGeom->getSphere();
        HitCenterPos = pSphere->getPos();
        radius = pSphere->r;
    }
    const f32 r = 1.0f;
    if (radius < r) {
        radius = r;
    }
    if ((pos - HitCenterPos).lengthSq() > 0.01f) {
        normal = (pos - HitCenterPos).normalizeFast();
        ret = true;
    } else {
        normal = MtVector3::Zero;
    }
    hit_pos = HitCenterPos + normal * radius;
    if (pNormal != nullptr) {
        *pNormal = normal;
    }
    if (pPos != nullptr) {
        *pPos = hit_pos;
    }
    return ret;
}

f32 cpJob02::getWireLookAtLength() const {
    f32 range = mpHuman->getJobAdjustParam(33);
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo()->checkAbility(static_cast<nAbility::ABILITY_ID>(101), level, param, 0)) {
            range += static_cast<f32>(param);
        }
    }
    return range;
}

f32 cpJob02::getWireLockAngle(bool isWide) const {
    if (isWide) {
        return mpHuman->getJobAdjustParam(31u);
    } else {
        return mpHuman->getJobAdjustParam(32u);
    }
}

const cpLockOn::cLockOnTarget* cpJob02::getLockonTarget(f32 range, f32 angle) {
    const cpLockOn::cLockOnTarget* plock = nullptr;
    if (mpHuman->isMyPlayer()) {
        cContextCharacter* pConChar = mpHuman->getContext();
        if (pConChar != nullptr) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalizeFast();
            plock = sLockOnManager::getInstance()->getShootTarget(mpHuman, cameraVec, pCamera->getCameraPos(), range, cos(angle * 0.0174532942f), nullptr, nullptr, 0);
            if (plock != nullptr) {
                if (mpHuman->getLockOnTargetMgrPtr() != nullptr && mpHuman->getLockOnTargetMgrPtr()->isActive()) {
                    mpHuman->getLockOnTargetMgrPtr()->setLockOnType(nDDOModel::TYPE_NO_EFF);
                    mpHuman->getLockOnTargetMgrPtr()->add(plock, true);
                }
            } else {
                if (mpHuman->getLockOnTargetMgrPtr() != nullptr && mpHuman->getLockOnTargetMgrPtr()->isActive()) {
                    mpHuman->getLockOnTargetMgrPtr()->endAll();
                }
            }
        }
    }
    return plock;
}

bool cpJob02::isCheckLockOnModeActPal() const {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                return false;
            } else {
                u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                if (static_cast<int>(ActNo) <= 8210) {
                    if ((ActNo - 29u) > 1u) {
                        if (ActNo != 195) {
                            return ((!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI && ((mpHuman->mObjStatus & 41012ul) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                        }
                    }
                    return ((((mpHuman->mObjStatus & 41012ul) == 0) && ((static_cast<unsigned long>(static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) | 1) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                } else {
                    if ((ActNo - 8211u) <= 6u) {
                        if (((79u >> ((ActNo - 8211u) & 31u)) & 1u) != 0) {
                            return ((((mpHuman->mObjStatus & 41012ul) == 0) && ((static_cast<unsigned long>(static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) | 1) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                        }
                    }
                    return ((!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI && ((mpHuman->mObjStatus & 41012ul) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

f32 cpJob02::getWireLockRange() const {
    f32 range = getWireLookAtLength();
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    MtVector3 offset = pCamera->getTargetPos() - pCamera->getCameraPos();
    f32 length = offset.length();
    return range + length;
}

bool cpJob02::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId((ActNo == 8203) ? 8204u : static_cast<unsigned int>(ActNo), nHuman::JOB_ID_02);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176));
                return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
            }
        }
        return static_cast<int>(skillLv) <= 0;
    } else {
        return false;
    }
}

bool cpJob02::checkTransCS06(s32 ActNo) {
    if (mpHuman != nullptr) {
        if (mpHuman->isDead()) {
            return false;
        } else {
            if (0.0f >= mCustom06WaitTime) {
                if (mpHuman->isCanCustomCancelAction()) {
                    if (ActNo != 4112) {
                        if (ActNo == 4111) {
                            return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 8945)) & 32) >> 5);
                        } else {
                            if ((ActNo == 4110) && (((mpHuman->mObjStatus >> 8) & 32ul) == 0)) {
                                return (mpHuman->mObjStatus & 4ul) == 0;
                            }
                            return false;
                        }
                    } else {
                        if ((mpHuman->mObjStatus & 4ul) != 0) {
                            nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4110u, nHuman::JOB_ID_02);
                            unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t0 != 0) {
                                if (static_cast<int>(skillID) <= 20) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                        u32 t2 = nHuman::getCustomSkillIdArrayIndex(skillID);
                                        return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                                    }
                                } else {
                                    return false;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

void cpJob02::setCS06WaitTimer(nHuman::HM_SKILL_LV skillLv) {
    switch (static_cast<unsigned int>(skillLv - 1)) {
        case 0:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(59u);
            break;
        }
        case 1:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(60u);
            break;
        }
        case 2:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(61u);
            break;
        }
        case 3:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(62u);
            break;
        }
        case 4:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(63u);
            break;
        }
        case 5:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(64u);
            break;
        }
        case 6:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(65u);
            break;
        }
        case 7:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(66u);
            break;
        }
        case 8:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(67u);
            break;
        }
        case 9:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(68u);
            break;
        }
        default:
        {
            break;
        }
    }
}

f32 cpJob02::getCS06WaitTimeMax() const {
    nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4110u, nHuman::JOB_ID_02);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
    if (t0 != 0) {
        if (static_cast<int>(skillID) <= 20) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(skillID)) * 4)) + 2376));
                switch (static_cast<unsigned int>(SkillLv - 1)) {
                    case 0:
                    {
                        return mpHuman->getJobAdjustParam(59u);
                    }
                    case 1:
                    {
                        return mpHuman->getJobAdjustParam(60u);
                    }
                    case 2:
                    {
                        return mpHuman->getJobAdjustParam(61u);
                    }
                    case 3:
                    {
                        return mpHuman->getJobAdjustParam(62u);
                    }
                    case 4:
                    {
                        return mpHuman->getJobAdjustParam(63u);
                    }
                    case 5:
                    {
                        return mpHuman->getJobAdjustParam(64u);
                    }
                    case 6:
                    {
                        return mpHuman->getJobAdjustParam(65u);
                    }
                    case 7:
                    {
                        return mpHuman->getJobAdjustParam(66u);
                    }
                    case 8:
                    {
                        return mpHuman->getJobAdjustParam(67u);
                    }
                    case 9:
                    {
                        return mpHuman->getJobAdjustParam(68u);
                    }
                    default:
                    {
                        return mpHuman->getJobAdjustParam(59u);
                    }
                }
            } else {
                return mpHuman->getJobAdjustParam(59u);
            }
        } else {
            return mpHuman->getJobAdjustParam(59u);
        }
    } else {
        return mpHuman->getJobAdjustParam(59u);
    }
}

bool cpJob02::checkForceTransCS12() {
    if (mpHuman != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 4131) {
            return false;
        } else {
            if (mpHuman->getActMgrPtr()->getActionNo() == 4133) {
                return false;
            } else {
                if ((mpHuman->mObjStatus & 4ul) != 0) {
                    return false;
                } else {
                    if (mpHuman->isCanCustomCancelAction()) {
                        nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4131u, nHuman::JOB_ID_02);
                        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                        if (t0 != 0) {
                            if (static_cast<int>(skillID) <= 20) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                    u32 t2 = nHuman::getCustomSkillIdArrayIndex(skillID);
                                    return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                }
            }
        }
    } else {
        return false;
    }
}

bool cpJob02::isCanSecondJump() const {
    f32 t0 = mpHuman->getJobAdjustParam(94u);
    return mSeocndJumpCount < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob02::callbackCreateShl(uShlBase* pShl) {
    if (pShl != nullptr) {
        const MtDTI& t0 = pShl->getDTI();
        MT_CTSTR v0_1 = uShlBakuensen::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (mpShlBakuensen != nullptr) {
                    mpShlBakuensen->kill();
                    mpShlBakuensen = nullptr;
                }
                mpShlBakuensen = static_cast<uShlBakuensen*>(pShl);
                mIsBakuensenSet = true;
                return;
            }
        }
    }
}

void cpJob02::callbackOcdSeal() {
    mKaenkoromoInfo.clear(*mpHuman);
}

void cpJob02::igniteBakuensenShl() {
    if (mIsBakuensenSet) {
        if (mpShlBakuensen != nullptr) {
            mpShlBakuensen->requestIgnite();
        }
    }
    mIsBakuensenSet = false;
    mpShlBakuensen = nullptr;
}

bool cpJob02::isSetBakuensen() const {
    return mIsBakuensenSet && (mpShlBakuensen != nullptr);
}

void cpJob02::onCs10HitCamera() {
    mIsCs10HitCamera = true;
    mCs10HitCameraTimer = mpHuman->getJobAdjustParam(126u);
}

bool cpJob02::isCanAirCS13() const {
    f32 t0 = mpHuman->getJobAdjustParam(127u);
    return mAirCountCS13 < static_cast<unsigned int>(static_cast<long>(t0));
}

bool cpJob02::isCanAirCS14() const {
    f32 t0 = mpHuman->getJobAdjustParam(137u);
    return mAirCountCS14 < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob02::callbackCSChange() {
    mKaenkoromoInfo.clear(*mpHuman);
}

const MtDTI& cpJob02::getDTI() const {
    return cpJob02::DTI;
}

const MtDTI& cpJob02::cKaenKoromoInfo::getDTI() const {
    return cpJob02::cKaenKoromoInfo::DTI;
}

const MtDTI& cpJob02::cPullUpInfo::getDTI() const {
    return cpJob02::cPullUpInfo::DTI;
}

