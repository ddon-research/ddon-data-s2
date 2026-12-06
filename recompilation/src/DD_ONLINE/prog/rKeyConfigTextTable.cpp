// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rKeyConfigTextTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cUIObject.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nKeyConfigTextTable::cKeyText::getDTI() const {
    return nKeyConfigTextTable::cKeyText::DTI;
}

inline nKeyConfigTextTable::cKeyText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nKeyConfigTextTable::cKeyText::MyDTI nKeyConfigTextTable::cKeyText::DTI("cKeyText", &::cUIObject::DTI, 32ul, 0u, 0u);

MtObject* nKeyConfigTextTable::cKeyText::MyDTI::newInstance() const {
    return new (16u) ::nKeyConfigTextTable::cKeyText;
}

const MtDTI& rKeyConfigTextTable::getDTI() const {
    return rKeyConfigTextTable::DTI;
}

rKeyConfigTextTable::~rKeyConfigTextTable() {
    // Approximate from the ELF
}

MT_CTSTR rKeyConfigTextTable::getExt() const {
    return "kctt";
}

u32 rKeyConfigTextTable::getDataVersion() const {
    return 1;
}

bool rKeyConfigTextTable::loadData(MtDataReader& r, nKeyConfigTextTable::cKeyText* data) {
    if (data != nullptr) {
        data->mKeyCustom = r.readU32();
        data->mDetailMsgId = r.readU32();
        data->mSortNo = r.readU32();
        data->mGroupMsgId = r.readU32();
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void rKeyConfigTextTable::createSortedArray() {
    DDON_STUB("rKeyConfigTextTable::createSortedArray")
    /* stub */
}

__attribute__((weak)) void rKeyConfigTextTable::sort(rKeyConfigTextTable::Predicate predicate) {
    if (predicate != nullptr) {
        mSortedArray.MtArray::sort(reinterpret_cast<bool(*)(const MtObject*, const MtObject*, u32)>(predicate), 0);
    }
}

const nKeyConfigTextTable::cKeyText* rKeyConfigTextTable::getSortedData(u32 index) const {
    if (index < mSortedArray.mLength) {
        return static_cast<const nKeyConfigTextTable::cKeyText*>(mSortedArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

void rKeyConfigTextTable::setCustomSortNo(u32 index, u32 customSortNo) {
    // Approximate from the ELF
    if (index < mSortedArray.mLength) {
        if (mSortedArray.getBuffer()[static_cast<int>(index)] != nullptr) {
            static_cast<nKeyConfigTextTable::cKeyText*>(mSortedArray.getBuffer()[static_cast<int>(index)])->mCustomSortNo = customSortNo;
        }
    }
}

inline rKeyConfigTextTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rKeyConfigTextTable::MyDTI rKeyConfigTextTable::DTI("rKeyConfigTextTable", &::rTbl2Base::DTI, 160ul, 0u, 0u);

MtObject* rKeyConfigTextTable::MyDTI::newInstance() const {
    return new (16u) rKeyConfigTextTable;
}

template MtTypedArray<nKeyConfigTextTable::cKeyText>::~MtTypedArray();

template nKeyConfigTextTable::cKeyText* rTbl2<nKeyConfigTextTable::cKeyText>::getData(unsigned int);

template bool rTbl2<nKeyConfigTextTable::cKeyText>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<nKeyConfigTextTable::cKeyText>::loadCore(MtDataReader&);

template const nKeyConfigTextTable::cKeyText* rTbl2<nKeyConfigTextTable::cKeyText>::getData(unsigned int) const;

template unsigned int rTbl2<nKeyConfigTextTable::cKeyText>::getDataNum() const;

// Approximate from the ELF
template rTbl2<nKeyConfigTextTable::cKeyText>::~rTbl2();

