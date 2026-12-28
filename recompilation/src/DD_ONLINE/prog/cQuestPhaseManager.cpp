// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestPhaseManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestPhaseComponent.h"
#include "cQuestPhaseEvent.h"
#include "cQuestPhaseState.h"
#include "cQuestPhaseState002.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestPhaseManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPhaseManager::MyDTI cQuestPhaseManager::DTI("cQuestPhaseManager", &::cQuestFunctionManagerBase::DTI, 56ul, 0u, 0u);

MtObject* cQuestPhaseManager::MyDTI::newInstance() const {
    return new (16u) cQuestPhaseManager;
}

void* cQuestPhaseManager::operator new(size_t sz, u32 align) {
    return cQuestPhaseManager::getAllocator()->memAlloc(sz, align, cQuestPhaseManager::DTI.getID());
}

cQuestPhaseState* cQuestPhaseManager::getQuestPhaseState() const {
    return mpState;
}

void cQuestPhaseManager::move() {
    if (mpState == nullptr) {
        return;
    }
    u32 eventNum = mEventList.length();
    for (u32 i = 0; i < eventNum;) {
        cQuestPhaseEvent* pEvent = mEventList[i];
        const bool isComplete = cQuestPhaseEvent::callPhaseEvent(mpState, pEvent, pEvent->getParamList());
        if (!isComplete) {
            i++;
            continue;
        }
        mEventList.erase(pEvent);
        delete pEvent;
        eventNum--;
    }
}

void cQuestPhaseManager::callbackQuestPhaseNotice(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE*>(pPacket);
    if (mpState == nullptr) {
        const u32 phaseGroupId = pNoticePacket->GroupId();
        if (phaseGroupId == 1) {
            mpState = new (16u) cQuestPhaseState002;
        } else if (phaseGroupId == 2) {
            mpState = new (16u) cQuestPhaseState002;
        }
    }
    if (mpState != nullptr) {
        {
            const u32 eventNum = mEventList.length();
            for (u32 i = 0; i < eventNum; i++) {
                cQuestPhaseEvent* pEvent = mEventList[i];
                cQuestPhaseEvent::callPhaseEventCancel(mpState, pEvent, pEvent->getParamList());
            }
        }
        mEventList.deleteAll(true);
    }
        mPhaseId = pNoticePacket->PhaseId();
    const u32 eventNum = pNoticePacket->m_EventList.length();
    for (u32 i = 0; i < eventNum; i++) {
        CDataQuestPhaseEvent* pEvent = pNoticePacket->m_EventList[i];
        cQuestPhaseEvent* pNewEvent = new (16u) cQuestPhaseEvent(pEvent->m_unEventId);
        const u32 num = pEvent->m_Params.length();
        for (u32 j = 0; j < num; j++) {
            CDataQuestPhaseEventParam* pParam = pEvent->m_Params[j];
            pNewEvent->addParam(pParam->m_unType, pParam->m_unIndex, pParam->m_unValue);
        }
        mEventList.add(pNewEvent);
    }
    move();
}

void cQuestPhaseManager::release() {
    if (mpState != nullptr) {
        delete mpState;
        mpState = nullptr;
    }
    mPhaseId = 0;
    if (mEventList.mLength != 0) {
        u32 v0_0 = mEventList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEventList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEventList.mpArray[i0_3];
                v1_0 = mEventList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEventList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEventList.mpArray));
    }
    mEventList.mpArray = nullptr;
    mEventList.mBufsiz = 0;
    mEventList.mLength = 0;
}

cQuestPhaseManager::cQuestPhaseManager() {
    mpState = nullptr;
    mPhaseId = 0;
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotQuestPhase::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cQuestPhaseManager::callbackQuestPhaseNotice));
}

cQuestPhaseManager::~cQuestPhaseManager() {
    if (mpState != nullptr) {
        delete mpState;
        mpState = nullptr;
    }
    if (mEventList.mLength != 0) {
        u32 v0_0 = mEventList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEventList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEventList.mpArray[i0_3];
                v1_0 = mEventList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEventList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEventList.mpArray));
    }
    mEventList.mpArray = nullptr;
    mEventList.mBufsiz = 0;
    mEventList.mLength = 0;
}

void cQuestPhaseManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpState", reinterpret_cast<MtObject* *>(&mpState), 0u, 0u);
}

MtUI* cQuestPhaseManager::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& cQuestPhaseManager::getDTI() const {
    return cQuestPhaseManager::DTI;
}

template MtTypedArray<cQuestPhaseEvent>::~MtTypedArray();

