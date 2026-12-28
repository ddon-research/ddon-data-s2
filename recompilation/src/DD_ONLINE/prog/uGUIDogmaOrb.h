#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "nGUIExt.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEfcHandle;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class rEffectProvider;
class rGUI;
class rGUIDogmaOrb;
class rGUIMessage;
class rSoundRequest;
class uGUISystemMsg;

// Declarations
class uGUIDogmaOrb;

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

class uGUIDogmaOrb : public uGUIBase
{
public:
    enum
    {
        RES_TYPE_ARISEN = 0,
        RES_TYPE_PAWN = 1,
        RES_TYPE_NUM = 2,
    };
    enum
    {
        SCREEN_NUM = 4,
        TREE_ICON_NUM = 5,
    };
    enum
    {
        CATEGORY_POS_UL = 0,
        CATEGORY_POS_DL = 1,
        CATEGORY_POS_DR = 2,
        CATEGORY_POS_UR = 3,
        CATEGORY_POS_CENTER_U = 4,
        CATEGORY_POS_CENTER_D = 5,
        CATEGORY_CIRCLE_NUM = 4,
        CATEGORY_POS_CENTER = 4,
        CATEGORY_NUM = 5,
        CIRCLE_ICON_NUM = 8,
        CIRCLE_GAUGE_NUM = 8,
        CATEGORY_SCREEN_ICON_NUM = 37,
        CATEGORY_INIT_POS = 4,
    };
    enum
    {
        INPUTEVENT_UPDATEINFORMATION = 66,
        INPUTEVENT_OPERATE_SCREEN = 67,
        INPUTEVENT_MOUSE_OPERATE_CATEGORY = 68,
        INPUTEVENT_OPERATE_CATEGORY = 69,
        INPUTEVENT_GETSKILL = 70,
        INPUTEVENT_MOUSE_SCROLL = 71,
        INPUTEVENT_SCROLL = 72,
        INPUTEVENT_MOVE_SCREENCURSOR = 73,
        INPUTEVENT_MOVE_CATEGORYCURSOR = 74,
        INPUTEVENT_DECIDE = 75,
        INPUTEVENT_MOUSE_DECIDE = 76,
    };
    enum
    {
        STATUS_NONE = 0,
        STATUS_UPDATE = 1,
        STATUS_ANIMATION = 2,
        STATUS_SCROLL = 3,
    };
    enum
    {
        PRIO_GAUGE = 8,
        PRIO_ICON = 10,
        PRIO_ICONEFC = 12,
        PRIO_CURSOR = 20,
    };
    enum
    {
        MODE_OPERATE_SCREEN = 0,
        MODE_OPERATE_CATEGORY = 1,
    };
public:
    class MyDTI;
    struct _SCRN_INST;
    struct _ICON_INST;
    struct _CIRCLE_INST;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct _ICON_INST
    {
    public:
        _ICON_INST();
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIObjNull* pNullPointerClosed;  // offset: 0x8
        cGUIObjNull* pNullPointerOpened;  // offset: 0x10
        cGUIInstAnimation* pIconClosed;  // offset: 0x18
        cGUIInstAnimation* pIconOpen;  // offset: 0x20
        cGUIInstAnimation* pIconOpened;  // offset: 0x28
        cGUIInstAnimation* pPoint;  // offset: 0x30
        u64 Price;  // offset: 0x38
        bool IsBuyed;  // offset: 0x40
        f32 SetFrame;  // offset: 0x44
        u32 ElementId;  // offset: 0x48
        u32 Type;  // offset: 0x4c
        u32 TypeValue;  // offset: 0x50
        u32 AddNum;  // offset: 0x54
    };
public:
    struct _CIRCLE_INST
    {
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIInstAnimation* pBG;  // offset: 0x8
        uGUIDogmaOrb::_ICON_INST Icon[8];  // offset: 0x10
        cGUIInstAnimation* pGauge[8];  // offset: 0x2d0
        bool IsFullGauge[8];  // offset: 0x310
        bool IsGetAllSkill;  // offset: 0x318
    };
public:
    struct _SCRN_INST
    {
    public:
        cGUIInstNull* pScreen;  // offset: 0x0
        cGUIInstAnimation* pGaugeOrg;  // offset: 0x8
        uGUIDogmaOrb::_ICON_INST IconLOrg;  // offset: 0x10
        uGUIDogmaOrb::_ICON_INST IconSOrg;  // offset: 0x68
        cGUIInstNull* pTreeNull;  // offset: 0xc0
        cGUIInstNull* pTreeCursorNull;  // offset: 0xc8
        cGUIInstAnimation* pTree;  // offset: 0xd0
        uGUIDogmaOrb::_ICON_INST IconL[5];  // offset: 0xd8
        f32 SetFrame;  // offset: 0x290
        bool IsGetTreeAllSkill;  // offset: 0x294
        uGUIDogmaOrb::_CIRCLE_INST Circle[4];  // offset: 0x298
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
    void setMode(bool IsPlayer, s32 PawnId);
    uGUIDogmaOrb();
    virtual ~uGUIDogmaOrb();
    virtual bool loadResource();  // vtable slot 76
    virtual void updatePtr();  // vtable slot 17
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateWait();
    void updateExit();
    void updateScroll();
    void updateWaitAnimation();
    void updateWaitServer();
    void initCommon();
    void initScreen0();
    void initScreen1();
    void initScreen2();
    void initScreen3();
    void initScreenCmnInst(_SCRN_INST* pScrnInst, const u32* pInstIdTbl);
    void initScreenTree(s32 ScreenNo, const u32* pInstIdTbl);
    void initScreenCircle(s32 ScreenNo, s32 CircleNo, const u32* pInstIdTbl);
    u32 evCtrlCursorDecide(cControl::Message* pMsg);
    u32 evCtrlCursorCancel(cControl::Message* pMsg);
    u32 evCtrlCursorUDMove(cControl::Message* pMsg);
    u32 evCtrlCursorLRMove(cControl::Message* pMsg);
    u32 evCtrlGaugeCursorRStick(cControl::Message* pMsg);
    u32 evCtrlGaugeMouseDecide(cControl::Message* pMsg);
    u32 evCtrlCategoryCursorDecide(cControl::Message* pMsg);
    u32 evCtrlCategoryCursorCancel(cControl::Message* pMsg);
    u32 evCtrlCategoryCursorTreeMove(cControl::Message* pMsg);
    u32 evCtrlCategoryCursorMove(cControl::Message* pMsg);
    u32 evCtrlCategoryCursorLRMove(cControl::Message* pMsg);
    u32 evCtrlCategoryMouseSelect(cControl::Message* pMsg);
    u32 evCtrlCategoryMouseDecide(cControl::Message* pMsg);
    u32 evCtrlCategoryTreeMouseSelect(cControl::Message* pMsg);
    u32 evCtrlCategoryTreeMouseDecide(cControl::Message* pMsg);
    void evDecide();
    void setParam();
    void initScreenDisp(s32 ScreenNo);
    void initCategoryDisp(s32 ScreenNo, s32 CategoryNo);
    bool getIsBuyed(s32 ScreenNo, s32 CategoryNo, s32 Idx);
    void initIconS(_ICON_INST* pIconS);
    void initIconL(_ICON_INST* pIconL);
    void updateCategoryFocusDisp(s32 ScreenNo, s32 CategoryNo);
    void setCategoryCircleFocus(s32 ScreenNo, s32 CircleNo, bool IsFocus);
    void setCategoryTreeFocus(s32 ScreenNo, bool IsFocus);
    void setIconSSequence(_ICON_INST* pIconS, u32 SeqId);
    void setIconLSequence(_ICON_INST* pIconL, u32 SeqId);
    void updateDogmaOrbNum();
    void updateBar();
    bool moveScreenCursor(nGUIExt::MSG_REASON Key);
    void updateScreenCursor();
    void updateCategoryCursor();
    void initCategoryCursorPos();
    void startBGEffect();
    void updateGaugeStatus(s32 ScreenNo, s32 CategoryNo);
    void updateGaugeDisp(s32 ScreenNo, s32 CategoryNo);
    void setNoDispExplain();
    void updateExplain();
    void updateGuide();
    f32 getIconLFrame(s32 ScreenNo, s32 IconIdx);
    f32 getIconSFrame(s32 ScreenNo, s32 CircleNo, s32 IconIdx);
    f32 getExplainIconFrame(s32 categoryPos, s32 currentPos);
    void updateBarPercent();
    s32 getBuyedSkillNum(s32 ScreenNo);
    bool isFreeScreen(u32 ScreenNo);
    void startGaugeUp();
    void setGetSkillIcon();
    void setDialog();
    void setSkillBuyed();
    bool isGetAllSkill(s32 ScreenNo, s32 CategoryNo);
    cGUIInstAnimation* setCircleGetAllSkill();
    bool isBuyCircleSkill();
    bool isNoBuyCircleSkill();
    bool isBuyTreeSkill();
    bool isRemainCategoryBonus();
    void setOrbInfo(u32 PageNo);
    void initRequest();
    void toOperateScreen();
    void toOperateCategory();
    void setCtrlStatus();
    bool releaseRequestServer();
    void releaseCallBack();
    bool getSkillRequestServer();
    bool getPawnSkillRequestServer();
    void getSkillCallBack();
    void requestSe(u32 ReqNo);
    void reqMoveScreenX(f32 PosX);
    void mgrMoveScreenX();
    u32 getTotalJobLevel();
    bool isExitOrbDevote();
protected:
    virtual void adjustScale() {}  // vtable slot 84
    void updatePointerPos();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rEffectProvider* mpEfcRes;  // offset: 0x8d0
    rGUIMessage* mpGMDRes;  // offset: 0x8d8
    rGUIMessage* mpCategoryGMDRes;  // offset: 0x8e0
    rGUIMessage* mpExplainGMDRes;  // offset: 0x8e8
    rGUIMessage* mpAbilityInfoGMDRes;  // offset: 0x8f0
    rGUIDogmaOrb* mpDogmaOrbTreeRes[2][4];  // offset: 0x8f8
    rGUIDogmaOrb* mpDogmaOrbBranchRes[2][4][4];  // offset: 0x938
    rSoundRequest* mpSoundRes;  // offset: 0xa38
    MtTypedArray<cEfcHandle> mEfcHandle;  // offset: 0xa40
    uGUISystemMsg* mpDialog;  // offset: 0xa60
    uGUIBase::cHorizontalList* mpCtrl;  // offset: 0xa68
    uGUIBase::cVerticalList* mpGaugeCtrl;  // offset: 0xa70
    uGUIBase::cHorizontalList* mpCircleCtrl;  // offset: 0xa78
    uGUIBase::cVerticalList* mpTreeCtrl;  // offset: 0xa80
    s32 mCircleCursorMoveOfs;  // offset: 0xa88
    s32 mNowScreenNo;  // offset: 0xa8c
    s32 mOldScreenNo;  // offset: 0xa90
    f32 mScreenBarCursorBaseY;  // offset: 0xa94
    f32 mScreenBarCursorMoveDist;  // offset: 0xa98
    f32 mScreenSize;  // offset: 0xa9c
    s32 mCategoryPos;  // offset: 0xaa0
    f32 mCount;  // offset: 0xaa4
    u32 mMode;  // offset: 0xaa8
    u32 mStatus;  // offset: 0xaac
    cGUIInstAnimation* mpAnimInst;  // offset: 0xab0
    bool mIsBuyNow;  // offset: 0xab8
    bool mIsPlayer;  // offset: 0xab9
    s32 mPawnId;  // offset: 0xabc
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0xac0
    f32 mAspect;  // offset: 0xb58
    f32 mAimPosX;  // offset: 0xb5c
    f32 mAimOldX;  // offset: 0xb60
    f32 mAimCounter;  // offset: 0xb64
    cGUIInstNull* mpNullHUD;  // offset: 0xb68
    cGUIInstNull* mpExplain;  // offset: 0xb70
    cGUIInstAnimation* mpExplainIcon;  // offset: 0xb78
    cGUIObjMessage* mpExplainTitle;  // offset: 0xb80
    cGUIObjMessage* mpExplainMessage;  // offset: 0xb88
    cGUIObjMessage* mpExplainNowTotalLv;  // offset: 0xb90
    cGUIObjMessage* mpExplainNowTotalLvNum;  // offset: 0xb98
    cGUIObjMessage* mpExplainGetTotalLv;  // offset: 0xba0
    cGUIObjMessage* mpExplainGetTotalLvNum;  // offset: 0xba8
    cGUIObjMessage* mpExplainPrice;  // offset: 0xbb0
    f32 mExplainBasePosX;  // offset: 0xbb8
    cGUIInstAnimation* mpDogmaOrbNamePlate;  // offset: 0xbc0
    cGUIInstAnimation* mpDogmaOrbNumPlate;  // offset: 0xbc8
    cGUIObjMessage* mpDogmaOrbNum;  // offset: 0xbd0
    cGUIInstAnimation* mpScreenBarCursor;  // offset: 0xbd8
    cGUIObjMessage* mpScreenBarAllPar;  // offset: 0xbe0
    cGUIInstNull* mpScreenBarNull;  // offset: 0xbe8
    cGUIInstAnimation* mpScreenBar[4];  // offset: 0xbf0
    f32 mScreenBarBasePosX;  // offset: 0xc10
    cGUIInstAnimation* mpIconOpenL;  // offset: 0xc18
    cGUIInstAnimation* mpCursor;  // offset: 0xc20
    _SCRN_INST mScreen[4];  // offset: 0xc28
public:
    static MyDTI DTI;
private:
    static const f32 DOGMAORB_SCROLL_TIME;
    static const f32 DOGMAORB_ICON_L_TOP_FRAME;
    static const f32 DOGMAORB_ICON_L_BASE_FRAME;
    static const f32 DOGMAORB_ICON_S_CIRCLEBASE_FRAME;
    static const f32 DOGMAORB_ICON_S_ICONBASE_FRAME;
    static const f32 DOGMAORB_ASPECT_BORDER;
    static const f32 DOGMAORB_LEFT_DISP_POS;
    static const f32 DOGMAORB_RIGHT_DISP_POS;
    static const f32 DOGMAORB_SCREEN_MOVE_X_CNT;
};

inline void* uGUIDogmaOrb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"

inline f32 uGUIDogmaOrb::getIconLFrame(s32 ScreenNo, s32 IconIdx) {
    if (IconIdx == 0) {
        return 16.0f + ScreenNo;
    }
    return ScreenNo * 4.0f + (IconIdx - 1);
}

inline f32 uGUIDogmaOrb::getIconSFrame(s32 ScreenNo, s32 CircleNo, s32 IconIdx) {
    return ScreenNo * 8.0f + CircleNo * 32.0f + IconIdx;
}

inline bool uGUIDogmaOrb::getIsBuyed(s32 ScreenNo, s32 CategoryNo, s32 Idx) {
    if (CategoryNo < 4) {
        return mScreen[ScreenNo].Circle[CategoryNo].Icon[Idx].IsBuyed;
    } else {
        return mScreen[ScreenNo].IconL[Idx].IsBuyed;
    }
}

inline u32 uGUIDogmaOrb::getTotalJobLevel() {
    if (mIsPlayer) {
        return cGUIUtility::getPlayerTotalJobLevel();
    }
    return cGUIUtility::getMyPawnTotalJobLevel(mPawnId);
}

inline void uGUIDogmaOrb::initCategoryCursorPos() {
    if (mCategoryPos < CATEGORY_CIRCLE_NUM) {
        if (mpCircleCtrl != nullptr) {
            mpCircleCtrl->setCurrentPos(7, false);
        }
    } else {
        if (mpTreeCtrl != nullptr) {
            mpTreeCtrl->setCurrentPos(4, false);
        }
    }
}

inline bool uGUIDogmaOrb::isBuyCircleSkill() {
    if (isNoBuyCircleSkill()) {
        return true;
    }
    const _CIRCLE_INST* pCircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
    s32 nol = (mpCircleCtrl->getCurrentPos() + CIRCLE_ICON_NUM - 1) % CIRCLE_ICON_NUM;
    s32 nor = (nol + 2) % CIRCLE_ICON_NUM;
    return pCircle->Icon[nol].IsBuyed || pCircle->Icon[nor].IsBuyed;
}

inline bool uGUIDogmaOrb::isBuyTreeSkill() {
    const _SCRN_INST* pscrn = &mScreen[mNowScreenNo];
    const s32 pos = mpTreeCtrl->getCurrentPos();
    if (pos != 0) {
        return pscrn->IconL[pos].Price <= getTotalJobLevel();
    }
    for (u32 circle = 0; circle < CATEGORY_CIRCLE_NUM; circle++) {
        for (u32 icon = 0; icon < CIRCLE_ICON_NUM; icon++) {
            if (!pscrn->Circle[circle].Icon[icon].IsBuyed) {
                return false;
            }
        }
    }
    for (s32 icon = 1; icon < TREE_ICON_NUM; icon++) {
        if (!pscrn->IconL[icon].IsBuyed) {
            return false;
        }
    }
    return true;
}

inline bool uGUIDogmaOrb::isFreeScreen(u32 ScreenNo) {
    return ScreenNo <= sQuestManagerExt::getInstance()->getOfferedChaliceNum();
}

inline bool uGUIDogmaOrb::isGetAllSkill(s32 ScreenNo, s32 CategoryNo) {
    if (CategoryNo < CATEGORY_CIRCLE_NUM) {
        _CIRCLE_INST* pcircle = &mScreen[ScreenNo].Circle[CategoryNo];
        if (pcircle->IsGetAllSkill) {
            return false;
        }
        for (s32 idx = 0; idx < CIRCLE_ICON_NUM; idx++) {
            if (!pcircle->Icon[idx].IsBuyed) {
                return false;
            }
        }
        return true;
    } else {
        _SCRN_INST* pscrn = &mScreen[ScreenNo];
        if (pscrn->IsGetTreeAllSkill) {
            return false;
        }
        for (s32 idx = 0; idx < TREE_ICON_NUM; idx++) {
            if (!pscrn->IconL[idx].IsBuyed) {
                return false;
            }
        }
        return true;
    }
}

inline bool uGUIDogmaOrb::isNoBuyCircleSkill() {
    const _CIRCLE_INST* pCircle = &mScreen[mNowScreenNo].Circle[mCategoryPos];
    s32 idx;
    for (idx = 0; idx < CIRCLE_ICON_NUM; idx++) {
        if (pCircle->Icon[idx].IsBuyed) {
            break;
        }
    }
    return idx == CIRCLE_ICON_NUM;
}

inline void uGUIDogmaOrb::mgrMoveScreenX() {
    if (mAimCounter <= 0.0f) {
        return;
    }
    mAimCounter -= mDeltaTime;
    if (mAimCounter <= 0.0f) {
        mPos.x = mAimPosX;
    } else {
        mPos.x = mAimPosX + (mAimOldX - mAimPosX) * (mAimCounter / 2.5f);
    }
    if (mpScreenBarNull != nullptr) {
        mpScreenBarNull->setPositionX(mScreenBarBasePosX - mPos.x);
    }
    if (mpExplain != nullptr) {
        mpExplain->setPositionX(mExplainBasePosX - mPos.x);
    }
}

inline void uGUIDogmaOrb::reqMoveScreenX(f32 PosX) {
    if (mAspect >= 1.6f) {
        return;
    }
    if (mPos.x == PosX) {
        return;
    }
    mAimPosX = PosX;
    mAimOldX = mPos.x;
    mAimCounter = 2.5f;
}

inline void uGUIDogmaOrb::requestSe(u32 ReqNo) {
    if (mpSoundRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, ReqNo, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    }
}

inline void uGUIDogmaOrb::setNoDispExplain() {
    cGUIUtility::setVisible(mpExplain, false);
}

inline void uGUIDogmaOrb::updateBar() {
    updateBarPercent();
}

inline void uGUIDogmaOrb::updateDogmaOrbNum() {
    if (mpDogmaOrbNum != nullptr) {
        MtString str;
        str.format("%d", sItemManager::getInstance()->getDogma());
        setObjectMessage(mpDogmaOrbNum, str, 0u, false);
    }
}

inline void uGUIDogmaOrb::updateScreenCursor() {
    if (mCategoryPos < CATEGORY_CIRCLE_NUM) {
        switch (mCategoryPos) {
            case CATEGORY_POS_UL:
            case CATEGORY_POS_DL:
                reqMoveScreenX(180.0f);
                break;
            case CATEGORY_POS_DR:
            case CATEGORY_POS_UR:
                reqMoveScreenX(-180.0f);
                break;
        }
    } else {
        reqMoveScreenX(0.0f);
    }
}

inline void* uGUIDogmaOrb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIDogmaOrb::DTI)->memAlloc(sz, align, ::uGUIDogmaOrb::DTI.::MtDTI::getID());
}

inline void uGUIDogmaOrb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIDogmaOrb::DTI)->memFree(p_addr);
}
