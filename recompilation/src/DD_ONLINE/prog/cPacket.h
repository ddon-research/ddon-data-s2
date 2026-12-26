#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtString;

// Declarations
class CPacket;
class CPacketBase;
class CPacketDataBase;

// Type aliases from DWARF
using DWORD = unsigned int;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f32 = float;
using f64 = double;
using s16 = short;
using s32 = int;
using s64 = __int64_t;
using s8 = signed char;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nPacket {

    int Read(CPacket& packet, u8& v);
    int Read(CPacket& packet, u32& v);
    int Read(CPacket& packet, u64& v);
    int Read(CPacket& packet, s8& v);
    int Read(CPacket& packet, s16& v);
    int Read(CPacket& packet, s32& v);
    int Read(CPacket& packet, s64& v);
    int Read(CPacket& packet, bool& v);
    int Read(CPacket& packet, f32& v);
    int Read(CPacket& packet, f64& v);
    int Read(CPacket& packet, u16& v);
    int Read(CPacket& packet, MtString& str);
    int Read(CPacket& packet, unsigned char* pBuf, int size);
    int Write(CPacket& packet, u8 v);
    int Write(CPacket& packet, u32 v);
    int Write(CPacket& packet, u64 v);
    int Write(CPacket& packet, s8 v);
    int Write(CPacket& packet, s16 v);
    int Write(CPacket& packet, s32 v);
    int Write(CPacket& packet, s64 v);
    int Write(CPacket& packet, bool v);
    int Write(CPacket& packet, const unsigned char* pBuf, int size);
    int Write(CPacket& packet, f32 v);
    int Write(CPacket& packet, f64 v);
    int Write(CPacket& packet, u16 v);
    int Write(CPacket& packet, MT_CTSTR t);
    int Write(CPacket& packet, const MtString& str);
    template <typename T> int Read(CPacket& packet, T& d);
    template <typename T> int Read(CPacket& packet, MtTypedArray<T>& ar);
    template <typename T, long unsigned int N> int Read(CPacket& packet, T(&ar)[N]);
    template <typename T, long unsigned int N> int Write(CPacket& packet, const T(&ar)[N]);
    template <typename T> int Write(CPacket& packet, const T& d);
    template <typename T> int Write(CPacket& packet, const MtTypedArray<T>& mtar);

}  // namespace nPacket

class CPacketBase
{
public:
    explicit CPacketBase();
    explicit CPacketBase(const unsigned char* pBuf, const size_t sizeBuf);
    virtual ~CPacketBase();
    const void* Data() const;
    void* Ptr();
    DWORD Size() const;
    bool IsEmpty() const;
    size_t Capacity() const;
    size_t PotentialCapacity() const;
    void Clear();
    void TrimLeft();
    bool IsReserve(const size_t more);
    size_t ReadBytes(void* pBuf, const size_t size);
    size_t WriteBytes(const void* const pBuf, const size_t size);
    void SeekReaderCursor(const size_t pos);
    void SeekWriterCursor(const size_t);
public:
    unsigned char* m_pStart;  // offset: 0x8
    unsigned char* m_pEnd;  // offset: 0x10
    unsigned char* m_pReader;  // offset: 0x18
    unsigned char* m_pWriter;  // offset: 0x20
    MtAllocator* mpAllocator;  // offset: 0x28
    unsigned char* m_pBuffer;  // offset: 0x30
private:
    static const size_t BuffSize = 25000;
};

class CPacketDataBase : public MtObject
{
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
    CPacketDataBase();
    virtual ~CPacketDataBase() {}
public:
    static MyDTI DTI;
};

class CPacket : public CPacketBase
{
public:
    explicit CPacket();
    explicit CPacket(const unsigned char* pBuf, size_t sizeBuf);
    virtual ~CPacket();
    void Update();
    u16 Type();
};

inline size_t CPacketBase::Capacity() const {
    return this->m_pEnd - this->m_pWriter;
}

inline void* CPacketDataBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CPacketDataBase::CPacketDataBase() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"

template <typename T>
int nPacket::Read(CPacket& packet, MtTypedArray<T>& ar) {
    ar.setAutoDelete(true);
    u32 num = 0;
    int ret = ::nPacket::Read(packet, num);
    if (ret > 0) {
        ar.reserve(num);
        for (u32 i = 0; i < num; i++) {
            T* pData = new (16) T;
            ret = ::nPacket::Read(packet, *pData);
            ar.add(pData);
        }
    }
    return ret;
}

template <typename T, long unsigned int N>
int nPacket::Read(CPacket& packet, T(&ar)[N]) {
    for (u32 i = 0; i < N; ++i) {
        if (::nPacket::Read(packet, ar[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

template <typename T, long unsigned int N>
int nPacket::Write(CPacket& packet, const T(&ar)[N]) {
    for (u32 i = 0; i < N; ++i) {
        if (::nPacket::Write(packet, ar[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

inline CPacket::CPacket() {
    // unproven
}

inline void CPacket::Update() {
    // unproven
    *reinterpret_cast<u16*>(m_pReader) = __builtin_bswap16(static_cast<u16>(Size()));
}

__attribute__((used)) inline CPacket::~CPacket() {
    // unproven
}

inline CPacketBase::CPacketBase() {
    m_pStart = m_pEnd = m_pReader = m_pWriter = nullptr;
    mpAllocator = MtMemory::getAllocator(7);
    m_pStart = m_pBuffer = static_cast<unsigned char*>(mpAllocator->memAlloc(BuffSize, 16));
    m_pEnd = m_pStart + BuffSize;
    m_pReader = m_pWriter = m_pStart;
}

inline const void* CPacketBase::Data() const {
    return m_pReader;
}

inline DWORD CPacketBase::Size() const {
    return static_cast<DWORD>(m_pWriter - m_pReader);
}

__attribute__((used)) inline CPacketBase::~CPacketBase() {
    if (m_pBuffer == nullptr) return;
    if (mpAllocator == nullptr) return;
    mpAllocator->memFree(static_cast<void*>(m_pBuffer));
}

inline void* CPacketDataBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CPacketDataBase::DTI)->memAlloc(sz, align, ::CPacketDataBase::DTI.::MtDTI::getID());
}

inline void CPacketDataBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CPacketDataBase::DTI)->memFree(p_addr);
}
