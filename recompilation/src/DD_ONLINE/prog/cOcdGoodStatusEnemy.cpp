// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdGoodStatusEnemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cOcdBase.h"
#include "cpErosionEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOcdErosionCancel::getDTI() const {
    return cOcdErosionCancel::DTI;
}

void cOcdErosionCancel::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    if (!mpModel->mIsEnemy) {
        return;
    }
    cpErosionEnemy* t0 = static_cast<uEnemy*>(mpModel)->getErosionEnemy();
    if (t0 == nullptr) {
        return;
    }
    mStatusParam.setActiveTime(t0->getErosionCancelTime());
}

void cOcdErosionCancel::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!mpModel->mIsEnemy) {
        return;
    }
    cpErosionEnemy* t0 = static_cast<uEnemy*>(mpModel)->getErosionEnemy();
    if (t0 == nullptr) {
        return;
    }
    mStatusParam.setActiveTime(t0->getErosionCancelTime());
}

MtObject* cOcdErosionCancel::MyDTI::newInstance() const {
    return new (16u) cOcdErosionCancel;
}

const MtDTI& cOcdPhysMagicChange::getDTI() const {
    return cOcdPhysMagicChange::DTI;
}

void cOcdPhysMagicChange::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdPhysMagicChange::final() {
    this->cOcdBase::final();
}

void cOcdPhysMagicChange::updateEfcHandle() {
    this->cOcdBase::updateEfcHandle();
}

MtObject* cOcdPhysMagicChange::MyDTI::newInstance() const {
    return new (16u) cOcdPhysMagicChange;
}

inline cOcdPhysMagicChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdPhysMagicChange::MyDTI cOcdPhysMagicChange::DTI("cOcdPhysMagicChange", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdErosionCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdErosionCancel::MyDTI cOcdErosionCancel::DTI("cOcdErosionCancel", &::cOcdBase::DTI, 480ul, 0u, 0u);

