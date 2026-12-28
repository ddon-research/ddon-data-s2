// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rEmCategory.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cEmCategory::cEmCategory() {
    memset(static_cast<void*>(&mCategory), 0, 390ul);
}

inline cEmCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmCategory::MyDTI cEmCategory::DTI("cEmCategory", &::MtObject::DTI, 400ul, 0u, 0u);

inline rEmCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmCategory::MyDTI rEmCategory::DTI("rEmCategory", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cEmCategory::MyDTI::newInstance() const {
    return new (16u) cEmCategory;
}

MtObject* rEmCategory::MyDTI::newInstance() const {
    return new (16u) rEmCategory;
}

bool rEmCategory::loadData(MtDataReader& r, cEmCategory* pData) {
    u32 t0 = r.readU32();
    pData->mCategory = t0;
    unsigned int i0_3 = 12;
    unsigned long v1_0;
    for (;;) {
        u32 t1 = r.mSeekPt;
        u32 t2 = r.mBufsiz;
        if (t1 >= t2) {
            if (r.refill()) {
                u32 t4 = r.mSeekPt;
                u8* t5 = r.mBuffer;
                u8 t6 = t5[r.mSeekPt];
                r.mSeekPt = t4 + 1u;
                v1_0 = static_cast<unsigned long>((t4 + 1u) & 0xFFFFFF00u) | static_cast<unsigned long>(t6 != 0);
            } else {
                v1_0 = 0;
            }
        } else {
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t1 + 1u;
            v1_0 = static_cast<unsigned long>((t1 + 1u) & 0xFFFFFF00u) | static_cast<unsigned long>(t6 != 0);
        }
        *(reinterpret_cast<char*>(pData) + i0_3) = static_cast<char>(static_cast<unsigned char>(v1_0));
        if ((i0_3 + 1u) != 398) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
    return true;
}

const MtDTI& rEmCategory::getDTI() const {
    return rEmCategory::DTI;
}

MT_CTSTR rEmCategory::getExt() const {
    return "ecg";
}

u32 rEmCategory::getDataVersion() const {
    return 10;
}

const MtDTI& cEmCategory::getDTI() const {
    return cEmCategory::DTI;
}

template cEmCategory* rTbl2<cEmCategory>::getData(unsigned int);

template bool rTbl2<cEmCategory>::load(MtStream&);

template bool rTbl2<cEmCategory>::loadCore(MtDataReader&);

template const cEmCategory* rTbl2<cEmCategory>::getData(unsigned int) const;

template unsigned int rTbl2<cEmCategory>::getDataNum() const;

template rTbl2<cEmCategory>::~rTbl2();

