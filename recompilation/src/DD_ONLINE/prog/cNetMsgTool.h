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
namespace nNetMsgData { namespace ToolBase { struct stMsgToolBaseData; } }
namespace nNetMsgData { namespace ToolEasy { struct stMsgToolEasyData; } }
namespace nNetMsgData { namespace ToolNormal { struct stMsgToolNormalData; } }
class sToolExt;

// Declarations
namespace nNetMsg { class cNetMsgToolBase; }
namespace nNetMsg { class cNetMsgToolEasy; }
namespace nNetMsg { class cNetMsgToolNormal; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetMsg {
    class cNetMsgToolBase : public nNetMsg::cNetMsgBase
    {
        friend class nNetMsg::cNetMsgToolEasy;
        friend class nNetMsg::cNetMsgToolNormal;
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
        cNetMsgToolBase();
        virtual ~cNetMsgToolBase();
        virtual bool sendMessage(sToolExt& rTool);  // vtable slot 9
        virtual bool receiveMessage(sToolExt& rTool);  // vtable slot 10
    private:
        nNetMsgData::ToolBase::stMsgToolBaseData* mpMsgToolBaseData;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgToolEasy : public nNetMsg::cNetMsgToolBase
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
        cNetMsgToolEasy();
        virtual ~cNetMsgToolEasy() {}
        virtual bool sendMessage(sToolExt& rTool);  // vtable slot 9
        virtual bool receiveMessage(sToolExt& rTool);  // vtable slot 10
        bool receiveMsgToolDamageProfileStart(sToolExt& rTool, nNetMsgData::ToolEasy::stMsgToolEasyData* pMsg);
        bool receiveMsgToolDamageProfileEnd(sToolExt& rTool, nNetMsgData::ToolEasy::stMsgToolEasyData* pMsg);
        bool receiveMsgToolDamageProfileNode(sToolExt& rTool, nNetMsgData::ToolEasy::stMsgToolEasyData* pMsg);
    private:
        nNetMsgData::ToolEasy::stMsgToolEasyData* mpMsgToolEasyData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgToolNormal : public nNetMsg::cNetMsgToolBase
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
        cNetMsgToolNormal();
        virtual ~cNetMsgToolNormal() {}
        virtual bool sendMessage(sToolExt& rTool);  // vtable slot 9
        virtual bool receiveMessage(sToolExt& rTool);  // vtable slot 10
    private:
        bool sendMsgToolBase(sToolExt& rTool);
        bool sendMsgToolPawnSet(sToolExt& rTool);
        bool receiveMsgToolBase(sToolExt& rTool);
        bool receiveMsgToolPawnSet(sToolExt& rTool);
    private:
        nNetMsgData::ToolNormal::stMsgToolNormalData* mpMsgToolNormalData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cNetMsgToolBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgToolBase::cNetMsgToolBase() {
}

inline void* nNetMsg::cNetMsgToolEasy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgToolEasy::cNetMsgToolEasy() {
}

inline void* nNetMsg::cNetMsgToolNormal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgToolNormal::cNetMsgToolNormal() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline nNetMsg::cNetMsgToolBase::~cNetMsgToolBase() {
    // unproven
}

inline void* nNetMsg::cNetMsgToolEasy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgToolEasy::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgToolEasy::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgToolEasy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgToolEasy::DTI)->memFree(p_addr);
}

inline void* nNetMsg::cNetMsgToolNormal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgToolNormal::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgToolNormal::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgToolNormal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgToolNormal::DTI)->memFree(p_addr);
}
