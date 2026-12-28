#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cRemoteCall.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMemoryStream;
class MtObject;
class MtPropertyList;
class MtQuaternion;
class MtStream;
class MtVector3;
namespace nNetBase { class cNetBase; }
namespace nNetBase { class cNetCtrl; }
namespace nNetMsg { class cNetMsgCtrlAction; }
namespace nNetMsg { class cNetMsgGameNormal; }
namespace nNetMsg { class cNetMsgSetNormal; }
namespace nNetMsg { class cNetMsgToolEasy; }
namespace nNetMsgData { namespace Base { struct stMsgBaseData; } }
namespace nNetMsgData { namespace Head { struct stMsgHead; } }
namespace nNetwork { class Coder; }
namespace nNetwork { class Decoder; }
class uControl;

namespace nNetMsg {
    enum MSG_ADR
    {
        MSG_ADR_LOCAL = 0,
        MSG_ADR_ALL = 1,
        MSG_ADR_OTHER = 2,
        MSG_ADR_PEER = 3,
        MSG_ADR_SERVER = 4,
        MSG_ADR_MAX = 5,
        MSG_ADR_DEFAULT = -1,
    };
}  // namespace nNetMsg

namespace nNetMsg {
    enum MSG_PRIO
    {
        MSG_PRIO_MAX = 16,
        MSG_PRIO_HIGH = 15,
        MSG_PRIO_NORMAL = 4,
        MSG_PRIO_LOW = 0,
        MSG_PRIO_H_H = 15,
        MSG_PRIO_H_N = 14,
        MSG_PRIO_H_L = 13,
        MSG_PRIO_N_H = 6,
        MSG_PRIO_N_N = 5,
        MSG_PRIO_N_L = 4,
        MSG_PRIO_L_H = 2,
        MSG_PRIO_L_N = 1,
        MSG_PRIO_L_L = 0,
        MSG_PRIO_DEFAULT = -1,
    };
}  // namespace nNetMsg

// Declarations
namespace nNetMsg { class cCoder; }
namespace nNetMsg { class cDecoder; }
namespace nNetMsg { class cNetMsgBase; }
namespace nNetMsg { class cNetMsgReceiveInfo; }

// Type aliases from DWARF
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

namespace nNetMsg {
    class cCoder : public ::MtObject
    {
        friend class nNetMsg::cNetMsgBase;
        friend class nNetMsg::cNetMsgCtrlAction;
        friend class nNetMsg::cNetMsgGameNormal;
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
        cCoder();
        cCoder(MtStream&);
        virtual ~cCoder();
        bool isOverFlow();
        void operator<<(const bool val);
        void operator<<(const s8);
        void operator<<(const s16);
        void operator<<(const s32 val);
        void operator<<(const s64);
        void operator<<(const u8 val);
        void operator<<(const u16 val);
        void operator<<(const u32 val);
        void operator<<(const u64 val);
        void operator<<(const f32 val);
        void operator<<(const f64 val);
        void write(const void*, u32);
        nNetwork::Coder* setCoder(MtStream& stream);
    private:
        nNetwork::Coder* mpCod;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cDecoder : public ::MtObject
    {
        friend class nNetMsg::cNetMsgBase;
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
        cDecoder();
        cDecoder(MtStream& stream);
        virtual ~cDecoder();
        bool isDrain();
        void operator>>(bool& val);
        void operator>>(s8&);
        void operator>>(s16&);
        void operator>>(s32& val);
        void operator>>(s64&);
        void operator>>(u8& val);
        void operator>>(u16& val);
        void operator>>(u32& val);
        void operator>>(u64& val);
        void operator>>(f32& val);
        void operator>>(f64& val);
        u32 read(void* buff, u32 size);
        nNetwork::Decoder* setDecoder(MtStream& stream);
    private:
        nNetwork::Decoder* mpDec;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgBase : public ::RpcTypeSet
    {
        friend class nNetBase::cNetCtrl;
        friend class nNetMsg::cNetMsgCtrlAction;
        friend class nNetMsg::cNetMsgSetNormal;
        friend class nNetMsg::cNetMsgToolEasy;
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
        cNetMsgBase();
        virtual ~cNetMsgBase();
        static nNetMsg::cNetMsgBase* createNetMsg(u32 msgId, nNetBase::cNetBase* pNetMsg);
        s32 getCallbackIndex();
        MtMemoryStream* getStream();
        void setStream(MtMemoryStream& stream);
        bool sendMessageCore();
        bool receiveMessageCore();
        u32 getSessionInstanceIndex();
        void setSessionInstanceIndex(u32 index);
        u8 getMsgGroup();
        u8 getMsgId();
        bool setCharacterId(u32 characterId);
    protected:
        virtual void setupIncludePacket(uControl& ctrl) {}  // vtable slot 8
        void setIncludePacket(u32 bit);
        bool isIncludePacket(u32 bit);
        u32 getIncludePacket();
        nNetMsg::cCoder& getCoder();
        nNetMsg::cDecoder& getDecoder();
        u32 getCharacterId();
        void push(const void*, u32);
        void pop(void*, u32);
        void sendLogStart(u32, u32);
        void receiveLogStart(u32, u32);
    public:
        void sendLogEnd();
        void receiveLogEnd();
        void setSendForceLogOn();
        void setSendForceLogOff();
        void setRecvForceLogOn();
        void setRecvForceLogOff();
        void setIsLogPush();
        void setIsLogPop();
        void setAdr(nNetMsg::MSG_ADR adr);
        void setMsgHead(nNetMsgData::Head::stMsgHead* pHead);
        nNetMsgData::Head::stMsgHead* getMsgHead();
    protected:
        nNetMsg::MSG_ADR getAdr();
        nNetBase::cNetBase* getNetBase();
        void pushUniqueId(u32 uniqueId);
    public:
        static u32 popUniqueId(u32 uniqueId);
    private:
        void setMsgGroup(u8 group);
        void setMsgId(u8 id);
    protected:
        template <typename T> void push(T& val);
    protected:
        MtMemoryStream* mpStream;  // offset: 0x10
        nNetMsg::cCoder mCod;  // offset: 0x18
        nNetMsg::cDecoder mDec;  // offset: 0x28
        nNetBase::cNetBase* mpNetBase;  // offset: 0x38
        nNetMsgData::Head::stMsgHead* mpMsgHead;  // offset: 0x40
    private:
        u32 mCharacterId;  // offset: 0x48
        u32 mIncludePacket;  // offset: 0x4c
        u32 mSessionInstanceIndex;  // offset: 0x50
        u8 mMsgGroup;  // offset: 0x54
        u8 mMsgId;  // offset: 0x55
        nNetMsg::MSG_ADR mAdr;  // offset: 0x58
        nNetMsgData::Base::stMsgBaseData* mpMsgBaseData;  // offset: 0x60
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgReceiveInfo : public ::MtNetObject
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
        cNetMsgReceiveInfo();
        virtual ~cNetMsgReceiveInfo() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MtVector3 getPos();
        void setPos(const MtVector3&);
        MtQuaternion getQuat();
        void setQuat(const MtQuaternion&);
        f32 getAngleY();
        void setAngleY(f32 AngleY);
    public:
        MtVector3 mPos;  // offset: 0x30
        MtQuaternion mQuat;  // offset: 0x40
        f32 mMoveRad;  // offset: 0x50
        f32 mMoveSpd;  // offset: 0x54
        s32 mMoveInfo;  // offset: 0x58
        u32 mRequestNo;  // offset: 0x5c
        u32 mCatchModelUID;  // offset: 0x60
        u32 mCaughtModelUID;  // offset: 0x64
        u32 mCatchType;  // offset: 0x68
        static MyDTI DTI;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cCoder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cCoder::cCoder() {
    this->mpCod = nullptr;
}

inline void* nNetMsg::cDecoder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cDecoder::cDecoder() {
    this->mpDec = nullptr;
}

inline nNetMsg::cDecoder::~cDecoder() {
    if (mpDec != nullptr) {
        delete mpDec;
        mpDec = nullptr;
    }
}

inline void* nNetMsg::cNetMsgBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u8 nNetMsg::cNetMsgBase::getMsgId() {
    return this->mMsgId;
}

inline void nNetMsg::cNetMsgBase::setIncludePacket(u32 bit) {
    this->mIncludePacket = bit | this->mIncludePacket;
}

inline u32 nNetMsg::cNetMsgBase::getIncludePacket() {
    return this->mIncludePacket;
}

inline nNetMsg::cDecoder& nNetMsg::cNetMsgBase::getDecoder() {
    return this->mDec;
}

inline void nNetMsg::cNetMsgBase::setAdr(nNetMsg::MSG_ADR adr) {
    this->mAdr = adr;
}

inline void* nNetMsg::cNetMsgReceiveInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/nNetworkCoder.h"

template <typename T>
void nNetMsg::cNetMsgBase::push(T& val) {
    mCod << val;
}

inline void nNetMsg::cCoder::operator<<(const bool val) {
    mpCod->writeU8(val);
}

inline void nNetMsg::cCoder::operator<<(const s32 val) {
    mpCod->writeS32(val);
}

inline void nNetMsg::cCoder::operator<<(const u8 val) {
    mpCod->writeU8(val);
}

inline void nNetMsg::cCoder::operator<<(const u16 val) {
    mpCod->writeU16(val);
}

inline void nNetMsg::cCoder::operator<<(const u32 val) {
    mpCod->writeU32(val);
}

inline void nNetMsg::cCoder::operator<<(const u64 val) {
    mpCod->writeU64(val);
}

inline void nNetMsg::cCoder::operator<<(const f32 val) {
    mpCod->writeF32(val);
}

inline void nNetMsg::cCoder::operator<<(const f64 val) {
    mpCod->writeF64(val);
}

inline nNetMsg::cDecoder::cDecoder(MtStream& stream) {
    mpDec = new nNetwork::Decoder(stream);
}

inline bool nNetMsg::cDecoder::isDrain() {
    return mpDec == nullptr || mpDec->isDrain();
}

inline void nNetMsg::cDecoder::operator>>(bool& val) {
    val = mpDec->readU8() != 0;
}

inline void nNetMsg::cDecoder::operator>>(s32& val) {
    val = mpDec->readS32();
}

inline void nNetMsg::cDecoder::operator>>(u8& val) {
    val = mpDec->readU8();
}

inline void nNetMsg::cDecoder::operator>>(u16& val) {
    val = mpDec->readU16();
}

inline void nNetMsg::cDecoder::operator>>(u32& val) {
    val = mpDec->readU32();
}

inline void nNetMsg::cDecoder::operator>>(u64& val) {
    val = mpDec->readU64();
}

inline void nNetMsg::cDecoder::operator>>(f32& val) {
    val = mpDec->readF32();
}

inline void nNetMsg::cDecoder::operator>>(f64& val) {
    val = mpDec->readF64();
}

inline u32 nNetMsg::cDecoder::read(void* buff, u32 size) {
    return mpDec->read(buff, size);
}

inline u32 nNetMsg::cNetMsgBase::getCharacterId() {
    return mCharacterId;
}

inline u8 nNetMsg::cNetMsgBase::getMsgGroup() {
    return mMsgGroup;
}

inline u32 nNetMsg::cNetMsgBase::getSessionInstanceIndex() {
    return mSessionInstanceIndex;
}

inline MtMemoryStream* nNetMsg::cNetMsgBase::getStream() {
    return mpStream;
}

inline bool nNetMsg::cNetMsgBase::setCharacterId(u32 characterId) {
    mCharacterId = characterId;
    return true;
}

inline void nNetMsg::cNetMsgBase::setMsgGroup(u8 group) {
    mMsgGroup = group;
}

inline void nNetMsg::cNetMsgBase::setMsgHead(nNetMsgData::Head::stMsgHead* pHead) {
    mpMsgHead = pHead;
}

inline void nNetMsg::cNetMsgBase::setMsgId(u8 id) {
    mMsgId = id;
}

inline void nNetMsg::cNetMsgBase::setSessionInstanceIndex(u32 index) {
    mSessionInstanceIndex = index;
}

inline void nNetMsg::cNetMsgBase::setStream(MtMemoryStream& stream) {
    mpStream = &stream;
}

inline nNetMsg::cNetMsgReceiveInfo::cNetMsgReceiveInfo() {
    mPos = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mMoveRad = 0.0f;
    mMoveSpd = 0.0f;
    mMoveInfo = 0;
    mRequestNo = 0;
    mCatchModelUID = 0;
    mCaughtModelUID = 0;
    mCatchType = 0;
}

inline MtAllocator* nNetMsg::cNetMsgReceiveInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgReceiveInfo::DTI);
}

inline void* nNetMsg::cNetMsgReceiveInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::nNetMsg::cNetMsgReceiveInfo::DTI.::MtDTI::getID());
}

inline void* nNetMsg::cCoder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cCoder::DTI)->memAlloc(sz, align, ::nNetMsg::cCoder::DTI.::MtDTI::getID());
}

inline void nNetMsg::cCoder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cCoder::DTI)->memFree(p_addr);
}

inline MtAllocator* nNetMsg::cDecoder::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cDecoder::DTI);
}

inline void nNetMsg::cDecoder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cDecoder::DTI)->memFree(p_addr);
}

inline void nNetMsg::cNetMsgBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgBase::DTI)->memFree(p_addr);
}

inline void nNetMsg::cNetMsgReceiveInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgReceiveInfo::DTI)->memFree(p_addr);
}
