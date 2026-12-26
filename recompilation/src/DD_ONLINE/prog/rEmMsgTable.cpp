// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rEmMsgTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTable.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmMsgTable::getDTI() const {
    return cEmMsgTable::DTI;
}

void cEmMsgTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyID", &mEnemyID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMessageId", &mMessageId, 0u, 0u);
}

MtUI* cEmMsgTable::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline cEmMsgTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmMsgTable::MyDTI cEmMsgTable::DTI("cEmMsgTable", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cEmMsgTable::MyDTI::newInstance() const {
    return new (16u) cEmMsgTable;
}

const MtDTI& rEmMsgTable::getDTI() const {
    return rEmMsgTable::DTI;
}

const MtDTI& rEmMsgTable::getDataDTI() {
    return cEmMsgTable::DTI;
}

MT_CTSTR rEmMsgTable::getExt() const {
    return "emt";
}

u16 rEmMsgTable::getDataVersion() {
    return 0;
}

bool rEmMsgTable::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    return loadData(r);
}

bool rEmMsgTable::loadData(MtDataReader& in) {
    u32 magic = in.readU32();
    u32 version = in.readU16();
    if (magic != mMagic || version != cEmMsgTable::DATA_VERSION) {
        return false;
    }
    u32 dmy = in.readU16();
    u32 Num = in.readU32();
    bool ret = true;
    for (u32 i = 0; i < Num; i++) {
        cEmMsgTable* pObj = new (16u) cEmMsgTable;
        if (pObj != nullptr) {
            ret &= loadData(in, pObj);
            mArray.add(pObj);
        }
    }
    return ret;
}

bool rEmMsgTable::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    (&w)->writeU32(0x4C4254u);
    (&w)->writeU16(static_cast<u16>(0));
    (&w)->writeU16(static_cast<u16>(0));
    (&w)->writeU32(mArray.mLength);
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t4 = mArray.mpArray[i0_3];
            if (t4 == nullptr) {
                v1_0 = v0_0;
            } else {
                (&w)->writeU32(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 8));
                (&w)->writeU32(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 12));
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

inline rEmMsgTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmMsgTable::MyDTI rEmMsgTable::DTI("rEmMsgTable", &::rTable::DTI, 176ul, 0u, 0u);

MtObject* rEmMsgTable::MyDTI::newInstance() const {
    return new (16u) rEmMsgTable;
}

