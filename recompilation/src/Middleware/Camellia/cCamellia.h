#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;

// Declarations
class cCamellia;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cCamellia : public MtObject
{
public:
    class MyDTI;
public:
    using KEY_TABLE_TYPE = u8[272];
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
    cCamellia();
    virtual ~cCamellia();
    void setKeyBytes(const u8* key, const s32 keyBitLength);
    u32 getOutputLength(u32 lInputLong) const;
    s32 encrypt(u8* pInput, u8* pOutput, u32 lSize) const;
    void encryptCamellia(const u8* pInput, u8* pOutput) const;
    s32 decrypt(u8* pInput, u8* pOutput, u32 lSize) const;
    void decryptCamellia(const u8* pInput, u8* pOutput) const;
private:
    void ekeygen(const s32 n, const u8* k, u8* e);
    void encryptBlock(const s32 n, const u8* p, const u8* e, u8* c) const;
    void decryptBlock(const s32 n, const u8* c, const u8* e, u8* p) const;
    void feistel(const u8* x, const u8* k, u8* y) const;
    void RotBlock(const u32* x, const s32 n, u32* y);
private:
    KEY_TABLE_TYPE mKeyTable;  // offset: 0x8
    s32 mKeyBitLength;  // offset: 0x118
public:
    static MyDTI DTI;
    static const u32 BLOCK_SIZE = 16;
    static const u32 KEY_128BIT_LENGTH = 16;
    static const u32 KEY_192BIT_LENGTH = 24;
    static const u32 KEY_256BIT_LENGTH = 32;
private:
    static const u32 TABLE_BYTE_LEN = 272;
};

inline void* cCamellia::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cCamellia::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamellia::DTI)->memAlloc(sz, align, ::cCamellia::DTI.::MtDTI::mID);
}

inline void cCamellia::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamellia::DTI)->memFree(p_addr);
}
