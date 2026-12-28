// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rTbl2ClanEmblemTextureId.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTbl2ClanEmblemTextureId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTbl2ClanEmblemTextureId::MyDTI cTbl2ClanEmblemTextureId::DTI("cTbl2ClanEmblemTextureId", &::MtObject::DTI, 24ul, 0u, 0u);

inline rTbl2ClanEmblemTextureId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTbl2ClanEmblemTextureId::MyDTI rTbl2ClanEmblemTextureId::DTI("rTbl2ClanEmblemTextureId", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cTbl2ClanEmblemTextureId::MyDTI::newInstance() const {
    return new (16u) cTbl2ClanEmblemTextureId;
}

void cTbl2ClanEmblemTextureId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
}

bool rTbl2ClanEmblemTextureId::loadData(MtDataReader& in, cTbl2ClanEmblemTextureId* pData) {
    pData->mId = in.readU32();
    MT_CHAR str[64] = {0};
    in.readString(str, 63);
    pData->mName = str;
    return true;
}

MtObject* rTbl2ClanEmblemTextureId::MyDTI::newInstance() const {
    return new (16u) rTbl2ClanEmblemTextureId;
}

const MtDTI& cTbl2ClanEmblemTextureId::getDTI() const {
    return cTbl2ClanEmblemTextureId::DTI;
}

const MtDTI& rTbl2ClanEmblemTextureId::getDTI() const {
    return rTbl2ClanEmblemTextureId::DTI;
}

MT_CTSTR rTbl2ClanEmblemTextureId::getExt() const {
    return "ceti_tbl";
}

u32 rTbl2ClanEmblemTextureId::getDataVersion() const {
    return 256;
}

template cTbl2ClanEmblemTextureId* rTbl2<cTbl2ClanEmblemTextureId>::getData(unsigned int);

template bool rTbl2<cTbl2ClanEmblemTextureId>::load(MtStream&);

template bool rTbl2<cTbl2ClanEmblemTextureId>::loadCore(MtDataReader&);

template const cTbl2ClanEmblemTextureId* rTbl2<cTbl2ClanEmblemTextureId>::getData(unsigned int) const;

template unsigned int rTbl2<cTbl2ClanEmblemTextureId>::getDataNum() const;

template rTbl2<cTbl2ClanEmblemTextureId>::~rTbl2();

