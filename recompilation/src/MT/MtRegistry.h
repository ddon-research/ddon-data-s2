#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtString;

// Declarations
class MtRegistry;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class MtRegistry : public MtObject
{
public:
    enum STORAGE_TYPE
    {
        STORAGE_XMLFILE = 0,
        STORAGE_INIFILE = 1,
        STORAGE_REGISTRY = 2,
    };
    enum ROOT_DIR
    {
        ROOT_CURRENT = 0,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual ~MtRegistry();
    static MtRegistry* getInstance();
    void setStorage(STORAGE_TYPE type, MT_CTSTR path, ROOT_DIR root_dir);
    MT_CTSTR getStoragePath();
    MtString getString(MT_CTSTR group_name, MT_CTSTR name, MT_CTSTR default_value);
    s32 getInt(MT_CTSTR group_name, MT_CTSTR name, s32 default_value);
    bool getBool(MT_CTSTR group_name, MT_CTSTR name, bool default_value);
    f32 getFloat(MT_CTSTR group_name, MT_CTSTR name, f32 default_value);
    void writeString(MT_CTSTR group_name, MT_CTSTR name, MT_CTSTR value);
    void writeInt(MT_CTSTR group_name, MT_CTSTR name, s32 value);
    void writeBool(MT_CTSTR group_name, MT_CTSTR name, bool value);
    void writeFloat(MT_CTSTR group_name, MT_CTSTR name, f32 value);
    bool isExistProfile(MT_CTSTR group_name, MT_CTSTR name);
    void deleteGroup(MT_CTSTR group_name);
    void deleteProfile(MT_CTSTR group_name, MT_CTSTR name);
    void deleteReadonlyProfileAll();
private:
    MtRegistry();
private:
    MT_CHAR mStoragePath[1024];  // offset: 0x8
    STORAGE_TYPE mStorageType;  // offset: 0x408
public:
    static MyDTI DTI;
private:
    static MtRegistry mInstance;
};

inline MtRegistry* MtRegistry::getInstance() {
    // unproven
    return &mInstance;
}
