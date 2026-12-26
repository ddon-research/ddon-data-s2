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
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sZoneStatus::getDTI() const {
    return sZoneStatus::DTI;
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
    // Approximate from the ELF
    u32 num = sPlayerManager::getInstance()->getUnitNum();
    if (num != 0) {
        sPlayerManager* v0_0 = sPlayerManager::getInstance();
        u32 v0_1 = num;
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        MtObject* v1_9;
        for (;;) {
            if (v0_1 == 0) {
                goto region_875020;
            } else {
                if (i0_3 >= v0_1) {
                    goto region_875020;
                } else {
                    v1_9 = v0_0->mRefArray.mpArray[static_cast<int>(i0_3)];
                    if (v1_9 == nullptr) {
                        goto region_875020;
                    } else {
                        const MtDTI& t0 = v1_9->getDTI();
                        MT_CTSTR v1_1 = uHuman::DTI.mName;
                        if (v1_1 != t0.mName) {
                            v1_0 = &t0;
                            for (;;) {
                                if (v1_0->mpParent == nullptr) {
                                    goto region_875020;
                                } else {
                                    if (v1_1 != v1_0->mpParent->mName) {
                                        v1_0 = v1_0->mpParent;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            if (v1_9 == nullptr) {
                                goto region_875020;
                            }
                        }
                    }
                }
            }
            updateZoneStatus(static_cast<uHuman*>(v1_9));
            region_875020:;
            if (num == (i0_3 + 1u)) {
                break;
            } else {
                v0_0 = sPlayerManager::getInstance();
                v0_1 = sPlayerManager::getInstance()->mRefArray.mLength;
                i0_3 += 1u;
            }
        }
    }
    if (sNpcManager::getInstance()->getUnitNum() != 0) {
        sNpcManager* v6_0 = sNpcManager::getInstance();
        u32 v6_1 = sNpcManager::getInstance()->getUnitNum();
        unsigned int i6_3 = 0;
        num = sNpcManager::getInstance()->getUnitNum();
        const MtDTI* v7_0;
        MtObject* v7_9;
        for (;;) {
            if (v6_1 == 0) {
                goto region_8750c0;
            } else {
                if (i6_3 >= v6_1) {
                    goto region_8750c0;
                } else {
                    v7_9 = v6_0->mRefArray.mpArray[static_cast<int>(i6_3)];
                    if (v7_9 == nullptr) {
                        goto region_8750c0;
                    } else {
                        const MtDTI& t2 = v7_9->getDTI();
                        MT_CTSTR v7_1 = uNpc::DTI.mName;
                        if (v7_1 != t2.mName) {
                            v7_0 = &t2;
                            for (;;) {
                                if (v7_0->mpParent == nullptr) {
                                    goto region_8750c0;
                                } else {
                                    if (v7_1 != v7_0->mpParent->mName) {
                                        v7_0 = v7_0->mpParent;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            if (v7_9 == nullptr) {
                                goto region_8750c0;
                            }
                        }
                    }
                }
            }
            if (static_cast<uNpc*>(v7_9)->isAttend()) {
                updateZoneStatus(static_cast<uHuman*>(v7_9));
            }
            region_8750c0:;
            if (num == (i6_3 + 1u)) {
                break;
            } else {
                v6_0 = sNpcManager::getInstance();
                v6_1 = sNpcManager::getInstance()->mRefArray.mLength;
                i6_3 += 1u;
            }
        }
    }
}

void sZoneStatus::reset() {
    mZoneStatusStack.releaseZoneAll();
}

u32 sZoneStatus::addZoneStatus(rZone* pZone, const MtVector3& pos) {
    return mZoneStatusStack.addZone(pZone, pos);
}

void sZoneStatus::eraseZoneStatus(u32 handle) {
    mZoneStatusStack.releaseZone(handle);
}

void sZoneStatus::releaseZoneStatus() {
    mZoneStatusStack.releaseZoneAll();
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

inline sZoneStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sZoneStatus::MyDTI sZoneStatus::DTI("sZoneStatus", &::cSystem::DTI, 72ul, 0u, 0u);

sZoneStatus* sZoneStatus::mpInstance;

MtObject* sZoneStatus::MyDTI::newInstance() const {
    return new (16u) sZoneStatus;
}

