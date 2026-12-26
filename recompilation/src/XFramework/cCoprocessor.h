#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class CoprocessorObject;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CoprocessorObject : public MtObject
{
public:
    enum eBufferAttribute
    {
        BA_READ_ONLY = 0,
        BA_WRITE_ONLY = 1,
        BA_READWRITE = 2,
        ATTR_WRITEBACK_NEVER = 0,
        ATTR_WRITEBACK = 2,
    };
    enum BehaviorFlag
    {
        CB_EXECUTE_ON_CPU = 1,
        CB_EXECUTE_ON_CoPU = 2,
        CB_EXECUTE_ON_OPTM = 4,
        CB_EXECUTE_ON_MASK = 15,
        CB_DEFAULT = 4,
    };
public:
    class MyDTI;
    struct additionalLazyInfo;
    struct JITInfo;
    struct LazyInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct additionalLazyInfo
    {
    public:
        additionalLazyInfo();
    public:
        void* pPutRequestLs;  // offset: 0x0
        u32 sizePutRequestBuffer;  // offset: 0x8
        u8 pad[8];  // offset: 0xc
    };
public:
    struct JITInfo
    {
    public:
        JITInfo();
        void clear();
    public:
        void* pEaBuffer;  // offset: 0x0
        u32 sizeBuffer;  // offset: 0x8
        void* pLsBuffer;  // offset: 0x10
        u8 attribute;  // offset: 0x18
        u8 pad[3];  // offset: 0x19
    };
public:
    struct LazyInfo
    {
    public:
        LazyInfo();
        void clear();
    public:
        void* pEaBuffer;  // offset: 0x0
        u32 sizeBuffer;  // offset: 0x8
        void* pLsBuffer;  // offset: 0x10
        u8 attribute;  // offset: 0x18
        u8 pad[3];  // offset: 0x19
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
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void setJITBuffer(u32 id, void* pBuffer, u32 sizeBuffer, eBufferAttribute attribute);
    void addLazyPointer(u32 id, void* pBuffer, u32 sizeBuffer, eBufferAttribute attribute);
    void setBehavior(u32 behavior);
    bool isExecuteOnCoPU() const;
    void clearJITInfo();
    void clearLazyInfo();
    u32 getSizePadder() const;
    void kick();
    void wait();
    CoprocessorObject();
    virtual ~CoprocessorObject();
    void* getJITBuffer(u32 id);
    u32 getJITSize(u32 id) const;
    u32 getLazyPointerSize(u32 id) const;
    void getLazyPointer(u32 id);
    void* waitGetLazyPointer(u32 id);
    void freeLazyPointer(u32 id);
    void putLazyPointer(u32 id);
    void waitPutLazyPointer(u32 id);
    virtual void initialize() = 0;  // vtable slot 6
    virtual void update() = 0;  // vtable slot 7
    virtual void finalize() = 0;  // vtable slot 8
    void preBoot();
    void preExit();
protected:
    additionalLazyInfo mAddLazyInfo[63];  // offset: 0x8
    u8 mLazyPad[16];  // offset: 0x5f0
private:
    u32 mBehavior;  // offset: 0x600
    u32 mSizeLS;  // offset: 0x604
    u8 mPad[8];  // offset: 0x608
public:
    JITInfo mJITInfo[8];  // offset: 0x610
    LazyInfo mLazyInfo[63];  // offset: 0x710
    static const u32 MAX_JIT_INFO = 8;
    static const u32 MAX_LAZY_INFO = 63;
    static MyDTI DTI;
};

inline void* CoprocessorObject::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CoprocessorObject::JITInfo::JITInfo() : pEaBuffer(nullptr), sizeBuffer(0), pLsBuffer(nullptr), attribute(0) {
    // unproven
}

inline CoprocessorObject::LazyInfo::LazyInfo() : pEaBuffer(nullptr), sizeBuffer(0), pLsBuffer(nullptr), attribute(0) {
    // unproven
}

inline CoprocessorObject::additionalLazyInfo::additionalLazyInfo() : pPutRequestLs(nullptr), sizePutRequestBuffer(0) {
    // unproven
}
