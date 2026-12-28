// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpTalk.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "rSituationMsgCtrl.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpTalk::MyDTI cpTalk::DTI("cpTalk", &::cpComponent::DTI, 264ul, 0u, 0u);

__attribute__((flatten)) MtObject* cpTalk::MyDTI::newInstance() const {
    return new (16u) cpTalk;
}

void* cpTalk::operator new(size_t sz, u32 align) {
    return cpTalk::getAllocator()->memAlloc(sz, align, cpTalk::DTI.getID());
}

void cpTalk::loadMsgData() {
    bool isLoadMsg = true;
    if (getNpcId() >= 7000 && getNpcId() < 8000) {
        isLoadMsg = false;
    }
    if (isLoadMsg) {
        MtString path;
        path.format("ui\\00_message\\npc\\base\\n%04d", getNpcId());
        MtString arcName;
        arcName.format("n%04d", getNpcId());
        MtString resName;
        resName.format("RES_ID_GMD");
        rGUIMessage* pMsgData = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resName.ptr(), 1, false));
        mTalkMsgData.setMsgData(pMsgData);
        resName.format("RES_ID_MSS");
        rMsgSet* pMsgSetData = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resName.ptr(), 1, false));
        mTalkMsgData.setMsgSetData(pMsgSetData);
        if (mpSituation) {
            mpSituation->release();
            mpSituation = nullptr;
        }
        resName.format("RES_ID_SMC");
        mpSituation = static_cast<rSituationMsgCtrl*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resName.ptr(), 1, false));
        if (pMsgData) {
            pMsgData->release();
        }
        if (pMsgSetData) {
            pMsgSetData->release();
        }
    }
}

void cpTalk::finishTalk() {
    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
    if (!pOwner) {
        return;
    }
    if (pOwner->isNpc()) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner);
        pNpc->setHeadCtrlEnable(false, false);
        uControlNpc* pCtrlNpc = pOwner->getCtrlNpc();
        if (pCtrlNpc) {
            if (pCtrlNpc->mDefTurnType != 0) {
                setDefMotForce();
            }
        }
    }
    mFaceMotFrame = -1.0f;
}

cpTalk::cpTalk() : mMessageNo(0u), mNpcId(-1), mFunction(0u), mStatus(0u), mFaceMotFrame(0.0f), mpTalkUnit(static_cast<uDDOModel*>(nullptr)), mShopId(-1), mShopListId(0u) {
    mPrivateVoice = false;
    mReqNoBase = 0;
    mRno1 = 0;
    mVoicePitch = 0;
    mRno0 = 0;
    mpSituation = nullptr;
    mpVoice = nullptr;
    mSetTalkMotNo = -1;
    mOwnerUnitQuestId = 0;
    mIsTalkedSituationTalk = false;
    mDisableTimer = 0.0f;
    mIsWaitMotion = false;
    mVoiceHandle = 0;
}

cpTalk::~cpTalk() {
    if (mpVoice != nullptr) {
        mpVoice->release();
        mpVoice = nullptr;
    }
    if (mpSituation == nullptr) {
        return;
    }
    mpSituation->release();
    mpSituation = nullptr;
}

void cpTalk::move() {
    if (mStatus <= 1) {
        if (mpTalkUnit != nullptr) {
            if (mpTalkUnit->isEnable()) {
                if (sTalkManager::getInstance()->getStatus() == 2) {
                    mpTalkUnit = nullptr;
                }
            } else {
                mpTalkUnit = nullptr;
            }
        }
        if (mpTalkUnit != nullptr) {
            uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
            if (pOwner != nullptr && pOwner->isNpc()) {
                uNpc* pNpc = static_cast<uNpc*>(pOwner);
                MtVector3 pos;
                pNpc->setHeadCtrlParam(true, 1, pos, 0, 0, 4);
            }
        } else {
            uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
            if (pOwner != nullptr) {
                bool no_touch = false;
                if (mDisableTimer > 0.0f) {
                    mDisableTimer -= sMain::getInstance()->mDeltaTime;
                    no_touch = true;
                }
                pOwner->setNoTouch(no_touch);
            }
        }
        if (sTalkManager::getInstance()->getStatus() == 2) {
            uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
            if (pModel == nullptr) { return; }
            if (sTalkManager::getInstance()->getTalkTarget() != pModel) { return; }
            pModel->requestReleaseTouch(mpTalkUnit, nDDOModel::TOUCH_RELEASE_FINISH);
            uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
            if (pOwner->isNpc()) {
                uNpc* pNpc = static_cast<uNpc*>(pOwner);
                if (pNpc->isDisableTalkMotCancel()) { mIsWaitMotion = true; }
            }
            if (!mIsWaitMotion) { finishTalk(); }
            mDisableTimer = 7.0f;
        }
    }
    if (mIsWaitMotion) {
        uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
        if (pOwner != nullptr && pOwner->isNpc()) {
            uNpc* pNpc = static_cast<uNpc*>(pOwner);
            if (!pNpc->isDisableTalkMotCancel()) {
                finishTalk();
                mIsWaitMotion = false;
            }
        } else {
            mIsWaitMotion = false;
        }
        mDisableTimer = 7.0f;
    }
    switch (mRno0) {
    case 0: moveFace_none(); break;
    case 1: moveFace_talk(); break;
    case 2: moveFace_eventWait(); break;
    case 3: moveFace_eyeClose(); break;
    }
}

void cpTalk::moveFace_eventWait() {
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->mbFsmEventPlay) {
        mRno0 = 0;
        mRno1 = 0;
    }
    switch (mRno1) {
    case 0: {
        mFaceMotFrame = static_cast<f32>(MtRandom::instance.randomU32() % 10 + 15) * sMain::getInstance()->mFps / 10.0f;
        mRno1 = 1;
        uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
        if (pOwner->isNpc()) {
            pOwner->setDDOMotion(MOT_BLEND2, 0xB00, true, 5, -1.0f, 0.0f, 1.0f);
        }
        break;
    }
    case 1:
        mFaceMotFrame -= sMain::getInstance()->mDeltaTime;
        if (mFaceMotFrame < 0.0f) {
            mRno1 = 0;
        }
        break;
    }
    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
    if (pOwner->getCtrlNpc() != nullptr && pOwner->getCtrlNpc()->isEyeClose()) {
        mRno0 = 3;
        mRno1 = 0;
    }
}

void cpTalk::setTouch(uDDOModel* pUnit) {
    if (sTalkManager::getInstance()->getStatus() != 0) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isTelopFSMEnd()) {
        return;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (pModel == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() != nullptr) {
        pModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
        return;
    }
    if (pModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(pModel);
        if (pHuman->isDead()) {
            return;
        }
    }
    sTalkManager::getInstance()->notifyTalkStart(pModel);
    mpTalkUnit = pUnit;
    initTalk();
}

void cpTalk::startFaceMot(u32 MotType, f32 SetFrame, u32 handle) {
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(t0)->isNpc()) {
        if (static_cast<uDDOModel*>(t0)->getCtrlNpc() != nullptr) {
            uControlNpc* t3 = static_cast<uDDOModel*>(t0)->getCtrlNpc();
            bool t5 = t3->mIsEyeClose;
            if (!t5) {
                float t6 = -1.0f;
                float t7 = 1.0f;
                static_cast<uDDOModel*>(t0)->setDDOMotion(MOT_BLEND2, (MotType + 10u) | 2816u, false, 1u, t6, 0.0f, t7);
                mFaceMotFrame = SetFrame;
                mVoiceHandle = handle;
                mRno0 = 1;
                mRno1 = 0;
            }
        } else {
            float t6 = -1.0f;
            float t7 = 1.0f;
            static_cast<uDDOModel*>(t0)->setDDOMotion(MOT_BLEND2, (MotType + 10u) | 2816u, false, 1u, t6, 0.0f, t7);
            mFaceMotFrame = SetFrame;
            mVoiceHandle = handle;
            mRno0 = 1;
            mRno1 = 0;
        }
    }
}

void cpTalk::setVoiceData(u8 voiceType) {
    rSoundStreamRequest* pVoice;
    MtString archiveId;
    archiveId.format("npc_common");
    MtString resId;
    resId.format("RES_ID_VOICE");
    mVoicePitch = 0;
    switch (voiceType) {
        case 1: case 2: case 3: case 4: case 5: case 6:
        case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46:
        case 67: case 68: case 69: case 70: case 71: case 72:
        case 87: case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98: {
            u32 category = sNpcManager::getInstance()->getCommonVoiceCategory(voiceType);
            archiveId.format("%s", sNpcManager::getInstance()->getCommonVoiceArcName(category));
            resId.format("RES_ID_VO");
            break;
        }
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
        case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83: case 84: case 85: case 86:
            archiveId.format("n%04d", mNpcId);
            mPrivateVoice = true;
            break;
        case 30:
            resId.format("RES_ID_VO_EM010100");
            break;
        case 31:
            resId.format("RES_ID_VO_EM010300");
            break;
        case 32:
            resId.format("RES_ID_VO_EM010600");
            break;
        case 33:
            resId.format("RES_ID_VO_EM015800");
            break;
        case 34: {
            MT_CTSTR fmt;
            if (getOwner()->isKindOf(uNpc::DTI)) {
                uNpc* pNpc = static_cast<uNpc*>(getOwner());
                cContextInstHm* pInstHm = static_cast<cContextInstHm*>(pNpc->getContextInst());
                s32 pwSex = cContextInterface::getSex(pInstHm);
                s32 pwVoice = cContextInterface::getVoice(pInstHm);
                s32 pwPersonality = cContextInterface::getPawnPersonality(pInstHm);
                mVoicePitch = cContextInterface::getVoicePitch(pInstHm);
                if (pwSex == 0) {
                    fmt = "pw_m%02d_%02d";
                } else {
                    fmt = "pw_f%02d_%02d";
                }
                archiveId.format(fmt, pwVoice, pwPersonality);
                resId.format("RES_ID_PWVO");
            }
            break;
        }
        default:
            resId.format("RES_ID_VO_M_01");
            break;
    }
    mReqNoBase = 1;
    switch (voiceType) {
        case 35: case 37: case 39: case 41: case 43: case 45:
        case 87: case 89: case 91: case 93: case 95: case 97:
            mReqNoBase = 11;
            break;
        case 36: case 38: case 40: case 42: case 44: case 46:
        case 88: case 90: case 92: case 94: case 96: case 98:
            mReqNoBase = 21;
            break;
        case 34:
            mReqNoBase = 100;
            break;
    }
    pVoice = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(archiveId, resId, 1, false));
    if (mpVoice != nullptr) {
        mpVoice->release();
        mpVoice = nullptr;
    }
    if (pVoice != nullptr) {
        mpVoice = pVoice;
        pVoice->addRef();
        pVoice->release();
    }
}

void cpTalk::callGreetingVoice() {
    if (mpVoice == nullptr || mpTalkUnit == nullptr) {
        return;
    }
    u32 reqNo = mReqNoBase;
    if (mPrivateVoice) {
        reqNo = MtRandom::getInstance().randomU32() % 3 + 1;
    }
    static_cast<sSoundExt*>(sSoundExt::getInstance())->requestVoice(sSoundExt::cVoiceRequest::VOICE_TYPE_NPC, mpVoice, reqNo, reinterpret_cast<uintptr>(mpTalkUnit), mpTalkUnit->getPos(), mVoicePitch / 2);
}

void cpTalk::callVoice(u32 reqNo) {
    if (mpVoice == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpVoice, reqNo, reinterpret_cast<const uintptr>(mpTalkUnit), mpTalkUnit->mPos, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

bool cpTalk::isForceListTalk() {
    if (mpOwner != nullptr) {
        if (!mpOwner->isKindOf(uDDOModel::DTI)) {
            return false;
        } else {
            uDDOModel* pObj = static_cast<uDDOModel*>(mpOwner);
            uControlNpc* pCtrlNpc = pObj->getCtrlNpc();
            if (pCtrlNpc != nullptr) {
                return pCtrlNpc->isForceListTalk();
            } else {
                return true;
            }
        }
    } else {
        return false;
    }
}

u32 cpTalk::getOwnerUnitQuestId() {
    if (mpOwner != nullptr) {
        if (!mpOwner->isKindOf(uDDOModel::DTI)) {
            return 0;
        } else {
            uDDOModel* pObj = static_cast<uDDOModel*>(mpOwner);
            uControlNpc* pCtrlNpc = pObj->getCtrlNpc();
            if (pCtrlNpc != nullptr) {
                return pCtrlNpc->getQuestId();
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) s32 cpTalk::getSituationTalkIdx() {
    DDON_STUB("cpTalk::getSituationTalkIdx")
    return {};
}

bool cpTalk::isEnableTalkMotion() {
    if (sArea::getInstance()->getArea(2) && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEvent()) {
        return false;
    }
    if (!sTalkManager::getInstance()->isTalkNow()) {
        return false;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (!pModel) {
        return false;
    }
    uControlNpc* pCtrlNpc = pModel->getCtrlNpc();
    if (!pCtrlNpc) {
        return false;
    }
    if (pCtrlNpc->getNpcId() == 7100) {
        return false;
    }
    if (sNpcManager::getInstance()->getTalkMot(pCtrlNpc->getDefNPCMotCategory() - 1, pCtrlNpc->getDefNPCMotNo()) < 0) {
        if (pCtrlNpc->getDefTurnType() == 0) {
            return true;
        }
        if (pCtrlNpc->isEnableTalkAct()) {
            setDefMotForce();
            pCtrlNpc->setEnableTalkAct(false);
        }
        return false;
    }
    return pCtrlNpc->isEnableTalkAct();
}

bool cpTalk::isDisableCancel() {
    if (getOwner() != nullptr) {
        if (static_cast<uDDOModel*>(getOwner())->isNpc() && static_cast<uNpc*>(getOwner())->isDisableTalkMotCancel()) {
            return true;
        }
    }
    return false;
}

s16 cpTalk::getTalkMotNo() {
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (pModel != nullptr) {
        uControlNpc* pCtrlNpc = pModel->getCtrlNpc();
        if (pCtrlNpc != nullptr) {
            return sNpcManager::getInstance()->getTalkMot(static_cast<unsigned char>(pCtrlNpc->getDefNPCMotCategory() + 255), static_cast<u8>(pCtrlNpc->mDefNPCMotNo));
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

void cpTalk::setTalkMot(s16 setMotNo) {
    if (mSetTalkMotNo == setMotNo) {
        return;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (pModel == nullptr) {
        return;
    }
    uControl* pCtrl = pModel->getCtrl();
    if (pCtrl == nullptr || pCtrl->mCtrlType != 16) {
        return;
    }
    if (pModel->isNpc()) {
        static_cast<uNpc*>(pModel)->setTalkMotAct(setMotNo);
    } else if (pModel->isEnemy()) {
        static_cast<uEnemy*>(pModel)->setTalkMotAct(setMotNo);
    }
    mSetTalkMotNo = setMotNo;
}

void cpTalk::setDefMot() {
    if (mSetTalkMotNo >= 0) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel && pModel->getCtrl() && pModel->getCtrl()->mCtrlType == 16) {
            if (pModel->isNpc()) {
                static_cast<uNpc*>(pModel)->setDefNPCMotAct(0);
            } else if (pModel->mIsEnemy) {
                static_cast<uEnemy*>(pModel)->setDefNPCMotAct(0);
            }
            mSetTalkMotNo = -1;
        }
    }
}

const MtDTI& cpTalk::getDTI() const {
    return cpTalk::DTI;
}

cTalkMsgData& cpTalk::getTalkMsgData() {
    return mTalkMsgData;
}

