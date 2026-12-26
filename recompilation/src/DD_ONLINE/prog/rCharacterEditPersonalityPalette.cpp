// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCharacterEditPersonalityPalette.h"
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
extern template __attribute__((noinline)) void rTbl2<cCharacterEditPersonalityPalette>::allocData(unsigned int);
#endif

const MtDTI& cCharacterEditPersonalityPalette::getDTI() const {
    return cCharacterEditPersonalityPalette::DTI;
}

inline cCharacterEditPersonalityPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditPersonalityPalette::MyDTI cCharacterEditPersonalityPalette::DTI("cCharacterEditPersonalityPalette", &::cCharacterEditPaletteBase::DTI, 24ul, 0u, 0u);

MtObject* cCharacterEditPersonalityPalette::MyDTI::newInstance() const {
    return new (16u) cCharacterEditPersonalityPalette;
}

const MtDTI& rCharacterEditPersonalityPalette::getDTI() const {
    return rCharacterEditPersonalityPalette::DTI;
}

bool rCharacterEditPersonalityPalette::loadData(MtDataReader& r, cCharacterEditPersonalityPalette* pData) {
    pData->loadData(r);
    nDDOIO::readData(r, pData->mUID);
    return true;
}

MT_CTSTR rCharacterEditPersonalityPalette::getExt() const {
    return "edt_personality_pal";
}

u32 rCharacterEditPersonalityPalette::getDataVersion() const {
    return 34;
}

__attribute__((weak)) bool rCharacterEditPersonalityPalette::loadCore(MtDataReader& r) {
    DDON_STUB("rCharacterEditPersonalityPalette::loadCore")
    return {};
}

inline rCharacterEditPersonalityPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCharacterEditPersonalityPalette::MyDTI rCharacterEditPersonalityPalette::DTI("rCharacterEditPersonalityPalette", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rCharacterEditPersonalityPalette::MyDTI::newInstance() const {
    return new (16u) rCharacterEditPersonalityPalette;
}

template cCharacterEditPersonalityPalette* rTbl2<cCharacterEditPersonalityPalette>::getData(unsigned int);

template bool rTbl2<cCharacterEditPersonalityPalette>::load(MtStream&);

template bool rTbl2<cCharacterEditPersonalityPalette>::loadCore(MtDataReader&);

template const cCharacterEditPersonalityPalette* rTbl2<cCharacterEditPersonalityPalette>::getData(unsigned int) const;

template unsigned int rTbl2<cCharacterEditPersonalityPalette>::getDataNum() const;

template rTbl2<cCharacterEditPersonalityPalette>::~rTbl2();

template void rTbl2<cCharacterEditPersonalityPalette>::allocData(unsigned int);

