// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCharacterEditPresetPalette.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cCharacterEditPaletteBase.h"
#include "cResPath.h"
#include "../../generated/shared/nDDOIO.h"
#include "rFacialEditJointPreset.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cCharacterEditPresetPalette>::allocData(unsigned int);
#endif

const MtDTI& cCharacterEditPresetPalette::getDTI() const {
    return cCharacterEditPresetPalette::DTI;
}

inline cCharacterEditPresetPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditPresetPalette::MyDTI cCharacterEditPresetPalette::DTI("cCharacterEditPresetPalette", &::cCharacterEditPaletteBase::DTI, 32ul, 0u, 0u);

MtObject* cCharacterEditPresetPalette::MyDTI::newInstance() const {
    return new (16u) cCharacterEditPresetPalette;
}

const MtDTI& rCharacterEditPresetPalette::getDTI() const {
    return rCharacterEditPresetPalette::DTI;
}

rCharacterEditPresetPalette::~rCharacterEditPresetPalette() {
    // Approximate from the ELF
}

bool rCharacterEditPresetPalette::loadData(MtDataReader& r, cCharacterEditPresetPalette* pData) {
    pData->loadData(r);
    nDDOIO::readData(r, pData->mUID);
    nDDOIO::readData(r, pData->mPath);
    return true;
}

MT_CTSTR rCharacterEditPresetPalette::getExt() const {
    return "edt_pset_pal";
}

u32 rCharacterEditPresetPalette::getDataVersion() const {
    return 34;
}

__attribute__((weak)) bool rCharacterEditPresetPalette::loadCore(MtDataReader& r) {
    u32 t1;
    this->::rTbl2Base::readDataValue(r, t1);
    u32 t4 = t1;
    if (this->mpData != nullptr) {
        delete[] this->mpData;
        this->mpData = nullptr;
    }
    this->mDataNum = 0;
    if (t4 != 0) {
        this->mpData = new (16u) cCharacterEditPresetPalette[t4];
        this->mDataNum = t4;
    }
    if (t1 != 0) {
        u32 t2 = 0;
        cCharacterEditPresetPalette* t3 = this->mpData;
        do {
            if (!this->loadData(r, &t3[t2])) {
                return false;
            }
            t2 += 1u;
        } while (t2 < t1);
    }
    return true;
}

inline rCharacterEditPresetPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCharacterEditPresetPalette::MyDTI rCharacterEditPresetPalette::DTI("rCharacterEditPresetPalette", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rCharacterEditPresetPalette::MyDTI::newInstance() const {
    return new (16u) rCharacterEditPresetPalette;
}

template cCharacterEditPresetPalette* rTbl2<cCharacterEditPresetPalette>::getData(unsigned int);

template bool rTbl2<cCharacterEditPresetPalette>::load(MtStream&);

template bool rTbl2<cCharacterEditPresetPalette>::loadCore(MtDataReader&);

template const cCharacterEditPresetPalette* rTbl2<cCharacterEditPresetPalette>::getData(unsigned int) const;

template unsigned int rTbl2<cCharacterEditPresetPalette>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cCharacterEditPresetPalette>::~rTbl2();

