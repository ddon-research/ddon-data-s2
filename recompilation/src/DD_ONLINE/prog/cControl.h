#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "nGUIExt.h"
#include "../../generated/shared/nKeyCustom.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtString;
class cGUIControlMgr;
class cGUIInstance;
class cGUIObject;
class cGUIPageList;
class cMenuPawnReqMenu;
class cTalkStateClanBaseManage;
class cTalkStatePartyMake;
namespace nInputTextKeyboardHook { struct Keycode; }
class uGUIAreaMaster;
class uGUIArisenCardPop;
class uGUIArisenCardPopPawn;
class uGUIBase;
class uGUIBazaarHistory;
class uGUIBazaarItemSearch;
class uGUIBazaarPopBuy;
class uGUIBazaarPopItemList;
class uGUIBazaarPopPriceSetting;
class uGUIBoxGachaInfo;
class uGUIBrowserBG;
class uGUICapLogo;
class uGUICaplinkChat;
class uGUICaplinkFilter;
class uGUICaplinkFriendList;
class uGUICaplinkImageSelect;
class uGUICaplinkMailNotice;
class uGUICaplinkMessage;
class uGUICaplinkProfile;
class uGUICaplinkProfileEdit;
class uGUICaplinkTag;
class uGUICaplinkTalk;
class uGUICaplinkTopMenu;
class uGUICaplinkTrophyList;
class uGUICaplinkTrophyReceive;
class uGUICaplinkTrophyTop;
class uGUICharaEditPartsWrap;
class uGUICharacter;
class uGUICharacterEdit;
class uGUICharacterEditPopCard;
class uGUICharacterSelect;
class uGUIChat;
class uGUIContentsBoard;
class uGUICraft;
class uGUIDialogTextBox;
class uGUIDogmaOrb;
class uGUIEmblemEdit;
class uGUIEntryBoard;
class uGUIEntryBoardInfo;
class uGUIEntryBoardPopRecruit;
class uGUIEntryBoardRecruit;
class uGUIFreeGroupChat;
class uGUIGPConfirm;
class uGUIGPShopDialog;
class uGUIGameMenu;
class uGUIGiveAndTake;
class uGUIInfo;
class uGUIItemAppraise;
class uGUIItemBaggageEx;
class uGUIItemKeyItem01;
class uGUIJobExam;
class uGUIJobMaster;
class uGUIJobOrbTree;
class uGUIJobSelect;
class uGUIJobSelectCommon;
class uGUIKeyConfig;
class uGUILoginBonus;
class uGUIMail;
class uGUIMailCreate;
class uGUIMailDetail;
class uGUIMap;
class uGUIMenuComm;
class uGUIMissionInfo;
class uGUIMissionResult;
class uGUINewspaper;
class uGUIOption;
class uGUIPPShop;
class uGUIPPShopBuy;
class uGUIPSStore;
class uGUIPawnExpeditionResult;
class uGUIPhoto;
class uGUIPhotoAlbum;
class uGUIPhotoUpload;
class uGUIPopCmd01;
class uGUIPopFilter;
class uGUIPopItemSelect;
class uGUIPopListDialog;
class uGUIPopPawnPoint;
class uGUIPresetEquip;
class uGUIQuestBoard;
class uGUIQuestDelivery;
class uGUIQuestHistory;
class uGUIQuestInfo;
class uGUIQuestList;
class uGUIQuestReward;
class uGUIRetrySelect;
class uGUIRimStone;
class uGUIRimWarp;
class uGUIServerSelectBase;
class uGUIShopBuy;
class uGUIShopItem;
class uGUISkill;
class uGUIStorage;

// Declarations
class cControl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cControl : public MtObject
{
    friend class cGUIControlMgr;
    friend class cGUIPageList;
    friend class cMenuPawnReqMenu;
    friend class cTalkStateClanBaseManage;
    friend class cTalkStatePartyMake;
    friend class uGUIAreaMaster;
    friend class uGUIArisenCardPop;
    friend class uGUIArisenCardPopPawn;
    friend class uGUIBase;
    friend class uGUIBazaarHistory;
    friend class uGUIBazaarItemSearch;
    friend class uGUIBazaarPopBuy;
    friend class uGUIBazaarPopItemList;
    friend class uGUIBazaarPopPriceSetting;
    friend class uGUIBoxGachaInfo;
    friend class uGUIBrowserBG;
    friend class uGUICapLogo;
    friend class uGUICaplinkChat;
    friend class uGUICaplinkFilter;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkImageSelect;
    friend class uGUICaplinkMailNotice;
    friend class uGUICaplinkMessage;
    friend class uGUICaplinkProfile;
    friend class uGUICaplinkProfileEdit;
    friend class uGUICaplinkTag;
    friend class uGUICaplinkTalk;
    friend class uGUICaplinkTopMenu;
    friend class uGUICaplinkTrophyList;
    friend class uGUICaplinkTrophyReceive;
    friend class uGUICaplinkTrophyTop;
    friend class uGUICharaEditPartsWrap;
    friend class uGUICharacter;
    friend class uGUICharacterEdit;
    friend class uGUICharacterEditPopCard;
    friend class uGUICharacterSelect;
    friend class uGUIChat;
    friend class uGUIContentsBoard;
    friend class uGUICraft;
    friend class uGUIDialogTextBox;
    friend class uGUIDogmaOrb;
    friend class uGUIEmblemEdit;
    friend class uGUIEntryBoard;
    friend class uGUIEntryBoardInfo;
    friend class uGUIEntryBoardPopRecruit;
    friend class uGUIEntryBoardRecruit;
    friend class uGUIFreeGroupChat;
    friend class uGUIGPConfirm;
    friend class uGUIGPShopDialog;
    friend class uGUIGameMenu;
    friend class uGUIGiveAndTake;
    friend class uGUIInfo;
    friend class uGUIItemAppraise;
    friend class uGUIItemBaggageEx;
    friend class uGUIItemKeyItem01;
    friend class uGUIJobExam;
    friend class uGUIJobMaster;
    friend class uGUIJobOrbTree;
    friend class uGUIJobSelect;
    friend class uGUIJobSelectCommon;
    friend class uGUIKeyConfig;
    friend class uGUILoginBonus;
    friend class uGUIMail;
    friend class uGUIMailCreate;
    friend class uGUIMailDetail;
    friend class uGUIMap;
    friend class uGUIMenuComm;
    friend class uGUIMissionInfo;
    friend class uGUIMissionResult;
    friend class uGUINewspaper;
    friend class uGUIOption;
    friend class uGUIPPShop;
    friend class uGUIPPShopBuy;
    friend class uGUIPSStore;
    friend class uGUIPawnExpeditionResult;
    friend class uGUIPhoto;
    friend class uGUIPhotoAlbum;
    friend class uGUIPhotoUpload;
    friend class uGUIPopCmd01;
    friend class uGUIPopFilter;
    friend class uGUIPopItemSelect;
    friend class uGUIPopListDialog;
    friend class uGUIPopPawnPoint;
    friend class uGUIPresetEquip;
    friend class uGUIQuestBoard;
    friend class uGUIQuestDelivery;
    friend class uGUIQuestHistory;
    friend class uGUIQuestInfo;
    friend class uGUIQuestList;
    friend class uGUIQuestReward;
    friend class uGUIRetrySelect;
    friend class uGUIRimStone;
    friend class uGUIRimWarp;
    friend class uGUIServerSelectBase;
    friend class uGUIShopBuy;
    friend class uGUIShopItem;
    friend class uGUISkill;
    friend class uGUIStorage;
public:
    enum
    {
        KONF_NONE = 0,
        KONF_ON = 1,
        KONF_TRG = 2,
        KONF_REP = 4,
        KONF_MOVEKEY = 8,
    };
    enum
    {
        CTRLF_NONE = 0,
        CTRLF_REPMOVE = 1,
        CTRLF_PRLLMOVE = 2,
        CTRLF_REVERSEMOVE = 4,
        CTRLF_DISABLEKEY = 8,
        CTRLF_DISABLEMOUSE = 16,
        CTRLF_LOCK = 32,
        CTRLF_EXECKBINPUT = 64,
        CTRLF_EXECNUMBOXEDIT = 128,
        CTRLF_EXECSOFTKEYBOARD = 256,
    };
    enum
    {
        RET_CONTINUE = 0,
        RET_SKIP = 1,
        RET_FREE = 2,
    };
public:
    class MyDTI;
    struct Message;
    class cMouseExecution;
    struct BUTTON_INFO;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Message : public MtObject
    {
    public:
        nGUIExt::MSG_REASON reason;  // offset: 0x8
        u32 flags;  // offset: 0xc
        s32 current;  // offset: 0x10
        s32 old;  // offset: 0x14
        s32 mouse_hit_id;  // offset: 0x18
        cControl* pSender;  // offset: 0x20
        void* pData;  // offset: 0x28
        u32 changeSE;  // offset: 0x30
        s32 click_vol;  // offset: 0x34
    };
public:
    class cMouseExecution : public MtObject
    {
    public:
        class MyDTI;
        class cMouseTouchInfo;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class cMouseTouchInfo : public MtObject
        {
        public:
            enum
            {
                MTIF_NONE = 0,
                MTIF_DISABLE = 1,
                MTIF_TCHILD = 2,
                MTIF_INMASK = 4,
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
            cMouseTouchInfo();
            virtual ~cMouseTouchInfo() {}
        public:
            u32 mFlg;  // offset: 0x8
            cGUIInstance* mpInstMT;  // offset: 0x10
            cGUIObject* mpObjMT;  // offset: 0x18
            cGUIObject* mpObjMO;  // offset: 0x20
            cGUIInstance* mpInstMask;  // offset: 0x28
            cGUIObject* mpObjMask;  // offset: 0x30
            s32 mPos;  // offset: 0x38
            u32 mMOType;  // offset: 0x3c
            u32 mAnmType;  // offset: 0x40
            nGUIExt::MSG_REASON msgMT;  // offset: 0x44
            s32 mClickVol;  // offset: 0x48
            MtObject* mpData;  // offset: 0x50
            u32 mLimitedReasonFlags;  // offset: 0x58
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
        cMouseExecution();
        virtual ~cMouseExecution();
        void move();
        void setParentCtrl(cControl* pParentCtrl);
        void clear();
        void sort();
        const cMouseTouchInfo* getMouseOverInfo() const;
        void clearFlag();
    public:
        cControl* mpParentCtrl;  // offset: 0x8
        MtTypedArray<cMouseTouchInfo> mMTI;  // offset: 0x10
        u32 mMouseOverIndex;  // offset: 0x30
        bool mIsMouseOver;  // offset: 0x34
        bool mIsOOMT;  // offset: 0x35
        static MyDTI DTI;
        static const u32 INVALID_IDX = 4294967295;
    };
public:
    struct BUTTON_INFO
    {
    public:
        BUTTON_INFO(u32& _uKeyOnF, s32& _sAddPos, bool& _bSendMsg);
    public:
        u32& uKeyOnF;  // offset: 0x0
        s32& sAddPos;  // offset: 0x8
        bool& bSendMsg;  // offset: 0x10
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
    static bool IsSameKeycode(const nInputTextKeyboardHook::Keycode& keycode, nKeyCustom::KB_CUSTOM kbCustom);
    static bool IsTrigger(nGUIExt::MSG_REASON msgReason);
    static bool IsRepeat(nGUIExt::MSG_REASON msgReason);
    void resetMessageEvent();
    void setEnableMsgEv(nGUIExt::MSG_REASON, bool);
    bool isEnableMsgEv(nGUIExt::MSG_REASON mr) const;
    void setSpdUpChkCnt(u32);
    u32 getSpdUpChkCnt();
    void setSpdUpChk(u32 uValue);
    u32 getSpdUpChk();
    void setSpdUpAdd(s32);
    s32 getSpdUpAdd();
    void setSpdUpAddAdd(s32 sValue);
    s32 getSpdUpAddAdd();
    void setSpdUpAddMax(s32 sValue);
    s32 getSpdUpAddMax();
    virtual void updateButton(nGUIExt::MSG_REASON Reason, BUTTON_INFO bt);  // vtable slot 6
    virtual void checkLoop(u32 uKeyOnF, s32 sMoveDir, nGUIExt::MSG_REASON Reason, s32& sAddPos);  // vtable slot 7
    bool isOnKeyLeft();
    bool isOnKeyRight();
    bool isOnKeyUp();
    bool isOnKeyDown();
    void setCheckKeyExtend();
    bool isExecuteMsgEvent();
    bool isSetKeyInfo(nGUIExt::MSG_REASON Reason);
    bool isSetKeyInfo();
    virtual bool isTabType() const;  // vtable slot 8
    virtual s32 getInputDirection(nGUIExt::MSG_REASON Reason) const;  // vtable slot 9
private:
    void sendMessage(nGUIExt::MSG_REASON reason, u32 flags, s32 current, s32 old, s32 mouse_hit_id, s32 click_vol);
    bool moveKey(nGUIExt::MSG_REASON reason);
    void moveKey();
    void moveKeyQueue();
    void moveChild();
    void moveChildCore(cControl* pChild);
    u32 moveMessageEvent(Message* pMsg);
    bool setkeyinfo(nGUIExt::MSG_REASON Reason, u32 Keyon);
    bool isOnKey(u32 Btn);
    Message* dispatchMessage();
    u32 checkKeyOn(nGUIExt::MSG_REASON msg);
    void purgeMessage();
    bool isParentInputActive();
public:
    u32 addMouseTouchList(cGUIInstance* pInst, s32 sPos, cGUIObject* pObjMO, u32 uAnmType);
    u32 addMouseTouchList(cGUIInstance* pInst, s32 sPos, u32 uMOType, u32 uAnmType);
    u32 addMouseTouchList(cGUIInstance* pInst, cGUIObject* pObj, s32 sPos, cGUIObject* pObjMO, u32 uMOType, u32 uAnmType, s32 sClickVol);
    u32 addMouseTouchListLight(cGUIInstance* pInstHit, cGUIObject* pObjHit, s32 sPos, s32 sClickVol);
    u32 getMouseTouchListLength();
    void clearMouseTouchList();
    void eraseMouseTouchList(s32 sPos);
    void eraseMouseTouchListVol(s32 sClickVol);
    void eraseMouseTouchListPosVol(s32 sPos, s32 sClickVol);
    void setMouseTouchListPos(u32 uIdx, s32 sPos);
    void setMouseTouchListPos(cGUIInstance* pInstSearch, s32 sPos);
    void setMouseTouchListPos(cGUIObject* pObjSearch, s32 sPos);
    void setMouseTouchListFlg(u32 uIdx, u32 uFlag);
    void orMouseTouchListFlg(u32 uIdx, u32 uFlag);
    void xorMouseTouchListFlg(u32, u32);
    void clrMouseTouchListFlg(u32 uIdx, u32 uFlag);
    bool isMouseTouchListFlg(u32, u32);
    u32 getMouseTouchListFlg(u32);
    void setMouseTouchListMask(u32 uIdx, cGUIObject* pObjMask);
    void setMouseTouchListMask(u32 uIdx, cGUIInstance* pInstMask);
    bool isMouseOver() const;
    s32 getMouseOverPos() const;
    s32 getMouseOverClickVol() const;
    void clearMouseExecFlag();
    static u32 MOUSE_REASON_FLAG(nGUIExt::MSG_REASON mr);
    void setMouseTouchListLimitedReason(u32 uIdx, u32 limitedReasonFlags);
    void setMouseTouchListData(u32 uIdx, MtObject* pData);
    static bool MACRO_REASONCHK(nGUIExt::MSG_REASON);
    virtual void setUsePresetSE(bool bUse);  // vtable slot 10
    virtual void setPresetSE(u32 uIdx, u32 uSEId);  // vtable slot 11
    u32 getPresetSEId(nGUIExt::MSG_REASON reason) const;
    virtual void reqPresetSE(Message* pMsg);  // vtable slot 12
    virtual void reqPresetSE(nGUIExt::MSG_REASON reason);  // vtable slot 13
    bool isCanUsePresetSE(Message* pMsg);
    virtual bool execute();  // vtable slot 14
    bool isExecuteEnable();
    bool isPadMove();
    bool isMouseMove();
    virtual void setFocus(bool flag);  // vtable slot 15
    bool getFocus();
    bool isLoop();
    virtual void setLoop(bool flag);  // vtable slot 16
    bool isTrgLoop();
    virtual void setTrgLoop(bool flag);  // vtable slot 17
    void setNoMoveNoEvent();
    void setMovePosAuto(bool);
    void setMovePosMW(bool);
    bool isMovePosMW();
    virtual void setCurrentPos(s32 sPos, bool bDisableLoop);  // vtable slot 18
    s32 getItemNum() const;
    u32 resetItemNum(s32 num, const u32* tags, s32 pos);
    virtual void setParent(cControl* parent, s32 bind_pos);  // vtable slot 19
    s32 getCurrentPos() const;
    void setParent(uGUIBase* parent);
    uGUIBase* getParent() const;
    cControl* getNext();
    bool isLeftLimit();
    bool isRightLimit();
    bool isTopLimit();
    bool isBottomLimit();
    bool isLeftLimitForLoop();
    bool isRightLimitForLoop();
    bool isTopLimitForLoop();
    bool isBottomLimitForLoop();
    void setDebugMode(bool);
    u32 getTag(s32) const;
    u32 getCurrentTag() const;
    u32 getOldTag() const;
    s32 getOldPos() const;
    bool isDiifPos();
    void setSingleInputMode(bool flag = false);
    s32 getBindPos() const;
    virtual f32 getRatioMultiLine(s32 DispRange) const;  // vtable slot 20
    virtual f32 getRatio() const;  // vtable slot 21
    s32 getDetailPos() const;
    void setEnableLimitLeft(bool);
    void setCtrlF(u32 uFlag);
    void orCtrlF(u32 uFlag);
    void xorCtrlF(u32);
    void clrCtrlF(u32 uFlag);
    bool isCtrlF(u32 uFlag);
    u32 getCtrlF();
    void setName(MT_CTSTR name);
    MT_CTSTR getName();
    cControl(s32 num, const u32* tags, s32 visible);
    virtual ~cControl();
protected:
    void setFocusSub(bool flag);
    bool isEnableLimitLeft() const;
public:
    template <typename T> void setMessageEvent(u32(T::*ptr)(Message*), nGUIExt::MSG_REASON mr, void* pData);
    template <typename T> void setMessageEventOOMT(u32(T::*ptr)(Message*), nGUIExt::MSG_REASON mr, void* pData);
private:
    u32(MtObject::*messageEvent[46])(Message*);  // offset: 0x8
    u32(MtObject::*messageEventOOMT[46])(Message*);  // offset: 0x2e8
    void* mpMessageEventData[46];  // offset: 0x5c8
    void* mpMessageEventDataOOMT[46];  // offset: 0x738
    Message mMessageQueue[8];  // offset: 0x8a8
    s32 mQueueWriteIndex;  // offset: 0xa68
    s32 mQueueReadIndex;  // offset: 0xa6c
    u8 mKeyInfoBuff[34];  // offset: 0xa70
    s32 mCheckKeyNum;  // offset: 0xa94
    u32 mSpdUpChkCnt;  // offset: 0xa98
    u32 mSpdUpChk;  // offset: 0xa9c
    s32 mSpdUpAdd;  // offset: 0xaa0
    s32 mSpdUpAddAdd;  // offset: 0xaa4
    s32 mSpdUpAddMax;  // offset: 0xaa8
    bool mAutoDispatch;  // offset: 0xaac
    bool mDebugMode;  // offset: 0xaad
    bool mIsEnableMsgEv[46];  // offset: 0xaae
    bool mIsExecuteMsgEvent;  // offset: 0xadc
    bool mIsSetNoMoveEvent;  // offset: 0xadd
public:
    cMouseExecution mMouseExec;  // offset: 0xae0
protected:
    bool mUsePresetSE;  // offset: 0xb18
    u32 mTblPresetSE[50];  // offset: 0xb1c
    bool mIsEnableLimitLeft;  // offset: 0xbe4
    bool mFocus;  // offset: 0xbe5
    bool mSingleInputMode;  // offset: 0xbe6
    bool mEnableLoop;  // offset: 0xbe7
    bool mEnableTrgLoop;  // offset: 0xbe8
    bool mMovePosAuto;  // offset: 0xbe9
    bool mMovePosMW;  // offset: 0xbea
    cControl* mpParent;  // offset: 0xbf0
    cControl* mpChild;  // offset: 0xbf8
    cControl* mpNext;  // offset: 0xc00
    s32 mBindPos;  // offset: 0xc08
    uGUIBase* mpParentGUI;  // offset: 0xc10
    s32 mCurrentPos;  // offset: 0xc18
    s32 mOldPos;  // offset: 0xc1c
    s32 mReserveAddPos;  // offset: 0xc20
    u32 mReserveAddKey;  // offset: 0xc24
    s32 mReserveMousePos;  // offset: 0xc28
    u32* mTags;  // offset: 0xc30
    s32 mItemNum;  // offset: 0xc38
    u32 mCtrlF;  // offset: 0xc3c
    MtString mName;  // offset: 0xc40
public:
    static MyDTI DTI;
    static const u32 BTN_NUM = 17;
    static const u32 BTN_NUM_EXT = 21;
    static const u32 KB_NUM = 12;
    static const u32 QUEUE_MAX = 8;
    static const u32 INVALID_SEID = 0;
    static const u32 DEFAULT_SEID = 4294967295;
    static const u32 HOLDFRAMEMAX_DEFAULT = 15;
    static const u32 INVALID_SE_NO = 4294967295;
    static const nKeyCustom::KB_CUSTOM tblBtn[21];
    static const nKeyCustom::KB_CUSTOM tblKey[12];
};

inline void* cControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cControl::setSpdUpChk(u32 uValue) {
    this->mSpdUpChk = uValue;
}

inline void cControl::setCheckKeyExtend() {
    this->mCheckKeyNum = 21;
}

inline bool cControl::isExecuteMsgEvent() {
    return this->mIsExecuteMsgEvent;
}

inline bool cControl::isMouseOver() const {
    return this->mMouseExec.mIsMouseOver;
}

inline bool cControl::getFocus() {
    return this->mFocus;
}

inline void cControl::setNoMoveNoEvent() {
    this->mIsSetNoMoveEvent = false;
}

inline s32 cControl::getItemNum() const {
    return this->mItemNum;
}

inline s32 cControl::getCurrentPos() const {
    return this->mCurrentPos;
}

inline uGUIBase* cControl::getParent() const {
    return this->mpParentGUI;
}

inline bool cControl::isTopLimit() {
    return this->mCurrentPos != 0;
}

inline s32 cControl::getOldPos() const {
    return this->mOldPos;
}

inline void cControl::setSingleInputMode(bool flag) {
    this->mSingleInputMode = false;
}

inline s32 cControl::getBindPos() const {
    return this->mBindPos;
}

inline void* cControl::cMouseExecution::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cControl::cMouseExecution::cMouseTouchInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cControl::cMouseExecution::cMouseTouchInfo::cMouseTouchInfo() {
    this->mFlg = 0;
    this->mpObjMask = nullptr;
    this->mpInstMask = nullptr;
    this->mpObjMO = nullptr;
    this->mpObjMT = nullptr;
    this->mpInstMT = nullptr;
    this->mPos = -1;
    this->mMOType = 0;
    this->mAnmType = 0;
    this->msgMT = static_cast<nGUIExt::MSG_REASON>(46);
    this->mClickVol = -1;
    this->mpData = nullptr;
    this->mLimitedReasonFlags = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

template <typename T>
void cControl::setMessageEvent(u32(T::*ptr)(cControl::Message*), nGUIExt::MSG_REASON mr, void* pData) {
    messageEvent[mr] = static_cast<u32(MtObject::*)(Message*)>(ptr);
    mpMessageEventData[mr] = pData;
    mAutoDispatch = true;
}

template <typename T>
void cControl::setMessageEventOOMT(u32(T::*ptr)(cControl::Message*), nGUIExt::MSG_REASON mr, void* pData) {
    messageEventOOMT[mr] = static_cast<u32(MtObject::*)(Message*)>(ptr);
    mpMessageEventDataOOMT[mr] = pData;
    mAutoDispatch = true;
}

inline void cControl::clrCtrlF(u32 uFlag) {
    mCtrlF &= ~uFlag;
}

inline void cControl::clrMouseTouchListFlg(u32 uIdx, u32 uFlag) {
    mMouseExec.mMTI[uIdx]->mFlg &= ~uFlag;
}

inline cControl::Message* cControl::dispatchMessage() {
    while (mQueueReadIndex != mQueueWriteIndex) {
        Message* pmsg = &mMessageQueue[mQueueReadIndex];
        mQueueReadIndex++;
        mQueueReadIndex &= 7;
        if (pmsg->reason >= nGUIExt::BTN_START && pmsg->reason < nGUIExt::MESSAGE_REASON_MAX) {
            return pmsg;
        }
    }
    return nullptr;
}

inline u32 cControl::getCurrentTag() const {
    return mTags != nullptr ? mTags[mCurrentPos] : mCurrentPos;
}

inline cControl* cControl::getNext() {
    // unproven
    return mpNext;
}

inline bool cControl::isBottomLimit() {
    return mCurrentPos == mItemNum - 1;
}

inline bool cControl::isCtrlF(u32 uFlag) {
    // unproven
    return (mCtrlF & uFlag) != 0;
}

inline bool cControl::isDiifPos() {
    return mOldPos != mCurrentPos;
}

inline bool cControl::isSetKeyInfo(nGUIExt::MSG_REASON Reason) {
    return (mReserveAddKey & (1 << Reason)) != 0;
}

inline bool cControl::isSetKeyInfo() {
    return mReserveAddKey != 0;
}

inline bool cControl::isTrgLoop() {
    return mEnableTrgLoop;
}

inline void cControl::moveChild() {
    cControl* pchild = mpChild;
    while (pchild != nullptr) {
        moveChildCore(pchild);
        pchild = pchild->getNext();
    }
}

inline void cControl::moveChildCore(cControl* pChild) {
    if (mCurrentPos != mOldPos) {
        if (pChild->getBindPos() != -1) {
            if (mCurrentPos - pChild->getBindPos() == 0) {
                pChild->setFocus(true);
            } else if (abs(mCurrentPos - pChild->getBindPos()) == 1) {
                if (pChild->getFocus()) {
                    pChild->setFocus(false);
                }
            }
        }
    }
    pChild->execute();
}

inline void cControl::orCtrlF(u32 uFlag) {
    mCtrlF |= uFlag;
}

inline void cControl::orMouseTouchListFlg(u32 uIdx, u32 uFlag) {
    mMouseExec.mMTI[uIdx]->mFlg |= uFlag;
}

inline void cControl::sendMessage(nGUIExt::MSG_REASON reason, u32 flags, s32 current, s32 old, s32 mouse_hit_id, s32 click_vol) {
    const s32 index = mQueueWriteIndex;
    mQueueWriteIndex = index + 1;
    mQueueWriteIndex &= 7;
    mMessageQueue[index].reason = reason;
    mMessageQueue[index].flags = flags;
    mMessageQueue[index].current = current;
    mMessageQueue[index].old = old;
    mMessageQueue[index].mouse_hit_id = mouse_hit_id;
    mMessageQueue[index].pSender = this;
    mMessageQueue[index].changeSE = -1;
    mMessageQueue[index].click_vol = click_vol;
}

inline void cControl::setCtrlF(u32 uFlag) {
    mCtrlF = uFlag;
}

inline void cControl::setMouseTouchListFlg(u32 uIdx, u32 uFlag) {
    if (uIdx < mMouseExec.mMTI.length()) {
        mMouseExec.mMTI[uIdx]->mFlg = uFlag;
    }
}

inline void cControl::setName(MT_CTSTR name) {
    mName = name;
}

inline void cControl::setParent(uGUIBase* parent) {
    mpParentGUI = parent;
}

inline void cControl::setSpdUpAddAdd(s32 sValue) {
    mSpdUpAddAdd = sValue;
}

inline void cControl::setSpdUpAddMax(s32 sValue) {
    mSpdUpAddMax = sValue;
}

inline bool cControl::setkeyinfo(nGUIExt::MSG_REASON Reason, u32 Keyon) {
    bool issendmsg = true;
    s32 addpos = 0;
    if ((Keyon & KONF_MOVEKEY) && mMovePosAuto) {
        if (Keyon & KONF_TRG) {
            mSpdUpChkCnt = 0;
            mSpdUpAdd = 0;
        }
        updateButton(Reason, BUTTON_INFO(Keyon, addpos, issendmsg));
        if (issendmsg && mSpdUpAddAdd > 0 && mSpdUpAddMax > 0) {
            if (++mSpdUpChkCnt >= mSpdUpChk) {
                mSpdUpChkCnt = 0;
                mSpdUpAdd += mSpdUpAddAdd;
                if (mSpdUpAdd > mSpdUpAddMax) {
                    mSpdUpAdd = mSpdUpAddMax;
                }
            }
        }
    }
    mReserveAddPos += addpos;
    mReserveAddKey |= 1 << Reason;
    return issendmsg;
}

inline cControl::BUTTON_INFO::BUTTON_INFO(u32& _uKeyOnF, s32& _sAddPos, bool& _bSendMsg) : uKeyOnF(_uKeyOnF), sAddPos(_sAddPos), bSendMsg(_bSendMsg) {
}

inline cControl::cMouseExecution::cMouseExecution() {
    mpParentCtrl = nullptr;
    mMTI.setAutoDelete(true);
    mMouseOverIndex = 0;
    mIsMouseOver = false;
    mIsOOMT = false;
}

inline void cControl::cMouseExecution::setParentCtrl(cControl* pParentCtrl) {
    mpParentCtrl = pParentCtrl;
}

inline MtAllocator* cControl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cControl::DTI);
}

inline void cControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cControl::DTI)->memFree(p_addr);
}

inline void cControl::cMouseExecution::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cControl::cMouseExecution::DTI)->memFree(p_addr);
}

inline void* cControl::cMouseExecution::cMouseTouchInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cControl::cMouseExecution::cMouseTouchInfo::DTI)->memAlloc(sz, align, ::cControl::cMouseExecution::cMouseTouchInfo::DTI.::MtDTI::getID());
}

inline void cControl::cMouseExecution::cMouseTouchInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cControl::cMouseExecution::cMouseTouchInfo::DTI)->memFree(p_addr);
}
