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

const MtDTI& MtArray::getDTI() const {
    return MtArray::DTI;
}

void* MtArray::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(sz, align, MtArray::DTI.mID);
}

__attribute__((weak)) void MtArray::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(p_addr);
}

void MtArray::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAutoDelete", &mAutoDelete, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLength", &mLength, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpArray", reinterpret_cast<MT_MFUNC>(&::MtArray::getClass), reinterpret_cast<MT_MFUNC>(&::MtArray::setClass), 160u, reinterpret_cast<MT_MFUNC>(&::MtArray::length), reinterpret_cast<MT_MFUNC>(&::MtArray::setCount));
}

__attribute__((noinline)) MtArray::~MtArray() {
    // Approximate from the ELF
    if (mAutoDelete) {
        if (mLength != 0) {
            u32 v0_0 = mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mpArray[i0_3];
                    v1_0 = mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mpArray));
        }
        mpArray = nullptr;
        mLength = 0;
        mBufsiz = 0;
    } else {
        if (mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mpArray));
        }
    }
    mpArray = nullptr;
    mLength = 0;
    mBufsiz = 0;
}

static auto ddon_emit_0x01be71d0 __attribute__((used)) = &MtArray::setAutoDelete;

static auto ddon_emit_0x01be71c0 __attribute__((used)) = &MtArray::isAutoDelete;

__attribute__((weak)) void MtArray::resize(u32 siz) {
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

__attribute__((weak)) void MtArray::insert(MtObject* pobj, u32 index) {
    DDON_STUB("MtArray::insert")
    /* stub */
}

static auto ddon_emit_0x01b31a50 __attribute__((used)) = &MtArray::length;

__attribute__((weak)) void MtArray::sort(bool(*pfunc)(const MtObject*, const MtObject*, u32), const u32 param) {
    DDON_STUB("MtArray::sort")
    /* stub */
}

__attribute__((weak)) void MtArray::sort(MtObject* pFuncOwner, bool(MtObject::*pfunc)(const MtObject*, const MtObject*, u32), const u32 param) {
    DDON_STUB("MtArray::sort")
    /* stub */
}

__attribute__((weak)) s32 MtArray::find(bool(*pfunc)(const MtObject*, u32), const u32 param) {
    DDON_STUB("MtArray::find")
    return {};
}

__attribute__((weak)) void MtArray::setCount(u32 c) {
    if (mAutoDelete) {
        deleteAll(true);
    }
    resize(c);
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

inline MtArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtArray::MyDTI MtArray::DTI("MtArray", &::MtObject::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* MtArray::MyDTI::newInstance() const {
    return new (16u) MtArray;
}

const MtDTI& MtMap::getDTI() const {
    return MtMap::DTI;
}

inline MtMap::MtMap() {
    memset(static_cast<void*>(&mpHashTable[0]), 0, 18441ul);
}

MtMap::~MtMap() {
    // Approximate from the ELF
    unsigned int i0_8 = 0;
    Cell* v1_3;
    for (;;) {
        if (mpHashTable[i0_8] != nullptr) {
            v1_3 = mpHashTable[i0_8];
            for (;;) {
                Cell* t0 = v1_3->mpNext;
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v1_3));
                mRefCount = mRefCount - 1u;
                if (t0 != nullptr) {
                    v1_3 = t0;
                } else {
                    break;
                }
            }
        }
        mpHashTable[i0_8] = nullptr;
        if ((i0_8 + 1u) != 256) {
            i0_8 = i0_8 + 1u;
        } else {
            break;
        }
    }
    memset(static_cast<void*>(&mList[0]), 0, 16388ul);
}

__attribute__((weak)) MtObject* MtMap::pop(MtString _key) {
    DDON_STUB("MtMap::pop")
    return nullptr;
}

__attribute__((weak)) void MtMap::erase(MtString _key) {
    DDON_STUB("MtMap::erase")
    /* stub */
}

MtObject* MtMap::at(u32 pos) {
    // Approximate from the ELF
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

__attribute__((weak)) void MtMap::del(u32 pos) {
    DDON_STUB("MtMap::del")
    /* stub */
}

__attribute__((weak)) bool MtMap::hash_add(MtObject* pobj, u32 _crc) {
    DDON_STUB("MtMap::hash_add")
    return {};
}

inline MtMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtMap::MyDTI MtMap::DTI("MtMap", &::MtObject::DTI, 18456ul, 0u, 0u);

MtObject* MtMap::MyDTI::newInstance() const {
    return new (16u) MtMap;
}

const MtDTI& MtTree::getDTI() const {
    return MtTree::DTI;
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

inline MtTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtTree::MyDTI MtTree::DTI("MtTree", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* MtTree::MyDTI::newInstance() const {
    return new (16u) MtTree;
}

const MtDTI& MtTree::Node::getDTI() const {
    return MtTree::Node::DTI;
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

inline MtTree::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtTree::Node::MyDTI MtTree::Node::DTI("MtTree::Node", &::MtObject::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* MtTree::Node::MyDTI::newInstance() const {
    DDON_STUB("MtTree::Node::MyDTI::newInstance")
    return nullptr;
}

