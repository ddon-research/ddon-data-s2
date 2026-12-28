// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "sZoneStatus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cSystem.h"
#include "cZoneCategoryStatus.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerMulti.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sZoneStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sZoneStatus::MyDTI sZoneStatus::DTI("sZoneStatus", &::cSystem::DTI, 72ul, 0u, 0u);

sZoneStatus* sZoneStatus::mpInstance;

MtObject* sZoneStatus::MyDTI::newInstance() const {
    return new (16u) sZoneStatus;
}

void* sZoneStatus::operator new(size_t sz, u32 align) {
    return sZoneStatus::getAllocator()->memAlloc(sz, align, sZoneStatus::DTI.getID());
}

sZoneStatus::sZoneStatus() {
    if (sZoneStatus::mpInstance == nullptr) sZoneStatus::mpInstance = this;
}

sZoneStatus::~sZoneStatus() {
    if (mpInstance == this) {
        mpInstance = nullptr;
    }
}

void sZoneStatus::move() {
    u32 num = sPlayerManager::getInstance()->getUnitNum();
    for (u32 i = 0; i < num; i++) {
        uHuman* p_pl = sPlayerManager::getInstance()->getUnit<uHuman>(i);
        if (p_pl == nullptr) {
            continue;
        }
        updateZoneStatus(p_pl);
    }
    num = sNpcManager::getInstance()->getUnitNum();
    for (u32 i = 0; i < num; i++) {
        uNpc* p_npc = sNpcManager::getInstance()->getUnit<uNpc>(i);
        if (p_npc == nullptr || !p_npc->isAttend()) {
            continue;
        }
        updateZoneStatus(p_npc);
    }
}

bool sZoneStatus::updateZoneStatus(uHuman* pChar) {
    if (pChar == nullptr) {
        return false;
    }
    pChar->resetZoneState();
    cZoneMultiListener listener;
    MtVector3 pos = pChar->getWorldPos();
    listener.setMyPos(pos);
    listener.moveMultiListener(&mZoneStatusStack);
    bool ret = false;
    for (u32 i = 0; i < listener.getLastHitNum(); i++) {
        const nZone::cLayoutElement* p_elm = listener.getLastHit(i);
        if (p_elm != nullptr) {
            ret = ret || callbackNotified(pChar, *p_elm);
        }
    }
    return ret;
}

void sZoneStatus::reset() {
    mZoneStatusStack.releaseZoneAll();
}

void sZoneStatus::releaseZoneStatus() {
    mZoneStatusStack.releaseZoneAll();
}

u32 sZoneStatus::addZoneStatus(rZone* pZone, const MtVector3& pos) {
    return mZoneStatusStack.addZone(pZone, pos);
}

void sZoneStatus::eraseZoneStatus(u32 handle) {
    mZoneStatusStack.releaseZone(handle);
}

bool sZoneStatus::callbackNotified(uHuman* pChar, const nZone::cLayoutElement& e) {
    bool ret = false;
    for (u32 j = 0; j < e.getContentsSize(); j++) {
        cZoneCategoryStatus* p_contents = e.getContentsOf<cZoneCategoryStatus>(j);
        if (p_contents != nullptr) {
            u32 status = p_contents->getChangeStatus();
            if (status != 0) {
                pChar->catchAbnormalCondition(status, nObjCondition::OCD_REASON_NONE, 30.0f, false);
                ret = true;
                if (status == 4101) {
                    pChar->addZoneState(nHuman::HUMAN_ZONE_STATE_BAD_WET);
                }
            }
        }
        cZoneCategoryCheckState* p_state = e.getContentsOf<cZoneCategoryCheckState>(j);
        if (p_state != nullptr) {
            u32 state = p_state->getCheckState();
            pChar->addZoneState(static_cast<nHuman::HUMAN_ZONE_STATE>(state));
            ret = true;
        }
    }
    return ret;
}

const MtDTI& sZoneStatus::getDTI() const {
    return sZoneStatus::DTI;
}

