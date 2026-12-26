// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rEmblemColorTable.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmblemColorTable::getDTI() const {
    return cEmblemColorTable::DTI;
}

inline cEmblemColorTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmblemColorTable::MyDTI cEmblemColorTable::DTI("cEmblemColorTable", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cEmblemColorTable::MyDTI::newInstance() const {
    return new (16u) cEmblemColorTable;
}

const MtDTI& rEmblemColorTable::getDTI() const {
    return rEmblemColorTable::DTI;
}

bool rEmblemColorTable::loadData(MtDataReader& r, cEmblemColorTable* pData) {
    s32 rr = r.readS32();
    s32 gg = r.readS32();
    s32 bb = r.readS32();
    s32 aa = r.readS32();
    pData->mColor.rgba = static_cast<u32>(((static_cast<s32>(static_cast<unsigned int>(aa) * 0x1000000) | (static_cast<s32>(static_cast<unsigned int>(bb) * 0x10000) & 0xFF0000)) | static_cast<unsigned char>(rr)) | static_cast<unsigned short>(gg * 256));
    return true;
}

MT_CTSTR rEmblemColorTable::getExt() const {
    return "ect";
}

u32 rEmblemColorTable::getDataVersion() const {
    return 3;
}

inline rEmblemColorTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmblemColorTable::MyDTI rEmblemColorTable::DTI("rEmblemColorTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rEmblemColorTable::MyDTI::newInstance() const {
    return new (16u) rEmblemColorTable;
}

template cEmblemColorTable* rTbl2<cEmblemColorTable>::getData(unsigned int);

template bool rTbl2<cEmblemColorTable>::load(MtStream&);

template bool rTbl2<cEmblemColorTable>::loadCore(MtDataReader&);

template const cEmblemColorTable* rTbl2<cEmblemColorTable>::getData(unsigned int) const;

template unsigned int rTbl2<cEmblemColorTable>::getDataNum() const;

template rTbl2<cEmblemColorTable>::~rTbl2();

