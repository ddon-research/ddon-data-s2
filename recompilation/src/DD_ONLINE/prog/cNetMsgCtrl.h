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
class cContextInterface;
class cDamageMsg;
namespace nNetMsgData { namespace CtrlAction { struct stMsgCtrlActionData; } }
namespace nNetMsgData { namespace CtrlBase { struct stMsgCtrlBaseData; } }
class uControl;
class uDDOModel;

// Declarations
namespace nNetMsg { class cNetMsgCtrlAction; }
namespace nNetMsg { class cNetMsgCtrlBase; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetMsg {
    class cNetMsgCtrlBase : public nNetMsg::cNetMsgBase
    {
        friend class nNetMsg::cNetMsgCtrlAction;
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
        cNetMsgCtrlBase();
        virtual ~cNetMsgCtrlBase();
        virtual bool sendMessage(uControl& rfCtrl);  // vtable slot 9
        virtual bool receiveMessage(uControl& rfCtrl);  // vtable slot 10
        static void receiveControlBaseCore(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlBase::stMsgCtrlBaseData* pMsgData, u32 msgId);
    private:
        nNetMsgData::CtrlBase::stMsgCtrlBaseData* mpMsgCtrlBaseData;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgCtrlAction : public nNetMsg::cNetMsgCtrlBase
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
        cNetMsgCtrlAction();
        virtual ~cNetMsgCtrlAction() {}
        virtual void setupIncludePacket(uControl& ctrl);  // vtable slot 8
        virtual bool sendMessage(uControl& rfCtrl);  // vtable slot 9
        virtual bool receiveMessage(uControl& rfCtrl);  // vtable slot 10
        static void receiveMessageCore(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, u32 msgId, u32 includePacket);
    protected:
        void pushPos(uControl& rfCtrl);
        void pushAngleY(uControl& rfCtrl);
        void pushActionNo(uControl& rfCtrl);
        static void popPos(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, bool set);
        static void popAngleY(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, bool set);
        static void popActionNo(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, bool set);
    private:
        bool sendPktBase(uControl& rfCtrl);
        bool sendPktAction(uControl& rfCtrl);
        bool sendPktCondition(uControl& rfCtrl);
        bool sendPktCliffHang(uControl& rfCtrl);
        bool sendPktEnemyClimb(uControl& rfCtrl);
        bool sendPktTarget(uControl& rfCtrl);
        bool sendPktShlDelete(uControl& rfCtrl);
        bool sendPktShlShot(uControl& rfCtrl);
        bool sendPktKillArea(uControl& rfCtrl);
        bool sendPktSafePos(uControl& rfCtrl);
        bool sendPktEnemyStatusCtrl(uControl& rfCtrl);
        bool sendPktWallClimb(uControl& rfCtrl);
        bool sendPktStateLive(uControl& rfCtrl);
        bool sendPktDamageAct(uControl& rfCtrl);
        bool sendPktEnemyWaitting(uControl& rfCtrl);
        bool sendPktEnemyStartWait(uControl& rfCtrl);
        bool sendPktCorePoint(uControl& rfCtrl);
        bool sendMsgSlaveDamage(uControl& rfCtrl);
        bool sendMsgActRescue(uControl& rfCtrl);
        bool sendMsgCatchRequest(uControl& rfCtrl);
        bool sendMsgCaughtResult(uControl& rfCtrl);
        bool sendMsgActBow(uControl& ctrl);
        bool sendMsgMasterParam(uControl& rfCtrl);
        bool sendMsgOmAction(uControl& rfCtrl, u32 msgId);
        bool sendMsgStickShlParam(uControl& rfCtrl);
        bool sendMsgCorePointSlave(uControl& rfCtrl);
        bool sendMsgOcdHolyAbsorp(uControl& rfCtrl);
        bool sendMsgCustomSkillSync(uControl& rfCtrl);
        bool sendMsgServerDamage(uControl& rfCtrl);
        bool sendMsgDamageCore(uControl& rfCtrl, const cDamageMsg* pMsg, bool isServer);
        bool sendMsgShlKillSync(uControl& ctrl);
        bool sendMsgCustomSkillChange(uControl& rfCtrl);
        bool sendMsgSoulAbsorp(uControl& rfCtrl);
        bool sendMsgShlRequestFromSlave(uControl& rfCtrl);
        static void receivePktBase(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktAction(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktCondition(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktCliffHang(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktEnemyClimb(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktTarget(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktShlDelete(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktShlShot(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktKillArea(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktSafePos(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktEnemyStatusCtrl(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktWallClimb(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktStateLive(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktDamageAct(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktEnemyWaitting(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktEnemyStartWait(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receivePktCorePoint(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgSlaveDamage(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgActRescue(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgCatchRequest(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgCaughtResult(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgActRespawn(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgActBow(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgMasterParam(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgOmAction(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, u32 msgId);
        static void receiveMsgStickShlParam(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgShlSlaveKillSend(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgShlKillSync(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgCorePointSlave(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgOcdHolyAbsorp(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgCustomSkillSync(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgCustomSkillChange(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgSoulAbsorp(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
        static void receiveMsgShlRequestFromSlave(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData);
    private:
        nNetMsgData::CtrlAction::stMsgCtrlActionData* mpMsgCtrlActionData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cNetMsgCtrlAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgCtrlAction::cNetMsgCtrlAction() {
}

inline void* nNetMsg::cNetMsgCtrlBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgCtrlBase::cNetMsgCtrlBase() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uControl.h"

inline void nNetMsg::cNetMsgCtrlAction::pushActionNo(uControl& rfCtrl) {
    s32 ActNo;
    u8 ActPrio;
    ActNo = rfCtrl.getContextInterface().getSendBuffActNo(0);
    ActPrio = rfCtrl.getContextInterface().getSendBuffActReqPrio();
    push(ActNo);
    push(ActPrio);
}

inline nNetMsg::cNetMsgCtrlBase::~cNetMsgCtrlBase() {
    // unproven
}

inline void* nNetMsg::cNetMsgCtrlAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgCtrlAction::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgCtrlAction::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgCtrlAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgCtrlAction::DTI)->memFree(p_addr);
}
