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

// Declarations
namespace nNetBase { class cNetGame; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetBase {
    class cNetGame : public nNetBase::cNetBase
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
        cNetGame();
        virtual ~cNetGame();
        virtual void sendNetMessage(u32 netMsgId);  // vtable slot 13
        virtual void receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId);  // vtable slot 14
        virtual void sendNetGame(nNetMsgData::nGame::NET_MSG_ID_GAME msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId);  // vtable slot 16
        virtual void sendNetGameEasy(nNetMsgData::nGame::NET_MSG_ID_GAME_EASY kind, u32 characterId);  // vtable slot 17
    public:
        static MyDTI DTI;
    };
}  // namespace nNetBase

inline void* nNetBase::cNetGame::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetBase::cNetGame::cNetGame() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* nNetBase::cNetGame::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetBase::cNetGame::DTI)->memAlloc(sz, align, ::nNetBase::cNetGame::DTI.::MtDTI::getID());
}

inline void nNetBase::cNetGame::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetBase::cNetGame::DTI)->memFree(p_addr);
}
