// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sArea.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cArea.h"
#include "cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sArea::getDTI() const {
    return sArea::DTI;
}

sArea::sArea() {
    DDON_STUB("sArea::sArea")
    /* stub */
}

sArea::~sArea() {
    DDON_STUB("sArea::~sArea")
    /* stub */
}

__attribute__((weak)) void sArea::move() {
    DDON_STUB("sArea::move")
    /* stub */
}

__attribute__((weak)) void sArea::reload() {
    DDON_STUB("sArea::reload")
    /* stub */
}

__attribute__((weak)) void sArea::reset() {
    DDON_STUB("sArea::reset")
    /* stub */
}

void sArea::jump(const MtDTI& dti) {
    mpJumpArea = &dti;
}

void sArea::createMenu(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Reload", static_cast<MT_MFUNC>(&::sArea::reload), 10u);
    addMenu(s, &mAreaInfo[0]);
}

__attribute__((weak)) sArea::AreaInfo* sArea::getAreaInfo(const MtDTI& dti) {
    DDON_STUB("sArea::getAreaInfo")
    return nullptr;
}

static auto ddon_emit_0x01b9e7a0 __attribute__((used)) = &sArea::getArea;

static auto ddon_emit_0x01b9e7c0 __attribute__((used)) = &sArea::getAreaNum;

static auto ddon_emit_0x01b9e7b0 __attribute__((used)) = &sArea::setArea;

__attribute__((weak)) void sArea::setAreaNum(u32) {
}

void sArea::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpArea", reinterpret_cast<MT_MFUNC>(&::sArea::getArea), reinterpret_cast<MT_MFUNC>(&::sArea::setArea), 160u, reinterpret_cast<MT_MFUNC>(&::sArea::getAreaNum), reinterpret_cast<MT_MFUNC>(&::sArea::setAreaNum));
    s << MtProperty(static_cast<MtObject*>(this), "mAreaPt", &mAreaPt, 1u, 0u);
}

__attribute__((weak)) void sArea::createAreaInfo(const MtDTI& dti) {
    DDON_STUB("sArea::createAreaInfo")
    /* stub */
}

__attribute__((weak)) void sArea::setupArea(const MtDTI* pdti) {
    DDON_STUB("sArea::setupArea")
    /* stub */
}

__attribute__((weak)) void sArea::addMenu(MtPropertyList& s, sArea::AreaInfo* pinfo) {
    DDON_STUB("sArea::addMenu")
    /* stub */
}

inline sArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArea::MyDTI sArea::DTI("sArea", &::cSystem::DTI, 28776ul, 0u, 0u);

sArea* sArea::mpInstance;

__attribute__((weak)) MtObject* sArea::MyDTI::newInstance() const {
    DDON_STUB("sArea::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sArea::AreaInfo::getDTI() const {
    return sArea::AreaInfo::DTI;
}

inline sArea::AreaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArea::AreaInfo::MyDTI sArea::AreaInfo::DTI("sArea::AreaInfo", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* sArea::AreaInfo::MyDTI::newInstance() const {
    return new (16u) sArea::AreaInfo;
}

