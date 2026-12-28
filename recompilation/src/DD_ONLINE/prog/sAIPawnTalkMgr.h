#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cArcLoader.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "nDDOUtility.h"
#include "rAIPawnAutoWordTbl.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "res_ptr.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cAIPawnAutoMotionNode;
class cAIPawnAutoWordNode;
class cTalkMsgData;
class cpAIPawnEmChecker;
class cpPawnThink;
class rAIPawnAutoMotionTbl;
class rAIPawnAutoWordTbl;
class rSoundStreamRequest;
class uDDOModel;

// Declarations
class sAIPawnTalkMgr;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cAIPawnTalkMotGroupArray = nDDOUtility::cArray<unsigned short, 44>;
using cArcLoader01 = cArcLoader<1>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class sAIPawnTalkMgr : public cSystem
{
    friend class cpAIPawnEmChecker;
    friend class cpPawnThink;
public:
    enum
    {
        ACTIVE_RNO_WAIT = 0,
        ACTIVE_RNO_MOVE = 1,
        ACTIVE_RNO_NUM = 2,
    };
public:
    class MyDTI;
    class cAIPawnTalkInfo;
    class cAIPawnTalkWaitNode;
public:
    using cReqMsgNoStack = nDDOUtility::cArray<unsigned int, 8>;
    using cReqPartyIndexStack = nDDOUtility::cArray<int, 8>;
    using cAIPawnTalkInfoStack = nDDOUtility::cArray<sAIPawnTalkMgr::cAIPawnTalkInfo, 16>;
    using cAIPawnTalkWaitPool = nDDOUtility::cArray<sAIPawnTalkMgr::cAIPawnTalkWaitNode, 32>;
    using cAIPawnTalkWaitStack = MtTypedArray<sAIPawnTalkMgr::cAIPawnTalkWaitNode>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cAIPawnTalkInfo : public MtObject
    {
    public:
        enum
        {
            PW_ID_INV = -1,
        };
    public:
        class MyDTI;
    public:
        using cPawnName = nDDOUtility::cArray<char, 13>;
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
        cAIPawnTalkInfo();
        virtual ~cAIPawnTalkInfo();
        bool initPawnTalkInfo(s32 talkPawnMemberIndex);
        bool updatePawnTalkInfo(bool full);
        void resetPawnTalkInfo();
        void loadPawnVoiceArc();
        void loadPawnVoiceRes();
        void loadPawnTalkMsgData();
        void incRefCntPawnTalkInfo();
        void decRefCntPawnTalkInfo();
    public:
        MtVector3 mPawnRealPos;  // offset: 0x10
        cPawnName mPawnFirstName;  // offset: 0x20
        u32 mPawnSex;  // offset: 0x30
        u32 mPawnVoiceType;  // offset: 0x34
        u32 mPawnPersonality;  // offset: 0x38
        s32 mPawnPitch;  // offset: 0x3c
        s32 mRefCnt;  // offset: 0x40
        s32 mPawnMemberIndex;  // offset: 0x44
        s32 mPawnStageNo;  // offset: 0x48
        f32 mInfoLifeTime;  // offset: 0x4c
        bool mPawnMaster;  // offset: 0x50
        bool mPawnLeave;  // offset: 0x51
        cArcLoader01 mVoiceArc;  // offset: 0x58
        res_ptr<rSoundStreamRequest> mpVoiceRes;  // offset: 0x98
        cTalkMsgData mTalkMsgData;  // offset: 0xa0
        static MyDTI DTI;
    };
public:
    class cAIPawnTalkWaitNode : public MtObject
    {
    public:
        enum
        {
            CTR_FLAG_BE = 0,
            CTR_FLAG_MSG_REQ = 1,
            CTR_FLAG_USE_POS = 2,
            CTR_FLAG_REQ_ERASE = 3,
            CTR_FLAG_NUM = 4,
        };
    public:
        class MyDTI;
    public:
        using cCtrlFlag = nDDOUtility::cBitSet<4>;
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
        cAIPawnTalkWaitNode();
        virtual ~cAIPawnTalkWaitNode();
        void releasePawnTalkWaitNode();
        void copyWaitNode(sAIPawnTalkMgr::cAIPawnTalkWaitNode& node);
        sAIPawnTalkMgr::cAIPawnTalkInfo* getTalkInfo();
        const sAIPawnTalkMgr::cAIPawnTalkInfo* getTalkInfo() const;
    private:
        const sAIPawnTalkMgr::cAIPawnTalkInfo* getTalkInfoCore() const;
    public:
        sAIPawnTalkMgr::cAIPawnTalkInfo* mpTalkInfo;  // offset: 0x8
        u32 mReqMsgNo;  // offset: 0x10
        u32 mReqSndNo;  // offset: 0x14
        cCtrlFlag mCtrlFlag;  // offset: 0x18
        f32 mLifeTime;  // offset: 0x1c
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
    sAIPawnTalkMgr();
    virtual ~sAIPawnTalkMgr();
    virtual void move();  // vtable slot 7
    virtual void reset();  // vtable slot 6
    static sAIPawnTalkMgr* getInstance();
    void initGame();
    void initStage();
    void reqPawnTalk(s32 talkPawnMemberIndex, u32 msgNo);
    void updateSendPawnTalk();
private:
    void reqPawnTalkCore(cAIPawnTalkInfo& info, u32 msgNo, bool usePos);
public:
    void receivePawnTalk(u32 talkPawnMemberIndex, u32 msgNo);
    void updatePawnTalkMsgActive();
    void updatePawnTalkMsgStack();
    void releasePawnTalkMsgActive();
    bool isPauseStatus();
    bool isLowLvMessage(u32 msgNo);
    void eraseLowLvMessage();
private:
    cAIPawnTalkWaitNode* allocAIPawnTalkWaitNode();
    bool updatePawnTalkMessageNode(cAIPawnTalkWaitNode& node);
    void updatePawnTalkMessageChat(cAIPawnTalkWaitNode& node);
    static bool sortFuncAIPawnTalkWaitNode(const cAIPawnTalkWaitNode* pA, const cAIPawnTalkWaitNode* pB, u32);
public:
    void initPawnTalkInfo(s32 talkPawnMemberIndex);
    void releasePawnTalkInfo(s32 talkPawnMemberIndex);
    cAIPawnTalkInfo* findPawnTalkInfo(s32 talkPawnMemberIndex, bool disablenLeave);
    void updatePawnTalkInfoStack();
    void resetPawnTalkSituation();
    void updatePawnTalkSituation();
    u32 getPawnTalkMotionNum(u32 situation);
    cAIPawnAutoMotionNode* getPawnTalkMotionNode(u32 situation, u32& beginIdx);
    u32 getPawnTalkMotionGroup(cAIPawnTalkMotGroupArray& dst, u32 situation);
    void setPawnTalkSituationQuest(bool success);
    bool isPawnTalkSituationQuestSuccess() const;
    bool isPawnTalkSituationQuestFailed() const;
    bool isPawnTalkSituationFieldIn() const;
    u32 convTalkSituationToMot(u32 situation) const;
    u32 convTalkSituationFromMot(u32 motSituation) const;
    u32 convTalkSituationWordToMsgNo(u32 wordSituation, u32 personal) const;
    u32 convTalkSituationWordToSndNo(u32 wordSituation, u32 personal) const;
    u32 lotAIPawnTalkMotioin(uDDOModel* pPawn, u32 motSituation, u32* pDstMoveType);
    u32 lotAIPawnTalkWord(uDDOModel* pPawn, u32 situation);
    f32 lotAIPawnTalkWaitFrame(uDDOModel* pPawn, u32 motSituation);
    u32 getAIPawnTalkPartyInMsg(uDDOModel* pPawn);
    void setIsSituationInBase(bool flg);
    bool isSituationInBase() const;
    void setIsSituationInBaseArea(bool flg);
    bool isSituationInBaseArea() const;
    void setIsSituationTargetCore(bool flg);
    bool isSituationTargetCore() const;
    void setPawnTalknTargetCoreTimer(f32 time);
    f32 getPawnTalknTargetCoreTimer() const;
private:
    void searchAIPawnTalkMotion(MtTypedArray<cAIPawnAutoMotionNode>& dst, uDDOModel* pPawn, u32 motGroup);
    void searchAIPawnTalkWordNode(MtTypedArray<cAIPawnAutoWordNode>& dst, uDDOModel* pPawn, u32 situation);
    cAIPawnAutoMotionNode* lotPawnTalkMotNode(uDDOModel* pPawn, u32 motSituation);
public:
    u32 mReqNum;  // offset: 0x14
    cReqMsgNoStack mReqMsgNoStack;  // offset: 0x18
    cReqPartyIndexStack mReqPartyIndexStack;  // offset: 0x38
private:
    s32 mReqCounter;  // offset: 0x58
    cAIPawnTalkInfoStack mTalkInfoStack;  // offset: 0x60
    res_ptr<rAIPawnAutoMotionTbl> mpAIPawnTalkMotionTbl;  // offset: 0xf60
    res_ptr<rAIPawnAutoWordTbl> mpAIPawnTalkWordTbl;  // offset: 0xf68
    cAIPawnTalkWaitPool mAIPawnTalkWaitPool;  // offset: 0xf70
    cAIPawnTalkWaitStack mAIPawnTalkWaitStack;  // offset: 0x1370
    bool mAIPawnTalkWaitStakAdd;  // offset: 0x1390
    cAIPawnTalkWaitNode mActiveNode;  // offset: 0x1398
    u32 mActiveRno;  // offset: 0x13b8
    u32 mActiveSoundHandle;  // offset: 0x13bc
    f32 mPawnTalkQuestSuccsessTimer;  // offset: 0x13c0
    f32 mPawnTalkQuestFailedTimer;  // offset: 0x13c4
    f32 mPawnTalkFieldInTimer;  // offset: 0x13c8
    bool mPawnTalkFieldInOldLobby;  // offset: 0x13cc
    bool mIsSituationInBase;  // offset: 0x13cd
    bool mIsSituationInBaseArea;  // offset: 0x13ce
    bool mIsSituationTargetCore;  // offset: 0x13cf
    f32 mPawnTalknTargetCoreTimer;  // offset: 0x13d0
public:
    static MyDTI DTI;
private:
    static sAIPawnTalkMgr* mpInstance;
};

inline void* sAIPawnTalkMgr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sAIPawnTalkMgr* sAIPawnTalkMgr::getInstance() {
    return ::sAIPawnTalkMgr::mpInstance;
}

inline void* sAIPawnTalkMgr::cAIPawnTalkInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* sAIPawnTalkMgr::cAIPawnTalkWaitNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "aStage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"

inline u32 sAIPawnTalkMgr::convTalkSituationWordToMsgNo(u32 wordSituation, u32 personal) const {
    const rAIPawnAutoWordTbl* p_paw_res = mpAIPawnTalkWordTbl.getResPtr();
    if (p_paw_res == nullptr) {
        return 0;
    }
    u32 num = p_paw_res->getDataNum();
    for (u32 i = 0; i < num; i++) {
        const cAIPawnAutoWordNode* p_node = p_paw_res->getData(i);
        if (p_node != nullptr && p_node->mAutoWordSituationID == wordSituation) {
            if (personal > 8) {
                return 0;
            }
            return p_node->mPersonalityMsgNos[personal];
        }
    }
    return 0;
}

inline u32 sAIPawnTalkMgr::convTalkSituationWordToSndNo(u32 wordSituation, u32 personal) const {
    const rAIPawnAutoWordTbl* p_paw_res = mpAIPawnTalkWordTbl.getResPtr();
    if (p_paw_res == nullptr) {
        return 0;
    }
    u32 num = p_paw_res->getDataNum();
    for (u32 i = 0; i < num; i++) {
        const cAIPawnAutoWordNode* p_node = p_paw_res->getData(i);
        if (p_node != nullptr && p_node->mAutoWordSituationID == wordSituation) {
            if (personal > 8) {
                return 0;
            }
            return p_node->mPersonalitySndNos[personal];
        }
    }
    return 0;
}

inline void sAIPawnTalkMgr::eraseLowLvMessage() {
    for (s32 i = mAIPawnTalkWaitStack.length(); i > 0; i--) {
        cAIPawnTalkWaitNode* node = mAIPawnTalkWaitStack[i - 1];
        if (node == nullptr) {
            continue;
        }
        if (!isLowLvMessage(node->mReqMsgNo)) {
            continue;
        }
        node->releasePawnTalkWaitNode();
        mAIPawnTalkWaitStack.erase(i - 1);
    }
}

inline cAIPawnAutoMotionNode* sAIPawnTalkMgr::getPawnTalkMotionNode(u32 situation, u32& beginIdx) {
    rAIPawnAutoMotionTbl* p_pam_res = mpAIPawnTalkMotionTbl.getResPtr();
    if (p_pam_res == nullptr) {
        return nullptr;
    }
    u32 num = p_pam_res->getDataNum();
    if (beginIdx >= num) {
        return nullptr;
    }
    for (u32 i = beginIdx; i < num; i++) {
        cAIPawnAutoMotionNode* p_node = p_pam_res->getData(i);
        if (p_node == nullptr) {
            continue;
        }
        if (p_node->mEnableSituation.check(situation)) {
            beginIdx = i + 1;
            return p_node;
        }
    }
    return nullptr;
}

inline bool sAIPawnTalkMgr::isLowLvMessage(u32 msgNo) {
    return msgNo != 25;
}

inline bool sAIPawnTalkMgr::isPauseStatus() {
    return sGame::getInstance()->isFadeOut() || sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6);
}

inline bool sAIPawnTalkMgr::isSituationTargetCore() const {
    return mIsSituationTargetCore;
}

inline void sAIPawnTalkMgr::releasePawnTalkMsgActive() {
    if (mActiveSoundHandle != 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->releaseRequestVoice(mActiveSoundHandle);
        mActiveSoundHandle = 0;
    }
    mActiveNode.releasePawnTalkWaitNode();
    mActiveRno = 0;
}

inline void sAIPawnTalkMgr::resetPawnTalkSituation() {
    mPawnTalkQuestSuccsessTimer = 0.0f;
    mPawnTalkQuestFailedTimer = 0.0f;
    mPawnTalkFieldInTimer = 0.0f;
    mPawnTalkFieldInOldLobby = false;
}

inline void sAIPawnTalkMgr::setIsSituationInBaseArea(bool flg) {
    mIsSituationInBaseArea = flg;
}

inline void sAIPawnTalkMgr::setIsSituationTargetCore(bool flg) {
    mIsSituationTargetCore = flg;
}

inline void sAIPawnTalkMgr::setPawnTalknTargetCoreTimer(f32 time) {
    mPawnTalknTargetCoreTimer = time;
}

inline void sAIPawnTalkMgr::updatePawnTalkInfoStack() {
    for (u32 i = 0; i < 16; i++) {
        if (mTalkInfoStack[i].mPawnLeave) {
            continue;
        }
        if (mTalkInfoStack[i].mInfoLifeTime <= 0.0f) {
            continue;
        }
        mTalkInfoStack[i].updatePawnTalkInfo(false);
    }
    for (u32 i = 0; i < 16; i++) {
        if (!mTalkInfoStack[i].mPawnLeave) {
            continue;
        }
        if (mTalkInfoStack[i].mInfoLifeTime <= 0.0f) {
            continue;
        }
        mTalkInfoStack[i].mInfoLifeTime -= sMain::getInstance()->mDeltaTime;
    }
}

inline void sAIPawnTalkMgr::updatePawnTalkMessageChat(sAIPawnTalkMgr::cAIPawnTalkWaitNode& node) {
    if (node.mCtrlFlag.check(cAIPawnTalkWaitNode::CTR_FLAG_MSG_REQ)) {
        return;
    }
    cAIPawnTalkInfo* p_info = node.getTalkInfo();
    if (p_info == nullptr || node.mReqMsgNo == 0) {
        return;
    }
    MT_CTSTR p_msg = p_info->mTalkMsgData.getMessage(node.mReqMsgNo - 1, 0);
    if (p_msg != nullptr) {
        sChat::getInstance()->addMessage(p_msg, sChat::CHAT_FILTER_GROUP_PAWN, p_info->mPawnFirstName.data(), true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    }
    node.mCtrlFlag.set(cAIPawnTalkWaitNode::CTR_FLAG_MSG_REQ);
}

inline void sAIPawnTalkMgr::updatePawnTalkSituation() {
    if (mPawnTalkQuestSuccsessTimer > 0.0f) {
        mPawnTalkQuestSuccsessTimer -= sMain::getInstance()->mDeltaTime;
    }
    if (mPawnTalkQuestFailedTimer > 0.0f) {
        mPawnTalkQuestFailedTimer -= sMain::getInstance()->mDeltaTime;
    }
    if (mPawnTalkFieldInTimer > 0.0f) {
        mPawnTalkFieldInTimer -= sMain::getInstance()->mDeltaTime;
    }
    aStage* p_stage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (p_stage != nullptr) {
        if (p_stage->isField()) {
            mPawnTalkFieldInTimer = 1800.0f;
        }
        mPawnTalkFieldInOldLobby = p_stage->isLobby();
    }
}

inline sAIPawnTalkMgr::cAIPawnTalkInfo::cAIPawnTalkInfo() {
    resetPawnTalkInfo();
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::decRefCntPawnTalkInfo() {
    ::sceAtomicDecrement32(&mRefCnt);
}

inline MtAllocator* sAIPawnTalkMgr::cAIPawnTalkInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::cAIPawnTalkInfo::DTI);
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::incRefCntPawnTalkInfo() {
    ::sceAtomicIncrement32(&mRefCnt);
}

inline bool sAIPawnTalkMgr::cAIPawnTalkInfo::initPawnTalkInfo(s32 talkPawnMemberIndex) {
    resetPawnTalkInfo();
    mPawnMemberIndex = talkPawnMemberIndex;
    if (!updatePawnTalkInfo(true)) {
        mPawnMemberIndex = -1;
        return false;
    }
    mRefCnt = 1;
    mInfoLifeTime = 150.0f;
    return true;
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::loadPawnVoiceArc() {
    mVoiceArc.clear();
    mpVoiceRes.releasePtr();
    ARC_TAGID tag_id = static_cast<sSoundExt*>(sSound::getInstance())->createPawnVoiceArcTag(mPawnSex, mPawnVoiceType, mPawnPersonality);
    mVoiceArc.addTag(tag_id);
    mVoiceArc.loadReqTag();
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::loadPawnVoiceRes() {
    rSoundStreamRequest* p_ssr = static_cast<sSoundExt*>(sSound::getInstance())->loadPawnVoiceStreamResource(mPawnSex, mPawnVoiceType, mPawnPersonality);
    if (p_ssr) {
        mpVoiceRes = p_ssr;
        p_ssr->release();
    }
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::cAIPawnTalkInfo::DTI)->memFree(p_addr);
}

inline void* sAIPawnTalkMgr::cAIPawnTalkInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::cAIPawnTalkInfo::DTI)->memAlloc(sz, align, ::sAIPawnTalkMgr::cAIPawnTalkInfo::DTI.getID());
}

inline void sAIPawnTalkMgr::cAIPawnTalkInfo::resetPawnTalkInfo() {
    mPawnRealPos = MtVector3::Zero;
    mRefCnt = 0;
    mPawnMemberIndex = PW_ID_INV;
    mPawnStageNo = -1;
    mPawnFirstName.fill(0);
    mPawnSex = 0u;
    mPawnVoiceType = 0u;
    mPawnPersonality = 0u;
    mPawnPitch = 0;
    mPawnMaster = false;
    mPawnLeave = false;
    mInfoLifeTime = 0.0f;
    mpVoiceRes.releasePtr();
    mTalkMsgData.reset();
}

inline sAIPawnTalkMgr::cAIPawnTalkWaitNode::cAIPawnTalkWaitNode() {
    mpTalkInfo = nullptr;
    mReqMsgNo = 0u;
    mReqSndNo = 0u;
    mLifeTime = 300.0f;
}

inline void sAIPawnTalkMgr::cAIPawnTalkWaitNode::copyWaitNode(sAIPawnTalkMgr::cAIPawnTalkWaitNode& node) {
    releasePawnTalkWaitNode();
    cAIPawnTalkInfo* p_info = node.mpTalkInfo;
    if (p_info != nullptr) {
        p_info->incRefCntPawnTalkInfo();
        mpTalkInfo = p_info;
    }
    mCtrlFlag = node.mCtrlFlag;
    mReqMsgNo = node.mReqMsgNo;
    mReqSndNo = node.mReqSndNo;
    mLifeTime = 450.0f;
}

inline sAIPawnTalkMgr::cAIPawnTalkInfo* sAIPawnTalkMgr::cAIPawnTalkWaitNode::getTalkInfo() {
    return const_cast<cAIPawnTalkInfo*>(getTalkInfoCore());
}

inline const sAIPawnTalkMgr::cAIPawnTalkInfo* sAIPawnTalkMgr::cAIPawnTalkWaitNode::getTalkInfo() const {
    return getTalkInfoCore();
}

inline const sAIPawnTalkMgr::cAIPawnTalkInfo* sAIPawnTalkMgr::cAIPawnTalkWaitNode::getTalkInfoCore() const {
    return mpTalkInfo;
}

inline void* sAIPawnTalkMgr::cAIPawnTalkWaitNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI)->memAlloc(sz, align, ::sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI.getID());
}

inline void sAIPawnTalkMgr::cAIPawnTalkWaitNode::releasePawnTalkWaitNode() {
    if (mpTalkInfo != nullptr) {
        mpTalkInfo->decRefCntPawnTalkInfo();
        mpTalkInfo = nullptr;
    }
    mCtrlFlag.clear();
    mReqMsgNo = 0u;
    mReqSndNo = 0u;
    mLifeTime = 300.0f;
}

inline MtAllocator* sAIPawnTalkMgr::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::DTI);
}

inline void sAIPawnTalkMgr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::DTI)->memFree(p_addr);
}

inline void sAIPawnTalkMgr::cAIPawnTalkWaitNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI)->memFree(p_addr);
}
