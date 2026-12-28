// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uNpc.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEquipData.h"
#include "cHumanAction.h"
#include "../../XFramework/cResource.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpFsmCtrl.h"
#include "cpHeadCtrl.h"
#include "cpHmHeadCtrl.h"
#include "cpInput.h"
#include "cpInputPad.h"
#include "cpInvincibleCtrl.h"
#include "cpLayout.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpNpc.h"
#include "cpObjCollision.h"
#include "cpPartnerPawn.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpTalk.h"
#include "cpTalkPartnerPawn.h"
#include "cpTalkPawn.h"
#include "cpWaypoint.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNpc.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "rEffectProvider.h"
#include "rHeadCtrl.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sControlManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sTalkManager.h"
#include "sWeatherManager.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uGUIGaugeNpc.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNpc {
extern const nNpc::voiceLoadTbl voiceLoadData[99] = {
    {1, "RES_ID_SE_M_01"},
    {2, "RES_ID_SE_M_02"},
    {3, "RES_ID_SE_M_03"},
    {4, "RES_ID_SE_F_01"},
    {5, "RES_ID_SE_F_02"},
    {6, "RES_ID_SE_F_03"},
    {7, "RES_ID_SE_N0001"},
    {8, "RES_ID_SE_N0002"},
    {9, "RES_ID_SE_N0003"},
    {10, "RES_ID_SE_N0004"},
    {11, "RES_ID_SE_N0005"},
    {12, "RES_ID_SE_N0006"},
    {13, "RES_ID_SE_N0007"},
    {14, "RES_ID_SE_N0008"},
    {15, "RES_ID_SE_N0009"},
    {16, "RES_ID_SE_N0010"},
    {17, "RES_ID_SE_N0011"},
    {18, "RES_ID_SE_N0012"},
    {19, "RES_ID_SE_N0013"},
    {20, "RES_ID_SE_N0014"},
    {21, "RES_ID_SE_N0015"},
    {22, "RES_ID_SE_N0016"},
    {23, "RES_ID_SE_N0017"},
    {24, "RES_ID_SE_N0018"},
    {25, "RES_ID_SE_N1013"},
    {26, "RES_ID_SE_N1026"},
    {27, "RES_ID_SE_N1035"},
    {28, "RES_ID_SE_N2000"},
    {29, "RES_ID_SE_N2102"},
    {30, "RES_ID_SE_EM010100"},
    {31, "RES_ID_SE_EM010300"},
    {32, "RES_ID_SE_EM010600"},
    {33, "RES_ID_SE_EM015800"},
    {34, "RES_ID_SE_PAWN"},
    {35, "RES_ID_SE_M_01"},
    {36, "RES_ID_SE_M_01"},
    {37, "RES_ID_SE_M_02"},
    {38, "RES_ID_SE_M_02"},
    {39, "RES_ID_SE_M_03"},
    {40, "RES_ID_SE_M_03"},
    {41, "RES_ID_SE_F_01"},
    {42, "RES_ID_SE_F_01"},
    {43, "RES_ID_SE_F_02"},
    {44, "RES_ID_SE_F_02"},
    {45, "RES_ID_SE_F_03"},
    {46, "RES_ID_SE_F_03"},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {0, nullptr},
    {67, "RES_ID_SE_M_04"},
    {68, "RES_ID_SE_M_05"},
    {69, "RES_ID_SE_M_06"},
    {70, "RES_ID_SE_F_04"},
    {71, "RES_ID_SE_F_05"},
    {72, "RES_ID_SE_F_06"},
    {73, "RES_ID_SE_N0020"},
    {74, "RES_ID_SE_N0021"},
    {75, "RES_ID_SE_N0022"},
    {76, "RES_ID_SE_N0023"},
    {77, "RES_ID_SE_N0501"},
    {78, "RES_ID_SE_N0548"},
    {79, "RES_ID_SE_N0549"},
    {80, "RES_ID_SE_N0550"},
    {81, "RES_ID_SE_N1043"},
    {82, "RES_ID_SE_N1044"},
    {83, "RES_ID_SE_N1045"},
    {84, "RES_ID_SE_N1046"},
    {85, "RES_ID_SE_N2500"},
    {86, "RES_ID_SE_N4510"},
    {87, "RES_ID_SE_M_04"},
    {88, "RES_ID_SE_M_04"},
    {89, "RES_ID_SE_M_05"},
    {90, "RES_ID_SE_M_05"},
    {91, "RES_ID_SE_M_06"},
    {92, "RES_ID_SE_M_06"},
    {93, "RES_ID_SE_F_04"},
    {94, "RES_ID_SE_F_04"},
    {95, "RES_ID_SE_F_05"},
    {96, "RES_ID_SE_F_05"},
    {97, "RES_ID_SE_F_06"},
    {98, "RES_ID_SE_F_06"},
    {0, nullptr},
};
}

inline uNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uNpc::MyDTI uNpc::DTI("uNpc", &::uHuman::DTI, 14256ul, 0u, 0u);

MtObject* uNpc::MyDTI::newInstance() const {
    return new (16u) uNpc;
}

void uNpc::setNpcName(MT_CTSTR name) {
    mNpcName = name;
    if (mpGUIGaugeNpc != nullptr) {
        mpGUIGaugeNpc->setObjectName(getNpcName());
    }
}

u32 uNpc::getNpcId() const {
    if (mpNpc != nullptr) {
        return mpNpc->getNpcId();
    } else {
        return 0;
    }
}

void uNpc::setNpcId(u32 id) {
    if (mpNpc == nullptr) {
        return;
    }
    mpNpc->mNpcId = id;
}

void uNpc::setHeadCtrlSpeedRate(f32 speedRate) {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    mpHeadCtrl->mAngleSpeedRate = speedRate;
}

void uNpc::setHeadCtrlEnable(bool isEnable, bool isDisableSeq) {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    mpHeadCtrl->setActive(isEnable);
    if (isDisableSeq) {
        mpHeadCtrl->mFlag = mpHeadCtrl->mFlag | 1u;
        mpHeadCtrl->mActive = true;
    } else {
        mpHeadCtrl->mFlag = mpHeadCtrl->mFlag & 0xFFFFFFFEu;
    }
}

void uNpc::setHeadCtrlParam(bool isDisableSeq, u32 type, const MtVector3& pos, u32 group, u32 setId, s32 jointId) {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    setHeadCtrlEnable(true, isDisableSeq);
    MtVector3 targetPos(MtVector3::Zero);
    switch (type) {
    case cFSMUnit::cParamSetNeck::TARGET_POSITION:
        targetPos = pos;
        break;
    case cFSMUnit::cParamSetNeck::TARGET_PLAYER:
    case cFSMUnit::cParamSetNeck::TARGET_NPC:
    case cFSMUnit::cParamSetNeck::TARGET_ENEMY: {
        uDDOModel* pModel;
        switch (type) {
        case cFSMUnit::cParamSetNeck::TARGET_PLAYER:
            pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_PLAYER, 0, 0);
            break;
        case cFSMUnit::cParamSetNeck::TARGET_NPC:
            pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_NPC, group, setId);
            break;
        default:
            pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_ENEMY, group, setId);
            break;
        }
        if (pModel == nullptr) {
            return;
        }
        if (jointId == -1) {
            targetPos = pModel->mWmat.m[3];
        } else {
            uModel::Joint* pJoint = pModel->getJointFromNo(jointId);
            if (pJoint == nullptr) {
                return;
            }
            MtVector3 jointPos(pJoint->mWmat.m[3]);
            if (jointPos == MtVector3(pModel->mWmat.m[3])) {
                return;
            }
            targetPos = jointPos;
        }
        break;
    }
    default:
        return;
    }
    mpHeadCtrl->setTargetPos(targetPos);
}

void uNpc::setHeadCtrlParam(bool isDisableSeq, const MtVector3& pos) {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    mpHeadCtrl->setActive(true);
    if (isDisableSeq) {
        mpHeadCtrl->mFlag = mpHeadCtrl->mFlag | 1u;
        mpHeadCtrl->mActive = true;
    } else {
        mpHeadCtrl->mFlag = mpHeadCtrl->mFlag & 0xFFFFFFFEu;
    }
    mpHeadCtrl->setTargetPos(pos);
}

void uNpc::initHeadCtrl() {
    if (mpFsmCtrl != nullptr) {
        return;
    }
    s16 headCtrl = 0;
    s8 category = getDefNPCMotCategory() - 1;
    if (category >= 0) {
        s8 no = getDefNPCMotNo();
        if (no >= 0) {
            headCtrl = sNpcManager::getInstance()->getHeadCtrl(category, no);
            if (getCtrlNpc() != nullptr) {
                if (getCtrlNpc()->getUnitType() == 2) {
                    headCtrl = 3;
                }
            }
        }
    }
    setHeadCtrl(headCtrl);
}

void uNpc::setHeadCtrl(s16 headCtrl) {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    if (headCtrl > -1) {
        switch (static_cast<unsigned int>(headCtrl)) {
            case 0:
            {
                cResource* pRes = sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\np\\np400000\\ik\\npc", 1u, false);
                if (pRes != nullptr) {
                    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
                    pRes->release();
                } else {
                    this->uHuman::initHeadCtrl();
                }
                break;
            }
            case 1:
            {
                cResource* pRes = sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\np\\np400000\\ik\\npc01", 1u, false);
                if (pRes != nullptr) {
                    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
                    pRes->release();
                } else {
                    this->uHuman::initHeadCtrl();
                }
                break;
            }
            case 2:
            {
                cResource* pRes = sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\np\\np400000\\ik\\npc02", 1u, false);
                if (pRes != nullptr) {
                    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
                    pRes->release();
                } else {
                    this->uHuman::initHeadCtrl();
                }
                break;
            }
            case 3:
            {
                cResource* pRes = sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\np\\np400000\\ik\\npc03", 1u, false);
                if (pRes != nullptr) {
                    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
                    pRes->release();
                } else {
                    this->uHuman::initHeadCtrl();
                }
                break;
            }
            case 4:
            {
                cResource* pRes = sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\np\\np400000\\ik\\npc04", 1u, false);
                if (pRes != nullptr) {
                    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
                    pRes->release();
                } else {
                    this->uHuman::initHeadCtrl();
                }
                break;
            }
            default:
            {
                this->uHuman::initHeadCtrl();
                break;
            }
        }
    }
}

void uNpc::setTouch(uDDOModel* pUnit, bool isTouchSave) {
    this->uHuman::setTouch(pUnit, isTouchSave);
    if (pUnit == nullptr) {
        return;
    }
    cpComponent* t2 = mComponentMgr.getRootComponent();
    if (t2 == nullptr) {
        return;
    }
    nDDOModel::TOUCH_TYPE t3 = mTouchType;
    if (t3 != nDDOModel::TOUCH_NPC) {
        return;
    }
    cpTalk* pCp = static_cast<cpTalk*>(t2->find(cpTalk::DTI, true, true));
    if (pCp == nullptr) {
        return;
    }
    unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCp) + 0);
    unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t5) + 144);
    pCp->setTouch(pUnit);
}

void uNpc::requestReleaseTouch(uDDOModel* pRelease, nDDOModel::TOUCH_RELEASE_TYPE type) {
    this->uDDOModel::requestReleaseTouch(pRelease, type);
    if (pRelease == nullptr) {
        return;
    }
    if (this == sTalkManager::getInstance()->getTalkTarget()) {
        sTalkManager::getInstance()->forceInterrupt();
    }
}

void uNpc::loadFSM(MT_CTSTR filePath) {
    if (filePath == nullptr || *filePath == '\0') {
        return;
    }
    
    cpFsmCtrl* pFsmCtrl = new (16u) cpFsmCtrl;
    cpComponent* pParentCp = mComponentMgr.getRootComponent();
    if (pParentCp != nullptr) {
        if (pParentCp->find(cpInput::DTI, true, true) != nullptr) {
            pFsmCtrl->setParent(pParentCp->find(cpInput::DTI, true, true));
        } else {
            pFsmCtrl->setParent(pParentCp);
        }
    }
    pFsmCtrl->setOwner(this);
    pFsmCtrl->setupFSM(filePath);
    mpFsmCtrl = pFsmCtrl;
}

void uNpc::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
}

MtUI* uNpc::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

__attribute__((weak)) void uNpc::setup() {
    DDON_STUB("uNpc::setup")
    /* stub */
}

bool uNpc::isAttend() {
    if (getCtrl() != nullptr) {
        if (getCtrl()->mCtrlType == 16) {
            return static_cast<uControlNpc*>(getCtrl())->isAttend();
        }
    }
    return false;
}

void uNpc::setCheckedCollisionBtl() {
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    getObjCollisionPtr()->killNode(15u, 1u);
    getObjCollisionPtr()->killNode(15u, 10u);
    getObjCollisionPtr()->createNodeFromIndex(15u, 1, false, 0xFFFFFFFFu);
}

void uNpc::setDefNPCMotAct(u32 noHokan) {
    s8 category = getDefNPCMotCategory();
    if (category > 0) {
        s8 no = getDefNPCMotNo();
        if (no >= 0) {
            cpComponent* pRootCp = getRootComponent();
            if (pRootCp != nullptr) {
                cpActionRequest* pActReqCp = static_cast<cpActionRequest*>(pRootCp->find(cpActionRequest::DTI, true, true));
                if (pActReqCp != nullptr) {
                    pActReqCp->requestArgAction(nHuman::ACT_SET_NPC_MOTION, category, no, noHokan, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            }
        }
    }
}

void uNpc::changeThinkToPlayer() {
    cpComponent* v0_10 = mComponentMgr.getRootComponent()->find(cpPawnThink::DTI, true, true);
    rkThinkData* p_think;
    unsigned short v1_10;
    if (v0_10 != nullptr) {
        cpComponent* t0 = mComponentMgr.getRootComponent()->find(cpAISensor::DTI, true, true);
        if (t0 == nullptr) {
            return;
        } else {
            v0_10->setActive(true);
            t0->setActive(true);
            if (mpContextPlayerInfo != nullptr) {
                p_think = sNpcManager::getInstance()->getThinkData(mpContextPlayerInfo->mCurrentJob_pri);
            } else {
                p_think = sNpcManager::getInstance()->getThinkData(255u);
            }
            uControl* v0_3 = getCtrl();
            if (v0_3 == nullptr) {
                v1_10 = 0;
            } else {
                const MtDTI& t1 = v0_3->getDTI();
                MT_CTSTR v0_1 = uControlNpc::DTI.mName;
                for (const MtDTI* v0_0 = &t1;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            v1_10 = 0;
                            break;
                        }
                    } else {
                        v1_10 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_3) + 686);
                        break;
                    }
                }
            }
        }
    } else {
        return;
    }
    static_cast<cpPawnThink*>(v0_10)->setModePartyNpc(p_think, static_cast<u32>(v1_10));
    cpComponent* t2 = mComponentMgr.getRootComponent()->find(cpWaypoint::DTI, true, true);
    if (t2 != nullptr) {
        static_cast<cpWaypoint*>(t2)->setGoalPointNo(-1, -1, -1);
        t2->setActive(false);
    }
    if (getScrCollisionPtr() != nullptr) {
        getScrCollisionPtr()->mFilter = 0x20070404;
    }
    cpObjCollisionBase* t3 = getObjCollisionPtr();
    if (t3 != nullptr) {
        t3->mHitGroup = 0;
        t3->mPushGroup = 4;
        t3->killNode(15u, 1u);
        getObjCollisionPtr()->killNode(15u, 10u);
        getObjCollisionPtr()->createNodeFromIndex(15u, 1, false, 0xFFFFFFFFu);
    }
    setGpCategory(1);
}

void uNpc::update() {
    if (getCtrl() != nullptr) {
        if (static_cast<uControlNpc*>(getCtrl())->isInvincible()) {
            cpComponent* v0_3 = mComponentMgr.getRootComponent()->find(cpInvincibleCtrl::DTI, true, true);
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v0_1 = cpInvincibleCtrl::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 == v0_0->mName) {
                    static_cast<cpInvincibleCtrl*>(v0_3)->setInvType(nObjCollision::INV_TYPE_NO_DAMAGE_NPC);
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uNpc::move() {
    DDON_STUB("uNpc::move")
    /* stub */
}

void uNpc::controlLantern(const uControlNpc* pCtrl) {
    if (pCtrl->mIsFsmEventNpc) {
        return;
    }
    cEquipData& data = cContextInterface::getContextEquip(mContextInterface.mpContextInstance);
    if (data.getEquip(static_cast<u8>(15), static_cast<u8>(0), true) == 0) {
        return;
    }
    const u8 t0 = pCtrl->mLantern;
    u32 hour = sWeatherManager::getInstance()->getWeatherTimeHour();
    bool t1 = isAbnormalConditionActive(12291u);
    if (t0 != 3) {
        if (hour > 4u) {
            if (hour <= 18u) {
                if (t1) {
                    recoverAbnormalCondition(12291u);
                }
            } else {
                if (!t1) {
                    catchAbnormalCondition(12291u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
                }
            }
        } else {
            if (!t1) {
                catchAbnormalCondition(12291u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
            }
        }
    } else {
        if (!t1) {
            catchAbnormalCondition(12291u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
        }
    }
}

void uNpc::createComponent() {
    this->uHuman::createComponent();
    cpLayout* t0 = new (16u) cpLayout;
    if (t0 != nullptr) {
        t0->setParent(mComponentMgr.getRootComponent());
        t0->setOwner(static_cast<MtObject*>(this));
    }
    cpTalkPartnerPawn* v1_3;
    if (isPartnerPawn()) {
        v1_3 = new (16u) cpTalkPartnerPawn;
    } else {
        v1_3 = static_cast<cpTalkPartnerPawn*>(new (16u) cpTalk);
    }
    if (v1_3 != nullptr) {
        v1_3->setParent(mComponentMgr.getRootComponent());
        v1_3->setOwner(static_cast<MtObject*>(this));
    }
    cpNpc* t2 = new (16u) cpNpc;
    if (t2 != nullptr) {
        t2->setParent(mComponentMgr.getRootComponent());
        t2->setOwner(static_cast<MtObject*>(this));
    }
    if (!mIsLightNpc) {
        cpPathFinding* t3 = new (16u) cpPathFinding;
        if (t3 != nullptr) {
            t3->setParent(mComponentMgr.getRootComponent());
            t3->setOwner(static_cast<MtObject*>(this));
        }
        cpWaypoint* t4 = new (16u) cpWaypoint;
        if (t4 != nullptr) {
            t4->setParent(mComponentMgr.getRootComponent());
            t4->setOwner(static_cast<MtObject*>(this));
        }
        cpAISensor* t5 = new (16u) cpAISensor;
        if (t5 != nullptr) {
            t5->setParent(mComponentMgr.getRootComponent());
            t5->setOwner(static_cast<MtObject*>(this));
            t5->setActive(false);
        }
        cpPawnThink* t6 = new (16u) cpPawnThink;
        if (t6 != nullptr) {
            t6->setParent(mComponentMgr.getRootComponent());
            t6->setOwner(static_cast<MtObject*>(this));
            t6->setActive(false);
        }
    }
    if (isPartnerPawn()) {
        cpPartnerPawn* t7 = new (16u) cpPartnerPawn;
        if (t7 != nullptr) {
            t7->setParent(mComponentMgr.getRootComponent());
            t7->setOwner(static_cast<MtObject*>(this));
        }
    }
    cpComponent* t8 = mComponentMgr.getRootComponent()->find(cpInputPad::DTI, true, true);
    if (t8 != nullptr) {
        t8->setActive(false);
        return;
    }
}

void uNpc::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
}

void uNpc::changeThinkToDefault() {
    cpPawnThink* p_pt = static_cast<cpPawnThink*>(mComponentMgr.getRootComponent()->find(cpPawnThink::DTI, true, true));
    if (p_pt == nullptr) {
        return;
    }
    cpAISensor* p_sensor = static_cast<cpAISensor*>(mComponentMgr.getRootComponent()->find(cpAISensor::DTI, true, true));
    if (p_sensor == nullptr) {
        return;
    }
    p_pt->setActive(false);
    p_sensor->setActive(false);
    p_pt->setModeOff();
    if (!isAttend()) {
        if (mGuardComponent.mpScrCollision != nullptr) {
            mGuardComponent.mpScrCollision->mFilter = 0x20070404u;
        }
        if (mGuardComponent.mpObjCollision != nullptr) {
            mGuardComponent.mpObjCollision->mHitGroup = 3u;
            mGuardComponent.mpObjCollision->mPushGroup = 5u;
            mGuardComponent.mpObjCollision->killNode(15u, 1u);
            mGuardComponent.mpObjCollision->killNode(15u, 10u);
            mGuardComponent.mpObjCollision->createNodeFromIndex(15u, 10, false, 0xffffffffu);
        }
    }
    cpInput* p_input = mGuardComponent.mpInput;
    if (p_input != nullptr) {
        p_input->resetPadOnTrg();
        p_input->mMoveInfo.type = 0;
        p_input->mMoveInfo.speed = 0.0f;
    }
    setGpCategory(1);
}

void uNpc::setCheckedCollisionNml() {
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    getObjCollisionPtr()->killNode(15u, 1u);
    getObjCollisionPtr()->killNode(15u, 10u);
    getObjCollisionPtr()->createNodeFromIndex(15u, 10, false, 0xFFFFFFFFu);
}

void uNpc::changeThinkToEnemy() {
    cpPawnThink* p_pt = static_cast<cpPawnThink*>(mComponentMgr.getRootComponent()->find(cpPawnThink::DTI, true, true));
    cpAISensor* p_sensor = reinterpret_cast<cpAISensor*>(p_pt);
    cpWaypoint* pWaypointCp = reinterpret_cast<cpWaypoint*>(p_pt);
    if (p_pt == nullptr) {
        return;
    }
    cpComponent* t0 = mComponentMgr.getRootComponent()->find(cpAISensor::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    p_pt->setActive(true);
    t0->setActive(true);
    p_pt->setModeHumanEnemy(getThinkData());
    cpComponent* t1 = mComponentMgr.getRootComponent()->find(cpWaypoint::DTI, true, true);
    if (t1 != nullptr) {
        static_cast<cpWaypoint*>(t1)->setGoalPointNo(-1, -1, -1);
        t1->setActive(false);
    }
    if (getScrCollisionPtr() != nullptr) {
        getScrCollisionPtr()->mFilter = 0x20070808;
        cpObjCollisionBase* t2 = getObjCollisionPtr();
        if (t2 != nullptr) {
            t2->mHitGroup = 1;
            t2->mPushGroup = 0;
            t2->killNode(15u, 1u);
            getObjCollisionPtr()->killNode(15u, 10u);
            getObjCollisionPtr()->createNodeFromIndex(15u, 1, false, 0xFFFFFFFFu);
        }
        setGpCategory(2);
    } else {
        cpObjCollisionBase* t2 = getObjCollisionPtr();
        if (t2 != nullptr) {
            t2->mHitGroup = 1;
            t2->mPushGroup = 0;
            t2->killNode(15u, 1u);
            getObjCollisionPtr()->killNode(15u, 10u);
            getObjCollisionPtr()->createNodeFromIndex(15u, 1, false, 0xFFFFFFFFu);
        }
        setGpCategory(2);
    }
}

void uNpc::initCharacterEdit() {
    MtString filePath;
    rCharacterEdit* pEditRes = nullptr;
    bool isLoadRes = true;
    uControl* pCtrl = getCtrl();
    if (pCtrl != nullptr) {
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl->cast(uControlNpc::DTI));
        if (pCtrlNpc != nullptr && pCtrlNpc->isEditData()) {
            cContextInstHm* pConHm = static_cast<cContextInstHm*>(getContextInst());
            pEditRes = cContextInterface::getCharacterEdit(pConHm);
            if (pEditRes != nullptr) {
                isLoadRes = false;
            }
        }
    }
    if (isLoadRes) {
        if (getNpcId() - 7000u > 999u && pCtrl != nullptr) {
            uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl->cast(uControlNpc::DTI));
            if (pCtrlNpc != nullptr) {
                filePath.format("obj\\np\\np400000\\edit\\n%04d_%02d", getNpcId(), 0);
                pEditRes = static_cast<rCharacterEdit*>(sArchiveManager::getInstance()->createRes(rCharacterEdit::DTI, filePath, 128, false));
                if (getClothType() != 0) {
                    filePath.format("obj\\np\\np400000\\edit\\n%04d_%02d", getNpcId(), getClothType());
                    rCharacterEdit* pAnotherEditRes = static_cast<rCharacterEdit*>(sArchiveManager::getInstance()->createRes(rCharacterEdit::DTI, filePath, 128, false));
                    if (pAnotherEditRes != nullptr) {
                        if (pEditRes != nullptr) {
                            pEditRes->release();
                        }
                        pAnotherEditRes->addRef();
                        pAnotherEditRes->release();
                        pEditRes = pAnotherEditRes;
                    }
                }
            }
        }
        if (pEditRes == nullptr) {
            pEditRes = cpCharacterEdit::createBodyPresetResource(getSex());
        }
        initCharacterEditCommon(pEditRes);
        if (pEditRes != nullptr) {
            pEditRes->release();
        }
    } else {
        initCharacterEditCommon(pEditRes);
    }
}

void uNpc::setTalkMotAct(s16 talkMotNo) {
    uControl* pCtrl = getCtrl();
    if (pCtrl == nullptr) {
        return;
    }
    if (pCtrl->mCtrlType != 16) {
        return;
    }
    cpComponent* pRootCp = mComponentMgr.getRootComponent();
    if (pRootCp == nullptr) {
        return;
    }
    cpActionRequest* pActReqCp = static_cast<cpActionRequest*>(pRootCp->find(cpActionRequest::DTI, true, true));
    if (pActReqCp == nullptr) {
        return;
    }
    pActReqCp->mRequestActionReq = 376;
    pActReqCp->mIsArgument = true;
    pActReqCp->mUparam0 = 6;
    pActReqCp->mUparam1 = talkMotNo;
    pActReqCp->mUparam2 = 0;
    pActReqCp->mUparam3 = 0;
    pActReqCp->mFparam0 = 0.0f;
    pActReqCp->mFparam1 = 0.0f;
    pActReqCp->mFparam2 = 0.0f;
    pActReqCp->mFparam3 = 0.0f;
}

void uNpc::setDispGauge(bool disp) {
    if (mpGUIGaugeNpc == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIGaugeNpc) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIGaugeNpc) + 16) = !disp ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u);
    if ((t0 & 18439u) != 18434) {
        return;
    }
    if (((!disp ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u)) & 18439u) == 18434) {
        return;
    }
    mpGUIGaugeNpc->callbackChangeVisibleTrueToFalse();
}

bool uNpc::isDispMiniMap() {
    uControlNpc* pCtrl = getCtrlNpc();
    if (pCtrl != nullptr) {
        if (!pCtrl->mIsAttend) {
            if (!pCtrl->mIsDispMiniMap) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

bool uNpc::isDisableTalkMotCancel() {
    if (getActMgrPtr()->getActionNo() == 376) {
        cAction* t0 = getActMgrPtr()->getAction();
        if (t0 != nullptr) {
            u32 category = static_cast<cHumanActSetNpcMotion*>(t0)->getCategory();
            u32 motion = static_cast<cHumanActSetNpcMotion*>(t0)->getMotionNo();
            cHumanActSetNpcMotion* pAct = static_cast<cHumanActSetNpcMotion*>(t0);
            s32 motIndex = pAct->getMotIndex();
            return sNpcManager::getInstance()->isDisableCancel(static_cast<unsigned char>(category), static_cast<unsigned char>(motion), motIndex);
        }
    }
    return false;
}

bool uNpc::isMotionCancelMyRoom() {
    if (getActMgrPtr()->getActionNo() == 386) {
        cAction* t0 = getActMgrPtr()->getAction();
        if (t0 != nullptr) {
            cHumanActSetNpcMotMyRoom* pAct = static_cast<cHumanActSetNpcMotMyRoom*>(t0);
            unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 84);
            s32 motIndex = pAct->getMotIndex();
            if (pAct->getEmotion() != 0) {
                return sNpcManager::getInstance()->isMotionCancelEmoMyRoom(t1, motIndex);
            } else {
                return sNpcManager::getInstance()->isMotionCancelMyRoom(t1, motIndex);
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 uNpc::trace(MtVector3& TargetPos, MtVector3& DestPos, f32& DestDir) {
    cpPathFinding* pPathFinding = static_cast<cpPathFinding*>(mComponentMgr.getRootComponent()->find(cpPathFinding::DTI, true, true));
    if (pPathFinding != nullptr) {
        return pPathFinding->trace(TargetPos, DestPos, DestDir);
    } else {
        return 0;
    }
}

void uNpc::setInvincible(bool IsInvincible) {
    static_cast<uControlNpc*>(getCtrl())->setInvincible(IsInvincible);
}

void uNpc::setGripFinger() {
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            if (mpContextPlayerInfo != nullptr) {
                setMotionEx(3u, static_cast<u32>((mpContextPlayerInfo->mCurrentJob_pri + 20) | 3072), -1.0f, 0.0f, 1.0f, 0u);
            } else {
                setMotionEx(3u, 3347u, -1.0f, 0.0f, 1.0f, 0u);
            }
        } else {
            setMotionEx(3u, 3302u, -1.0f, 0.0f, 1.0f, 0u);
        }
    } else {
        setMotionEx(3u, 3302u, -1.0f, 0.0f, 1.0f, 0u);
    }
}

const MtDTI& uNpc::getDTI() const {
    return uNpc::DTI;
}

