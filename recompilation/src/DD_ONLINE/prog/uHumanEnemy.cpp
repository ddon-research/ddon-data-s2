// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uHumanEnemy.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cHitInfoAfter.h"
#include "cOcdBase.h"
#include "cOcdDamageInfo.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpErosionEnemyBase.h"
#include "cpErosionEnemySmall.h"
#include "cpHpDamageCtrl.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpLayout.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpReturnTerritory.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpShlShotCtrl.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnEmParam.h"
#include "rArchiveListArray.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCatchInfoParam.h"
#include "rCaughtInfoParam.h"
#include "rCharacterEdit.h"
#include "rEffectProvider.h"
#include "rHumanEnemyParam.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rMotionList.h"
#include "rNamedParam.h"
#include "rObjCollision.h"
#include "rOcdParam.h"
#include "rRegionStatusParam.h"
#include "rShlParamList.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "res_ptr.h"
#include "rkThinkData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern cOcdInfo HumanBadStatusList[31];
extern cOcdInfo HumanEnchantList[5];
extern cOcdInfo HumanGoodStatusList[27];
extern cOcdInfo HumanOriginalList[9];
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
namespace nEnemy { extern const MT_CTSTR EM_RES_SEARCH_NAME[122]; }

const MtDTI& uHumanEnemy::getDTI() const {
    return uHumanEnemy::DTI;
}

uHumanEnemy::~uHumanEnemy() {
    if (mprHumanEnemyParam != nullptr) {
        mprHumanEnemyParam->release();
        mprHumanEnemyParam = nullptr;
    }
    if (mprHmEmComMotion != nullptr) {
        mprHmEmComMotion->release();
        mprHmEmComMotion = nullptr;
    }
    if (mprHmEmAtkMotion != nullptr) {
        mprHmEmAtkMotion->release();
        mprHmEmAtkMotion = nullptr;
    }
    if (mprHmEmShlParamList != nullptr) {
        mprHmEmShlParamList->release();
        mprHmEmShlParamList = nullptr;
    }
    if (mprHmEmPRegion != nullptr) {
        mprHmEmPRegion->release();
        mprHmEmPRegion = nullptr;
    }
    if (mprHmEmCRegion == nullptr) {
        return;
    }
    mprHmEmCRegion->release();
    mprHmEmCRegion = nullptr;
}

__attribute__((weak)) void uHumanEnemy::setup() {
    DDON_STUB("uHumanEnemy::setup")
    /* stub */
}

void uHumanEnemy::kill() {
    this->uHuman::kill();
    if (mpDamageNode != nullptr) {
        getObjCollisionPtr()->killNode(mpDamageNode);
        mpDamageNode = nullptr;
    }
    if (mpEmEffect == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEmEffect, 4u);
    mpEmEffect = nullptr;
}

void uHumanEnemy::move() {
    if (getPawnThinkPtr() != nullptr) {
        getPawnThinkPtr()->setActive(isMaster());
    }
    if ((mEnemyID - 0x11030u) <= 5u) {
        requestOutline(6u);
    }
    this->uCharacter::move();
}

void uHumanEnemy::before() {
    if (isMaster()) {
        if (getThinkMode() != 0) {
            cContextInterface::addCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2));
        } else {
            cContextInterface::subCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2));
        }
    } else {
        if (cContextInterface::isCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2))) {
            mThinkMode = 1;
        } else {
            mThinkMode = 0;
        }
    }
}

void uHumanEnemy::after() {
    if ((mObjStatus & 520ul) != 0) {
        if (mpDamageNode == nullptr) {
            mpDamageNode = getObjCollisionPtr()->createNodeFromIndex(15u, 9, false, 0xFFFFFFFFu);
        }
    } else {
        if (mpDamageNode != nullptr) {
            getObjCollisionPtr()->killNode(mpDamageNode);
            mpDamageNode = nullptr;
        }
    }
    mShrinkCntResetTimer = mShrinkCntResetTimer - mDeltaTime;
    if (0.0f >= mShrinkCntResetTimer) {
        mShrinkCnt = 0;
        mShrinkCntResetTimer = 0.0f;
    }
    if (!isMaster()) {
        return;
    }
    if (mGuardComponent.mpPawnThink == nullptr) {
        return;
    }
    if (getThinkMode() != 1) {
        return;
    }
    if (getPawnThinkPtr()->getThinkMgrTarget() == nullptr) {
        return;
    }
    cContextInterface::setTargetUid(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, getPawnThinkPtr()->getThinkMgrTarget()->getUnitParam());
}

void uHumanEnemy::updateEfcHandle() {
    this->uHuman::updateEfcHandle();
    if (mpEmEffect == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEmEffect)) {
        return;
    }
    mpEmEffect->mpOwner = nullptr;
    mpEmEffect = nullptr;
}

void uHumanEnemy::setupBeforeContext(bool initSet) {
    this->uHuman::setupBeforeContext(initSet);
    if (getOcdCtrlPtr() != nullptr) {
        getOcdCtrlPtr()->setOcdList(0u, HumanGoodStatusList, 27u);
        getOcdCtrlPtr()->setOcdList(2u, HumanEnchantList, 5u);
        getOcdCtrlPtr()->setOcdList(3u, HumanOriginalList, 9u);
        getOcdCtrlPtr()->setOcdList(1u, HumanBadStatusList, 31u);
        rOcdStatusParamRes* pOcdCommonRes = sObjCondition::getInstance()->getOcdStatusCommonRes(sObjCondition::OCD_COMMON_HMEM);
        if (pOcdCommonRes != nullptr) {
            getOcdCtrlPtr()->setStatusCommonParamRes(pOcdCommonRes);
        }
    }
    MT_CHAR alt_path_tmp[64];
    MT_CTSTR alt_path = nEnemy::makeAltPath(mEnemyID, alt_path_tmp);
    u32 tag_id = rArchiveListArray::convTagId(alt_path);
    registResource(initSet, tag_id);
    cpErosionEnemySmall* pErosionEnemy = getErosionEnemySmall();
    if (pErosionEnemy == nullptr) {
        return;
    }
    pErosionEnemy->setupBeforeContext(initSet);
}

void uHumanEnemy::draw(cDraw* pDraw) {
    this->uHuman::draw(pDraw);
}

void uHumanEnemy::registResource(bool initSet, u32 tagId) {
    for (u32 i = 0; i != 122; i = i + 1u) {
        ARC_SEARCHID t0 = rArchiveListArray::convSearchId(nEnemy::EM_RES_SEARCH_NAME[i]);
        if (sArchiveManager::getInstance()->isEnableArcRes(tagId, t0)) {
            cResource* t1 = sArchiveManager::getInstance()->createRes(tagId, t0, 1u, false);
            registResourceCore(i, t1, false);
            if (t1 != nullptr) {
                t1->release();
            }
        }
    }
    cpComponent* t2 = mComponentMgr.find(cpMotionSe::DTI, true);
    if (t2 != nullptr) {
        if (static_cast<sSoundExt*>(sSound::getInstance())->getEnemyShareSeResource() != nullptr) {
            static_cast<cpMotionSe*>(t2)->setRequest(static_cast<sSoundExt*>(sSound::getInstance())->getEnemyShareSeResource(), 14u);
        }
    }
}

void uHumanEnemy::registResourceCore(u32 resType, cResource* pResource, bool initSet) {
    if (pResource == nullptr) {
        return;
    }
    if (static_cast<int>(resType) <= 113) {
        if (static_cast<int>(resType) <= 102) {
            if (static_cast<int>(resType) <= 90) {
                if (static_cast<int>(resType) <= 29) {
                    switch (resType - 2u) {
                        case 0:
                        {
                            mprHmEmComMotion = static_cast<rMotionList*>(pResource);
                            pResource->addRef();
                            break;
                        }
                        case 1:
                        {
                            mprHmEmAtkMotion = static_cast<rMotionList*>(pResource);
                            pResource->addRef();
                            break;
                        }
                        case 4:
                        {
                            setMotionList(static_cast<rMotionList*>(pResource), 5u);
                            break;
                        }
                        case 5:
                        {
                            setMotionList(static_cast<rMotionList*>(pResource), 9u);
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                } else {
                    if (static_cast<int>(resType) <= 75) {
                        if (static_cast<int>(resType) <= 50) {
                            switch (resType - 30u) {
                                case 0:
                                {
                                    cpPawnThink* p_comp = static_cast<cpPawnThink*>(mComponentMgr.getRootComponent()->find(cpPawnThink::DTI, true, true));
                                    rAIPawnEmParam* p_ai_pw_em_prm = reinterpret_cast<rAIPawnEmParam*>(p_comp);
                                    cpAIPawnEmChecker* p_ai_pawn_em_checker = reinterpret_cast<cpAIPawnEmChecker*>(p_comp);
                                    p_comp->mcThink.mcThinkTblList.setThinkTblList(static_cast<rkThinkData*>(pResource));
                                    u32 start_think_tbl = mThinkTbl_Select;
                                    p_comp->mcThink.setThinkTbl(static_cast<s32>(start_think_tbl), true);
                                    p_comp->mcThink.setResetThinkTbl(static_cast<s32>(start_think_tbl));
                                    p_comp->mcThink.setMainThinkTbl(static_cast<s32>(start_think_tbl));
                                    break;
                                }
                                case 2:
                                {
                                    if (getObjCollisionPtr() != nullptr) {
                                        getObjCollisionPtr()->setResource(static_cast<rObjCollision*>(pResource), 14u);
                                    }
                                    break;
                                }
                                case 3:
                                {
                                    cpObjCollisionBase* t2 = getObjCollisionPtr();
                                    if (t2 != nullptr) {
                                        t2->setResource(static_cast<rObjCollision*>(pResource), nErosionEnemyBase::getErosionColBank(static_cast<uDDOModel*>(this)));
                                    }
                                    break;
                                }
                                case 8:
                                {
                                    mprHmEmPRegion = static_cast<rParentRegionStatusParam*>(pResource);
                                    pResource->addRef();
                                    break;
                                }
                                default:
                                {
                                    break;
                                }
                            }
                        } else {
                            switch (resType - 51u) {
                                case 0:
                                {
                                    mprHmEmShlParamList = static_cast<rShlParamList*>(pResource);
                                    pResource->addRef();
                                    break;
                                }
                                case 4:
                                {
                                    if (getCatchCtrlPtr() != nullptr) {
                                        getCatchCtrlPtr()->setResource(static_cast<rCatchInfoParam*>(pResource));
                                    }
                                    break;
                                }
                                case 5:
                                {
                                    if (getCatchCtrlPtr() != nullptr) {
                                        getCatchCtrlPtr()->setResource(static_cast<rCaughtInfoParam*>(pResource));
                                    }
                                    break;
                                }
                                case 7:
                                {
                                    cpComponent* t3 = mComponentMgr.find(cpMotionSe::DTI, true);
                                    if (t3 != nullptr) {
                                        static_cast<cpMotionSe*>(t3)->setRequest(static_cast<rSoundRequest*>(pResource), 11u);
                                    }
                                    break;
                                }
                                case 8:
                                {
                                    cpComponent* t1 = mComponentMgr.find(cpMotionSe::DTI, true);
                                    if (t1 != nullptr) {
                                        static_cast<cpMotionSe*>(t1)->setRequest(static_cast<rSoundRequest*>(pResource), 1u);
                                    }
                                    break;
                                }
                                case 9:
                                {
                                    cpComponent* t1 = mComponentMgr.find(cpMotionSe::DTI, true);
                                    if (t1 != nullptr) {
                                        static_cast<cpMotionSe*>(t1)->setRequest(static_cast<rSoundRequest*>(pResource), 1u);
                                    }
                                    break;
                                }
                                case 10:
                                {
                                    cpComponent* t1 = mComponentMgr.find(cpMotionSe::DTI, true);
                                    if (t1 != nullptr) {
                                        static_cast<cpMotionSe*>(t1)->setRequest(static_cast<rSoundRequest*>(pResource), 1u);
                                    }
                                    break;
                                }
                                case 11:
                                {
                                    cpComponent* t4 = mComponentMgr.find(cpMotionSe::DTI, true);
                                    if (t4 != nullptr) {
                                        static_cast<cpMotionSe*>(t4)->setMotionSe(static_cast<rSoundMotionSe*>(pResource));
                                    }
                                    break;
                                }
                                case 13:
                                {
                                    if (mpEffectProvider != nullptr) {
                                        mpEffectProvider->setResource(static_cast<rEffectProvider*>(pResource), cpEffectProvider::EPV_TYPE_ORIGINAL);
                                    }
                                    break;
                                }
                                case 18:
                                {
                                    if (getOcdCtrlPtr() != nullptr) {
                                        getOcdCtrlPtr()->setStatusParamRes(static_cast<rOcdStatusParamRes*>(pResource));
                                    }
                                    break;
                                }
                                default:
                                {
                                    break;
                                }
                            }
                        }
                    } else {
                        if (resType == 76) {
                            cpComponent* t0 = mComponentMgr.find(cpAIPawnEmChecker::DTI, true);
                            if (t0 != nullptr) {
                                cpAIPawnEmChecker* p_ai_pawn_em_checker = static_cast<cpAIPawnEmChecker*>(t0);
                                p_ai_pawn_em_checker->mpEmParam.setPtr(static_cast<rAIPawnEmParam*>(pResource));
                            }
                        } else {
                            if (resType == 77) {
                                mprHumanEnemyParam = static_cast<rHumanEnemyParam*>(pResource);
                                setHumanEnemyParam();
                                pResource->addRef();
                            }
                        }
                    }
                }
            } else {
                if (resType == 91) {
                    setMagicChantParam(static_cast<rMagicChantParam*>(pResource));
                }
            }
        } else {
            if (resType == 103) {
                mprHmEmCRegion = static_cast<rChildRegionStatusParam*>(pResource);
                pResource->addRef();
            }
        }
    } else {
        if (resType == 114) {
            if (getErosionEnemySmall() != nullptr) {
                getErosionEnemySmall()->setErosionSoundRes(static_cast<rSoundRequest*>(pResource));
            }
        }
    }
}

void uHumanEnemy::setEnemyEnumID(nEnemy::ENEMY_ID id) {
    if (static_cast<unsigned int>(id) <= 385) {
        mEnemyResID = id;
        mEnemyID = nEnemy::emBaseInfoTbl[static_cast<unsigned int>(id)].id;
    } else {
        mEnemyResID = nEnemy::EM_INVALID_ID;
        mEnemyID = 0xFFFFFFFF;
    }
}

u32 uHumanEnemy::getEnemyID() const {
    return mEnemyID;
}

nHuman::JOB_ENUM uHumanEnemy::getJobIDFromEmID(u32 emID) {
    switch (emID - 0x11000u) {
        case 0:
        {
            return nHuman::JOB_ID_TOP;
        }
        case 1:
        {
            return nHuman::JOB_ID_02;
        }
        case 2:
        {
            return nHuman::JOB_ID_03;
        }
        case 3:
        {
            return nHuman::JOB_ID_04;
        }
        case 4:
        {
            return nHuman::JOB_ID_05;
        }
        case 5:
        {
            return nHuman::JOB_ID_06;
        }
        case 6:
        {
            return nHuman::JOB_ID_07;
        }
        case 17:
        {
            return nHuman::JOB_ID_02;
        }
        case 18:
        {
            return nHuman::JOB_ID_03;
        }
        case 19:
        {
            return nHuman::JOB_ID_04;
        }
        case 20:
        {
            return nHuman::JOB_ID_05;
        }
        case 21:
        {
            return nHuman::JOB_ID_06;
        }
        case 22:
        {
            return nHuman::JOB_ID_07;
        }
        case 33:
        {
            return nHuman::JOB_ID_02;
        }
        case 34:
        {
            return nHuman::JOB_ID_03;
        }
        case 35:
        {
            return nHuman::JOB_ID_04;
        }
        case 36:
        {
            return nHuman::JOB_ID_05;
        }
        case 37:
        {
            return nHuman::JOB_ID_06;
        }
        case 38:
        {
            return nHuman::JOB_ID_07;
        }
        case 39:
        {
            return nHuman::JOB_ID_08;
        }
        case 40:
        {
            return nHuman::JOB_ID_09;
        }
        case 49:
        {
            return nHuman::JOB_ID_03;
        }
        case 50:
        {
            return nHuman::JOB_ID_04;
        }
        case 51:
        {
            return nHuman::JOB_ID_06;
        }
        case 52:
        {
            return nHuman::JOB_ID_07;
        }
        case 53:
        {
            return nHuman::JOB_ID_09;
        }
        case 64:
        {
            return nHuman::JOB_ID_03;
        }
        case 65:
        {
            return nHuman::JOB_ID_06;
        }
        case 67:
        {
            return nHuman::JOB_ID_03;
        }
        case 81:
        {
            return nHuman::JOB_ID_02;
        }
        case 82:
        {
            return nHuman::JOB_ID_03;
        }
        case 83:
        {
            return nHuman::JOB_ID_04;
        }
        case 84:
        {
            return nHuman::JOB_ID_05;
        }
        case 85:
        {
            return nHuman::JOB_ID_06;
        }
        case 86:
        {
            return nHuman::JOB_ID_07;
        }
        case 87:
        {
            return nHuman::JOB_ID_08;
        }
        case 88:
        {
            return nHuman::JOB_ID_09;
        }
        case 97:
        {
            return nHuman::JOB_ID_02;
        }
        case 98:
        {
            return nHuman::JOB_ID_03;
        }
        case 99:
        {
            return nHuman::JOB_ID_04;
        }
        case 100:
        {
            return nHuman::JOB_ID_05;
        }
        case 101:
        {
            return nHuman::JOB_ID_06;
        }
        case 102:
        {
            return nHuman::JOB_ID_07;
        }
        case 103:
        {
            return nHuman::JOB_ID_08;
        }
        case 113:
        {
            return nHuman::JOB_ID_02;
        }
        case 114:
        {
            return nHuman::JOB_ID_03;
        }
        case 115:
        {
            return nHuman::JOB_ID_04;
        }
        case 116:
        {
            return nHuman::JOB_ID_05;
        }
        case 117:
        {
            return nHuman::JOB_ID_06;
        }
        case 118:
        {
            return nHuman::JOB_ID_07;
        }
        default:
        {
            return nHuman::JOB_ID_TOP;
        }
    }
}

u32 uHumanEnemy::getThinkMode() {
    return mThinkMode;
}

void uHumanEnemy::setThinkMode(u32 thinkMode) {
    mThinkMode = thinkMode;
}

cEvaluationName::cEvaluation* uHumanEnemy::getEvaluation() {
    return (getPawnThinkPtr() == nullptr) ? static_cast<cEvaluationName::cEvaluation*>(nullptr) : (&getPawnThinkPtr()->mcEvaluation);
}

void uHumanEnemy::createComponent() {
    cpAISensor* p_comp_sensor = new (16u) cpAISensor;
    if (p_comp_sensor) {
        p_comp_sensor->setParent(mComponentMgr.getRootComponent());
        p_comp_sensor->setOwner(this);
    }
    
    cpPawnThink* p_comp_think = new (16u) cpPawnThink;
    if (p_comp_think) {
        p_comp_think->setParent(mComponentMgr.getRootComponent());
        p_comp_think->setOwner(this);
        p_comp_think->setModeHumanEnemy(nullptr);
    }
    
    cpPathFinding* p_comp_trace = new (16u) cpPathFinding;
    if (p_comp_trace) {
        p_comp_trace->setParent(mComponentMgr.getRootComponent());
        p_comp_trace->setOwner(this);
    }
    
    uHuman::createComponent();
    
    cpInput* p_input = static_cast<cpInput*>(mComponentMgr.getRootComponent()->find(cpInput::DTI, true, true));
    if (p_input) {
        p_input->mUsePad = false;
    }
    
    cpLayout* p_layout = new (16u) cpLayout;
    if (p_layout) {
        p_layout->setParent(mComponentMgr.getRootComponent());
        p_layout->setOwner(this);
    }
    
    cpReturnTerritory* p_ret_terri = new (16u) cpReturnTerritory;
    if (p_ret_terri) {
        p_ret_terri->setParent(mComponentMgr.getRootComponent());
        p_ret_terri->setOwner(this);
    }
}

void uHumanEnemy::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
    mpErosionEnemySmall = static_cast<cpErosionEnemySmall*>(mComponentMgr.getRootComponent()->find(cpErosionEnemySmall::DTI, true, true));
}

__attribute__((weak)) void uHumanEnemy::setHumanEnemyParam() {
    DDON_STUB("uHumanEnemy::setHumanEnemyParam")
    /* stub */
}

bool uHumanEnemy::checkCalc(const cAttackParam* pAtkParam) {
    // Approximate from the ELF
    if (pAtkParam->mAttackID == 5) {
        sEnemyManager* t0 = sEnemyManager::getInstance();
        if (!t0->isCategoryActive(nEnemy::EM_CATEGORY_ZOMBIE, getEnemyID())) {
            sEnemyManager* t1 = sEnemyManager::getInstance();
            if (!t1->isCategoryActive(nEnemy::EM_CATEGORY_GHOST, getEnemyID())) {
                sEnemyManager* t2 = sEnemyManager::getInstance();
                if (t2->isCategoryActive(nEnemy::EM_CATEGORY_SKELETON, getEnemyID())) {
                    return false;
                } else {
                    return true;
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

void uHumanEnemy::callbackAttack(cHitInfo* pHitInfo) {
    this->uHuman::callbackAttack(pHitInfo);
    callbackAttackEva(pHitInfo);
}

void uHumanEnemy::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    this->uHuman::callbackDamageAfter(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    callbackDamageAfterEva(pHitInfo);
}

void uHumanEnemy::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (isMaster()) {
        mThinkMode = 1;
    }
    this->uCharacter::callbackDamageAfter_calc(pHitInfo);
}

void uHumanEnemy::callbackShrink(cHitInfoAfter* pHitInfo) {
    if (isMaster()) {
        mShrinkCnt = mShrinkCnt + 1u;
        mShrinkCntResetTimer = 300.0f;
        if (mResetAtkCnt != 0) {
            if ((mObjStatus & 1ul) != 0) {
                if (mShrinkCnt >= mResetAtkCnt) {
                    if (mpKeyCommand->isActiveCheckCommand()) {
                        if (getActMgrPtr()->checkPriority(nAction::PRIO_REACTION, pHitInfo, false)) {
                            mShrinkCnt = 0;
                            u32 t0 = mResetActNo;
                            getActionRequestPtr()->mDamageAction = t0;
                            getActionRequestPtr()->mDamageActionReq = t0;
                        }
                    }
                }
            }
        }
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 4) {
            mpJob04->deleteHealingCircle();
        }
    }
    this->uHuman::callbackShrink(pHitInfo);
}

void uHumanEnemy::callbackBlow(cHitInfoAfter* pHitInfo) {
    if (isMaster()) {
        mShrinkCnt = mShrinkCnt + 1u;
        mShrinkCntResetTimer = 300.0f;
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 4) {
            mpJob04->deleteHealingCircle();
            mpJob04->deleteAttackCircle();
            mpJob04->deleteDefenceCircle();
        }
    }
    this->uHuman::callbackBlow(pHitInfo);
}

void uHumanEnemy::callbackChecked(cHitInfo* pHitInfo) {
    this->uHuman::callbackChecked(pHitInfo);
    if (getErosionEnemySmall() == nullptr) {
        return;
    }
    getErosionEnemySmall()->callbackChecked(pHitInfo);
}

void uHumanEnemy::callbackHealedAfter_make(cHitInfoAfter* pHitInfo) {
    if (mEnemyID == 0x11003) {
        pHitInfo->mHealedInfo.mHpHealAtkAdj[0] = pHitInfo->mHealedInfo.mHpHealAtkAdj[0] + -0.3f;
    }
    this->uDDOModel::callbackHealedAfter_make(pHitInfo);
}

void uHumanEnemy::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    this->uHuman::makeDamageAttackInfo(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    pHitInfo->mCommonInfo.mpAttackParam->mHitSlowRate = 0.0f;
}

void uHumanEnemy::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    uHuman::makeOcdAttackInfo(pHitInfo);
    const cDmJobAdjParam* pParam = static_cast<sObjCollision*>(sObjCollision::getInstance())->getDmJobAdjParam(getJob());
    f32 rate = 1.0f;
    if (pParam != nullptr) {
        rate = pParam->mHumanEmOcdAdj;
    }
    f32 adj = 1.0f - rate;
    for (u32 i = 0; i < 31; i++) {
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromUID((i | 0x1000) + 1);
        if (pData != nullptr) {
            pData->addOcdAttackAdj(static_cast<nObjCollision::OCD_ATTACK_ADJ_TYPE>(0), -adj);
        }
    }
}

void uHumanEnemy::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    uHuman::makeOcdAttackInfoShl(pHitInfo);
    f32 ocdAdj = 1.0f;
    const cDmJobAdjParam* pAdjData = sObjCollision::getInstance()->getDmJobAdjParam(getJob());
    if (pAdjData != nullptr) {
        ocdAdj = pAdjData->mHumanEmOcdAdj;
    }
    for (u32 i = 0; i < 31u; i++) {
        u32 OcdUID = (i | 4096u) + 1u;
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(OcdUID);
        if (pData != nullptr) {
            pData->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_ABILITY, -(1.0f - ocdAdj));
        }
    }
}

u32 uHumanEnemy::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    u32 t0 = this->uHuman::replaceCollisionAttr(attr, pCollNode);
    return !isReturnTerritoryFlag() ? t0 : (t0 & 0xFFFFFFFEu);
}

inline uHumanEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHumanEnemy::MyDTI uHumanEnemy::DTI("uHumanEnemy", &::uHuman::DTI, 14320ul, 0u, 0u);

MtObject* uHumanEnemy::MyDTI::newInstance() const {
    return new (16u) uHumanEnemy;
}

