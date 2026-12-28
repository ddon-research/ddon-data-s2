// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtCollection.h"
#include "MtAllocator.h"
#include "MtCRC.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* MtArray::MyDTI::newInstance() const {
    return new (16u) MtArray;
}

void* MtArray::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(sz, align, MtArray::DTI.mID);
}

void MtArray::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(p_addr);
}

void MtArray::setClass(MtObject* pobj, u32 i) {
    if (i < mLength) {
        mpArray[i] = pobj;
    }
}

MtObject* MtArray::getClass(u32 i) {
    if (i < mLength) {
        return mpArray[i];
    } else {
        return nullptr;
    }
}

void MtArray::setCount(u32 c) {
    if (mAutoDelete) {
        deleteAll(true);
    }
    resize(c);
}

void MtArray::resize(u32 siz) {
    if (mBufsiz < siz) {
        extendBuffer(siz);
    }
    if (mLength < siz) {
        for (u32 i = mLength; i < siz; i++) {
            mpArray[i] = nullptr;
        }
        mLength = siz;
    } else {
        while (siz < mLength) {
            u32 index = mLength - 1;
            if (mAutoDelete) {
                delete mpArray[index];
            }
            u32 length = mLength;
            while (++index < length) {
                mpArray[index - 1] = mpArray[index];
            }
            mLength = length - 1;
        }
    }
}

void MtArray::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAutoDelete", &mAutoDelete, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLength", &mLength, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpArray", reinterpret_cast<MT_MFUNC>(&::MtArray::getClass), reinterpret_cast<MT_MFUNC>(&::MtArray::setClass), 160u, reinterpret_cast<MT_MFUNC>(&::MtArray::length), reinterpret_cast<MT_MFUNC>(&::MtArray::setCount));
}

static auto ddon_emit_0x01b31a50 __attribute__((used)) = &MtArray::length;

void MtArray::sort(bool(*pfunc)(const MtObject*, const MtObject*, u32), const u32 param) {
    s32 n = mLength;
    if (n < 2) {
        return;
    }
    s32 h = n;
    while (h >= 2) {
        h = h / 2;
        for (s32 i = h, j; i < n; i++) {
            MtObject* t = mpArray[i];
            for (j = i; j >= h; j -= h) {
                if (pfunc(t, mpArray[j - h], param)) {
                    break;
                }
                mpArray[j] = mpArray[j - h];
            }
            mpArray[j] = t;
        }
    }
}

void MtArray::sort(MtObject* pFuncOwner, bool(MtObject::*pfunc)(const MtObject*, const MtObject*, u32), const u32 param) {
    s32 n = mLength;
    if (n < 2) {
        return;
    }
    for (s32 h = n / 2; h > 0; h /= 2) {
        for (s32 i = h; i < n; ++i) {
            MtObject* t = mpArray[i];
            s32 j = i;
            for (; j >= h && !(pFuncOwner->*pfunc)(t, mpArray[j - h], param); j -= h) {
                mpArray[j] = mpArray[j - h];
            }
            mpArray[j] = t;
        }
    }
}

s32 MtArray::find(bool(*pfunc)(const MtObject*, u32), const u32 param) {
    const s32 LoopNum = mLength;
    for (s32 i = 0; i < LoopNum; ++i) {
        MtObject* pobj = mpArray[i];
        if (pfunc(pobj, param)) {
            return i;
        }
    }
    return -1;
}

MtObject* MtHeapArray::MyDTI::newInstance() const {
    return new (16u) MtHeapArray;
}

MtObject* MtMap::MyDTI::newInstance() const {
    return new (16u) MtMap;
}

bool MtMap::hash_add(MtObject* pobj, u32 _crc) {
    u32 bucket = _crc & 0xff;
    if (mpHashTable[bucket] == nullptr) {
        Cell* add = static_cast<Cell*>(MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(sizeof(Cell), 16));
        mRefCount++;
        add->mCrc = _crc;
        add->mpObj = pobj;
        add->mpNext = nullptr;
        mpHashTable[bucket] = add;
    } else {
        Cell* at = mpHashTable[bucket];
        while (at->mpNext != nullptr) {
            if (at->mCrc == _crc) {
                return false;
            }
            at = at->mpNext;
        }
        Cell* add = static_cast<Cell*>(MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(sizeof(Cell), 16));
        mRefCount++;
        add->mCrc = _crc;
        add->mpObj = pobj;
        add->mpNext = nullptr;
        at->mpNext = add;
    }
    mList[mListNum] = _crc;
    mListNum++;
    if (mAutoSort) {
        for (u32 i = 0; i < mListNum - 1; i++) {
            for (u32 j = mListNum - 1; j > i; j--) {
                if (mList[j] < mList[j - 1]) {
                    u32 t = mList[j];
                    mList[j] = mList[j - 1];
                    mList[j - 1] = t;
                }
            }
        }
    }
    return true;
}

MtObject* MtMap::pop(MtString _key) {
    u32 crc;
    Cell* v0_1;
    MtObject* v2_1;
    if (_key.value != nullptr) {
        crc = MtCRC::getCRC(_key.ptr(), _key.value->length);
        if (mpHashTable[static_cast<unsigned char>(crc)] == nullptr) {
            v2_1 = nullptr;
            return v2_1;
        } else {
            v0_1 = mpHashTable[static_cast<unsigned char>(crc)];
        }
    } else {
        crc = MtCRC::getCRC(_key.ptr(), 0u);
        if (mpHashTable[static_cast<unsigned char>(crc)] == nullptr) {
            v2_1 = nullptr;
            return v2_1;
        } else {
            v0_1 = mpHashTable[static_cast<unsigned char>(crc)];
        }
    }
    for (;;) {
        if (v0_1->mCrc != crc) {
            if (v0_1->mpNext != nullptr) {
                v0_1 = v0_1->mpNext;
            } else {
                break;
            }
        } else {
            v2_1 = v0_1->mpObj;
            return v2_1;
        }
    }
    v2_1 = nullptr;
    return v2_1;
}

void MtMap::erase(MtString _key) {
    u32 crc = MtCRC::getCRC(_key.ptr(), _key.length());
    hash_del(crc);
}

MtObject* MtMap::at(u32 pos) {
    MtObject* v2_0;
    if (pos >= mListNum) {
        v2_0 = nullptr;
    } else {
        unsigned int v0_0 = mList[pos];
        if (mpHashTable[static_cast<unsigned char>(v0_0)] == nullptr) {
            v2_0 = nullptr;
        } else {
            for (Cell* v0_1 = mpHashTable[static_cast<unsigned char>(v0_0)];;) {
                if (v0_1->mCrc != v0_0) {
                    if (v0_1->mpNext != nullptr) {
                        v0_1 = v0_1->mpNext;
                    } else {
                        break;
                    }
                } else {
                    v2_0 = v0_1->mpObj;
                    return v2_0;
                }
            }
            v2_0 = nullptr;
        }
    }
    return v2_0;
}

void MtMap::del(u32 pos) {
    if (pos < mListNum) {
        hash_del(mList[pos]);
    }
}

MtObject* MtTree::Node::MyDTI::newInstance() const {
    return new (16u) Node(nullptr);
}

MtTree::Node::~Node() {
    if (mFlgAutoDeleteObject) {
        if (mpObject != nullptr) {
            delete mpObject;
            mpObject = nullptr;
        }
    }
    if (mFlgAutoDeleteNext) {
        if (mpNext != nullptr) {
            delete mpNext;
            mpNext = nullptr;
        }
    }
    if (!mFlgAutoDeleteChild) {
        return;
    }
    if (mpChild == nullptr) {
        return;
    }
    delete mpChild;
    mpChild = nullptr;
}

MtUI* MtTree::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void MtTree::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpObject", &mpObject, 4u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpChild", reinterpret_cast<MtObject* *>(&mpChild), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBack", reinterpret_cast<MtObject* *>(&mpBack), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNext", reinterpret_cast<MtObject* *>(&mpNext), 0u, 0u);
}

MtObject* MtTree::MyDTI::newInstance() const {
    return new (16u) MtTree;
}

MtTree::MtTree() {
    mpRoot = nullptr;
    mFlgAutoDelete = true;
}

MtTree::~MtTree() {
    if (!mFlgAutoDelete) {
        return;
    }
    if (mpRoot == nullptr) {
        return;
    }
    delete mpRoot;
    mpRoot = nullptr;
}

MtUI* MtTree::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void MtTree::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpRoot", reinterpret_cast<MtObject* *>(&mpRoot), 0u, 0u);
}

const MtDTI& MtArray::getDTI() const {
    return MtArray::DTI;
}

const MtDTI& MtTree::Node::getDTI() const {
    return MtTree::Node::DTI;
}

const MtDTI& MtTree::getDTI() const {
    return MtTree::DTI;
}

const MtDTI& MtMap::getDTI() const {
    return MtMap::DTI;
}

const MtDTI& MtHeapArray::getDTI() const {
    return MtHeapArray::DTI;
}

void MtArray::insert(MtObject* pobj, u32 index) {
    const u32 t0 = mLength;
    if (index < t0 && mpArray[index] == nullptr) {
        mpArray[index] = pobj;
        return;
    }
    add(nullptr);
    MtObject** t1 = mpArray;
    for (u32 i = t0; i != index; i--) {
        t1[i] = t1[i - 1];
    }
    t1[index] = pobj;
}

static auto ddon_emit_0x01be71c0 __attribute__((used)) = &MtArray::isAutoDelete;

static auto ddon_emit_0x01be71d0 __attribute__((used)) = &MtArray::setAutoDelete;

inline MtArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtArray::MyDTI MtArray::DTI("MtArray", &::MtObject::DTI, 32ul, 0u, 0u);

inline MtHeapArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtHeapArray::MyDTI MtHeapArray::DTI("MtHeapArray", &::MtArray::DTI, 32ul, 0u, 0u);

inline MtMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtMap::MyDTI MtMap::DTI("MtMap", &::MtObject::DTI, 18456ul, 0u, 0u);

inline MtTree::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtTree::Node::MyDTI MtTree::Node::DTI("MtTree::Node", &::MtObject::DTI, 56ul, 0u, 0u);

inline MtTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtTree::MyDTI MtTree::DTI("MtTree", &::MtObject::DTI, 24ul, 0u, 0u);

inline void* MtHeapArray::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::MtHeapArray::DTI.::MtDTI::getID());
}

inline MtTree::Node::Node(MtObject* pRegistObject) {
    mpObject = pRegistObject;
    mpNext = nullptr;
    mpBack = nullptr;
    mpParent = nullptr;
    mpChild = nullptr;
    mFlgAutoDeleteObject = true;
    mFlgAutoDeleteChild = true;
    mFlgAutoDeleteNext = true;
}

inline void* MtTree::Node::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtTree::Node::DTI)->memAlloc(sz, align, ::MtTree::Node::DTI.getID());
}

template <typename Key>
bool MtMap::add(const Key* _key, MtObject* pobj) {
    return hash_add(pobj, MtCRC::getCRC(_key, sizeof(Key), 0xffffffff));
}

template bool MtMap::add<int>(const int*, MtObject*);

template bool MtMap::add<unsigned int>(const unsigned int*, MtObject*);

template <typename Key>
MtObject* MtMap::pop(const Key* _key) {
    u32 crc = MtCRC::getCRC(_key, sizeof(Key), 0xffffffff);
    MtMap::Cell* pcell = hash_get(crc);
    if (pcell == nullptr) {
        return nullptr;
    }
    return pcell->mpObj;
}

template MtObject* MtMap::pop<int>(const int*);

template MtObject* MtMap::pop<unsigned int>(const unsigned int*);

