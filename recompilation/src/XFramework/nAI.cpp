// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nAI.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nAI::EnumObject::getDTI() const {
    return nAI::EnumObject::DTI;
}

const MT_ENUM* nAI::EnumObject::getTable(s32& count) {
    count = 0;
    return nullptr;
}

MtObject* nAI::EnumObject::MyDTI::newInstance() const {
    return new (16u) ::nAI::EnumObject;
}

const MtDTI& nAI::EnumProp::getDTI() const {
    return nAI::EnumProp::DTI;
}

nAI::EnumProp::~EnumProp() {
}

void nAI::EnumProp::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mEnumName", &mEnumName, 0u, 0u);
}

void nAI::EnumProp::open() {
    struct TABLE {
        MT_CTSTR name;
        s32 value;
    };
    mValue = 0;
    const MtDTI* pdti = MtDTI::from(mEnumName.ptr(), MtDTI::mDTI);
    if (pdti != nullptr) {
        MtObject* pEnum = pdti->newInstance();
        if (pEnum != nullptr) {
            MT_CTSTR n = mName.ptr();
            s32 num = 0;
            TABLE* pTable = (*reinterpret_cast<TABLE* (***)(MtObject*, s32&)>(pEnum))[6](pEnum, num);
            s32 value = 0;
            if (pTable != nullptr) {
                for (s32 i = 0; i < num; i++) {
                    if (strcmp(pTable[i].name, n) == 0) {
                        value = pTable[i].value;
                        break;
                    }
                }
            }
            mValue = value;
            delete pEnum;
        }
    }
}

nAI::EnumProp& nAI::EnumProp::operator=(nAI::EnumProp& p) {
    mValue = p.mValue;
    mName = p.mName.ptr();
    mEnumName = p.mEnumName.ptr();
    return *this;
}

MtObject* nAI::EnumProp::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(::nAI::EnumProp::DTI)->memAlloc(sizeof(::nAI::EnumProp), 16u, ::nAI::EnumProp::DTI.getID())) ::nAI::EnumProp;
}

const MtDTI& nAI::LocalPropertyList::getDTI() const {
    return nAI::LocalPropertyList::DTI;
}

MtObject* nAI::LocalPropertyList::MyDTI::newInstance() const {
    return new (16u) ::nAI::LocalPropertyList;
}

inline nAI::LocalPropertyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nAI::LocalPropertyList::MyDTI nAI::LocalPropertyList::DTI("nAI::LocalPropertyList", &::MtObject::DTI, 24ul, 0u, 0u);

inline nAI::EnumObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nAI::EnumObject::MyDTI nAI::EnumObject::DTI("nAI::EnumObject", &::MtObject::DTI, 8ul, 0u, 0u);

inline nAI::EnumProp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nAI::EnumProp::MyDTI nAI::EnumProp::DTI("nAI::EnumProp", &::MtObject::DTI, 40ul, 0u, 0u);

inline void nAI::LocalPropertyList::destroyPool() {
    // unproven
    if (mPool != nullptr) {
        delete[] mPool;
    }
    mPoolLength = 0;
    mPool = nullptr;
}

