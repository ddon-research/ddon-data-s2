#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjMessage;
class cGUIObjPolygon;
class rGUI;
class rGUIMessage;
class uGUIAnnounce;
class uGUIRetrySelect;
class uGUISystemMsg;

// Declarations
class uGUIRetry;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIRetry : public uGUIBase
{
public:
    enum
    {
        DIALOG_DECIDE = 0,
        DIALOG_CANCEL = 1,
        DIALOG_NONE = 2,
    };
    enum
    {
        TYPE_DOWN = 0,
        TYPE_REVIVE_PAWN = 1,
        TYPE_REVIVE_PLAYER = 2,
        TYPE_REVIVE_LOST_PAWN = 3,
    };
public:
    class MyDTI;
    struct stItem;
    struct stCount;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stItem
    {
    public:
        stItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimIcon;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimText;  // offset: 0x10
        cGUIInstAnimation* mpInstAnimNum;  // offset: 0x18
        cGUIObjMessage* mpObjMsgText;  // offset: 0x20
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x28
        cGUIObjPolygon* mpObjPolyMouseCollision;  // offset: 0x30
        bool isEnable;  // offset: 0x38
    };
public:
    struct stCount
    {
    public:
        stCount();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsg;  // offset: 0x8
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
    uGUIRetry();
    virtual ~uGUIRetry();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
    void initDown();
    void initDownDialog();
    void restartDown();
    void initDialog(MT_CTSTR text, MT_CTSTR analyze);
    void updateDialog();
    void initRevive(u32 type);
    void initReviveDialog();
    void restartRevive();
    void hideRevive();
    void setTimer(s32 timer);
    void setText(u32 index, MT_CTSTR text, MT_CTSTR analyze, bool isDispIcon);
    void setNum(u32 index, u64 num);
    void setEnable(u32 index, bool isEnable);
    void setListSelect(s32 pos);
    u32 getListSelect();
    u32 getConfirmSelect();
    bool isDecide();
    bool isCancel();
    void resetDecideFlag();
    void reqDecideAnim();
private:
    void updateInit();
    void updateExit();
    void updateList();
    void updateConfirm();
    void updateCountDown();
    void updateHide();
    u32 evCtrlListDecide(cControl::Message* msg);
    u32 evCtrlListCancel(cControl::Message* msg);
    u32 evCtrlListMove(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    void setWindowSize(u32 list_num);
    void clearItem();
    void adjustCursor();
    bool isOpenCommunicationShortCut();
    u32 getNeedGPNum();
    bool isHaveTicket();
    void setInstPosY(cGUIInstNull* pInst, f32 pos);
    void setInstFrame(cGUIInstAnimation* pInst, f32 frame);
    void setInstPrio(cGUIInstAnimation* pInst, u32 prio);
    bool isInstVisible(cGUIInstance* pInst);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getCmnMsg(u32 index);
    MT_CTSTR getDlgMsg(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    cGUIInstNull* mpInstNull;  // offset: 0x8d8
    cGUIInstNull* mpInstNullList;  // offset: 0x8e0
    cGUIInstNull* mpInstNullCount;  // offset: 0x8e8
    cGUIInstAnimation* mpInstAnimWindow;  // offset: 0x8f0
    cGUIInstAnimation* mpInstAnimWindowFrame;  // offset: 0x8f8
    stItem mItem[5];  // offset: 0x900
    stCount mCount[2];  // offset: 0xa40
    uGUIBase::cReferenceUIChargesInfo mCharge;  // offset: 0xa60
    uGUIBase::cReferenceUIVlCursor mCursor;  // offset: 0xbc0
    uGUIBase::cVerticalList* mpListCtrl;  // offset: 0xc70
    f32 mListBasePos;  // offset: 0xc78
    u32 mType;  // offset: 0xc7c
    u32 mTimerIndex;  // offset: 0xc80
    s32 mTimer;  // offset: 0xc84
    uGUIAnnounce* mpGUIAnnounce;  // offset: 0xc88
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0xc90
    uGUIRetrySelect* mpGUISelect;  // offset: 0xc98
    u32 mDialogResult;  // offset: 0xca0
    bool mIsDecide;  // offset: 0xca4
    bool mIsCancel;  // offset: 0xca5
public:
    static MyDTI DTI;
private:
    static const u32 SELECT_MAX = 5;
    static const u32 COUNT_NUM = 2;
};

inline void* uGUIRetry::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIRetry::stItem::stItem() {
    this->isEnable = false;
    this->mpObjPolyMouseCollision = nullptr;
    this->mpObjMsgNum = nullptr;
    this->mpObjMsgText = nullptr;
    this->mpInstAnimNum = nullptr;
    this->mpInstAnimText = nullptr;
    this->mpInstAnimIcon = nullptr;
    this->mpInstNull = nullptr;
}

inline uGUIRetry::stCount::stCount() {
    this->mpObjMsg = nullptr;
    this->mpInstAnim = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUISystemMsg.h"

inline void uGUIRetry::adjustCursor() {
    const u32 t1 = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
    if (t1 < SELECT_MAX) {
        if (mItem[t1].mpInstNull != nullptr) {
            mCursor.setPosTargetY(mItem[t1].mpInstNull->getPositionY(), false);
        }
    }
}

inline u32 uGUIRetry::getConfirmSelect() {
    return mDialogResult;
}

inline u32 uGUIRetry::getListSelect() {
    return mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
}

inline MT_CTSTR uGUIRetry::getMsg(u32 index) {
    // unproven
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline bool uGUIRetry::isCancel() {
    return mIsCancel;
}

inline bool uGUIRetry::isDecide() {
    return mIsDecide;
}

inline bool uGUIRetry::isInstVisible(cGUIInstance* pInst) {
    return pInst != nullptr && pInst->isVisible();
}

inline bool uGUIRetry::isOpenCommunicationShortCut() {
    return static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == sGUIExt::cSCM::RNO0_EXEC && static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mMode == sGUIExt::cSCM::MODE_SCC;
}

inline void uGUIRetry::resetDecideFlag() {
    mIsDecide = false;
    mIsCancel = false;
}

inline void uGUIRetry::setInstPrio(cGUIInstAnimation* pInst, u32 prio) {
    if (pInst != nullptr) {
        pInst->setPriority(prio);
    }
}

inline void uGUIRetry::setListSelect(s32 pos) {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(pos, false);
    }
}

inline MtAllocator* uGUIRetry::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIRetry::DTI);
}

inline void uGUIRetry::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRetry::DTI)->memFree(p_addr);
}

inline void uGUIRetry::updateDialog() {
    if (this->mpGUISystemMsg != nullptr) {
        if (this->mpGUISystemMsg->::uGUIBase::mResult == static_cast<uGUIBase::GUI_RESULT>(1)) {
            this->mDialogResult = 1;
            if (this->mpGUISystemMsg->::uGUISystemMsg::getChoicePos(-1) == 0) {
                this->mDialogResult = 0;
            }
            if (this->mpGUISystemMsg != nullptr) {
                this->mpGUISystemMsg->::uGUIBase::mEndType = 0;
                this->mpGUISystemMsg->end();
            }
            this->mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::reqWindowActive(static_cast<uGUIBase*>(this));
        }
    } else {
        this->mDialogResult = 1;
    }
}
