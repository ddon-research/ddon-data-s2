#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class rGUI;
class rGUIMessage;

// Declarations
class uGUIClock;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIClock : public uGUIBase
{
public:
    enum COUNT_TYPE
    {
        COUNT_TYPE_NONE = 0,
        COUNT_TYPE_INVITE = 1,
        COUNT_TYPE_INVITE_MEMBER = 2,
        COUNT_TYPE_QUICK = 3,
        COUNT_TYPE_ENTRY = 4,
    };
    enum GUICLOCK_COMMUSTATUS
    {
        COMMUSTATUS_GREEN = 0,
        COMMUSTATUS_GREEN_CHK = 1,
        COMMUSTATUS_YELLOW = 2,
        COMMUSTATUS_YELLOW_CHK = 3,
        COMMUSTATUS_RED = 4,
        COMMUSTATUS_RED_CHK = 5,
    };
public:
    class MyDTI;
    struct stGUIClockInst;
    struct stGUIClockObj;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stGUIClockInst
    {
    public:
        cGUIInstNull* Null;  // offset: 0x0
        cGUIInstNull* Null_all;  // offset: 0x8
        cGUIInstAnimation* msg_mail;  // offset: 0x10
        cGUIInstAnimation* msg_info;  // offset: 0x18
        cGUIInstAnimation* msg_time;  // offset: 0x20
        cGUIInstAnimation* msg_type;  // offset: 0x28
        cGUIInstAnimation* msg_server;  // offset: 0x30
        cGUIInstAnimation* indicator;  // offset: 0x38
        cGUIInstAnimation* fix_online;  // offset: 0x40
        cGUIInstAnimation* msg_count[2];  // offset: 0x48
    };
public:
    struct stGUIClockObj
    {
    public:
        cGUIObjMessage* msg_notice;  // offset: 0x0
        cGUIObjMessage* msg_type;  // offset: 0x8
        cGUIObjMessage* msg_time;  // offset: 0x10
        cGUIObjMessage* msg_server;  // offset: 0x18
        cGUIObjMessage* msg_info;  // offset: 0x20
        cGUIObjMessage* msg_count_m_time[2];  // offset: 0x28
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
    uGUIClock();
    virtual ~uGUIClock();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    void updateInit();
    void updateWait();
    void updateExit();
    void updateDisp();
    void dispTime();
    void dispMail();
    void dispInfo();
    void dispServer();
    void dispPop();
    void dispCount();
    void startCount(COUNT_TYPE type);
    void moveCount(u32 id);
    void endCount(u32 id);
    bool checkMoveCount(COUNT_TYPE type);
    u32 convCommuStatus(u32 idx);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    stGUIClockInst mGUIClockInst;  // offset: 0x8d8
    stGUIClockObj mGUIClockObj;  // offset: 0x930
    u32 mOldHour;  // offset: 0x968
    u32 mOldMin;  // offset: 0x96c
    u32 mOldInfoNum;  // offset: 0x970
    u32 mOldMailNum;  // offset: 0x974
    u32 mOldNewsNum;  // offset: 0x978
    COUNT_TYPE mCountType[2];  // offset: 0x97c
    uGUIBase::cReferenceUIIconOnlineStatus mIconOnlineStatus;  // offset: 0x988
public:
    static MyDTI DTI;
private:
    static const u32 MAX_COUNT_NUM = 2;
};

inline void* uGUIClock::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"

inline u32 uGUIClock::convCommuStatus(u32 idx) {
    u32 tbl[] = {0xf4246, 0xf4245, 0xf4247, 0xf4244, 0xf4248, 0xf4242};
    return tbl[idx];
}

inline void uGUIClock::dispMail() {
    u32 mailNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getUnreadMailNum();
    if (mailNum == 0) {
        mOldMailNum = 0;
        mGUIClockInst.msg_mail->setVisible(false);
    } else {
        if (mailNum != mOldMailNum) {
            mGUIClockInst.msg_mail->setVisible(true);
            mOldMailNum = mailNum;
        }
    }
}

inline void uGUIClock::dispPop() {
    if (mGUIClockInst.indicator == nullptr) {
        return;
    }
    const cCharacterData::stOptionData& option_data = sGame::getInstance()->getCharData()->mCharData.mOption;
    if (!option_data.mIsClockDispPing) {
        mGUIClockInst.indicator->setVisible(false);
        return;
    }
    mGUIClockInst.indicator->setVisible(true);
    u32 idx = 0;
    s32 rtt = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAverageRTT();
    if (rtt == 0) {
        idx = 5;
    } else if (rtt <= 300) {
        idx = 0;
    } else if (rtt <= 500) {
        idx = 2;
    } else {
        idx = 4;
    }
    mGUIClockInst.indicator->setSequenceId(convCommuStatus(idx));
}

inline void uGUIClock::dispServer() {
    if (mGUIClockObj.msg_server == nullptr || mGUIClockObj.msg_server->getDTI() != cGUIObjMessage::DTI) {
        return;
    }
    const cCharacterData::stOptionData& option_data = sGame::getInstance()->getCharData()->mCharData.mOption;
    if (!option_data.mIsClockDispCh) {
        mGUIClockInst.msg_server->setVisible(false);
    } else {
        mGUIClockInst.msg_server->setVisible(true);
    }
}

inline MtAllocator* uGUIClock::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClock::DTI);
}

inline void uGUIClock::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClock::DTI)->memFree(p_addr);
}
