// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCharacterEditTalkLvPalette.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cCharacterEditPaletteBase.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cCharacterEditTalkLvPalette>::allocData(unsigned int);
#endif

inline cCharacterEditTalkLvPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditTalkLvPalette::MyDTI cCharacterEditTalkLvPalette::DTI("cCharacterEditTalkLvPalette", &::cCharacterEditPaletteBase::DTI, 24ul, 0u, 0u);

inline rCharacterEditTalkLvPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCharacterEditTalkLvPalette::MyDTI rCharacterEditTalkLvPalette::DTI("rCharacterEditTalkLvPalette", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cCharacterEditTalkLvPalette::MyDTI::newInstance() const {
    return new (16u) cCharacterEditTalkLvPalette;
}

MtObject* rCharacterEditTalkLvPalette::MyDTI::newInstance() const {
    return new (16u) rCharacterEditTalkLvPalette;
}

bool rCharacterEditTalkLvPalette::loadData(MtDataReader& r, cCharacterEditTalkLvPalette* pData) {
    pData->loadData(r);
    nDDOIO::readData(r, pData->mUID);
    return true;
}

bool rCharacterEditTalkLvPalette::loadCore(MtDataReader& r) {
    u32 dat_num;
    readDataValue(r, dat_num);
    u32 num = dat_num;
    deleteData();
    if (num != 0) {
        mpData = new (16u) cCharacterEditTalkLvPalette[num];
        mDataNum = num;
    }
    cCharacterEditTalkLvPalette* p_dat = mpData;
    for (u32 i = 0; i < dat_num; i++) {
        if (!loadData(r, &p_dat[i])) {
            return false;
        }
    }
    return true;
}

const MtDTI& rCharacterEditTalkLvPalette::getDTI() const {
    return rCharacterEditTalkLvPalette::DTI;
}

MT_CTSTR rCharacterEditTalkLvPalette::getExt() const {
    return "edt_talk_pal";
}

u32 rCharacterEditTalkLvPalette::getDataVersion() const {
    return 34;
}

const MtDTI& cCharacterEditTalkLvPalette::getDTI() const {
    return cCharacterEditTalkLvPalette::DTI;
}

template cCharacterEditTalkLvPalette* rTbl2<cCharacterEditTalkLvPalette>::getData(unsigned int);

template bool rTbl2<cCharacterEditTalkLvPalette>::load(MtStream&);

template bool rTbl2<cCharacterEditTalkLvPalette>::loadCore(MtDataReader&);

template const cCharacterEditTalkLvPalette* rTbl2<cCharacterEditTalkLvPalette>::getData(unsigned int) const;

template unsigned int rTbl2<cCharacterEditTalkLvPalette>::getDataNum() const;

template rTbl2<cCharacterEditTalkLvPalette>::~rTbl2();

template void rTbl2<cCharacterEditTalkLvPalette>::allocData(unsigned int);

