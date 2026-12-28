#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCipher.h"
#include "MtDTI.h"
#include "MtObject.h"
#include "MtString.h"

// Forward declarations
class MtAllocator;
class MtCipher;
class MtDTI;
class MtFile;
class MtObject;
class MtString;
class cGameHttpClient;
namespace nNetwork { class Connect; }
namespace nNetwork { class PacketReader; }
namespace nNetwork { class Session; }
namespace nNetwork { namespace nSharedMemory2 { class Object; } }
namespace nUserSession { class CPacket_S2C_LOBBY_DATA_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE; }
namespace nUserSession { class CPacket_S2C_RECV_BINARY_MSG_NOTICE; }

// Declarations
class MtCipherStream;
class MtClipboardStream;
class MtFileStream;
class MtMemoryCachedStream;
class MtMemoryStream;
class MtStream;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class MtStream : public MtObject
{
public:
    enum SEEK_ORIGIN
    {
        ORG_BEGIN = 0,
        ORG_CURRENT = 1,
        ORG_END = 2,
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
    MtStream();
    virtual ~MtStream() {}
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual bool isAsyncReadable();  // vtable slot 9
    virtual u32 getPosition();  // vtable slot 10
    virtual void close() {}  // vtable slot 11
    virtual void flush() {}  // vtable slot 12
    virtual u32 read(void*, u32);  // vtable slot 13
    virtual u32 readAsync(void* buf, u32 bufsize);  // vtable slot 14
    virtual void readWait() {}  // vtable slot 15
    virtual bool isAsyncReading() const;  // vtable slot 16
    virtual u32 write(const void*, u32);  // vtable slot 17
    virtual void setLength(u32) {}  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    virtual u32 seek(s32, SEEK_ORIGIN);  // vtable slot 20
    virtual void skip(u32 size);  // vtable slot 21
    virtual bool isAsyncOperationSucceeded() const;  // vtable slot 22
public:
    static MyDTI DTI;
};

class MtCipherStream : public MtStream
{
public:
    enum MODE
    {
        MODE_READ = 1,
        MODE_WRITE = 2,
    };
public:
    class MyDTI;
public:
    typedef struct
    {
    public:
        void set(MT_CTSTR);
    public:
        u8 key[64];  // offset: 0x0
    } CIPHER_KEY;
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
    MtCipherStream(MODE mode, MtStream& stream, u8* key, u32 bufsize);
    MtCipherStream(MODE mode, MtStream& stream, CIPHER_KEY& k, u32 bufsize);
    virtual ~MtCipherStream();
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual bool isAsyncReadable();  // vtable slot 9
    virtual u32 getPosition();  // vtable slot 10
    virtual void close();  // vtable slot 11
    virtual void flush();  // vtable slot 12
    virtual u32 read(void* buf, u32 bufsize);  // vtable slot 13
    virtual u32 readAsync(void* buf, u32 bufsize);  // vtable slot 14
    virtual void readWait();  // vtable slot 15
    virtual u32 write(const void* buf, u32 bufsize);  // vtable slot 17
    virtual void setLength(u32 length);  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    virtual u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);  // vtable slot 20
    virtual void skip(u32 size);  // vtable slot 21
private:
    MtCipherStream();
private:
    u32 mMode;  // offset: 0x8
    MtCipher mCipher;  // offset: 0x10
    MtStream* mpStream;  // offset: 0x1d78
    u32 mCurrentPos;  // offset: 0x1d80
    u32 mEndPos;  // offset: 0x1d84
    u8* mpBuffer;  // offset: 0x1d88
    u32 mWindowPos;  // offset: 0x1d90
    u32 mWindowSize;  // offset: 0x1d94
public:
    static MyDTI DTI;
};

class MtClipboardStream : public MtStream
{
public:
    enum MODE
    {
        MODE_READ = 1,
        MODE_WRITE = 2,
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
    MtClipboardStream();
    MtClipboardStream(MODE mode, u32 bufsiz);
    virtual ~MtClipboardStream();
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual u32 getPosition();  // vtable slot 10
    virtual void close();  // vtable slot 11
    virtual void flush();  // vtable slot 12
    virtual u32 read(void* buf, u32 bufsiz);  // vtable slot 13
    virtual u32 write(const void* buf, u32 bufsiz);  // vtable slot 17
    virtual void setLength(u32);  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    virtual u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);  // vtable slot 20
    static void freeMCStream();
private:
    MODE mMode;  // offset: 0x8
public:
    static MyDTI DTI;
private:
    static MtMemoryCachedStream* mMCStream;
};

class MtFileStream : public MtStream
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
    MtFileStream();
    MtFileStream(MtFile& file);
    virtual ~MtFileStream();
    virtual void open(MtFile& file);  // vtable slot 23
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual bool isAsyncReadable();  // vtable slot 9
    virtual u32 getPosition();  // vtable slot 10
    virtual void close();  // vtable slot 11
    virtual void flush();  // vtable slot 12
    virtual u32 read(void* buf, u32 bufsiz);  // vtable slot 13
    virtual u32 readAsync(void* buf, u32 bufsize);  // vtable slot 14
    virtual void readWait();  // vtable slot 15
    virtual bool isAsyncReading() const;  // vtable slot 16
    virtual u32 write(const void* buf, u32 bufsiz);  // vtable slot 17
    virtual void setLength(u32);  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    virtual u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);  // vtable slot 20
    MT_CTSTR getPath();
    static bool copy(MT_CTSTR src, MT_CTSTR dst);
protected:
    MtFile* mpFile;  // offset: 0x8
public:
    static MyDTI DTI;
};

class MtMemoryCachedStream : public MtStream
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
    MtMemoryCachedStream();
    MtMemoryCachedStream(MT_CTSTR filename, u32 bufsiz);
    virtual ~MtMemoryCachedStream();
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual u32 getPosition();  // vtable slot 10
    virtual void close();  // vtable slot 11
    virtual void flush();  // vtable slot 12
    virtual u32 read(void* ptr, u32 bytes);  // vtable slot 13
    virtual u32 write(const void* ptr, u32 bytes);  // vtable slot 17
    virtual u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);  // vtable slot 20
    virtual void setLength(u32 length);  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    MT_CTSTR getFileName() const;
private:
    u8* mBuffer;  // offset: 0x8
    u32 mSeekPt;  // offset: 0x10
    u32 mLength;  // offset: 0x14
    u32 mWindowPos;  // offset: 0x18
    u32 mEndPos;  // offset: 0x1c
    MtString mFilename;  // offset: 0x20
    MtFile* mpFile;  // offset: 0x28
public:
    static MyDTI DTI;
};

class MtMemoryStream : public MtStream
{
    friend class cGameHttpClient;
    friend class nNetwork::Connect;
    friend class nNetwork::PacketReader;
    friend class nNetwork::Session;
    friend class nNetwork::nSharedMemory2::Object;
    friend class nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE;
    friend class nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE;
public:
    enum MODE
    {
        MODE_READ = 1,
        MODE_WRITE = 2,
        MODE_EXPAND = 4,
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
    MtMemoryStream(u32 bufsiz, u32 mode, MtAllocator* pallocator);
    MtMemoryStream(void* pbuf, u32 bufsiz, u32 mode);
    virtual ~MtMemoryStream();
    virtual bool isReadable();  // vtable slot 6
    virtual bool isWritable();  // vtable slot 7
    virtual bool isSeekable();  // vtable slot 8
    virtual u32 getPosition();  // vtable slot 10
    virtual void close();  // vtable slot 11
    virtual void flush();  // vtable slot 12
    virtual u32 read(void* ptr, u32 bytes);  // vtable slot 13
    virtual u32 readAsync(void* ptr, u32 bytes);  // vtable slot 14
    virtual u32 write(const void* ptr, u32 bytes);  // vtable slot 17
    virtual void setLength(u32 length);  // vtable slot 18
    virtual u32 getLength();  // vtable slot 19
    virtual void* getBuffer();  // vtable slot 23
    virtual u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin);  // vtable slot 20
    virtual bool isBufferOverflowed() const;  // vtable slot 24
private:
    void extendBuffer(u32 bytes);
private:
    u8* mBuffer;  // offset: 0x8
    u32 mSeekPt;  // offset: 0x10
    u32 mLength;  // offset: 0x14
    u32 mMode;  // offset: 0x18
    u32 mBufferOverflow : 1;  // offset: 0x1c
    MtAllocator* mpAllocator;  // offset: 0x20
public:
    static MyDTI DTI;
};

inline void* MtCipherStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtCipherStream::MtCipherStream() {
}

inline void* MtClipboardStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtClipboardStream::MtClipboardStream() {
}

inline void* MtFileStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtMemoryCachedStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtMemoryCachedStream::MtMemoryCachedStream() {
}

inline void* MtMemoryStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtStream::MtStream() {
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtFile.h"
#include "MtMemoryAllocator.h"

inline MT_CTSTR MtFileStream::getPath() {
    return mpFile != nullptr ? mpFile->getPath() : "";
}

__attribute__((used)) inline void* MtMemoryStream::getBuffer() {
    return mBuffer;
}

inline void* MtCipherStream::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtCipherStream::DTI)->memAlloc(sz, align, ::MtCipherStream::DTI.::MtDTI::mID);
}

inline void MtCipherStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtCipherStream::DTI)->memFree(p_addr);
}

inline void* MtClipboardStream::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtClipboardStream::DTI)->memAlloc(sz, align, ::MtClipboardStream::DTI.::MtDTI::mID);
}

inline void MtClipboardStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtClipboardStream::DTI)->memFree(p_addr);
}

inline void MtFileStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtFileStream::DTI)->memFree(p_addr);
}

inline void* MtMemoryCachedStream::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtMemoryCachedStream::DTI)->memAlloc(sz, align, ::MtMemoryCachedStream::DTI.::MtDTI::mID);
}

inline void MtMemoryCachedStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtMemoryCachedStream::DTI)->memFree(p_addr);
}

inline void MtMemoryStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtMemoryStream::DTI)->memFree(p_addr);
}
