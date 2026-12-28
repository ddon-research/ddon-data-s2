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
class MtStream;
class MtUI;
namespace nNetwork { class RpcNetSystem_AnsDetour; }
namespace nNetwork { class RpcNetSystem_Config; }
namespace nNetwork { class RpcNetSystem_Core; }
namespace nNetwork { class RpcNetSystem_HealthCheck; }
namespace nNetwork { class RpcNetSystem_Leave; }
namespace nNetwork { class RpcNetSystem_LinkState; }
namespace nNetwork { class RpcNetSystem_Match; }
namespace nNetwork { class RpcNetSystem_ReqDetour; }
namespace nNetwork { class RpcNetSystem_RouteKey; }
namespace nNetwork { class RpcNetSystem_RouteKeyAck; }
namespace nNetwork { class RpcNetSystem_Terminate; }
namespace nNetwork { class RpcNetSystem_TryConnect; }
namespace nNetwork { class TagChecker; }

// Declarations
class RpcTypeSet;
class cRemoteCall;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cRemoteCall : public MtObject
{
    friend class nNetwork::RpcNetSystem_AnsDetour;
    friend class nNetwork::RpcNetSystem_Config;
    friend class nNetwork::RpcNetSystem_Core;
    friend class nNetwork::RpcNetSystem_HealthCheck;
    friend class nNetwork::RpcNetSystem_Leave;
    friend class nNetwork::RpcNetSystem_LinkState;
    friend class nNetwork::RpcNetSystem_Match;
    friend class nNetwork::RpcNetSystem_ReqDetour;
    friend class nNetwork::RpcNetSystem_RouteKey;
    friend class nNetwork::RpcNetSystem_RouteKeyAck;
    friend class nNetwork::RpcNetSystem_Terminate;
    friend class nNetwork::RpcNetSystem_TryConnect;
    friend class nNetwork::TagChecker;
public:
    enum
    {
        ATTR_NONE = 0,
        ATTR_USE_SEREALIZER = 1,
        ATTR_USE_DEADCOPY = 2,
        ATTR_USE_ENCODE = 4,
        SYS_ATTR_SEND = 65536,
        SYS_ATTR_ACK = 131072,
    };
public:
    class MyDTI;
    class MyType;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class MyType
    {
    public:
        MyType();
        ~MyType();
        u32 getID() const;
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
    cRemoteCall();
    cRemoteCall(s32 id);
    virtual ~cRemoteCall();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void serialize(MtStream& queue);  // vtable slot 6
    virtual void deserialize(MtStream& queue);  // vtable slot 7
    u32 getAttribute() const;
    void setAttribute(u32 attr);
    static void writeOut(MtStream& out, cRemoteCall& call);
    static cRemoteCall* newInstance(MtStream& in);
private:
    static void deadcopy(MtStream& dst, cRemoteCall& src);
    static void deadcopy(cRemoteCall& dst, MtStream& src);
private:
    u32 mAttribute;  // offset: 0x8
public:
    static MyDTI DTI;
protected:
    static MyType TYPE;
};

class RpcTypeSet : public cRemoteCall
{
public:
    RpcTypeSet();
    RpcTypeSet(s32);
};

inline void* cRemoteCall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cRemoteCall::~cRemoteCall() {
    return;
}

inline cRemoteCall::MyType::MyType() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline RpcTypeSet::RpcTypeSet() {
    // unproven
    setAttribute(ATTR_USE_DEADCOPY);
}

inline u32 cRemoteCall::getAttribute() const {
    return mAttribute;
}

inline void cRemoteCall::setAttribute(u32 attr) {
    mAttribute = attr;
}

inline void* cRemoteCall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cRemoteCall::DTI)->memAlloc(sz, align, ::cRemoteCall::DTI.::MtDTI::mID);
}

inline void cRemoteCall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cRemoteCall::DTI)->memFree(p_addr);
}
