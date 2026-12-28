// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rArchiveImport.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rArchiveImport::cArchiveImport::MyDTI::newInstance() const {
    return new (16u) rArchiveImport::cArchiveImport;
}

rArchiveImport::cArchiveImport::~cArchiveImport() {
}

void rArchiveImport::cArchiveImport::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mALTFileName", &mALTFileName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbFilter", &mbFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALTVersion", &mALTVersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m02_00", &m02_00, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m02_01", &m02_01, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m02_02", &m02_02, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m02_03", &m02_03, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALA", &mALA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALA02_00", &mALA02_00, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALA02_01", &mALA02_01, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALA02_02", &mALA02_02, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mALA02_03", &mALA02_03, 0u, 0u);
}

MtObject* rArchiveImport::MyDTI::newInstance() const {
    return new (16u) rArchiveImport;
}

rArchiveImport::~rArchiveImport() {
    if (mArchiveImport.mAutoDelete) {
        u32 v3_0;
        if (mArchiveImport.mLength != 0) {
            u32 v0_0 = mArchiveImport.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mArchiveImport.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mArchiveImport.mpArray[i0_3];
                    v1_0 = mArchiveImport.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mArchiveImport.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mArchiveImport.mLength = 0;
}

void rArchiveImport::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mArchiveImport", static_cast<MtObject*>(&mArchiveImport), 0u, 0u);
}

MtUI* rArchiveImport::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rArchiveImport::load(MtStream& in) {
    MtSerializer sz(65536);
    if (sz.deserializeBinary(in, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr) {
        mArchiveImport.mAutoDelete = true;
        return true;
    } else {
        return false;
    }
}

bool rArchiveImport::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(nullptr));
}

const MtDTI& rArchiveImport::cArchiveImport::getDTI() const {
    return rArchiveImport::cArchiveImport::DTI;
}

const MtDTI& rArchiveImport::getDTI() const {
    return rArchiveImport::DTI;
}

MT_CTSTR rArchiveImport::getExt() const {
    return "aimp";
}

inline rArchiveImport::cArchiveImport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rArchiveImport::cArchiveImport::MyDTI rArchiveImport::cArchiveImport::DTI("rArchiveImport::cArchiveImport", &::MtObject::DTI, 40ul, 0u, 0u);

inline rArchiveImport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rArchiveImport::MyDTI rArchiveImport::DTI("rArchiveImport", &::cResource::DTI, 144ul, 0u, 0u);

template MtTypedArray<rArchiveImport::cArchiveImport>::~MtTypedArray();

