// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sFlag.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sFlag* sFlag::mpInstance;

inline sFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sFlag::MyDTI sFlag::DTI("sFlag", &::cSystem::DTI, 912ul, 0u, 0u);

MtObject* sFlag::MyDTI::newInstance() const {
    return new (16u) sFlag;
}

void* sFlag::operator new(size_t sz, u32 align) {
    return sFlag::getAllocator()->memAlloc(sz, align, sFlag::DTI.getID());
}

sFlag::sFlag() {
    mpInstance = this;
    init();
}

sFlag::~sFlag() {
}

void sFlag::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sFlag::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sFlag::init() {
    reset();
}

void sFlag::reset() {
    memset(static_cast<void*>(&mSystemFlag), 0, 884ul);
}

void sFlag::move() {
    update();
}

void sFlag::clear() {
}

bool sFlag::update() {
    mStatusFlag.clear();
    return true;
}

void sFlag::setFlag(u32 Type, u32 FlagNo, bool Set, bool IsHost, bool IsRecv) {
    switch (Type) {
    case FLAG_TYPE_MAIN_QUEST:
        setFlagNoSync(mMainQuestFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_SET_QUEST:
        setFlagNoSync(mSetQuestFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_GAME_GLOBAL:
        setFlagNoSync(mGameGlobalFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_SYSTEM:
        setFlagNoSync(mSystemFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_SYSTEM_FIX:
        setFlagNoSync(mSystemFixFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_STATUS:
        setFlagNoSync(mStatusFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_LOT:
        break;
    case FLAG_TYPE_SCE_CTRL:
        setFlagNoSync(mSceCtrlFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_DEMO_CTRL:
        setFlagNoSync(mDemoCtrlFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_TUTORIAL_TARGET:
        setFlagNoSync(mTutoTargetFlag, FlagNo, Set);
        break;
    case FLAG_TYPE_DEMO_LAYOUT:
        setFlagNoSync(mDemoLayoutFlag, FlagNo, Set);
        break;
    default:
        break;
    }
}

void sFlag::resetSystemFlagStage() {
    nDDOUtility::cBitSet<32>& t0 = sFlag::getInstance()->mSystemFixFlag;
    t0.off(3);
    t0.off(11);
    t0.off(14);
    t0.off(15);
    t0.off(16);
    t0.off(17);
    t0.off(18);
}

bool sFlag::isHumanEventBusy() const {
    return sFlag::getInstance()->chkFlag_SystemFix(11) || sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6);
}

const MtDTI& sFlag::getDTI() const {
    return sFlag::DTI;
}

