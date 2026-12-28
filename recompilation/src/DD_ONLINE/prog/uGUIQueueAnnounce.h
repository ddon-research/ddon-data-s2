#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "sGUIExt.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cDraw;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjChildAnimationRoot;
class cGUIObjColorAdjust;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjTexture;
class rGUI;

// Declarations
class uGUIQueueAnnounce;
class uGUIQueueAnnounceCaution;
class uGUIQueueAnnouncePawn;
class uGUIQueueAnnounceQuest;
class uGUIQueueAnnounceQuestAllClear;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIQueueAnnounce : public uGUIBase
{
public:
    enum TYPE
    {
        TYPE_MAIN = 0,
        TYPE_SUB = 1,
        TYPE_BOARD = 2,
        TYPE_CLAN = 3,
        TYPE_GROUND = 4,
        TYPE_END = 5,
        TYPE_TUTORIAL = 6,
        TYPE_NUM = 7,
        TYPE_NONE = 7,
    };
    enum STATE
    {
        STATE_ACCEPT = 0,
        STATE_CANCEL = 1,
        STATE_CLEAR = 2,
        STATE_FAILED = 3,
        STATE_UPDATE = 4,
        STATE_DISCOVER = 5,
        STATE_PARTY_REWARD = 6,
        STATE_ALL_CLEAR = 7,
        STATE_START = 8,
        STATE_EX_UPDATE = 9,
        STATE_END = 10,
        STATE_CAUTION = 11,
        STATE_CLEAR_CAUTION = 12,
        STATE_WARNING = 13,
        STATE_CLEAR_WARNING = 14,
        STATE_PAWN_RESCUE_START = 15,
        STATE_PAWN_RESURRECTION = 16,
        STATE_PAWN_RESCUE_CLEAR = 17,
        STATE_PAWN_RESCUE_FAILED = 18,
        STATE_PAWN_LOST = 19,
        STATE_STAGE_START = 20,
        STATE_STAGE_CLEAR = 21,
        STATE_NEXT_STAGE = 22,
        STATE_JOB_LVUP = 23,
        STATE_CRAFT_LVUP = 24,
        STATE_NUM = 25,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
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
    uGUIQueueAnnounce();
    virtual ~uGUIQueueAnnounce();
    void setType(u32 uType);
    void setState(u32 uState);
    void setName(MT_CTSTR str);
    void setInfo(MT_CTSTR str);
    void setNumber(s32 number);
    void setScheduleId(u32 ScheduleId);
    bool isFadeOut() const;
    virtual void kill();  // vtable slot 16
protected:
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    void updateExit();
    void requestSE();
protected:
    rGUI* mpGUIRes;  // offset: 0x8c8
    TYPE mType;  // offset: 0x8d0
    STATE mState;  // offset: 0x8d4
    MtStringEx<256> mName;  // offset: 0x8d8
    MtStringEx<256> mInfo;  // offset: 0x9dc
    s32 mNumber;  // offset: 0xae0
    u32 mScheduleId;  // offset: 0xae4
    f32 mFadeCount;  // offset: 0xae8
    f32 mFadeCountChk;  // offset: 0xaec
    bool mIsFadeOut;  // offset: 0xaf0
public:
    static MyDTI DTI;
};

class uGUIQueueAnnounceCaution : public uGUIQueueAnnounce
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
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
    uGUIQueueAnnounceCaution();
    virtual ~uGUIQueueAnnounceCaution();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
private:
    void updateInit();
    void updateIn();
    void updateWait();
    void updateOut();
    void updateDisp();
private:
    f32 mFadeCount;  // offset: 0xaf4
    f32 mFadeCountChk;  // offset: 0xaf8
    cGUIInstNull* mpINST_Null_all;  // offset: 0xb00
    cGUIInstAnimation* mpINST_anim;  // offset: 0xb08
    cGUIObjMessage* mpOBJ_msg_announce_m_announce;  // offset: 0xb10
public:
    static MyDTI DTI;
};

class uGUIQueueAnnouncePawn : public uGUIQueueAnnounce
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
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
    uGUIQueueAnnouncePawn();
    virtual ~uGUIQueueAnnouncePawn();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
protected:
    virtual void moveAfter();  // vtable slot 10
private:
    void updateInit();
    void updateIn();
    void updateWait();
    void updateOut();
    void setFixFrame();
private:
    f32 mFrameCount;  // offset: 0xaf4
    f32 mFrameCountMax;  // offset: 0xaf8
    cGUIInstNull* mpINST_Null_all;  // offset: 0xb00
    cGUIInstAnimation* mpINST_fix_pawn;  // offset: 0xb08
    cGUIInstAnimation* mpINST_msg_fix_anounce;  // offset: 0xb10
    cGUIObjMessage* mpOBJ_msg_fix_anounce_m_anounce;  // offset: 0xb18
    cGUIObjNull* mpOBJ_msg_fix_anounce_f_Null;  // offset: 0xb20
    cGUIObjColorAdjust* mpOBJ_msg_fix_anounce_f_ColorAdjust00;  // offset: 0xb28
    cGUIObjColorAdjust* mpOBJ_msg_fix_anounce_f_ColorAdjust01;  // offset: 0xb30
    cGUIObjColorAdjust* mpOBJ_fix_pawn_f_ColorAdjust00;  // offset: 0xb38
    cGUIObjChildAnimationRoot* mpOBJ_fix_pawn_f_pawnfont00;  // offset: 0xb40
    cGUIObjChildAnimationRoot* mpOBJ_fix_pawn_f_pawnfont01;  // offset: 0xb48
    cGUIObjChildAnimationRoot* mpOBJ_fix_pawn_f_pawnfont02;  // offset: 0xb50
    cGUIObjTexture* mpOBJ_fix_pawn_f_pawnfont00_f_num;  // offset: 0xb58
    cGUIObjTexture* mpOBJ_fix_pawn_f_pawnfont01_f_num;  // offset: 0xb60
    cGUIObjTexture* mpOBJ_fix_pawn_f_pawnfont02_f_num;  // offset: 0xb68
    cGUIObjMessage* mpOBJ_fix_pawn_f_pawnfont00_m_num;  // offset: 0xb70
    cGUIObjMessage* mpOBJ_fix_pawn_f_pawnfont01_m_num;  // offset: 0xb78
public:
    static MyDTI DTI;
};

class uGUIQueueAnnounceQuest : public uGUIQueueAnnounce
{
public:
    class MyDTI;
    struct stIconItem;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stIconItem
    {
    public:
        cGUIInstNull* pInstNull;  // offset: 0x0
        uGUIBase::cReferenceUIIconItemCharges mIconItem;  // offset: 0x10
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
    uGUIQueueAnnounceQuest();
    virtual ~uGUIQueueAnnounceQuest();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    void setPos(MtVector3&);
    MtVector3 getPos();
    void setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData);
private:
    void updateInit();
    void updateIn();
    void updateWait();
    void updateOut();
    void updateDisp();
    virtual void evEnd();  // vtable slot 48
    void setupReward();
    void setupItem(u32 uItemNo, bool bIsClose, bool bIsCharges);
private:
    cGUIInstNull* mpINST_Null_questanounce;  // offset: 0xaf8
    cGUIInstAnimation* mpINST_msg_fix_quest;  // offset: 0xb00
    cGUIObjMessage* mpOBJ_msg_quest_m_questname;  // offset: 0xb08
    cGUIObjMessage* mpOBJ_msg_quest_m_questlog;  // offset: 0xb10
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_local00;  // offset: 0xb18
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_local01;  // offset: 0xb20
    cGUIObjColorAdjust* mpOBJ_msg_fix_quest_ColorAdjust_font;  // offset: 0xb28
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_ef;  // offset: 0xb30
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_crest;  // offset: 0xb38
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_bg02;  // offset: 0xb40
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_bg04;  // offset: 0xb48
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_reward;  // offset: 0xb50
    cGUIInstNull* mpInstNullItems;  // offset: 0xb58
    cGUIInstNull* mpInstNullIconItem;  // offset: 0xb60
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_base01;  // offset: 0xb68
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_base03;  // offset: 0xb70
    u32 mItemNum;  // offset: 0xb78
    f32 mIconItemOfsX;  // offset: 0xb7c
    stIconItem mIconItem[5];  // offset: 0xb80
    sGUIExt::stQueueAnnounce mQueueAnnounceData;  // offset: 0x19e0
public:
    static MyDTI DTI;
    static const u32 ITEM_MAX = 5;
};

class uGUIQueueAnnounceQuestAllClear : public uGUIQueueAnnounce
{
public:
    enum
    {
        QUEST_DISP_MAX = 4,
        QUEST_INFO_MAX = 16,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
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
    uGUIQueueAnnounceQuestAllClear();
    virtual ~uGUIQueueAnnounceQuestAllClear();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    void setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData);
private:
    void updateInit();
    void updateIn();
    void updateWait();
    void updateOut();
    void updateQuestIn();
    void updateQuestOut();
    void updateDisp();
    virtual void evEnd();  // vtable slot 48
    void setQuestName();
    bool isAnsetQueueAnnoucneData();
    void claerAnsetQueueAnnoucneData();
private:
    cGUIInstNull* mpINST_Null_questanounce;  // offset: 0xaf8
    cGUIInstAnimation* mpINST_msg_fix_quest;  // offset: 0xb00
    cGUIObjMessage* mpOBJ_msg_quest_m_questname[4];  // offset: 0xb08
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_local00;  // offset: 0xb28
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_local01;  // offset: 0xb30
    cGUIObjColorAdjust* mpOBJ_msg_fix_quest_ColorAdjust_font;  // offset: 0xb38
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_ef;  // offset: 0xb40
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_crest;  // offset: 0xb48
    cGUIObjNull* mpOBJ_msg_fix_quest_Null_reward;  // offset: 0xb50
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_bg02;  // offset: 0xb58
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_bg04;  // offset: 0xb60
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_base01;  // offset: 0xb68
    cGUIObjTexture* mpOBJ_msg_fix_quest_f_base03;  // offset: 0xb70
    sGUIExt::stQueueAnnounce mQueueAnnounceData[16];  // offset: 0xb78
public:
    static MyDTI DTI;
};

inline void* uGUIQueueAnnounce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIQueueAnnounce::setScheduleId(u32 ScheduleId) {
    this->mScheduleId = ScheduleId;
}

inline void* uGUIQueueAnnounceCaution::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIQueueAnnouncePawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIQueueAnnounceQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIQueueAnnounceQuestAllClear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIQueueAnnounce::setInfo(MT_CTSTR str) {
    mInfo = str;
}

inline void uGUIQueueAnnounce::setName(MT_CTSTR str) {
    mName = str;
}

inline void uGUIQueueAnnounce::setNumber(s32 number) {
    mNumber = number;
}

inline void uGUIQueueAnnounce::setState(u32 uState) {
    mState = static_cast<STATE>(uState);
}

inline void uGUIQueueAnnounce::setType(u32 uType) {
    mType = static_cast<TYPE>(uType);
}

inline bool uGUIQueueAnnounceQuestAllClear::isAnsetQueueAnnoucneData() {
    for (u32 i = 0; i < 16; i++) {
        if (mQueueAnnounceData[i].mEnable) {
            return true;
        }
    }
    return false;
}

inline void uGUIQueueAnnounceQuestAllClear::setQuestName() {
    u32 count = 0;
    for (u32 i = 0; i < QUEST_INFO_MAX; i++) {
        if (mQueueAnnounceData[i].mEnable) {
            setObjectMessage(mpOBJ_msg_quest_m_questname[count], mQueueAnnounceData[i].mName, 0, false);
            mQueueAnnounceData[i].mEnable = false;
            count++;
            if (count >= QUEST_DISP_MAX) {
                break;
            }
        }
    }
    for (; count < QUEST_DISP_MAX; count++) {
        setObjectMessage(mpOBJ_msg_quest_m_questname[count], "", 0, false);
    }
}

inline void* uGUIQueueAnnounce::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounce::DTI)->memAlloc(sz, align, ::uGUIQueueAnnounce::DTI.::MtDTI::getID());
}

inline void uGUIQueueAnnounce::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounce::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIQueueAnnounceCaution::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceCaution::DTI);
}

inline void uGUIQueueAnnounceCaution::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceCaution::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIQueueAnnouncePawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnouncePawn::DTI);
}

inline void uGUIQueueAnnouncePawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnouncePawn::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIQueueAnnounceQuest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceQuest::DTI);
}

inline void uGUIQueueAnnounceQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceQuest::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIQueueAnnounceQuestAllClear::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceQuestAllClear::DTI);
}

inline void uGUIQueueAnnounceQuestAllClear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQueueAnnounceQuestAllClear::DTI)->memFree(p_addr);
}
