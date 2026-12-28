// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rShlParamList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cShlGroupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlGroupParam::MyDTI cShlGroupParam::DTI("cShlGroupParam", &::MtObject::DTI, 104ul, 0u, 0u);

inline rShlParamList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShlParamList::MyDTI rShlParamList::DTI("rShlParamList", &::cResource::DTI, 160ul, 0u, 0u);

MtObject* cShlGroupParam::MyDTI::newInstance() const {
    return new (16u) cShlGroupParam;
}

cShlGroupParam::~cShlGroupParam() {
    mShlList.deleteAll(true);
}

void cShlGroupParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "name", &name, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Num", reinterpret_cast<MT_MFUNC>(&::cShlGroupParam::getParamNum), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "epvPath", &epvPath[0], 32u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "sePath", &sePath[0], 32u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "colPath", &colPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ddoVersion", &ddoVersion, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seOption", &seOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isNoArc", &isNoArc, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlList", static_cast<MtObject*>(&mShlList), 0u, 0u);
}

static auto ddon_emit_0x01ab0d60 __attribute__((used)) = &cShlGroupParam::getParamNum;

const cShlParamBase* cShlGroupParam::getParam(u32 index) const {
    if (index < mShlList.mLength) {
        return static_cast<const cShlParamBase*>(mShlList.mpArray[index]);
    } else {
        return nullptr;
    }
}

MtObject* rShlParamList::MyDTI::newInstance() const {
    return new (16u) rShlParamList;
}

rShlParamList::~rShlParamList() {
    mParamList.deleteAll(true);
}

void rShlParamList::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mParamList", static_cast<MtObject*>(&mParamList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCmnEpvPath", &mCmnEpvPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCmnSePath", &mCmnSePath, 0u, 0u);
}

void rShlParamList::clear() {
}

bool rShlParamList::load(MtStream& in) {
    MtSerializer sz(0x10000);
    if (sz.deserializeBinary(in, DATA_VERSION, this, MtSerializer::MODE_STATE) != nullptr) {
        setupGroup();
        return true;
    }
    return false;
}

bool rShlParamList::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(31), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rShlParamList::DTI));
}

const cShlParamBase* rShlParamList::getParam(u32 group, u32 index) const {
    if (group < mParamList.length()) {
        const cShlGroupParam* t0 = static_cast<const cShlGroupParam*>(mParamList[group]);
        if (index < t0->mShlList.length()) {
            return static_cast<const cShlParamBase*>(t0->mShlList[index]);
        }
    }
    return nullptr;
}

const MtDTI& rShlParamList::getDTI() const {
    return rShlParamList::DTI;
}

MT_CTSTR rShlParamList::getExt() const {
    return "shl";
}

const MtDTI& cShlGroupParam::getDTI() const {
    return cShlGroupParam::DTI;
}

