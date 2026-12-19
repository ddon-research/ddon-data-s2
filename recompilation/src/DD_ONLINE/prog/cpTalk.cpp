// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "nQuest.h"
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

const MtDTI& cpTalk::getDTI() const {
    return cpTalk::DTI;
}

void* cpTalk::operator new(size_t sz, u32 align) {
    return cpTalk::getAllocator()->memAlloc(sz, align, cpTalk::DTI.getID());
}

cTalkMsgData& cpTalk::getTalkMsgData() {
    return mTalkMsgData;
}

__attribute__((weak)) bool cpTalk::isEnableTalkMotion() {
    DDON_STUB("cpTalk::isEnableTalkMotion")
    return {};
}

bool cpTalk::isDisableCancel() {
    // Approximate from the ELF
    if (getOwner() != nullptr) {
        if (static_cast<uDDOModel*>(getOwner())->isNpc() && static_cast<uNpc*>(getOwner())->isDisableTalkMotCancel()) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void cpTalk::loadMsgData() {
    DDON_STUB("cpTalk::loadMsgData")
    /* stub */
}

__attribute__((weak)) void cpTalk::setVoiceData(u8 voiceType) {
    DDON_STUB("cpTalk::setVoiceData")
    /* stub */
}

__attribute__((weak)) void cpTalk::callGreetingVoice() {
    DDON_STUB("cpTalk::callGreetingVoice")
    /* stub */
}

void cpTalk::callVoice(u32 reqNo) {
    // Approximate from the ELF
    if (mpVoice == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpVoice, reqNo, reinterpret_cast<const uintptr>(mpTalkUnit), mpTalkUnit->mPos, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void cpTalk::startFaceMot(u32 MotType, f32 SetFrame, u32 handle) {
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(t0)->isNpc()) {
        if (static_cast<uDDOModel*>(t0)->getCtrlNpc() != nullptr) {
            if (!static_cast<uDDOModel*>(t0)->getCtrlNpc()->mIsEyeClose) {
                static_cast<uDDOModel*>(t0)->setDDOMotion(MOT_BLEND2, (MotType + 10u) | 2816u, false, 1u, -1.0f, 0.0f, 1.0f);
                mFaceMotFrame = SetFrame;
                mVoiceHandle = handle;
                mRno0 = 1;
                mRno1 = 0;
            }
        } else {
            static_cast<uDDOModel*>(t0)->setDDOMotion(MOT_BLEND2, (MotType + 10u) | 2816u, false, 1u, -1.0f, 0.0f, 1.0f);
            mFaceMotFrame = SetFrame;
            mVoiceHandle = handle;
            mRno0 = 1;
            mRno1 = 0;
        }
    }
}

s16 cpTalk::getTalkMotNo() {
    // Approximate from the ELF
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (pModel != nullptr) {
        uControlNpc* pCtrlNpc = pModel->getCtrlNpc();
        if (pCtrlNpc != nullptr) {
            return sNpcManager::getInstance()->getTalkMot(static_cast<unsigned char>(static_cast<unsigned long>(pCtrlNpc->getDefNPCMotCategory()) + 255), static_cast<u8>(pCtrlNpc->mDefNPCMotNo));
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

__attribute__((weak)) void cpTalk::moveFace_eventWait() {
    DDON_STUB("cpTalk::moveFace_eventWait")
    /* stub */
}

__attribute__((weak)) void cpTalk::setTalkMot(s16 setMotNo) {
    DDON_STUB("cpTalk::setTalkMot")
    /* stub */
}

__attribute__((weak)) void cpTalk::setDefMot() {
    DDON_STUB("cpTalk::setDefMot")
    /* stub */
}

__attribute__((weak)) void cpTalk::finishTalk() {
    DDON_STUB("cpTalk::finishTalk")
    /* stub */
}

cpTalk::cpTalk() : mMessageNo(0u), mNpcId(-1), mFunction(0u), mStatus(0u), mFaceMotFrame(0.0f), mpTalkUnit(static_cast<uDDOModel*>(nullptr)), mShopId(-1), mShopListId(0u) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpTalk::move() {
    DDON_STUB("cpTalk::move")
    /* stub */
}

__attribute__((weak)) s32 cpTalk::getSituationTalkIdx() {
    DDON_STUB("cpTalk::getSituationTalkIdx")
    return {};
}

u32 cpTalk::getOwnerUnitQuestId() {
    // Approximate from the ELF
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

bool cpTalk::isForceListTalk() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpTalk::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpTalk::setTouch")
    /* stub */
}

inline cpTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpTalk::MyDTI cpTalk::DTI("cpTalk", &::cpComponent::DTI, 264ul, 0u, 0u);

__attribute__((flatten)) MtObject* cpTalk::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cpTalk;
}

