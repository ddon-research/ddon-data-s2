// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmAct015850.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cEmActAttack.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmAct015850AtkDashEnd::getDTI() const {
    return cEmAct015850AtkDashEnd::DTI;
}

void cEmAct015850AtkDashEnd::move() {
    this->cEmActAtkDashEnd::move();
    if (!mpEnemy->isStatusRage()) {
        mpEnemy->mMotion[0].mSpeed = 1.0f;
    } else {
        mpEnemy->mMotion[0].mSpeed = 1.3f;
    }
}

MtObject* cEmAct015850AtkDashEnd::MyDTI::newInstance() const {
    return new (16u) cEmAct015850AtkDashEnd;
}

const MtDTI& cEmAct015850AtkDashFinish::getDTI() const {
    return cEmAct015850AtkDashFinish::DTI;
}

void cEmAct015850AtkDashFinish::move() {
    this->cEmActAtkDashFinish::move();
    if (!mpEnemy->isStatusRage()) {
        mpEnemy->mMotion[0].mSpeed = 1.0f;
    } else {
        mpEnemy->mMotion[0].mSpeed = 1.3f;
    }
}

MtObject* cEmAct015850AtkDashFinish::MyDTI::newInstance() const {
    return new (16u) cEmAct015850AtkDashFinish;
}

const MtDTI& cEmAct015850AtkDashMove::getDTI() const {
    return cEmAct015850AtkDashMove::DTI;
}

void cEmAct015850AtkDashMove::move() {
    this->cEmActAtkDashMove::move();
    if (!mpEnemy->isStatusRage()) {
        mpEnemy->mMotion[0].mSpeed = 1.0f;
    } else {
        mpEnemy->mMotion[0].mSpeed = 1.3f;
    }
}

MtObject* cEmAct015850AtkDashMove::MyDTI::newInstance() const {
    return new (16u) cEmAct015850AtkDashMove;
}

inline cEmAct015850AtkDashMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015850AtkDashMove::MyDTI cEmAct015850AtkDashMove::DTI("cEmAct015850AtkDashMove", &::cEmActAtkDashMove::DTI, 80ul, 0u, 0u);

inline cEmAct015850AtkDashEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015850AtkDashEnd::MyDTI cEmAct015850AtkDashEnd::DTI("cEmAct015850AtkDashEnd", &::cEmActAtkDashEnd::DTI, 80ul, 0u, 0u);

inline cEmAct015850AtkDashFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015850AtkDashFinish::MyDTI cEmAct015850AtkDashFinish::DTI("cEmAct015850AtkDashFinish", &::cEmActAtkDashFinish::DTI, 80ul, 0u, 0u);

