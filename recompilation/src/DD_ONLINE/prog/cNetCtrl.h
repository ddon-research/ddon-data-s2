#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cNetBase.h"
#include "cNetMsgBase.h"
#include "nNetMsgData.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace nNetMsg { class cNetMsgBase; }
class uControl;

// Declarations
namespace nNetBase { class cNetCtrl; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetBase {
    class cNetCtrl : public nNetBase::cNetBase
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
        cNetCtrl();
        virtual ~cNetCtrl();
        virtual void sendNetMessage(u32 netMsgId);  // vtable slot 13
        virtual void receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId);  // vtable slot 14
        virtual void sendNetAction(nNetMsgData::nCtrl::NET_MSG_ID msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId);  // vtable slot 15
        virtual uControl* getOwner() const;  // vtable slot 11
        virtual void setOwner(uControl* pOwner);  // vtable slot 12
    private:
        uControl* mpOwner;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
}  // namespace nNetBase

inline void* nNetBase::cNetCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetBase::cNetCtrl::cNetCtrl() {
    this->mpOwner = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* nNetBase::cNetCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetBase::cNetCtrl::DTI)->memAlloc(sz, align, ::nNetBase::cNetCtrl::DTI.::MtDTI::getID());
}

inline void nNetBase::cNetCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetBase::cNetCtrl::DTI)->memFree(p_addr);
}
