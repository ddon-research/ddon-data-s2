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
namespace nNetMsgData { namespace GameBase { struct stMsgGameBaseData; } }
namespace nNetMsgData { namespace GameEasy { struct stMsgGameEasyData; } }
namespace nNetMsgData { namespace GameNormal { struct stMsgGameNormalData; } }
class sGame;

// Declarations
namespace nNetMsg { class cNetMsgGameBase; }
namespace nNetMsg { class cNetMsgGameEasy; }
namespace nNetMsg { class cNetMsgGameNormal; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetMsg {
    class cNetMsgGameBase : public nNetMsg::cNetMsgBase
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
        cNetMsgGameBase();
        virtual ~cNetMsgGameBase();
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        nNetMsgData::GameBase::stMsgGameBaseData* mpMsgGameBaseData;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgGameEasy : public nNetMsg::cNetMsgGameBase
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
        cNetMsgGameEasy();
        virtual ~cNetMsgGameEasy() {}
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        nNetMsgData::GameEasy::stMsgGameEasyData* mpMsgGameEasyData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgGameNormal : public nNetMsg::cNetMsgGameBase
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
        cNetMsgGameNormal();
        virtual ~cNetMsgGameNormal() {}
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        bool sendMsgGameStage(sGame& rfGame);
        bool sendMsgGameReviveStock(sGame& rfGame);
        bool sendMsgGamePawnMessage(sGame& rGame);
        bool sendMsgGameFlag(sGame& rfGame);
        bool sendMsgGameSetEmDie(sGame& rfGame);
        bool sendMsgGameOpenDoor(sGame& rfGame);
        bool sendMsgGameFreeMarker(sGame& rfGame);
        bool sendMsgGameLostReturnReq(sGame& rfGame);
        bool sendMsgGamePawnOrder(sGame& rGame);
        bool receiveMsgGameStage(sGame& rfGame);
        bool receiveMsgGameReviveStock(sGame& rfGame);
        bool receiveMsgGamePawnMessage(sGame& rGame);
        bool receiveMsgGameFlag(sGame& rfGame);
        bool receiveMsgGameSetEmDie(sGame& rfGame);
        bool receiveMsgGameOpenDoor(sGame& rfGame);
        bool receiveMsgGameFreeMarker(sGame& rfGame);
        bool receiveMsgGameLostReturnReq(sGame& rfGame);
        bool receiveMsgGamePawnOrder(sGame& rGame);
    private:
        nNetMsgData::GameNormal::stMsgGameNormalData* mpMsgGameNormalData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cNetMsgGameBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameBase::cNetMsgGameBase() {
}

inline void* nNetMsg::cNetMsgGameEasy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameEasy::cNetMsgGameEasy() {
}

inline void* nNetMsg::cNetMsgGameNormal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameNormal::cNetMsgGameNormal() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* nNetMsg::cNetMsgGameEasy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameEasy::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgGameEasy::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgGameEasy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameEasy::DTI)->memFree(p_addr);
}

inline void* nNetMsg::cNetMsgGameNormal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameNormal::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgGameNormal::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgGameNormal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameNormal::DTI)->memFree(p_addr);
}
