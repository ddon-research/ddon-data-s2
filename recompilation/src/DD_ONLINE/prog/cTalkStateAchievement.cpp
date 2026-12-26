// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateAchievement.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sTalkManager.h"
#include "uGUIAchievement.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateAchievement::getDTI() const {
    return cTalkStateAchievement::DTI;
}

void* cTalkStateAchievement::operator new(size_t sz, u32 align) {
    return cTalkStateAchievement::getAllocator()->memAlloc(sz, align, cTalkStateAchievement::DTI.getID());
}

nTalk::TALK_STATE cTalkStateAchievement::getState() const {
    return nTalk::TALK_STATE_ACHIEVEMENT;
}

void cTalkStateAchievement::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateAchievement::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateAchievement::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                sTalkManager::getInstance()->deleteGUISingleton();
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                uGUIBase* t1 = (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIAchievement::DTI));
                if (t1 != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 2316) = 1;
                }
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStateAchievement::cTalkStateAchievement() {
}

cTalkStateAchievement::~cTalkStateAchievement() {
}

void cTalkStateAchievement::createProperty(MtPropertyList& s) {
}

inline cTalkStateAchievement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAchievement::MyDTI cTalkStateAchievement::DTI("cTalkStateAchievement", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateAchievement::MyDTI::newInstance() const {
    return new (16u) cTalkStateAchievement;
}

