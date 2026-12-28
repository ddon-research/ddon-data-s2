// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdGoodStatus.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cOcdBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cOcdGoodStatusBase::MyDTI::newInstance() const {
    return new (16u) cOcdGoodStatusBase;
}

void cOcdGoodStatusBase::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdGoodStatusBase::final() {
    this->cOcdBase::final();
}

MtObject* cOcdGoodPhysAtk::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPhysAtk;
}

MtObject* cOcdGoodPhysDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPhysDef;
}

MtObject* cOcdGoodMgcAtk::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMgcAtk;
}

MtObject* cOcdGoodMgcDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMgcDef;
}

MtObject* cOcdGoodPower::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPower;
}

MtObject* cOcdGoodEndurance::MyDTI::newInstance() const {
    return new (16u) cOcdGoodEndurance;
}

MtObject* cOcdGoodGuts::MyDTI::newInstance() const {
    return new (16u) cOcdGoodGuts;
}

MtObject* cOcdGoodFireDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodFireDef;
}

MtObject* cOcdGoodIceDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodIceDef;
}

MtObject* cOcdGoodElectricDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodElectricDef;
}

MtObject* cOcdGoodHolyDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodHolyDef;
}

MtObject* cOcdGoodDarkDef::MyDTI::newInstance() const {
    return new (16u) cOcdGoodDarkDef;
}

MtObject* cOcdGoodHitPoint::MyDTI::newInstance() const {
    return new (16u) cOcdGoodHitPoint;
}

MtObject* cOcdGoodStamina::MyDTI::newInstance() const {
    return new (16u) cOcdGoodStamina;
}

MtObject* cOcdGoodExpLuck::MyDTI::newInstance() const {
    return new (16u) cOcdGoodExpLuck;
}

MtObject* cOcdGoodMoneyLuck::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMoneyLuck;
}

const MtDTI& cOcdGoodStatusBase::getDTI() const {
    return cOcdGoodStatusBase::DTI;
}

const MtDTI& cOcdGoodMoneyLuck::getDTI() const {
    return cOcdGoodMoneyLuck::DTI;
}

const MtDTI& cOcdGoodExpLuck::getDTI() const {
    return cOcdGoodExpLuck::DTI;
}

const MtDTI& cOcdGoodStamina::getDTI() const {
    return cOcdGoodStamina::DTI;
}

const MtDTI& cOcdGoodHitPoint::getDTI() const {
    return cOcdGoodHitPoint::DTI;
}

const MtDTI& cOcdGoodDarkDef::getDTI() const {
    return cOcdGoodDarkDef::DTI;
}

const MtDTI& cOcdGoodHolyDef::getDTI() const {
    return cOcdGoodHolyDef::DTI;
}

const MtDTI& cOcdGoodElectricDef::getDTI() const {
    return cOcdGoodElectricDef::DTI;
}

const MtDTI& cOcdGoodIceDef::getDTI() const {
    return cOcdGoodIceDef::DTI;
}

const MtDTI& cOcdGoodFireDef::getDTI() const {
    return cOcdGoodFireDef::DTI;
}

const MtDTI& cOcdGoodGuts::getDTI() const {
    return cOcdGoodGuts::DTI;
}

const MtDTI& cOcdGoodEndurance::getDTI() const {
    return cOcdGoodEndurance::DTI;
}

const MtDTI& cOcdGoodPower::getDTI() const {
    return cOcdGoodPower::DTI;
}

const MtDTI& cOcdGoodMgcDef::getDTI() const {
    return cOcdGoodMgcDef::DTI;
}

const MtDTI& cOcdGoodMgcAtk::getDTI() const {
    return cOcdGoodMgcAtk::DTI;
}

const MtDTI& cOcdGoodPhysDef::getDTI() const {
    return cOcdGoodPhysDef::DTI;
}

const MtDTI& cOcdGoodPhysAtk::getDTI() const {
    return cOcdGoodPhysAtk::DTI;
}

inline cOcdGoodStatusBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodStatusBase::MyDTI cOcdGoodStatusBase::DTI("cOcdGoodStatusBase", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodPhysAtk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPhysAtk::MyDTI cOcdGoodPhysAtk::DTI("cOcdGoodPhysAtk", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodPhysDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPhysDef::MyDTI cOcdGoodPhysDef::DTI("cOcdGoodPhysDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodMgcAtk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMgcAtk::MyDTI cOcdGoodMgcAtk::DTI("cOcdGoodMgcAtk", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodMgcDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMgcDef::MyDTI cOcdGoodMgcDef::DTI("cOcdGoodMgcDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodPower::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPower::MyDTI cOcdGoodPower::DTI("cOcdGoodPower", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodEndurance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodEndurance::MyDTI cOcdGoodEndurance::DTI("cOcdGoodEndurance", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodGuts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodGuts::MyDTI cOcdGoodGuts::DTI("cOcdGoodGuts", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodFireDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodFireDef::MyDTI cOcdGoodFireDef::DTI("cOcdGoodFireDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodIceDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodIceDef::MyDTI cOcdGoodIceDef::DTI("cOcdGoodIceDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodElectricDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodElectricDef::MyDTI cOcdGoodElectricDef::DTI("cOcdGoodElectricDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodHolyDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodHolyDef::MyDTI cOcdGoodHolyDef::DTI("cOcdGoodHolyDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodDarkDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodDarkDef::MyDTI cOcdGoodDarkDef::DTI("cOcdGoodDarkDef", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodHitPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodHitPoint::MyDTI cOcdGoodHitPoint::DTI("cOcdGoodHitPoint", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodStamina::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodStamina::MyDTI cOcdGoodStamina::DTI("cOcdGoodStamina", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodExpLuck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodExpLuck::MyDTI cOcdGoodExpLuck::DTI("cOcdGoodExpLuck", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdGoodMoneyLuck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMoneyLuck::MyDTI cOcdGoodMoneyLuck::DTI("cOcdGoodMoneyLuck", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

