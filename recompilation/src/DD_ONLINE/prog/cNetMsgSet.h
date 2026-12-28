#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cNetMsgBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace nNetMsgData { namespace SetBase { struct stMsgSetBaseData; } }
namespace nNetMsgData { namespace SetNormal { struct stMsgSetNormalData; } }
class sSetManager;

// Declarations
namespace nNetMsg { class cNetMsgSetBase; }
namespace nNetMsg { class cNetMsgSetNormal; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetMsg {
    class cNetMsgSetBase : public nNetMsg::cNetMsgBase
    {
        friend class nNetMsg::cNetMsgSetNormal;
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
        cNetMsgSetBase();
        virtual ~cNetMsgSetBase();
        virtual bool sendMessage(sSetManager& rSetMgr);  // vtable slot 9
        virtual bool receiveMessage(sSetManager& rSetMgr);  // vtable slot 10
    private:
        nNetMsgData::SetBase::stMsgSetBaseData* mpMsgSetBaseData;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgSetNormal : public nNetMsg::cNetMsgSetBase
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
        cNetMsgSetNormal();
        virtual ~cNetMsgSetNormal() {}
        virtual bool sendMessage(sSetManager& rSetMgr);  // vtable slot 9
        virtual bool receiveMessage(sSetManager& rSetMgr);  // vtable slot 10
    private:
        bool sendMsgSetRequestMaster(sSetManager& rSetMgr);
        bool sendMsgSetChangeMaster(sSetManager& rSetMgr);
        bool sendMsgSetReleaseMaster(sSetManager& rSetMgr);
        bool sendMsgSetMasterInfo(sSetManager& rSetMgr);
        bool sendMsgSetThrowMaster(sSetManager& rSetMgr);
        bool sendMsgSetRequestCreateContext(sSetManager& rSetMgr);
        bool sendMsgSetCreateContext(sSetManager& rSetMgr);
        bool receiveMsgSetRequestMaster(sSetManager& rSetMgr);
        bool receiveMsgSetChangeMaster(sSetManager& rSetMgr);
        bool receiveMsgSetReleaseMaster(sSetManager& rSetMgr);
        bool receiveMsgSetMasterInfo(sSetManager& rSetMgr);
        bool receiveMsgSetThrowMaster(sSetManager& rSetMgr);
        bool receiveMsgSetRequestCreateContext(sSetManager& rSetMgr);
        bool receiveMsgSetCreateContext(sSetManager& rSetMgr);
    private:
        nNetMsgData::SetNormal::stMsgSetNormalData* mpMsgSetNormalData;  // offset: 0x70
    public:
        static MyDTI DTI;
    private:
        static const s32 SEND_INFO_MAX = 50;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cNetMsgSetBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgSetBase::cNetMsgSetBase() {
}

inline void* nNetMsg::cNetMsgSetNormal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgSetNormal::cNetMsgSetNormal() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline nNetMsg::cNetMsgSetBase::~cNetMsgSetBase() {
    // unproven
}

inline void* nNetMsg::cNetMsgSetNormal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgSetNormal::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgSetNormal::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgSetNormal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgSetNormal::DTI)->memFree(p_addr);
}
