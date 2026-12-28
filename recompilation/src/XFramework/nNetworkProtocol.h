#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtObject.h"
#include "nNetworkQueue.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
namespace nNetwork { class Decoder; }
namespace nNetwork { class PacketReader; }
namespace nNetwork { class PacketWriter; }
namespace nNetwork { class Route; }
namespace nNetwork { class Session; }

// Declarations
namespace nNetwork { class Protocol; }
namespace nNetwork { class ProtocolBroadcast; }
namespace nNetwork { class ProtocolMinimum; }
namespace nNetwork { class ProtocolStandard; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nNetwork {
    class Protocol : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        Protocol(MT_CTSTR name, bool system, bool broadcast);
        virtual ~Protocol() {}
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
        virtual void setup(nNetwork::Session* ps);  // vtable slot 6
        virtual void move();  // vtable slot 7
        virtual void create(s32 index);  // vtable slot 8
        virtual void remove(s32 index);  // vtable slot 9
        virtual bool put(const void*, u32, s32, u32, u32, s32) = 0;  // vtable slot 10
        virtual bool get(s32, nNetwork::PacketWriter&, u32, const nNetwork::Route*) = 0;  // vtable slot 11
        virtual void receive(s32, nNetwork::PacketReader&) = 0;  // vtable slot 12
        virtual void dbgGetSummary(s32 index, MtString& sum);  // vtable slot 13
        bool isSystem() const;
        bool isBroadcast() const;
    protected:
        u32 getRpc(const void* data_ptr, u32 param) const;
        void recTag(s32 route_index, u32 tag);
        void recRtt(s32 route_index, u32 rtt);
        void recQueueDelay(s32 route_index, u32 delay);
        void process(u32 callback, s32 index, const void* data_ptr, u32 data_size);
    protected:
        bool mSystem;  // offset: 0x8
        bool mBroadcast;  // offset: 0x9
        nNetwork::Session* mpSession;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class ProtocolBroadcast : public nNetwork::Protocol
    {
    public:
        enum
        {
            STATE_NONE = 0,
            STATE_SEND = 1,
            STATE_RECV = 2,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        ProtocolBroadcast(MT_CTSTR name);
        virtual ~ProtocolBroadcast();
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
        virtual void move();  // vtable slot 7
        virtual bool put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag);  // vtable slot 10
        virtual bool get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route);  // vtable slot 11
        virtual void receive(s32 index, nNetwork::PacketReader& packet);  // vtable slot 12
        bool isReady() const;
        u32 getProgress() const;
    protected:
        void clear();
    protected:
        s32 mState;  // offset: 0x18
        u32 mIndex;  // offset: 0x1c
        u32 mParam;  // offset: 0x20
        u32 mProgress;  // offset: 0x24
        u32 mSendPos;  // offset: 0x28
        u32 mSendSize;  // offset: 0x2c
        u32 mSendSequence;  // offset: 0x30
        u8* mpSendBuffer;  // offset: 0x38
        u32 mSendStart;  // offset: 0x40
        u32 mRecvSize;  // offset: 0x44
        u32 mSrcKey;  // offset: 0x48
        u8* mpRecvBuffer;  // offset: 0x50
        u32 mLastSec;  // offset: 0x58
        u32 mUnrelSize;  // offset: 0x5c
        u8 mUnrelBuffer[448];  // offset: 0x60
        u32 mRecvSequence[16];  // offset: 0x220
        u32 mRecvPos[16];  // offset: 0x260
        u8 mRecvAck[16][256];  // offset: 0x2a0
    public:
        static const u32 UNIT_NUM = 65536;
        static const u32 UNIT_SIZE = 448;
        static const u32 HEAD_SIZE = 8;
        static const u32 DATA_SIZE = 29360128;
        static const u32 ACK_SIZE = 256;
        static MyDTI DTI;
    protected:
        static const u32 MASK_CALLBACK = 15;
    };
}  // namespace nNetwork

namespace nNetwork {
    class ProtocolMinimum : public nNetwork::Protocol
    {
    public:
        class MyDTI;
        struct Buffer;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct Buffer
        {
        public:
            void clear();
        public:
            u8 mFlag;  // offset: 0x0
            u8 mLength;  // offset: 0x1
            u8 mBuffer[255];  // offset: 0x2
        };
    public:
        ProtocolMinimum(MT_CTSTR name);
        virtual ~ProtocolMinimum() {}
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
        virtual void remove(s32 index);  // vtable slot 9
        virtual bool put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag);  // vtable slot 10
        virtual bool get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route);  // vtable slot 11
        virtual void receive(s32 index, nNetwork::PacketReader& packet);  // vtable slot 12
        virtual void dbgGetSummary(s32 index, MtString& sum);  // vtable slot 13
    protected:
        Buffer mBuffer[16];  // offset: 0x18
    public:
        static const u32 HEAD_SIZE = 2;
        static const u32 DATA_SIZE = 255;
        static MyDTI DTI;
    protected:
        static const u32 MASK_CALLBACK = 15;
    };
}  // namespace nNetwork

namespace nNetwork {
    class ProtocolStandard : public nNetwork::Protocol
    {
        friend class nNetwork::Session;
    public:
        class MyDTI;
        class Queue;
        struct QHeader;
        class Buffer;
        struct FHeader;
        struct UHeader;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct QHeader
        {
        public:
            u8 mFlag;  // offset: 0x0
            u8 mCtrl;  // offset: 0x1
            u8 mPrio;  // offset: 0x2
            u8 mSend;  // offset: 0x3
            u16 mGetElapse;  // offset: 0x4
            u16 m1stElapse;  // offset: 0x6
            u32 mPutTime;  // offset: 0x8
        };
    public:
        class Buffer
        {
        public:
            Buffer();
            ~Buffer();
            void clear();
            void write(nNetwork::Decoder* pdec, u32 data_size, u16 seq);
            const void* getBuffer() const;
            u32 getLength() const;
        public:
            bool mFatal;  // offset: 0x0
            u16 mSequence;  // offset: 0x2
            u8* mpBlock;  // offset: 0x8
            u8* mpExtra;  // offset: 0x10
            u32 mLength;  // offset: 0x18
            u32 mTag;  // offset: 0x1c
        };
    public:
        struct FHeader
        {
        public:
            u16 seq;  // offset: 0x0
            u16 ack;  // offset: 0x2
            u8 idle;  // offset: 0x4
            u8 unit;  // offset: 0x5
        };
    public:
        struct UHeader
        {
        public:
            u8 flag;  // offset: 0x0
            u8 length;  // offset: 0x1
        };
    public:
        class Queue : public nNetwork::TransportQueue<nNetwork::ProtocolStandard::QHeader, 128>
        {
        public:
            class MyDTI;
        public:
            class MyDTI : public ::MtDTI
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
            Queue();
            virtual ~Queue() {}
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            void move();
            void clear();
            void reset();
            u32 pos(u16 seq) const;
        public:
            u16 mHeadSequence;  // offset: 0x440
            u16 mTailSequence;  // offset: 0x442
            u16 mSendSequence;  // offset: 0x444
            u16 mRecvSequence;  // offset: 0x446
            MtNetTime::Total mAckTime;  // offset: 0x448
            u32 mCutoff;  // offset: 0x450
            u32 mSmoothedSpace;  // offset: 0x454
            u32 mSmoothedUnrel;  // offset: 0x458
            u32 mTotal[16];  // offset: 0x45c
            u32 mCutoffTime;  // offset: 0x49c
            static MyDTI DTI;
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
        ProtocolStandard(MT_CTSTR name, bool system);
        virtual ~ProtocolStandard();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void move();  // vtable slot 7
        virtual void create(s32 index);  // vtable slot 8
        virtual void remove(s32 index);  // vtable slot 9
        virtual bool put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag);  // vtable slot 10
        virtual bool get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route);  // vtable slot 11
        virtual void receive(s32 index, nNetwork::PacketReader& packet);  // vtable slot 12
        virtual void dbgGetSummary(s32 index, MtString& sum);  // vtable slot 13
        void setRedundancy(u32 r);
        u32 getRedundancy() const;
    protected:
        u32 mRedundancy;  // offset: 0x18
        Queue mQueue[16];  // offset: 0x20
        Buffer mBuffer[16];  // offset: 0x4a20
    public:
        static const u32 DATA_SIZE = 16384;
        static MyDTI DTI;
    protected:
        static const u32 SIZE_OF_FHEADER = 6;
        static const u32 SIZE_OF_UHEADER = 2;
        static const u32 UNRELIABLE_NUM = 16;
        static const u32 QUEUE_SIZE = 128;
        static const u32 DEVIDE_THR = 192;
        static const u32 MASK_CALLBACK = 15;
        static const u32 FLAG_RELIABLE = 16;
        static const u32 FLAG_1STSEND = 32;
        static const u32 FLAG_DEVIDE = 64;
        static const u32 FLAG_VOICE = 128;
        static const u32 CTRL_TAG = 255;
        static const u32 CTRL_TOTAL = 254;
    };
}  // namespace nNetwork

inline void* nNetwork::Protocol::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::ProtocolBroadcast::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::ProtocolMinimum::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::ProtocolStandard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::ProtocolStandard::Queue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetwork::ProtocolStandard::Queue::Queue() {
    this->mHeadSequence = 1;
    this->mTailSequence = 1;
    this->mSendSequence = 0;
    this->mRecvSequence = 0;
    this->mAckTime = 0;
    this->mCutoff = 0;
    this->mSmoothedSpace = 512;
    this->mSmoothedUnrel = 256;
    this->mCutoffTime = 0;
    this->mTotal[14] = 0;
    this->mTotal[15] = 0;
    this->mTotal[12] = 0;
    this->mTotal[13] = 0;
    this->mTotal[10] = 0;
    this->mTotal[11] = 0;
    this->mTotal[8] = 0;
    this->mTotal[9] = 0;
    this->mTotal[6] = 0;
    this->mTotal[7] = 0;
    this->mTotal[4] = 0;
    this->mTotal[5] = 0;
    this->mTotal[2] = 0;
    this->mTotal[3] = 0;
    this->mTotal[0] = 0;
    this->mTotal[1] = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline bool nNetwork::Protocol::isBroadcast() const {
    return mBroadcast;
}

inline bool nNetwork::Protocol::isSystem() const {
    return mSystem;
}

inline MtAllocator* nNetwork::ProtocolBroadcast::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtAllocator* nNetwork::ProtocolMinimum::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolMinimum::DTI);
}

inline void nNetwork::ProtocolMinimum::Buffer::clear() {
    // unproven
    mLength = 0;
}

inline nNetwork::ProtocolStandard::Buffer::Buffer() {
    // unproven
    mFatal = false;
    mSequence = 0;
    mpBlock = nullptr;
    mpExtra = nullptr;
    mLength = 0;
    mTag = 0;
}

inline const void* nNetwork::ProtocolStandard::Buffer::getBuffer() const {
    return mpExtra != nullptr ? mpExtra : mpBlock;
}

inline u32 nNetwork::ProtocolStandard::Buffer::getLength() const {
    return mLength;
}

inline nNetwork::ProtocolStandard::Buffer::~Buffer() {
    // unproven
    clear();
}

inline u32 nNetwork::ProtocolStandard::Queue::pos(u16 seq) const {
    return (seq - mHeadSequence) & 0xffff;
}

inline void nNetwork::ProtocolBroadcast::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolBroadcast::DTI)->memFree(p_addr);
}

inline void nNetwork::ProtocolMinimum::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolMinimum::DTI)->memFree(p_addr);
}

inline void nNetwork::ProtocolStandard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolStandard::DTI)->memFree(p_addr);
}

inline void* nNetwork::ProtocolStandard::Queue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolStandard::Queue::DTI)->memAlloc(sz, align, ::nNetwork::ProtocolStandard::Queue::DTI.::MtDTI::mID);
}

inline void nNetwork::ProtocolStandard::Queue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolStandard::Queue::DTI)->memFree(p_addr);
}
