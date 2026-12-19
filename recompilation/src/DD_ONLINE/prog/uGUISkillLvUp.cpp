// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUISkillLvUp.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/nGUI.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUISkillLvUp::getDTI() const {
    return uGUISkillLvUp::DTI;
}

void* uGUISkillLvUp::operator new(size_t sz, u32 align) {
    return uGUISkillLvUp::getAllocator()->memAlloc(sz, align, uGUISkillLvUp::DTI.getID());
}

uGUISkillLvUp::uGUISkillLvUp() : uGUIBase(0u, false), mLv(0u), mId(0u), mIconId(0u), mType(0u), mJobId(0u), mpInstNull(static_cast<cGUIInstNull*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)), mpObjMsgJobName(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLv(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNullSkillIcon(static_cast<cGUIInstNull*>(nullptr)) {
    // Approximate from the ELF
    mTimer = 0.0f;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUISkillLvUp"), 0u, false);
}

uGUISkillLvUp::~uGUISkillLvUp() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUISkillLvUp::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUISkillLvUp::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SKILL_ANNOUNCE_GUI"), 129u, 1434444217l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUISkillLvUp::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    cGUIInstance* t0 = getInstance(11u, false);
    mpInstNull = static_cast<cGUIInstNull*>(t0);
    setInstNull(static_cast<cGUIInstNull*>(t0), true);
    cGUIInstance* t1 = getInstance(152u, false);
    mpInstAnim = static_cast<cGUIInstAnimation*>(t1);
    mpObjMsgName = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 7u));
    mpObjMsgLv = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnim), 35u));
    mpObjMsgLvUnit = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnim), 34u));
    mpObjMsgJobName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnim), 33u));
    mpInstNullSkillIcon = static_cast<cGUIInstNull*>(getInstance(720u, false));
    cGUIInstance* t2 = getInstance(722u, false);
    mSkill.setup(static_cast<uGUIBase*>(this), t2, getInstance(723u, false), static_cast<cGUIInstance*>(nullptr));
    mSkill.setLevelVisible(false);
    mJob.setup(static_cast<uGUIBase*>(this), getInstance(721u, false));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISkillLvUp::updateMove);
}

void uGUISkillLvUp::kill() {
    this->uGUIBase::kill();
}

void uGUISkillLvUp::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUISkillLvUp::setLvUpInfo(u32 type, u32 job_id, u32 id, u32 icon_id, u32 lv) {
    mType = type;
    mJobId = job_id;
    mId = id;
    mIconId = icon_id;
    mLv = lv;
    if (lv <= 1u) {
        if (type != 7) {
            if (type == 6) {
                mType = 3;
            } else {
                if (type == 5) {
                    mType = 2;
                }
            }
        } else {
            mType = 4;
        }
    }
}

void uGUISkillLvUp::updateMove() {
    // Approximate from the ELF
    const nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow != nullptr) {
        if (pFlow->id == 2) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISkillLvUp::updateExit);
        } else {
            if (pFlow->id == 31) {
                mTimer = mTimer - mDeltaTime;
                if (0.0f >= mTimer) {
                    mTimer = 0.0f;
                    setPlayingFlow(getFlow(32u), true);
                }
            }
        }
    }
    if (mType != 0) {
        mSkill.uGUIBase::cReferenceUIIconSkill::update();
    } else {
        (&mJob)->update();
    }
}

void uGUISkillLvUp::updateExit() {
    end();
}

__attribute__((weak)) void uGUISkillLvUp::evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow) {
    DDON_STUB("uGUISkillLvUp::evChangeFlow")
    /* stub */
}

inline uGUISkillLvUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkillLvUp::MyDTI uGUISkillLvUp::DTI("uGUISkillLvUp", &::uGUIBase::DTI, 2624ul, 0u, 0u);

__attribute__((flatten)) MtObject* uGUISkillLvUp::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUISkillLvUp;
}

