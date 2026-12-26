// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uDDOBaseModel.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "../../XFramework/cUnit.h"
#include "nLayout.h"
#include "../../XFramework/uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uDDOBaseModel::getDTI() const {
    return uDDOBaseModel::DTI;
}

void uDDOBaseModel::setup() {
    this->cUnit::setup();
    mMaxLightNum = getHitLightToModel();
    mComponentMgr.setup();
}

void uDDOBaseModel::move() {
    mComponentMgr.move();
    this->uBaseModel::move();
}

void uDDOBaseModel::sync() {
}

void uDDOBaseModel::moveAfter() {
    mComponentMgr.moveAfter();
    this->uBaseModel::moveAfter();
}

void uDDOBaseModel::draw(cDraw* pDraw) {
    this->uBaseModel::draw(pDraw);
}

void uDDOBaseModel::kill() {
    mComponentMgr.kill();
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uDDOBaseModel::setupComponentPtr() {
}

void uDDOBaseModel::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mComponentMgr", static_cast<MtObject*>(&mComponentMgr), 0u, 0u);
}

u32 uDDOBaseModel::getHitLightToModel() {
    return 4;
}

inline uDDOBaseModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOBaseModel::MyDTI uDDOBaseModel::DTI("uDDOBaseModel", &::uBaseModel::DTI, 4560ul, 0u, 0u);

MtObject* uDDOBaseModel::MyDTI::newInstance() const {
    return new (16u) uDDOBaseModel;
}

