#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cQuestFunctionManagerBAse.h"
#include "nQuest.h"
#include "rCycleQuestInfo.h"
#include "rTutorialQuestGroup.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cArcLoaderBase;
class cJobMasterCtrl;
class cTalkMsgData;
namespace nQuest { class QUEST_ID; }
class rCycleQuestInfo;
class rGUIMessage;
class rJobMasterCtrl;
class rJobTutorialQuestList;
class rPawnQuestTalk;
class rQuestSequenceList;
class rQuestTextData;
class rTutorialQuestGroup;

// Declarations
class cQuestResourceManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cQuestResourceManager : public cQuestFunctionManagerBase
{
public:
    enum
    {
        QUEST_RESOURCE_NUM = 200,
    };
public:
    class MyDTI;
    class cQuestResource;
    class cQuestContentResource;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cQuestResource : public MtObject
    {
        friend class cQuestResourceManager;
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
        MT_CTSTR getQuestName() const;
        MT_CTSTR getRewardName() const;
        MT_CTSTR getOrderMsg() const;
        MT_CTSTR getPurposeMsg(s32 purposeNo) const;
        MT_CTSTR getFindInfoMsg() const;
        MT_CTSTR getFindInfoDetailMsg() const;
        MT_CTSTR getSayPatternMsg(s32 msgIdx) const;
        u32 getPurposeNum() const;
        MT_CTSTR getContentsDetailMsg() const;
        MT_CTSTR getCycleContentsDetailMsg() const;
        cTalkMsgData* getMessageData() const;
        cTalkMsgData* getExmineData() const;
        rPawnQuestTalk* getPawnQuestTalk() const;
        nQuest::QUEST_ID getQuestId() const;
        u32 getQuestIdU32() const;
        bool isFinishedLoading() const;
        bool hasQuestText() const;
        s32 getGmdIdx(nQuest::QUEST_TEXT_TYPE textType) const;
        s32 getGmdIdx(nQuest::QUEST_TEXT_TYPE textType, s32 idx) const;
        u32 getPriority() const;
        u64 getTimeStamp() const;
        void setTimeStamp(u64 createTime);
        void init(nQuest::QUEST_ID questId);
        void move();
    protected:
        bool loadArchive();
        void loadResource();
        void loadMessageData();
        void loadExmineData();
    public:
        cQuestResource();
        cQuestResource(u64 time);
        virtual ~cQuestResource();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    protected:
        TICKET mArcTicket;  // offset: 0x8
        u64 mCreateTime;  // offset: 0x10
        rGUIMessage* mpQuestText;  // offset: 0x18
        rQuestTextData* mpQuestTextDetail;  // offset: 0x20
        cTalkMsgData* mpQuestMessageData;  // offset: 0x28
        cTalkMsgData* mpQuestExmineData;  // offset: 0x30
        rPawnQuestTalk* mpPawnQuestTalk;  // offset: 0x38
        nQuest::QUEST_ID mQuestId;  // offset: 0x40
        bool mIsFinishedLoading;  // offset: 0x50
    public:
        static MyDTI DTI;
    };
public:
    class cQuestContentResource : public MtObject
    {
        friend class cQuestResourceManager;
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
        rGUIMessage* getContentTextRes() const;
        nQuest::QUEST_ID getQuestId() const;
        u32 getQuestIdU32() const;
        bool isFinishedLoading() const;
        bool hasCycleContentInfo() const;
        u32 getContentCategory() const;
        u32 getContentSubCategory() const;
        bool isContentRelease() const;
        void setIsContentRelease(bool isContentRelease);
        void initContentCategory(u32 ContentCategory, u32 ContentSubCategory);
        void move();
    protected:
        bool loadArchive();
        void loadResource();
    public:
        cQuestContentResource();
        virtual ~cQuestContentResource();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    protected:
        TICKET mArcTicket;  // offset: 0x8
        rGUIMessage* mpCycleQuestInfo;  // offset: 0x10
        u32 mContentCategory;  // offset: 0x18
        u32 mContentSubCategory;  // offset: 0x1c
        bool mIsFinishedLoading;  // offset: 0x20
        bool mIsContentRelease;  // offset: 0x21
    public:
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
    MT_CTSTR getQuestName(nQuest::QUEST_ID questId) const;
    MT_CTSTR getRewardBoxQuestName(nQuest::QUEST_ID questId) const;
    MT_CTSTR getOrderMsg(nQuest::QUEST_ID questId) const;
    MT_CTSTR getPurposeMsg(nQuest::QUEST_ID questId, s32 purposeNo) const;
    MT_CTSTR getFindInfoMsg(nQuest::QUEST_ID questId) const;
    MT_CTSTR getFindInfoDetailMsg(nQuest::QUEST_ID questId) const;
    MT_CTSTR getSayPatternMsg(nQuest::QUEST_ID questId, s32 msgIdx) const;
    u32 getPurposeNum(nQuest::QUEST_ID questId) const;
    MT_CTSTR getContentsDetailMsg(nQuest::QUEST_ID questId) const;
    MT_CTSTR getCycleContentsDetailMsg(nQuest::QUEST_ID questId) const;
    cTalkMsgData* getMessageData(nQuest::QUEST_ID questId) const;
    cTalkMsgData* getExmineData(nQuest::QUEST_ID questId) const;
    rPawnQuestTalk* getPawnQuestTalk(nQuest::QUEST_ID questId) const;
    u32 getQuestSequence(nQuest::QUEST_ID questId) const;
    MT_CTSTR getOrderCondition(u32 Idx) const;
    MT_CTSTR getLightQuestPurpose(u32 Idx) const;
    cJobMasterCtrl* getJobMasterCtrlData(u32 JobId) const;
    u32 getJobTutorialQuestNum() const;
    nQuest::QUEST_ID getJobTutorialQuestId(u32 idx) const;
    rCycleQuestInfo::cCycleQuestInfo* getCycleQuestInfo(u32 ContentType, u32 ContentSubType);
    MT_CTSTR getContentTextCore(u32 ContentType, u32 ContentSubType, u32 Idx);
    MT_CTSTR getCycleContentsName(u32 ContentType, u32 ContentSubType);
    MT_CTSTR getCycleContentsInfo(u32 ContentType, u32 ContentSubType);
    MT_CTSTR getCycleContentsOrderPlace(u32 ContentType, u32 ContentSubType);
    MT_CTSTR getCycleContentsSituationName(u32 ContentType, u32 ContentSubType, u32 Period);
    MT_CTSTR getCycleContentsSituationInfo(u32 ContentType, u32 ContentSubType, u32 Period);
    MT_CTSTR getCycleContentsSituationDetailedInfo(u32 ContentType, u32 ContentSubType, u32 Period);
    u32 getCycleContentsGatherStageNo(u32 ContentType, u32 ContentSubType);
    u32 getCycleContentsGatherStartPos(u32 ContentType, u32 ContentSubType);
    u32 getCycleContentsGatherNpcId(u32 ContentType, u32 ContentSubType);
    u32 getCycleContentsCategory(u32 NpcId);
    u32 getCycleContentsSubCategory(u32 NpcId);
    u32 getCycleContentsSubCategory(u32 NpcId, u32 Id);
    u32 getCycleContentsSubCategoryNum(u32 NpcId);
    const rTutorialQuestGroup::cGroup* getTutorialQuestGroup(u32 groupId) const;
    bool isFinishedLoading(nQuest::QUEST_ID questId) const;
    bool isFinishedLoadingRewardBox(nQuest::QUEST_ID questId) const;
    bool hasQuestText(nQuest::QUEST_ID questId) const;
    bool hasRequest(nQuest::QUEST_ID questId) const;
    void setFlagContentRelease(u32 ContentCategory, u32 ContentSubCategory, bool isContentRelease);
    void setFlagOpenNewspaper(bool isOpen);
protected:
    cQuestResource* getQuestResource(nQuest::QUEST_ID questId) const;
    cQuestResource* getQuestResourceRewardBox(nQuest::QUEST_ID questId) const;
    cQuestContentResource* getQuestContentResource(u32 ContentCategory, u32 ContentSubCategory) const;
public:
    void requestLoadResource(nQuest::QUEST_ID questId);
    void requestLoadResourceRewardBox(nQuest::QUEST_ID questId);
    void initContentCategory(u32 ContentCategory, u32 ContentSubCategory);
    void move();
    virtual void release();  // vtable slot 6
    void releaseRewardBox();
    void initGame();
    void releaseContentResource();
protected:
    cQuestResource* newInstanceQuestResource(nQuest::QUEST_ID questId);
    void deleteInstanceQuestResource(cQuestResource* * pResource);
    void releaseQuestResource();
public:
    cQuestResourceManager();
    virtual ~cQuestResourceManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtTypedArray<cQuestResource> mRewardBoxResource;  // offset: 0x8
    cQuestResource* mpQuestResource[200];  // offset: 0x28
    rQuestSequenceList* mpQuestSequence;  // offset: 0x668
    rJobTutorialQuestList* mpJobTutoQuestList;  // offset: 0x670
    rGUIMessage* mpOrderCondition;  // offset: 0x678
    rGUIMessage* mpLightQuestText;  // offset: 0x680
    rJobMasterCtrl* mpJobMasterCtrl;  // offset: 0x688
    rCycleQuestInfo* mpCycleQuestInfo;  // offset: 0x690
    rTutorialQuestGroup* mpTutoQuestGroup;  // offset: 0x698
    u32 mQuestResourceNum;  // offset: 0x6a0
    MtTypedArray<cQuestContentResource> mContentResource;  // offset: 0x6a8
    bool mIsOpenNews;  // offset: 0x6c8
public:
    static MyDTI DTI;
};

inline void* cQuestResourceManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestResourceManager::cQuestResource::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u64 cQuestResourceManager::cQuestResource::getTimeStamp() const {
    return this->mCreateTime;
}

inline void* cQuestResourceManager::cQuestContentResource::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGUIMessage* cQuestResourceManager::cQuestContentResource::getContentTextRes() const {
    return this->mpCycleQuestInfo;
}

inline u32 cQuestResourceManager::cQuestContentResource::getContentCategory() const {
    return this->mContentCategory;
}

inline u32 cQuestResourceManager::cQuestContentResource::getContentSubCategory() const {
    return this->mContentSubCategory;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/rGUIMessage.h"
#include "rQuestTextData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"

inline void cQuestResourceManager::deleteInstanceQuestResource(cQuestResourceManager::cQuestResource* * pResource) {
    if (*pResource != nullptr) {
        mQuestResourceNum--;
        delete *pResource;
        *pResource = nullptr;
    }
}

inline cQuestResourceManager::cQuestContentResource* cQuestResourceManager::getQuestContentResource(u32 ContentCategory, u32 ContentSubCategory) const {
    for (u32 i = 0; i < mContentResource.length(); i++) {
        cQuestContentResource* pRes = static_cast<cQuestContentResource*>(mContentResource.MtArray::operator[](i));
        if (pRes != nullptr && pRes->mContentCategory == ContentCategory && pRes->mContentSubCategory == ContentSubCategory) {
            return pRes;
        }
    }
    return nullptr;
}

inline cQuestResourceManager::cQuestResource* cQuestResourceManager::getQuestResource(nQuest::QUEST_ID questId) const {
    for (u32 i = 0; i < 200; i++) {
        if (mpQuestResource[i] == nullptr || mpQuestResource[i]->getQuestId() != questId) {
            continue;
        }
        return mpQuestResource[i];
    }
    return nullptr;
}

inline cQuestResourceManager::cQuestResource* cQuestResourceManager::getQuestResourceRewardBox(nQuest::QUEST_ID questId) const {
    const u32 resNum = mRewardBoxResource.length();
    for (u32 i = 0; i < resNum; i++) {
        cQuestResource* pRes = mRewardBoxResource[i];
        if (pRes == nullptr) {
            continue;
        }
        if (pRes->getQuestId() != questId) {
            continue;
        }
        return pRes;
    }
    return nullptr;
}

inline cQuestResourceManager::cQuestResource* cQuestResourceManager::newInstanceQuestResource(nQuest::QUEST_ID questId) {
    cQuestResource* pRes = new (16u) cQuestResource(static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime().getTime());
    if (pRes == nullptr) {
        return nullptr;
    }
    pRes->init(questId);
    mQuestResourceNum++;
    return pRes;
}

inline void cQuestResourceManager::releaseContentResource() {
    if (mIsOpenNews) {
        return;
    }
    u32 contentResNum = mContentResource.length();
    for (u32 idx = 0; idx < contentResNum; idx++) {
        cQuestContentResource* pRes = mContentResource[idx];
        if (!pRes->isContentRelease()) {
            continue;
        }
        mContentResource.erase(idx);
        contentResNum--;
        idx--;
        delete pRes;
        if (contentResNum == 0) {
            break;
        }
    }
}

inline bool cQuestResourceManager::cQuestContentResource::isContentRelease() const {
    return mIsContentRelease;
}

inline bool cQuestResourceManager::cQuestContentResource::loadArchive() {
    if (mIsFinishedLoading) {
        return true;
    }
    if (mArcTicket == sArchiveManager::INVALID_TICKET) {
        return false;
    }
    if (!sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
        return false;
    }
    loadResource();
    mIsFinishedLoading = true;
    return true;
}

inline void cQuestResourceManager::cQuestContentResource::move() {
    loadArchive();
}

inline void cQuestResourceManager::cQuestContentResource::setIsContentRelease(bool isContentRelease) {
    mIsContentRelease = isContentRelease;
}

inline cQuestResourceManager::cQuestResource::cQuestResource() : mArcTicket(sArchiveManager::INVALID_TICKET), mCreateTime(0), mpQuestText(nullptr), mpQuestTextDetail(nullptr), mpQuestMessageData(nullptr), mpQuestExmineData(nullptr), mpPawnQuestTalk(nullptr), mQuestId(0u), mIsFinishedLoading(false) {
}

inline cQuestResourceManager::cQuestResource::cQuestResource(u64 time) : mArcTicket(sArchiveManager::INVALID_TICKET), mCreateTime(time), mpQuestText(nullptr), mpQuestTextDetail(nullptr), mpQuestMessageData(nullptr), mpQuestExmineData(nullptr), mpPawnQuestTalk(nullptr), mQuestId(0u), mIsFinishedLoading(false) {
}

inline MtAllocator* cQuestResourceManager::cQuestResource::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getContentsDetailMsg() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_CONTENTS_DETAIL);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getCycleContentsDetailMsg() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_GM_INFO);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline cTalkMsgData* cQuestResourceManager::cQuestResource::getExmineData() const {
    return mpQuestExmineData;
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getFindInfoDetailMsg() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_FIND_INFO_DETAIL);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getFindInfoMsg() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_FIND_INFO);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline s32 cQuestResourceManager::cQuestResource::getGmdIdx(nQuest::QUEST_TEXT_TYPE textType) const {
    return getGmdIdx(textType, 0);
}

inline s32 cQuestResourceManager::cQuestResource::getGmdIdx(nQuest::QUEST_TEXT_TYPE textType, s32 idx) const {
    if (!hasQuestText()) {
        return -1;
    }
    s32 count = 0;
    const u32 nodeNum = mpQuestTextDetail->mArray.length();
    for (u32 i = 0; i < nodeNum; i++) {
        rQuestTextData::cTextData* pTextData = mpQuestTextDetail->mArray[i];
        if (pTextData->mType != textType) {
            continue;
        }
        count++;
        if (count > idx) {
            const u32 gmdIdx = pTextData->mMsgGmdIdx;
            if (gmdIdx < mpQuestText->getMessageNum()) {
                return gmdIdx;
            }
        }
    }
    return -1;
}

inline cTalkMsgData* cQuestResourceManager::cQuestResource::getMessageData() const {
    return mpQuestMessageData;
}

inline rPawnQuestTalk* cQuestResourceManager::cQuestResource::getPawnQuestTalk() const {
    return mpPawnQuestTalk;
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getPurposeMsg(s32 purposeNo) const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_PURPOSE, purposeNo);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline nQuest::QUEST_ID cQuestResourceManager::cQuestResource::getQuestId() const {
    return mQuestId;
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getQuestName() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_NAME);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline MT_CTSTR cQuestResourceManager::cQuestResource::getSayPatternMsg(s32 msgIdx) const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_SAY_PATTERN, msgIdx);
    if (gmdIdx == -1) {
        return "";
    }
    return mpQuestText->getMessage(gmdIdx);
}

inline bool cQuestResourceManager::cQuestResource::hasQuestText() const {
    return mpQuestText != nullptr && mpQuestTextDetail != nullptr;
}

inline bool cQuestResourceManager::cQuestResource::isFinishedLoading() const {
    return mIsFinishedLoading;
}

inline bool cQuestResourceManager::cQuestResource::loadArchive() {
    if (mIsFinishedLoading) {
        return true;
    }
    if (mArcTicket == sArchiveManager::INVALID_TICKET) {
        return false;
    }
    if (!sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
        return false;
    }
    loadResource();
    mIsFinishedLoading = true;
    return true;
}

inline void cQuestResourceManager::cQuestResource::move() {
    loadArchive();
}

inline void* cQuestResourceManager::cQuestResource::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::cQuestResource::DTI)->memAlloc(sz, align, ::cQuestResourceManager::cQuestResource::DTI.::MtDTI::getID());
}

inline void cQuestResourceManager::cQuestResource::setTimeStamp(u64 createTime) {
    mCreateTime = createTime;
}

inline MtAllocator* cQuestResourceManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::DTI);
}

inline void cQuestResourceManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::DTI)->memFree(p_addr);
}

inline void cQuestResourceManager::cQuestResource::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::cQuestResource::DTI)->memFree(p_addr);
}

inline void* cQuestResourceManager::cQuestContentResource::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::cQuestContentResource::DTI)->memAlloc(sz, align, ::cQuestResourceManager::cQuestContentResource::DTI.::MtDTI::getID());
}

inline void cQuestResourceManager::cQuestContentResource::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestResourceManager::cQuestContentResource::DTI)->memFree(p_addr);
}

inline cQuestResourceManager::cQuestContentResource::cQuestContentResource() {
    this->mArcTicket = ::sArchiveManager::INVALID_TICKET;
    this->mIsFinishedLoading = false;
    this->mIsContentRelease = false;
    this->mContentCategory = 0;
    this->mContentSubCategory = 0;
    this->mpCycleQuestInfo = nullptr;
}
