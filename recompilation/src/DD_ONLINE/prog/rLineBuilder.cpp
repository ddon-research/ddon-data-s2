// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rLineBuilder.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rLineBuilder::getDTI() const {
    return rLineBuilder::DTI;
}

rLineBuilder::~rLineBuilder() {
    if (mMergedMoveLine.mLength != 0) {
        u32 v0_0 = mMergedMoveLine.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMergedMoveLine.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMergedMoveLine.mpArray[i0_3];
                v1_0 = mMergedMoveLine.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMergedMoveLine.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMergedMoveLine.mpArray));
    }
    mMergedMoveLine.mpArray = nullptr;
    mMergedMoveLine.mBufsiz = 0;
    mMergedMoveLine.mLength = 0;
}

void rLineBuilder::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMergedMoveLine", static_cast<MtObject*>(&mMergedMoveLine), 0u, 0u);
}

MtUI* rLineBuilder::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rLineBuilder::clear() {
    if (mMergedMoveLine.mLength != 0) {
        u32 v0_0 = mMergedMoveLine.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMergedMoveLine.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMergedMoveLine.mpArray[i0_3];
                v1_0 = mMergedMoveLine.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMergedMoveLine.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMergedMoveLine.mpArray));
    }
    mMergedMoveLine.mpArray = nullptr;
    mMergedMoveLine.mBufsiz = 0;
    mMergedMoveLine.mLength = 0;
}

bool rLineBuilder::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

bool rLineBuilder::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rLineBuilder::DTI));
}

MT_CTSTR rLineBuilder::getExt() const {
    return "mlb";
}

inline rLineBuilder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLineBuilder::MyDTI rLineBuilder::DTI("rLineBuilder", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rLineBuilder::MyDTI::newInstance() const {
    return new (16u) rLineBuilder;
}

const MtDTI& rLineBuilder::MergedMoveLine::getDTI() const {
    return rLineBuilder::MergedMoveLine::DTI;
}

void rLineBuilder::MergedMoveLine::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBasis", &mBasis, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChain", static_cast<MtObject*>(&mChain), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEntries", reinterpret_cast<MT_MFUNC>(&::rLineBuilder::MergedMoveLine::getNumEntries), reinterpret_cast<MT_MFUNC>(&::rLineBuilder::MergedMoveLine::setU32Dummy), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* rLineBuilder::MergedMoveLine::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01a9b6f0 __attribute__((used)) = &rLineBuilder::MergedMoveLine::getNumEntries;

void rLineBuilder::MergedMoveLine::setU32Dummy(u32) {
}

inline rLineBuilder::MergedMoveLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLineBuilder::MergedMoveLine::MyDTI rLineBuilder::MergedMoveLine::DTI("rLineBuilder::MergedMoveLine", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* rLineBuilder::MergedMoveLine::MyDTI::newInstance() const {
    return new (16u) rLineBuilder::MergedMoveLine;
}

const MtDTI& rLineBuilder::MergedMoveLine::ChainLine::getDTI() const {
    return rLineBuilder::MergedMoveLine::ChainLine::DTI;
}

void rLineBuilder::MergedMoveLine::ChainLine::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLine", &mLine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mDTI", reinterpret_cast<MT_MFUNC>(&::rLineBuilder::MergedMoveLine::ChainLine::getBaseDTIId), reinterpret_cast<MT_MFUNC>(&::rLineBuilder::MergedMoveLine::ChainLine::setBaseDTIId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* rLineBuilder::MergedMoveLine::ChainLine::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rLineBuilder::MergedMoveLine::ChainLine::setBaseDTIId(u32 id) {
    const MtDTI* p = MtDTI::from(id);
    if (p == nullptr) {
        return;
    }
    mpDTI = p;
}

__attribute__((weak)) u32 rLineBuilder::MergedMoveLine::ChainLine::getBaseDTIId() const {
    DDON_STUB("rLineBuilder::MergedMoveLine::ChainLine::getBaseDTIId")
    return {};
}

inline rLineBuilder::MergedMoveLine::ChainLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLineBuilder::MergedMoveLine::ChainLine::MyDTI rLineBuilder::MergedMoveLine::ChainLine::DTI("rLineBuilder::MergedMoveLine::ChainLine", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* rLineBuilder::MergedMoveLine::ChainLine::MyDTI::newInstance() const {
    return new (16u) rLineBuilder::MergedMoveLine::ChainLine;
}

template MtTypedArray<rLineBuilder::MergedMoveLine::ChainLine>::~MtTypedArray();

template MtTypedArray<rLineBuilder::MergedMoveLine>::~MtTypedArray();

