// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cQuestPhaseEvent.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestPhaseState.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestPhaseEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPhaseEvent::MyDTI cQuestPhaseEvent::DTI("cQuestPhaseEvent", &::MtObject::DTI, 48ul, 0u, 0u);

inline cQuestPhaseEvent::cParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPhaseEvent::cParam::MyDTI cQuestPhaseEvent::cParam::DTI("cQuestPhaseEvent::cParam", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cQuestPhaseEvent::MyDTI::newInstance() const {
    return new (16u) cQuestPhaseEvent;
}

void* cQuestPhaseEvent::operator new(size_t sz, u32 align) {
    return cQuestPhaseEvent::getAllocator()->memAlloc(sz, align, cQuestPhaseEvent::DTI.getID());
}

bool cQuestPhaseEvent::callPhaseEvent(cQuestPhaseState* pState, cQuestPhaseEvent* pEvent, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = false;
    switch (pEvent->getEventId()) {
    case 1:
        isComplete = phaseEventSetupDividePlayer(pState, paramList);
        break;
    case 2:
        isComplete = phaseEventDicideDividePlayer(pState, paramList);
        break;
    case 3:
        isComplete = phaseEventEnemyAddGoodOcd(pState, paramList);
        break;
    case 4:
        isComplete = phaseEventEnemyResetGoodOcd(pState, paramList);
        break;
    case 5:
        isComplete = phaseEventReturnPlayer(pState, paramList);
        break;
    case 6:
        isComplete = phaseEventExistDividePlayer(pState, paramList);
        break;
    case 7:
        isComplete = phaseEventDicideDividePlayerEx(pState, paramList);
        break;
    }
    return isComplete;
}

bool cQuestPhaseEvent::phaseEventDicideDividePlayer(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    u32 v0_0 = paramList.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = paramList.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 1) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 12)) == 0) {
                    u32 t0 = static_cast<cQuestPhaseEvent::cParam*>(v0_1[i0_2])->getValue();
                    cQuestPhaseState::setDivideSuccess(pState, t0, false);
                    if (t0 != 0) {
                        cQuestPhaseState::setWarpPlayerId(pState, t0);
                        cQuestPhaseState::setWarpPlayer(pState);
                        cQuestPhaseState::resetDivideSetup(pState);
                        return true;
                    } else {
                        return false;
                    }
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    cQuestPhaseState::setDivideSuccess(pState, 0u, false);
    return false;
}

bool cQuestPhaseEvent::phaseEventReturnPlayer(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = true;
    cQuestPhaseState::resetDivideSetup(pState);
    u8 listIdx = 0;
    u32 plList[3] = {0, 0, 0};
    for (u32 idx = 0; idx < 3; idx++) {
        if (isValidParam(paramList, 1, idx)) {
            plList[listIdx] = getParamValue(paramList, 1, idx);
            listIdx++;
        }
    }
    cQuestPhaseState::setReturnPlayerId(pState, plList[0], plList[1], plList[2]);
    return isComplete;
}

bool cQuestPhaseEvent::phaseEventDicideDividePlayerEx(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    u32 v0_0 = paramList.mLength;
    u32 v5_3;
    u32 v5_5;
    if (v0_0 == 0) {
        v5_3 = 0;
        v5_5 = 0;
    } else {
        MtObject* * v0_1 = paramList.mpArray;
        unsigned int i0_2 = 0;
        u32 v2_4;
        for (;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 1) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 12)) == 0) {
                    v2_4 = static_cast<cQuestPhaseEvent::cParam*>(v0_1[i0_2])->getValue();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = 0;
                break;
            }
        }
        for (unsigned int i3_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i3_2]) + 8)) == 1) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i3_2]) + 12)) == 1) {
                    v5_3 = static_cast<cQuestPhaseEvent::cParam*>(v0_1[i3_2])->getValue();
                    v5_5 = v2_4;
                    break;
                }
            }
            if ((i3_2 + 1u) < v0_0) {
                i3_2 = i3_2 + 1u;
            } else {
                v5_3 = 0;
                v5_5 = v2_4;
                break;
            }
        }
    }
    cQuestPhaseState::resetDivideSetup(pState);
    cQuestPhaseState::setDivideSuccess(pState, v5_5, false);
    cQuestPhaseState::setDivideSuccess(pState, v5_3, false);
    cQuestPhaseState::resetReturnPlayerId(pState);
    if (v5_5 != 0) {
        if (v5_3 != 0) {
            cQuestPhaseState::setDivideCharacterId(pState, v5_5, 0u);
            cQuestPhaseState::setDivideCharacterId(pState, v5_3, 1u);
        }
    }
    return true;
}

void cQuestPhaseEvent::callPhaseEventCancel(cQuestPhaseState* pState, cQuestPhaseEvent* pEvent, const cQuestPhaseEvent::ParamArray& paramList) {
    if (pEvent->getEventId() == 5) {
        cQuestPhaseState::resetReturnPlayerId(pState);
    } else {
        if (pEvent->getEventId() == 2) {
            cQuestPhaseState::resetWarpPlayerId(pState);
        }
    }
}

const cQuestPhaseEvent::ParamArray& cQuestPhaseEvent::getParamList() const {
    return mParamList;
}

void cQuestPhaseEvent::addParam(u32 type, u32 idx, u32 value) {
    cParam* pParam = new (16u) cParam(type, idx, value);
    if (pParam != nullptr) {
        mParamList.add(pParam);
    }
}

cQuestPhaseEvent::cQuestPhaseEvent(u32 eventId) {
    mEventId = eventId;
}

cQuestPhaseEvent::~cQuestPhaseEvent() {
    if (mParamList.mLength != 0) {
        u32 v0_0 = mParamList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mParamList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mParamList.mpArray[i0_3];
                v1_0 = mParamList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mParamList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mParamList.mpArray));
    }
    mParamList.mpArray = nullptr;
    mParamList.mBufsiz = 0;
    mParamList.mLength = 0;
}

void cQuestPhaseEvent::createProperty(MtPropertyList& s) {
}

MtObject* cQuestPhaseEvent::cParam::MyDTI::newInstance() const {
    return new (16u) cQuestPhaseEvent::cParam;
}

cQuestPhaseEvent::cParam::~cParam() {
}

void cQuestPhaseEvent::cParam::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestPhaseEvent::getDTI() const {
    return cQuestPhaseEvent::DTI;
}

const MtDTI& cQuestPhaseEvent::cParam::getDTI() const {
    return cQuestPhaseEvent::cParam::DTI;
}

inline u32 cQuestPhaseEvent::cParam::getIndex() const {
    // unproven
    return mIdx;
}

inline u32 cQuestPhaseEvent::cParam::getType() const {
    // unproven
    return mType;
}

template MtTypedArray<cQuestPhaseEvent::cParam>::~MtTypedArray();

