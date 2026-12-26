#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"

// Forward declarations
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class MtObject;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class MtObject
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    MtObject();
    virtual ~MtObject() {}
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void trace();
    static void usage();
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
    virtual bool isEnableInstance() const;  // vtable slot 3
    virtual void createProperty(MtPropertyList&) {}  // vtable slot 4
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    bool isKindOf(const MtDTI& dti) const;
    static MtDTI* getMyDTIPtr();
    MtObject* cast(const MtDTI& target_type);
    const MtObject* cast(const MtDTI& target_type) const;
    template <typename T> void setProp(MT_CTSTR name, const T& val, s32 index);
    template <typename T> T getProp(MT_CTSTR name, s32 index);
public:
    static const u32 INITIAL_ALLOCATOR = 0;
    static MyDTI DTI;
};

inline MtObject::MtObject() {
}

inline MtObject* MtObject::cast(const MtDTI& target_type) {
    if (getDTI() == target_type) {
        return this;
    }
    return nullptr;
}

inline const MtObject* MtObject::cast(const MtDTI& target_type) const {
    if (getDTI() == target_type) {
        return this;
    }
    return nullptr;
}

inline bool MtObject::isKindOf(const MtDTI& dti) const {
    return getDTI() == dti;
}
