#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nHuman.h"
#include "sGUIExt.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjTexture;
class cGUIUtility;
class cMenuDialogFlow;
class rGUI;
class rSoundRequest;
class sEventManager;
class sGUIExt;
class sScenario;
class uGUIAchievement;
class uGUIAreaMaster;
class uGUIBazaar;
class uGUIBoxGachaInfo;
class uGUICaplinkFriendList;
class uGUICaplinkMenuBase;
class uGUICaplinkProfileEdit;
class uGUICaplinkTrophyReceive;
class uGUIClanShop;
class uGUIGPShop;
class uGUIGameMenu;
class uGUIItemBase01;
class uGUIJobOrbTree;
class uGUINewspaper;
class uGUINpcWindow;
class uGUIOption;
class uGUIPPShopBuy;
class uGUIPSStore;
class uGUIQuestBoard;
class uGUIQuestDelivery;
class uGUIQuestList;
class uGUIRetry;
class uGUIRimWarp;
class uGUISkill;

// Declarations
class uGUISystemMsg;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUISystemMsg : public uGUIBase
{
    friend class cGUIUtility;
    friend class cMenuDialogFlow;
    friend class sEventManager;
    friend class sGUIExt;
    friend class sScenario;
    friend class uGUIAchievement;
    friend class uGUIAreaMaster;
    friend class uGUIBazaar;
    friend class uGUIBoxGachaInfo;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkMenuBase;
    friend class uGUICaplinkProfileEdit;
    friend class uGUICaplinkTrophyReceive;
    friend class uGUIClanShop;
    friend class uGUIGPShop;
    friend class uGUIGameMenu;
    friend class uGUIItemBase01;
    friend class uGUIJobOrbTree;
    friend class uGUINewspaper;
    friend class uGUIOption;
    friend class uGUIPPShopBuy;
    friend class uGUIPSStore;
    friend class uGUIQuestBoard;
    friend class uGUIQuestDelivery;
    friend class uGUIQuestList;
    friend class uGUIRetry;
    friend class uGUIRimWarp;
    friend class uGUISkill;
public:
    enum EXIT_FUNC_TYPE
    {
        EXIT_FUNC_END = 0,
        EXIT_FUNC_STOP = 1,
    };
    enum
    {
        ERRTYPE_NONE = 0,
        ERRTYPE_WARNING = 1,
        ERRTYPE_ERROR = 2,
    };
    enum
    {
        MODE_DEFAULT = 0,
        MODE_LIST = 1,
        MODE_YON = 2,
        MODE_MAX = 3,
    };
    enum
    {
        SKIPTYPE_BUTTON = 0,
        SKIPTYPE_COUNT = 1,
        SKIPTYPE_COUNT_BUTTON = 2,
    };
    enum
    {
        CHOICEPOS_ERROR = -3,
        CHOICEPOS_CANCEL = -2,
        CHOICEPOS_NONE = -1,
    };
    enum
    {
        INSTYON_YES = 0,
        INSTYON_NO = 1,
        INSTYON_NUM = 2,
    };
    enum
    {
        INPUTEVENT_CANCEL = 66,
        INPUTEVENT_DECIDE = 67,
        INPUTEVENT_LIST_MOVE = 68,
    };
public:
    class MyDTI;
    class cPageInfo;
    class cChoiceInfo;
    struct stReserveSE;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cChoiceInfo : public MtObject
    {
        friend class uGUINpcWindow;
        friend class uGUISystemMsg;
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
        cChoiceInfo();
        virtual ~cChoiceInfo();
        void setMsg(MT_CTSTR msg);
        MT_CTSTR getMsg();
        void setErrorMsg(MT_CTSTR msg);
        MT_CTSTR getErrorMsg();
    public:
        u32 mSdlId;  // offset: 0x8
        u32 mJobId;  // offset: 0xc
        bool mIsEnable;  // offset: 0x10
        bool mIsDispLv;  // offset: 0x11
        uGUIBase::cMsgAnalyzer mMAWMsg;  // offset: 0x18
    private:
        MT_CHAR mMsg[256];  // offset: 0xc0
        MtStringEx<128> mErrorMsg;  // offset: 0x1c0
    public:
        static MyDTI DTI;
    };
public:
    struct stReserveSE
    {
    public:
        stReserveSE();
    public:
        u32 seID;  // offset: 0x0
        sGUIExt::cSEPlayer sound;  // offset: 0x8
    };
public:
    class cPageInfo : public MtObject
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
        cPageInfo();
        virtual ~cPageInfo();
        void initChoicePos();
    public:
        MT_CHAR mText[2048];  // offset: 0x8
        MT_CHAR mChoiceTitle[256];  // offset: 0x808
        MtTypedArray<uGUISystemMsg::cChoiceInfo> mArrayChoiceInfo;  // offset: 0x908
        s32 mChoicePos;  // offset: 0x928
        s32 mCancelChoicePos;  // offset: 0x92c
        s32 mDefaultChoicePos;  // offset: 0x930
        uGUIBase::cMsgAnalyzer mMAWText;  // offset: 0x938
        uGUIBase::cMsgAnalyzer mMAWCTitle;  // offset: 0x9e0
        static MyDTI DTI;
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
    uGUISystemMsg(u32 errType, u32 baseInitFlags, bool isChatSubMenu);
    virtual ~uGUISystemMsg();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void setSE(nGUIExt::MSG_REASON reason, u32 seId, rSoundRequest* pRes);
    void setSerialNo(u32 uSerialNo);
    u32 getSerialNo();
    void setMode(u32 uMode);
    u32 getMode();
    void setSkipType(u32 uSkipType);
    u32 getSkipType();
    void setCntSkipChk(f32 fCnt);
    f32 getCntSkipChk();
    void setCntSkipRevChk(f32 fCnt);
    f32 getCntSkipRevChk();
    void setText(MT_CTSTR pText, s32 sPage);
    void setTextReal(MT_CTSTR pText, s32 sPage);
    void addText(MT_CTSTR pText, s32 sPage);
    MT_CTSTR getText(s32 sPage);
    void addPageInfo(MT_CTSTR msg);
    bool isFinalPage();
    u32 getFinalPageIdx();
    void setChoiceTitle(MT_CTSTR msg, s32 sPage);
    void addChoiceInfo(MT_CTSTR msg, u32 uScheduleId, nHuman::JOB_ENUM job, s32 sPage, bool isDispLv);
    void setChoiceEnable(u32 idx, bool isEnable, s32 sPage);
    void setChoiceErrorMsg(u32 idx, MT_CTSTR pErrorMsg, s32 sPage);
    s32 getChoicePos(s32 sPage);
    void setCancelChoicePos(s32 sCancelChoicePos, s32 sPage);
    void setCancelChoiceOff(bool isOff);
    void setDefaultChoicePos(s32 sDefaultChoicePos, s32 sPage);
    u32 getErrType();
    u32 getCurrentPage();
    void setEnableCloseBtn(bool);
    bool isEnableCloseBtn();
    void setPointerPosPrio(u32 uPrio);
    u32 getPointerPosPrio();
    void setMsgAnalyzeWorkText(u32 uIdx, MT_CTSTR pMsg, s32 sPage);
    void setMsgAnalyzeWorkText(u32 uIdx, s32 sNum, s32 sPage);
    void setMsgAnalyzeWorkChoiceTitle(u32 uIdx, MT_CTSTR pMsg, s32 sPage);
    void setMsgAnalyzeWorkChoiceTitle(u32 uIdx, s32 sNum, s32 sPage);
    void setMsgAnalyzeWorkChoiceMsg(u32 uIdx, MT_CTSTR pMsg, s32 sChoicePos, s32 sPage);
    void setMsgAnalyzeWorkChoiceMsg(u32 uIdx, s32 sNum, s32 sChoicePos, s32 sPage);
    void setAnalyzeMsg(bool isAnalyze);
    void exit();
    void setExitFunc(EXIT_FUNC_TYPE exitFuncType);
    bool isStop() const;
    void restart();
    void updateWindowActiveBar();
    void setMoveAsMenu(bool is_menu);
    bool isMoveAsMenu();
    virtual void updateDisp(bool bInit);  // vtable slot 91
private:
    void updateInit();
    void updateExit();
    void updateStop();
protected:
    virtual void updateWait();  // vtable slot 92
    virtual void createListCtrl();  // vtable slot 93
    virtual u32 evCtrlListMove(cControl::Message* msg);  // vtable slot 94
    virtual u32 evCtrlListDecide(cControl::Message* msg);  // vtable slot 95
    virtual u32 evCtrlListCancel(cControl::Message* msg);  // vtable slot 96
    void evListMove();
    void evListDecide();
    void evListCancel();
    cControl* getListCtrl();
    s32 getEnablePage(s32 sPage);
    virtual void setPointerPriority(u32 uPrio);  // vtable slot 97
    void callSe(nGUIExt::MSG_REASON Key);
    void callDecideSe();
    virtual void setFocusForActiveBar(bool IsActive);  // vtable slot 82
private:
    bool evCtrlScrollList(cControl::Message* msg);
    void initScrollList();
    u32 updateScrollList();
    void showScrollListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideScrollListItem(uGUIBase::cScrollListItemBase* pItemBase);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cGUIInstAnimation* mpInstLine;  // offset: 0x8d0
    u32 mErrType;  // offset: 0x8d8
    f32 mDistMsgToLine;  // offset: 0x8dc
    f32 mDistLineToList;  // offset: 0x8e0
    uGUIBase::cReferenceUICloseBtn mCloseBtn;  // offset: 0x8e8
    bool mReqUpdateDisp;  // offset: 0x940
protected:
    cGUIInstAnimation* mpInstSkip;  // offset: 0x948
    cGUIObjTexture* mpObjSkip;  // offset: 0x950
    cGUIObjMessage* mpObjText;  // offset: 0x958
    cGUIObjPolygon* mpObjWndwBgC;  // offset: 0x960
    cGUIObjPolygon* mpObjWndwBgB;  // offset: 0x968
    cGUIObjPolygon* mpObjMask;  // offset: 0x970
    cGUIInstNull* mpInstNullListRoot;  // offset: 0x978
    cGUIInstNull* mpInstNullChoice[12];  // offset: 0x980
    cGUIInstAnimation* mpInstAnimChoice[12];  // offset: 0x9e0
    cGUIObjMessage* mpObjMsgChoiceInfo[12];  // offset: 0xa40
    cGUIObjPolygon* mpObjPolyChoiceInfoMO[12];  // offset: 0xaa0
    uGUIBase::cReferenceUIIconQuest mIconQuest[12];  // offset: 0xb00
    uGUIBase::cReferenceUIIconJob mIconJob[12];  // offset: 0x1580
    uGUIBase::cReferenceUIButton mBtnY;  // offset: 0x19a0
    uGUIBase::cReferenceUIButton mBtnN;  // offset: 0x1b30
    uGUIBase::cAdjustableWindow mWindow;  // offset: 0x1cc0
    u32 mSerialNo;  // offset: 0x1d60
    u32 mMode;  // offset: 0x1d64
    MtTypedArray<cPageInfo> mArrayPageInfo;  // offset: 0x1d68
    u32 mCurrentPage;  // offset: 0x1d88
    cControl* mpCtrl;  // offset: 0x1d90
    uGUIBase::cHorizontalList* mpCtrlYoN;  // offset: 0x1d98
    u32 mSkipType;  // offset: 0x1da0
    u32 mPointerPosPrio;  // offset: 0x1da4
    f32 mCntSkip;  // offset: 0x1da8
    f32 mCntSkipChk;  // offset: 0x1dac
    f32 mCntSkipRevChk;  // offset: 0x1db0
    f32 mDistList;  // offset: 0x1db4
    nDDOUtility::cArray<stReserveSE, 50> mReserveSEList;  // offset: 0x1db8
    bool mIsReserveSEUpdate;  // offset: 0x2268
    bool mIsUserSE;  // offset: 0x2269
    bool mIsCancelChoiseOff;  // offset: 0x226a
    bool mIsAnalyzeMsg;  // offset: 0x226b
    bool mIsMoveAsMenu;  // offset: 0x226c
    void(uGUIBase::*mpExitFunc)();  // offset: 0x2270
    uGUIBase::cScrollList mScrollList;  // offset: 0x2280
    uGUIBase::cScrollListItemBase mScrollDispList[12];  // offset: 0x2530
    nDDOUtility::cArray<cGUIObjNull*, 3> mActiveBarObjects;  // offset: 0x2950
public:
    static MyDTI DTI;
    static const u32 PAGEINFO_MAX = 32;
    static const u32 CHOICEINFODISP_MAX = 12;
    static const u32 DISABLE_SE = 4294967295;
protected:
    static const u32 CHOICEINFO_MAX = 64;
    static const s32 DIST_LIST = 20;
};

inline void* uGUISystemMsg::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uGUISystemMsg::getSerialNo() {
    return this->mSerialNo;
}

inline u32 uGUISystemMsg::getCurrentPage() {
    return this->mCurrentPage;
}

inline void uGUISystemMsg::setPointerPosPrio(u32 uPrio) {
    this->mPointerPosPrio = uPrio;
}

inline void uGUISystemMsg::exit() {
    if (this->mpExitFunc == static_cast<void(uGUIBase::*)()>(0)) {
        return;
    }
    this->::uGUIBase::mpCurrentFunc = this->mpExitFunc;
}

inline void* uGUISystemMsg::cPageInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUISystemMsg::cChoiceInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

#include <string.h>
inline void uGUISystemMsg::evListCancel() {
    if (mCurrentPage < mArrayPageInfo.length()) {
        cPageInfo* pPage = mArrayPageInfo.at(mCurrentPage);
        if (pPage != nullptr) {
            if (pPage->mCancelChoicePos >= 0) {
                switch (mMode) {
                    case MODE_LIST:
                        mScrollList.setListPos(pPage->mCancelChoicePos, false);
                        break;
                    case MODE_YON:
                        mpCtrlYoN->setCurrentPos(pPage->mCancelChoicePos, false);
                        break;
                }
            }
            pPage->mChoicePos = pPage->mCancelChoicePos;
        }
    }
    mCurrentPage++;
    if (mCurrentPage >= mArrayPageInfo.length()) {
        mCurrentPage = mArrayPageInfo.length() - 1;
        if (mpExitFunc != nullptr) {
            setNextFunc(mpExitFunc);
        }
    } else {
        updateDisp(true);
    }
}

inline void uGUISystemMsg::evListDecide() {
    if (mCurrentPage < mArrayPageInfo.length()) {
        cPageInfo* const pPage = mArrayPageInfo.at(mCurrentPage);
        if (pPage != nullptr) {
            const s32 choicePos = getListCtrl() != nullptr ? getListCtrl()->getCurrentPos() : 0;
            pPage->mChoicePos = choicePos;
        }
    }
    mCurrentPage++;
    if (mCurrentPage >= mArrayPageInfo.length()) {
        mCurrentPage = mArrayPageInfo.length() - 1;
        if (mpExitFunc != nullptr) {
            setNextFunc(mpExitFunc);
        }
    } else {
        updateDisp(true);
    }
}

inline void uGUISystemMsg::evListMove() {
    updateDisp(false);
}

inline s32 uGUISystemMsg::getEnablePage(s32 sPage) {
    if (sPage < 0) {
        sPage = mCurrentPage;
        if (sPage < 0 || sPage >= static_cast<s32>(mArrayPageInfo.length())) {
            return -1;
        }
    } else if (static_cast<s32>(mArrayPageInfo.length()) <= sPage) {
        return -1;
    }
    return sPage;
}

inline u32 uGUISystemMsg::getErrType() {
    return mErrType;
}

inline cControl* uGUISystemMsg::getListCtrl() {
    cControl* control;
    switch (mMode) {
    case MODE_LIST:
        control = mScrollList.getCtrl();
        break;
    case MODE_YON:
        control = mpCtrlYoN;
        break;
    default:
        control = mpCtrl;
        break;
    }
    return control;
}

inline void uGUISystemMsg::setAnalyzeMsg(bool isAnalyze) {
    mIsAnalyzeMsg = isAnalyze;
}

inline void uGUISystemMsg::setCntSkipChk(f32 fCnt) {
    mCntSkipChk = fCnt;
}

inline void uGUISystemMsg::setCntSkipRevChk(f32 fCnt) {
    mCntSkipRevChk = fCnt;
}

inline void uGUISystemMsg::setMode(u32 uMode) {
    mMode = uMode;
}

inline void uGUISystemMsg::setSerialNo(u32 uSerialNo) {
    mSerialNo = uSerialNo;
}

inline void uGUISystemMsg::setSkipType(u32 uSkipType) {
    mSkipType = uSkipType;
}

inline uGUISystemMsg::cChoiceInfo::cChoiceInfo() {
    mSdlId = 0u;
    mJobId = 0u;
    mIsEnable = true;
    mIsDispLv = false;
    memset(mMsg, 0, sizeof(mMsg));
}

inline MtAllocator* uGUISystemMsg::cChoiceInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::cChoiceInfo::DTI);
}

inline MT_CTSTR uGUISystemMsg::cChoiceInfo::getErrorMsg() {
    return mErrorMsg;
}

inline MT_CTSTR uGUISystemMsg::cChoiceInfo::getMsg() {
    // unproven
    return mMsg;
}

inline void uGUISystemMsg::cChoiceInfo::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::cChoiceInfo::DTI)->memFree(p_addr);
}

inline void* uGUISystemMsg::cChoiceInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUISystemMsg::cChoiceInfo::DTI.getID());
}

inline void uGUISystemMsg::cChoiceInfo::setErrorMsg(MT_CTSTR msg) {
    u32& length = *reinterpret_cast<u32*>(&mErrorMsg);
    char* const str = reinterpret_cast<char*>(&mErrorMsg) + 0x4;
    if (msg == nullptr) {
        str[0] = 0;
        length = 0;
    } else if (str != msg) {
        const s32 len = strlen(msg);
        length = len <= 127 ? len : 127;
        if (length != 0) {
            memcpy(str, msg, length);
            str[length] = 0;
        } else {
            str[0] = 0;
        }
    }
}

inline void uGUISystemMsg::cChoiceInfo::setMsg(MT_CTSTR msg) {
    memset(mMsg, 0, sizeof(mMsg));
    snprintf(mMsg, sizeof(mMsg) - 1, msg);
}

inline uGUISystemMsg::cPageInfo::cPageInfo() {
    memset(mText, 0, sizeof(mText));
    memset(mChoiceTitle, 0, sizeof(mChoiceTitle));
    mArrayChoiceInfo.deleteAll(true);
    mArrayChoiceInfo.reserve(64u);
    mChoicePos = -1;
    mCancelChoicePos = -2;
    mDefaultChoicePos = 0;
}

inline MtAllocator* uGUISystemMsg::cPageInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::cPageInfo::DTI);
}

inline void* uGUISystemMsg::cPageInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUISystemMsg::cPageInfo::DTI.getID());
}

inline MtAllocator* uGUISystemMsg::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::DTI);
}

inline void uGUISystemMsg::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::DTI)->memFree(p_addr);
}

inline void uGUISystemMsg::cPageInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUISystemMsg::cPageInfo::DTI)->memFree(p_addr);
}
