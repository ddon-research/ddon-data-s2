#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetStorage.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtNetError;
class MtNetStorage;
class MtNetUniqueId;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class uNetStorage;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uNetStorage : public cUnit
{
public:
    enum
    {
        STATE_CLOSED = 0,
        STATE_OPEN = 1,
        STATE_WRITE = 2,
        STATE_READ = 3,
        STATE_ENUM = 4,
        STATE_UNLINK = 5,
        STATE_FATAL = 6,
        STATE_NUM = 7,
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
    uNetStorage();
    virtual ~uNetStorage();
    virtual void move();  // vtable slot 9
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool open(s32 type, s32 access, MT_CTSTR pfilename, MtNetUniqueId* uniq_id);
    void close();
    s32 read(void* pbuf, s32 size);
    s32 write(void* pbuf, s32 size);
    s32 enumerate(MtNetStorage::FileList* file_list);
    s32 unlink();
    void abort();
    const MtNetStorage::Result& getResult() const;
    s32 getState() const;
    bool isOpen() const;
protected:
    virtual void onReadComplete() {}  // vtable slot 24
    virtual void onWriteComplete() {}  // vtable slot 25
    virtual void onEnumerateComplete() {}  // vtable slot 26
    virtual void onUnlinkComplete() {}  // vtable slot 27
    virtual void onFatal(MtNetError* err) {}  // vtable slot 28
private:
    MtNetStorage* mpStorage;  // offset: 0x48
    MtNetStorage::Result mResult;  // offset: 0x50
    s32 mState;  // offset: 0x5c
public:
    static const u32 MAX_STORAGE_PATH = 64;
    static MyDTI DTI;
};

inline void* uNetStorage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uNetStorage::uNetStorage() {
    this->mState = 0;
    this->mpStorage = nullptr;
    this->mResult.mProgress = 0;
    this->mResult.mValue = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uNetStorage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uNetStorage::DTI)->memAlloc(sz, align, ::uNetStorage::DTI.::MtDTI::mID);
}

inline void uNetStorage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uNetStorage::DTI)->memFree(p_addr);
}
