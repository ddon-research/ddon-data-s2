// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cPacket.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CPacketDataBase::getDTI() const {
    return CPacketDataBase::DTI;
}

inline CPacketDataBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CPacketDataBase::MyDTI CPacketDataBase::DTI("CPacketDataBase", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* CPacketDataBase::MyDTI::newInstance() const {
    return new (16u) CPacketDataBase;
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, u8& v) {
    if (packet.m_pWriter >= (&packet.m_pReader[1])) {
        v = *packet.m_pReader;
        packet.m_pReader = &packet.m_pReader[1];
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, u32& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[4])) {
        v = __builtin_bswap32(static_cast<unsigned int>([](const void* p) -> unsigned int { typedef const unsigned int t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader))));
        packet.m_pReader = &packet.m_pReader[4];
        return 4;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, u64& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[8])) {
        v = static_cast<u64>(([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) * 0x100000000000000ul) + (((((((([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) & 0xFF00) * 0x10000000000ul) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) & 0xFF0000) * 0x1000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) * 256) & 0xFF00000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 8) & 0xFF000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 24) & 0xFF0000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 40) & 0xFF00ul)) | ([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 56)));
        packet.m_pReader = &packet.m_pReader[8];
        return 8;
    } else {
        return 0;
    }
}

int nPacket::Read(CPacket& packet, s8& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[1])) {
        v = static_cast<s8>(*packet.m_pReader);
        packet.m_pReader = &packet.m_pReader[1];
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, s32& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[4])) {
        v = static_cast<s32>(__builtin_bswap32(static_cast<unsigned int>([](const void* p) -> unsigned int { typedef const unsigned int t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)))));
        packet.m_pReader = &packet.m_pReader[4];
        return 4;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, s64& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[8])) {
        v = static_cast<s64>(([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) * 0x100000000000000ul) + (((((((([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) & 0xFF00) * 0x10000000000ul) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) & 0xFF0000) * 0x1000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) * 256) & 0xFF00000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 8) & 0xFF000000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 24) & 0xFF0000ul)) | (([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 40) & 0xFF00ul)) | ([](const void* p) -> unsigned long { typedef const unsigned long t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader)) >> 56)));
        packet.m_pReader = &packet.m_pReader[8];
        return 8;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, bool& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[1])) {
        v = *reinterpret_cast<const bool*>(packet.m_pReader);
        packet.m_pReader = &packet.m_pReader[1];
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, f32& v) {
        if (&packet.m_pReader[4] <= packet.m_pWriter) {
            typedef s32 t0 __attribute__((aligned(1)));
            s32 t = *(t0*)packet.m_pReader;
            *(s32*)&v = __builtin_bswap32(t);
            packet.m_pReader = &packet.m_pReader[4];
            return 4;
        } else {
            return 0;
        }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, f64& v) {
        if (&packet.m_pReader[8] <= packet.m_pWriter) {
            typedef u64 t0 __attribute__((aligned(1)));
            u64 t = *(t0*)packet.m_pReader;
            *(u64*)&v = ((((((t >> 56) | ((t >> 40) & 0xFF00ul)) | ((t >> 24) & 0xFF0000ul)) | ((t >> 8) & 0xFF000000ul)) | ((t << 8) & 0xFF00000000ul)) | ((t & 0xFF0000ul) << 24) | ((t & 0xFF00ul) << 40)) + (t << 56);
            packet.m_pReader = &packet.m_pReader[8];
            return 8;
        } else {
            return 0;
        }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, u16& v) {
    // Approximate from the ELF
    if (packet.m_pWriter >= (&packet.m_pReader[2])) {
        v = __builtin_bswap16(static_cast<unsigned short>([](const void* p) -> unsigned short { typedef const unsigned short t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*packet.m_pReader))));
        packet.m_pReader = &packet.m_pReader[2];
        return 2;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, MtString& str) {
        if (&packet.m_pReader[2] > packet.m_pWriter) {
            return 0;
        }
        typedef u16 t0 __attribute__((aligned(1)));
        u16 usReadLen = *(t0*)packet.m_pReader;
        packet.m_pReader = &packet.m_pReader[2];
        if (usReadLen == 0) {
            return 2;
        }
        usReadLen = __builtin_bswap16(usReadLen);
        if (usReadLen > 2048) {
            return 0;
        }
        int nRemainBufLen = packet.m_pEnd - packet.m_pReader;
        if (nRemainBufLen <= 0) {
            return nRemainBufLen;
        }
        char temp[2048];
        memset(temp, 0, sizeof(temp));
        int ret = 0;
        if (static_cast<size_t>(static_cast<DWORD>(packet.m_pWriter - packet.m_pReader)) >= static_cast<size_t>(usReadLen)) {
            memcpy(temp, packet.m_pReader, usReadLen);
            packet.m_pReader = &packet.m_pReader[usReadLen];
            ret = usReadLen;
        }
        str = temp;
        return ret;
}

__attribute__((weak)) int nPacket::Read(CPacket& packet, unsigned char* pBuf, int size) {
        if (static_cast<size_t>(static_cast<DWORD>(packet.m_pWriter - packet.m_pReader)) < static_cast<size_t>(size)) {
            return 0;
        }
        memcpy(pBuf, packet.m_pReader, size);
        packet.m_pReader += size;
        return size;
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, u8 v) {
    if (packet.m_pWriter != packet.m_pEnd) {
        *packet.m_pWriter = v;
        packet.m_pWriter = &packet.m_pWriter[1];
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, u32 v) {
    // Approximate from the ELF
    if (packet.Capacity() > 3ul) {
        [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap32(static_cast<unsigned int>(v)), &(*packet.m_pWriter));
        packet.m_pWriter = &packet.m_pWriter[4];
        return 4;
    } else {
        return 0;
    }
}

int nPacket::Write(CPacket& packet, u64 v) {
    // Approximate from the ELF
    if (packet.Capacity() > 7ul) {
        [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned long>((v * 0x100000000000000ul) + ((((((((v & 0xFF00ul) * 0x10000000000ul) | ((v & 0xFF0000ul) * 0x1000000ul)) | ((v * 256ul) & 0xFF00000000ul)) | ((v >> 8) & 0xFF000000ul)) | ((v >> 24) & 0xFF0000ul)) | ((v >> 40) & 0xFF00ul)) | (v >> 56))), &(*packet.m_pWriter));
        packet.m_pWriter = &packet.m_pWriter[8];
        return 8;
    } else {
        return 0;
    }
}

int nPacket::Write(CPacket& packet, s8 v) {
    // Approximate from the ELF
    if (packet.m_pWriter != packet.m_pEnd) {
        *packet.m_pWriter = static_cast<unsigned char>(v);
        packet.m_pWriter = &packet.m_pWriter[1];
        return 1;
    } else {
        return 0;
    }
}

int nPacket::Write(CPacket& packet, s32 v) {
    // Approximate from the ELF
    if (packet.Capacity() > 3ul) {
        [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap32(static_cast<unsigned int>(v)), &(*packet.m_pWriter));
        packet.m_pWriter = &packet.m_pWriter[4];
        return 4;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, s64 v) {
    // Approximate from the ELF
    if (packet.Capacity() > 7ul) {
        [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }((static_cast<unsigned long>(v) * 0x100000000000000ul) + ((((((static_cast<unsigned long>((v & 0xFF00l) * 1099511627776l) | static_cast<unsigned long>((v & 0xFF0000l) * 16777216l)) | static_cast<unsigned long>(static_cast<s64>(static_cast<unsigned long>(v) * 256) & 0xFF00000000l)) | ((static_cast<unsigned long>(v) >> 8) & 0xFF000000ul)) | ((static_cast<unsigned long>(v) >> 24) & 0xFF0000ul)) | ((static_cast<unsigned long>(v) >> 40) & 0xFF00ul)) | (static_cast<unsigned long>(v) >> 56)), &(*packet.m_pWriter));
        packet.m_pWriter = &packet.m_pWriter[8];
        return 8;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, bool v) {
    // Approximate from the ELF
    unsigned char* t0 = packet.m_pWriter;
    if (t0 != packet.m_pEnd) {
        *t0 = static_cast<unsigned char>(v);
        packet.m_pWriter = &t0[1];
        return 1;
    } else {
        return 0;
    }
}

int nPacket::Write(CPacket& packet, const unsigned char* pBuf, int size) {
    // Approximate from the ELF
    if (static_cast<unsigned long>(packet.Capacity()) >= static_cast<unsigned long>(size)) {
        memcpy(static_cast<void*>(packet.m_pWriter), static_cast<const void*>(pBuf), size);
        packet.m_pWriter = &packet.m_pWriter[size];
        return size;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, f32 v) {
        if (packet.Capacity() < 4) {
            return 0;
        }
        u32 t0 = __builtin_bswap32(*(u32*)&v);
        f32 t1 = *(f32*)&t0;
        memcpy(packet.m_pWriter, &t1, sizeof(t1));
        packet.m_pWriter += 4;
        return 4;
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, f64 v) {
        if (packet.Capacity() < 8) {
            return 0;
        }
        u64 t2 = *(u64*)&v;
        u64 t0 = (((((((t2 >> 40) & 0xFF00ul) | (t2 >> 56)) | ((t2 >> 24) & 0xFF0000ul)) | ((t2 >> 8) & 0xFF000000ul)) | ((t2 << 8) & 0xFF00000000ul)) | ((t2 & 0xFF0000ul) << 24) | ((t2 & 0xFF00ul) << 40)) + (t2 << 56);
        f64 t1 = *(f64*)&t0;
        memcpy(packet.m_pWriter, &t1, sizeof(t1));
        packet.m_pWriter += 8;
        return 8;
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, u16 v) {
    // Approximate from the ELF
    if (packet.Capacity() > 1ul) {
        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(v)), &(*packet.m_pWriter));
        packet.m_pWriter = &packet.m_pWriter[2];
        return 2;
    } else {
        return 0;
    }
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, MT_CTSTR t) {
        u16 len = strlen(t);
        if (packet.Capacity() < 2) {
            return 0;
        }
        typedef u16 t0 __attribute__((aligned(1)));
        *(t0*)packet.m_pWriter = __builtin_bswap16(len);
        packet.m_pWriter += 2;
        if (len == 0) {
            return 1;
        }
        return nPacket::Write(packet, reinterpret_cast<const unsigned char*>(t), len);
}

__attribute__((weak)) int nPacket::Write(CPacket& packet, const MtString& str) {
        u16 len = str.length();
        if (packet.Capacity() < 2) {
            return 0;
        }
        typedef u16 t0 __attribute__((aligned(1)));
        *(t0*)packet.m_pWriter = __builtin_bswap16(len);
        packet.m_pWriter += 2;
        if (len == 0) {
            return 1;
        }
        return nPacket::Write(packet, reinterpret_cast<const unsigned char*>(str.ptr()), len);
}

