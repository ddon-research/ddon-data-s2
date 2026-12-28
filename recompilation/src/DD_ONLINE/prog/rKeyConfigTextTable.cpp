// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rKeyConfigTextTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cUIObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nKeyConfigTextTable { bool GroupPredicate(const nKeyConfigTextTable::cKeyText* a, const nKeyConfigTextTable::cKeyText* b, u32 param); }
using u32 = unsigned int;
namespace nKeyConfigTextTable { bool CustomPredicate(const nKeyConfigTextTable::cKeyText* a, const nKeyConfigTextTable::cKeyText* b, u32 param); }

inline nKeyConfigTextTable::cKeyText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nKeyConfigTextTable::cKeyText::MyDTI nKeyConfigTextTable::cKeyText::DTI("cKeyText", &::cUIObject::DTI, 32ul, 0u, 0u);

inline rKeyConfigTextTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rKeyConfigTextTable::MyDTI rKeyConfigTextTable::DTI("rKeyConfigTextTable", &::rTbl2Base::DTI, 160ul, 0u, 0u);

MtObject* nKeyConfigTextTable::cKeyText::MyDTI::newInstance() const {
    return new (16u) ::nKeyConfigTextTable::cKeyText;
}

bool nKeyConfigTextTable::GroupPredicate(const nKeyConfigTextTable::cKeyText* a, const nKeyConfigTextTable::cKeyText* b, u32 param) {
    if (a != nullptr) {
        if (b != nullptr) {
            if (a->mGroupMsgId == b->mGroupMsgId) {
                return a->mSortNo >= b->mSortNo;
            } else {
                return b->mGroupMsgId < a->mGroupMsgId;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

bool nKeyConfigTextTable::CustomPredicate(const nKeyConfigTextTable::cKeyText* a, const nKeyConfigTextTable::cKeyText* b, u32 param) {
    if (a != nullptr) {
        if (b != nullptr) {
            if (a->mCustomSortNo == b->mCustomSortNo) {
                return a->mSortNo >= b->mSortNo;
            } else {
                return b->mCustomSortNo < a->mCustomSortNo;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

MtObject* rKeyConfigTextTable::MyDTI::newInstance() const {
    return new (16u) rKeyConfigTextTable;
}

rKeyConfigTextTable::~rKeyConfigTextTable() {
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

void rKeyConfigTextTable::createSortedArray() {
    mSortedArray.clear(true);
    const u32 n = getDataNum();
    if (n > 0) {
        mSortedArray.reserve(n);
        for (u32 i = 0; i < n; i++) {
            nKeyConfigTextTable::cKeyText* const src = getData(i);
            if (src != nullptr) {
                mSortedArray.add(src);
            }
        }
        mSortedArray.sort(nKeyConfigTextTable::GroupPredicate, 0);
        for (u32 i = 0; i < n; i++) {
            nKeyConfigTextTable::cKeyText* const key_text = mSortedArray[i];
            if (key_text != nullptr) {
                key_text->mSerialNumber = i + 1;
            }
        }
    }
}

void rKeyConfigTextTable::sort(rKeyConfigTextTable::Predicate predicate) {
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
    if (index < mSortedArray.mLength) {
        if (mSortedArray.getBuffer()[static_cast<int>(index)] != nullptr) {
            static_cast<nKeyConfigTextTable::cKeyText*>(mSortedArray.getBuffer()[static_cast<int>(index)])->mCustomSortNo = customSortNo;
        }
    }
}

const MtDTI& rKeyConfigTextTable::getDTI() const {
    return rKeyConfigTextTable::DTI;
}

MT_CTSTR rKeyConfigTextTable::getExt() const {
    return "kctt";
}

u32 rKeyConfigTextTable::getDataVersion() const {
    return 1;
}

const MtDTI& nKeyConfigTextTable::cKeyText::getDTI() const {
    return nKeyConfigTextTable::cKeyText::DTI;
}

template MtTypedArray<nKeyConfigTextTable::cKeyText>::~MtTypedArray();

template nKeyConfigTextTable::cKeyText* rTbl2<nKeyConfigTextTable::cKeyText>::getData(unsigned int);

template bool rTbl2<nKeyConfigTextTable::cKeyText>::load(MtStream&);

template bool rTbl2<nKeyConfigTextTable::cKeyText>::loadCore(MtDataReader&);

template const nKeyConfigTextTable::cKeyText* rTbl2<nKeyConfigTextTable::cKeyText>::getData(unsigned int) const;

template unsigned int rTbl2<nKeyConfigTextTable::cKeyText>::getDataNum() const;

template rTbl2<nKeyConfigTextTable::cKeyText>::~rTbl2();

