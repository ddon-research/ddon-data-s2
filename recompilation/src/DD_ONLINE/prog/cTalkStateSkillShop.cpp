// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateSkillShop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sTalkManager.h"
#include "uGUIBase.h"
#include "uGUISkill.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateJobChange::getDTI() const {
    return cTalkStateJobChange::DTI;
}

void* cTalkStateJobChange::operator new(size_t sz, u32 align) {
    return cTalkStateJobChange::getAllocator()->memAlloc(sz, align, cTalkStateJobChange::DTI.getID());
}

nTalk::TALK_STATE cTalkStateJobChange::getState() const {
    return nTalk::TALK_STATE_JOB_CHANGE;
}

MtObject* cTalkStateJobChange::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cTalkStateSkillAbility::getDTI() const {
    return cTalkStateSkillAbility::DTI;
}

void* cTalkStateSkillAbility::operator new(size_t sz, u32 align) {
    return cTalkStateSkillAbility::getAllocator()->memAlloc(sz, align, cTalkStateSkillAbility::DTI.getID());
}

nTalk::TALK_STATE cTalkStateSkillAbility::getState() const {
    return nTalk::TALK_STATE_SKILL_ABILITY;
}

MtObject* cTalkStateSkillAbility::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cTalkStateSkillShop::getDTI() const {
    return cTalkStateSkillShop::DTI;
}

void cTalkStateSkillShop::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateSkillShop::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateSkillShop::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                uGUIBase* t1 = (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUISkill::DTI));
                if (t1 != nullptr) {
                    if (getState() == nTalk::TALK_STATE_JOB_CHANGE) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 2360) = 0;
                    } else {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 2360) = 1;
                    }
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::ARTS_SUPPORT, sGUIExt::SHOPTITLE_TYPE::NODISP);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        talkEnd();
    }
}

cTalkStateSkillShop::cTalkStateSkillShop() {
}

cTalkStateSkillShop::~cTalkStateSkillShop() {
}

void cTalkStateSkillShop::createProperty(MtPropertyList& s) {
}

MtObject* cTalkStateSkillShop::MyDTI::newInstance() const {
    return nullptr;
}

inline cTalkStateSkillShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateSkillShop::MyDTI cTalkStateSkillShop::DTI("cTalkStateSkillShop", &::cTalkState::DTI, 16ul, 0u, 1u);

inline cTalkStateJobChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateJobChange::MyDTI cTalkStateJobChange::DTI("cTalkStateJobChange", &::cTalkStateSkillShop::DTI, 16ul, 0u, 1u);

inline cTalkStateSkillAbility::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateSkillAbility::MyDTI cTalkStateSkillAbility::DTI("cTalkStateSkillAbility", &::cTalkStateSkillShop::DTI, 16ul, 0u, 1u);

