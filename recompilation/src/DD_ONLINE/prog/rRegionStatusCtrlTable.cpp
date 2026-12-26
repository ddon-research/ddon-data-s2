// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rRegionStatusCtrlTable.h"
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

const MtDTI& cRegionStatusCtrlTable::getDTI() const {
    return cRegionStatusCtrlTable::DTI;
}

void cRegionStatusCtrlTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRegionStatusKeyNo", &mRegionStatusKeyNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "RegionStatusActive", reinterpret_cast<MT_MFUNC>(&::cRegionStatusCtrlTable::isRegionStatusActive), reinterpret_cast<MT_MFUNC>(&::cRegionStatusCtrlTable::setRegionStatusActive), 160u, reinterpret_cast<MT_MFUNC>(&::cRegionStatusCtrlTable::getRegionStatusNum), reinterpret_cast<MT_MFUNC>(&::cRegionStatusCtrlTable::setRegionStatusNum));
}

bool cRegionStatusCtrlTable::isRegionStatusActive(u32 no) const {
    return ((mRegionStatusActive[no >> 5] >> (no & 31u)) & 1u) != 0;
}

void cRegionStatusCtrlTable::setRegionStatusActive(bool active, u32 no) {
    mRegionStatusActive[no >> 5] = static_cast<unsigned int>(static_cast<unsigned long>(mRegionStatusActive[no >> 5] & (static_cast<unsigned int>(1ul << (no & 31u)) ^ 0xFFFFFFFFu)) | (static_cast<unsigned long>(active) << static_cast<unsigned long>(no & 31u)));
}

static auto ddon_emit_0x01aaf2e0 __attribute__((used)) = &cRegionStatusCtrlTable::getRegionStatusNum;

void cRegionStatusCtrlTable::setRegionStatusNum(u32) {
}

inline cRegionStatusCtrlTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRegionStatusCtrlTable::MyDTI cRegionStatusCtrlTable::DTI("cRegionStatusCtrlTable", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cRegionStatusCtrlTable::MyDTI::newInstance() const {
    return new (16u) cRegionStatusCtrlTable;
}

const MtDTI& rRegionStatusCtrlTable::getDTI() const {
    return rRegionStatusCtrlTable::DTI;
}

const MtDTI& rRegionStatusCtrlTable::getDataDTI() {
    return cRegionStatusCtrlTable::DTI;
}

MT_CTSTR rRegionStatusCtrlTable::getExt() const {
    return "rsc";
}

u16 rRegionStatusCtrlTable::getDataVersion() {
    return 256;
}

bool rRegionStatusCtrlTable::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    return loadData(r);
}

bool rRegionStatusCtrlTable::loadData(MtDataReader& in) {
    u32 magic = in.readU32();
    u32 version = in.readU16();
    if (magic != mMagic || version != cRegionStatusCtrlTable::DATA_VERSION) {
        return false;
    }
    u32 dmy = in.readU16();
    u32 Num = in.readU32();
    bool ret = true;
    for (u32 i = 0; i < Num; i++) {
        cRegionStatusCtrlTable* pObj = new (16u) cRegionStatusCtrlTable;
        if (pObj != nullptr) {
            ret &= loadData(in, pObj);
            mArray.add(pObj);
        }
    }
    return ret;
}

bool rRegionStatusCtrlTable::save(MtStream& out) {
    // Approximate from the ELF
    MtDataWriter w(out, 4096u, 4096u);
    (&w)->writeU32(0x4C4254u);
    (&w)->writeU16(static_cast<u16>(256));
    (&w)->writeU16(static_cast<u16>(0));
    (&w)->writeU32(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 152));
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 152)) != 0) {
        unsigned int v0_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 152);
        unsigned int i0_9 = 0;
        unsigned int i1_10;
        unsigned int v3_0;
        for (;;) {
            unsigned long v1_3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 168)) + (static_cast<unsigned long>(i0_9) * 8)) + 0);
            if (v1_3 == 0) {
                v3_0 = v0_0;
            } else {
                (&w)->writeS32(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_3) + 8)));
                i1_10 = 0;
                for (;;) {
                    (&w)->writeU32(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_3 + static_cast<unsigned long>(i1_10 * 4u)) + 12));
                    if ((i1_10 + 1u) != 16) {
                        i1_10 = i1_10 + 1u;
                    } else {
                        break;
                    }
                }
                v3_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 152);
            }
            if ((i0_9 + 1u) < v3_0) {
                v0_0 = v3_0;
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

inline rRegionStatusCtrlTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRegionStatusCtrlTable::MyDTI rRegionStatusCtrlTable::DTI("rRegionStatusCtrlTable", &::rTable::DTI, 176ul, 0u, 0u);

MtObject* rRegionStatusCtrlTable::MyDTI::newInstance() const {
    return new (16u) rRegionStatusCtrlTable;
}

