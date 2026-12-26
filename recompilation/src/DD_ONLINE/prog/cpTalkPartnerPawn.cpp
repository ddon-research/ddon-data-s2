// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cpTalkPartnerPawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cpComponent.h"
#include "cpTalkPawn.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpTalkPartnerPawn::getDTI() const {
    return cpTalkPartnerPawn::DTI;
}

void* cpTalkPartnerPawn::operator new(size_t sz, u32 align) {
    return cpTalkPartnerPawn::getAllocator()->memAlloc(sz, align, cpTalkPartnerPawn::DTI.getID());
}

void cpTalkPartnerPawn::loadMsgData() {
    cpTalkPawn::loadMsgData();
    uHuman* pHuman = static_cast<uHuman*>(getOwner());
    if (pHuman == nullptr) {
        return;
    }
    cContextInstHm* pInstHm = static_cast<cContextInstHm*>(pHuman->getContextInst());
    s32 personality = cContextInterface::getPawnPersonality(pInstHm);
    MT_CHAR search[256];
    snprintf(search, 256, "RES_ID_TALK%02d_GMD", personality);
    u32 search_id_gmd = rArchiveListArray::convSearchId(search);
    snprintf(search, 256, "RES_ID_TALK%02d_MSS", personality);
    u32 search_id_mss = rArchiveListArray::convSearchId(search);
    rGUIMessage* p_gmd = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("pawn_sys"), search_id_gmd, 1, false));
    mTalkMsgData.setMsgData(p_gmd);
    rMsgSet* p_mss = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("pawn_sys"), search_id_mss, 1, false));
    mTalkMsgData.setMsgSetData(p_mss);
    if (p_gmd != nullptr) {
        p_gmd->release();
    }
    if (p_mss != nullptr) {
        p_mss->release();
    }
}

void cpTalkPartnerPawn::loadSoundData() {
    if (mprPawnTalkSoundStreamResource != nullptr) {
        mprPawnTalkSoundStreamResource->release();
        mprPawnTalkSoundStreamResource = nullptr;
    }
    if (mpOwner != nullptr) {
        const MtDTI& t0 = mpOwner->getDTI();
        MT_CTSTR v0_1 = uHuman::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (mpOwner != nullptr) {
                    cContextInstance* t1 = static_cast<uDDOModel*>(mpOwner)->getContextInst();
                    u32 t2 = cContextInterface::getSex(static_cast<const cContextInstHm*>(t1));
                    u8 t3 = cContextInterface::getVoice(static_cast<const cContextInstHm*>(t1));
                    mVoicePitch = cContextInterface::getVoicePitch(static_cast<const cContextInstHm*>(t1));
                    u16 t4 = cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(t1));
                    ARC_TAGID t5 = static_cast<sSoundExt*>(sSound::getInstance())->createPawnVoiceArcTag(t2, t3, t4);
                    sArchiveManager* t6 = sArchiveManager::getInstance();
                    cResource* t7 = t6->createRes(t5, rArchiveListArray::convSearchId("RES_ID_PWVO"), 1u, false);
                    if (t7 != nullptr) {
                        t7->addRef();
                        mprPawnTalkSoundStreamResource = static_cast<rSoundStreamRequest*>(t7);
                        t7->release();
                    }
                }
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

void cpTalkPartnerPawn::requestPawnTalkVoice(u32 talk) {
    if (mprPawnTalkSoundStreamResource != nullptr) {
        u32 reqNo = talk <= 49 ? talk : talk + 101;
        s32 pitch = mVoicePitch / 2;
        mVoiceHandle = static_cast<sSoundExt*>(sSound::getInstance())->requestVoice(2, mprPawnTalkSoundStreamResource, reqNo, reinterpret_cast<uintptr>(this), pitch);
    }
}

bool cpTalkPartnerPawn::isPlayVoice() {
    return mVoiceHandle != 0;
}

void cpTalkPartnerPawn::callGreetingVoice() {
}

cpTalkPartnerPawn::cpTalkPartnerPawn() {
    mVoiceHandle = 0;
}

cpTalkPartnerPawn::~cpTalkPartnerPawn() {
}

void cpTalkPartnerPawn::move() {
    this->cpTalkPawn::move();
    if (mVoiceHandle == 0) {
        return;
    }
    if (static_cast<sSoundExt*>(sSound::getInstance())->getVoiceStatus(mVoiceHandle) == 1) {
        return;
    }
    mVoiceHandle = 0;
}

void cpTalkPartnerPawn::setTouch(uDDOModel* pUnit) {
    if (sTalkManager::getInstance()->getStatus() != 0) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isTelopFSMEnd()) {
        return;
    }
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(t0)->isHuman()) {
        if (!static_cast<uDDOModel*>(t0)->isDead()) {
            sTalkManager::getInstance()->notifyTalkStart(static_cast<uDDOModel*>(t0));
            mpTalkUnit = pUnit;
        }
    } else {
        sTalkManager::getInstance()->notifyTalkStart(static_cast<uDDOModel*>(t0));
        mpTalkUnit = pUnit;
    }
}

inline cpTalkPartnerPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpTalkPartnerPawn::MyDTI cpTalkPartnerPawn::DTI("cpTalkPartnerPawn", &::cpTalkPawn::DTI, 1048ul, 0u, 0u);

MtObject* cpTalkPartnerPawn::MyDTI::newInstance() const {
    return new (16u) cpTalkPartnerPawn;
}

