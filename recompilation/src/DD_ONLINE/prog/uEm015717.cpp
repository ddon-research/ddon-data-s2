// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm015717.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cEnemyAction.h"
#include "cpActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEm4LegL.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uEm015717::MyDTI::newInstance() const {
    return new (16u) uEm015717;
}

void uEm015717::setupActionList() {
    // workaround
    enum {
        ACT_BANK_PERSONAL = 4,
    };
    // workaround
    extern const cActList Enemy015717ActionList[3];
    uEm4LegL::setupActionList();
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(ACT_BANK_PERSONAL, Enemy015717ActionList, nullptr);
    }
}

MtObject* cEm015717ActAtkDashStart::MyDTI::newInstance() const {
    return new (16u) cEm015717ActAtkDashStart;
}

MtObject* cEm015717ActAtkDashLoop::MyDTI::newInstance() const {
    return new (16u) cEm015717ActAtkDashLoop;
}

MtObject* cEm015717ActAtkDashFinish::MyDTI::newInstance() const {
    return new (16u) cEm015717ActAtkDashFinish;
}

void cEm015717ActAtkDashStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEm015717ActAtkDashStart::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEm015717ActAtkDashStart::final() {
    this->cEmActAttackBase::final();
}

void cEm015717ActAtkDashLoop::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEm015717ActAtkDashLoop::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEm015717ActAtkDashLoop::final() {
    this->cEmActAttackBase::final();
}

void cEm015717ActAtkDashFinish::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEm015717ActAtkDashFinish::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEm015717ActAtkDashFinish::final() {
    this->cEmActAttackBase::final();
}

const MtDTI& uEm015717::getDTI() const {
    return uEm015717::DTI;
}

const MtDTI& cEm015717ActAtkDashStart::getDTI() const {
    return cEm015717ActAtkDashStart::DTI;
}

const MtDTI& cEm015717ActAtkDashLoop::getDTI() const {
    return cEm015717ActAtkDashLoop::DTI;
}

const MtDTI& cEm015717ActAtkDashFinish::getDTI() const {
    return cEm015717ActAtkDashFinish::DTI;
}

inline uEm015717::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015717::MyDTI uEm015717::DTI("uEm015717", &::uEm4LegL::DTI, 23744ul, 0u, 0u);

extern const cActList Enemy015717ActionList[3] = {
    cActList(&cEm015717ActAtkDashStart::DTI, 257, cActParam(296, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEm015717ActAtkDashLoop::DTI, 257, cActParam(297, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 21, 16)),
    cActList(&cEm015717ActAtkDashFinish::DTI, 257, cActParam(299, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
};

inline cEm015717ActAtkDashStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm015717ActAtkDashStart::MyDTI cEm015717ActAtkDashStart::DTI("cEm015717ActAtkDashStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEm015717ActAtkDashLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm015717ActAtkDashLoop::MyDTI cEm015717ActAtkDashLoop::DTI("cEm015717ActAtkDashLoop", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEm015717ActAtkDashFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm015717ActAtkDashFinish::MyDTI cEm015717ActAtkDashFinish::DTI("cEm015717ActAtkDashFinish", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

