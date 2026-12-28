#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#include "cAIObject.h"
#include "cAIUserProcess.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtPoint;
class MtPropertyList;
class MtStream;
class MtString;
class cAICopiableParameter;
class cAIFSM;
class cAIUserProcess;
class rAIConditionTree;

// Declarations
class cAIFSMCluster;
class cAIFSMLink;
class cAIFSMNode;
class cAIFSMNodeProcess;
class rAIFSM;
class rAIFSMList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cAIFSMCluster : public cAIResource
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
    cAIFSMCluster();
    virtual ~cAIFSMCluster();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void copy(cAIFSMCluster* pSource);  // vtable slot 7
    bool createNodeList(u32 num);
    void setNodeNum(u32 num);
    u32 getNodeNum();
    u32 getNodeNumWithSetting(u32 setting);
    void setNode(cAIFSMNode* pNode, u32 index);
    cAIFSMNode* getNode(u32 index);
    cAIFSMNode* searchNode(u32 id);
    cAIFSMNode* searchNodeByUniqueId(u32 id);
    void setInitialStateId(u32);
    u32 getInitialStateId();
    cAIFSMNode* getInitialStateNode();
    void setOwnerNodeUniqueId(u32);
    u32 getOwnerNodeUniqueId();
protected:
    void destroyNodeList();
    void clearNodeList();
    void eraseNodeAll();
    void eraseNode(u32 index);
private:
    u32 mId;  // offset: 0x8
    u32 mOwnerNodeUniqueId;  // offset: 0xc
    u32 mInitialStateId;  // offset: 0x10
    u32 mNodeNum;  // offset: 0x14
    cAIFSMNode* * mpNodeList;  // offset: 0x18
public:
    static MyDTI DTI;
};

class cAIFSMLink : public cAIResource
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
    cAIFSMLink();
    virtual ~cAIFSMLink() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(cAIFSMLink* pSource);  // vtable slot 6
    void setDestinationNodeId(u32);
    u32 getDestinationNodeId();
    bool existCondition();
    u32 getConditionId();
protected:
    u32 mDestinationNodeId;  // offset: 0x8
    bool mExistCondition;  // offset: 0xc
    u32 mConditionId;  // offset: 0x10
public:
    static const u32 NO_DESTINATION_ID = 4294967295;
    static MyDTI DTI;
};

class cAIFSMNode : public cAIResource
{
    friend class cAIFSM;
    friend class cAIFSMCluster;
public:
    enum SETTING
    {
        SET_AFTER_TRANSITION_CHECK = 1,
        SET_IMMEDIATE_NEXT_MOVE = 2,
        SET_GO_ON_BY_TRANSITION = 4,
        SET_TRANSITION_FROM_ALL_ONCE = 8,
        DEFAULT_SETTING = 1,
        NO_SETTING = 0,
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
    cAIFSMNode();
    cAIFSMNode(MT_CTSTR nodeName);
    virtual ~cAIFSMNode();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void copy(cAIFSMNode* pSource);  // vtable slot 7
    u32 getId();
    void setUniqueId(u32);
    u32 getUniqueId();
    void setSubCluster(cAIFSMCluster*);
    cAIFSMCluster* getSubCluster();
    void setOwnerId(u32);
    u32 getOwnerId();
    bool createLinkList(u32 num);
    void destroyLinkList();
    void clearLinkList();
    void setLinkNum(u32 num);
    u32 getLinkNum();
    void setLink(cAIFSMLink* pLink, u32 index);
    cAIFSMLink* getLink(u32 index);
    bool createProcessList(u32 num);
    void setProcessNum(u32 num);
    u32 getProcessNum();
    void setProcess(cAIFSMNodeProcess* pProcess, u32 index);
    cAIFSMNodeProcess* getProcess(u32 index);
    void setUIPos(const MtPoint&);
    void setUIPos(s32, s32);
    s32 getUIPosX();
    s32 getUIPosY();
    void setColorType(u32);
    u32 getColorType();
    void setting(u32, bool);
    void setting(u32);
    u32 getSetting();
    u32 checkSetting(u32 s);
    void setUserAttribute(u32, bool);
    void setUserAttribute(u32);
    u32 checkUserAttribute(u32);
    bool existConditionTrainsitionFromAll();
    u32 getConditionTrainsitionFromAllId();
protected:
    void eraseLinkAll();
    void eraseLink(u32 index);
    void destroySubCluster();
    void destroyProcessList();
    void clearProcessList();
    void eraseProcessAll();
    void eraseProcess(u32 index);
private:
    void defaultInit();
protected:
    u32 mId;  // offset: 0x8
    u32 mUniqueId;  // offset: 0xc
    u32 mOwnerId;  // offset: 0x10
    u32 mLinkNum;  // offset: 0x14
    cAIFSMLink* * mpLinkList;  // offset: 0x18
    cAIFSMCluster* mpSubCluster;  // offset: 0x20
    u32 mProcessNum;  // offset: 0x28
    cAIFSMNodeProcess* * mpProcessList;  // offset: 0x30
    u32 mSetting;  // offset: 0x38
    u32 mUserAttribute;  // offset: 0x3c
    union
    {
    public:
        u32 mUIPos;  // offset: 0x0
        struct
        {
        public:
            u32 mUIPosX : 16;  // offset: 0x0
            u32 mUIPosY : 16;  // offset: 0x0
        };  // offset: 0x0
    };  // offset: 0x40
    u8 mColorType;  // offset: 0x44
    u8 mPad[3];  // offset: 0x45
    bool mExistConditionTrainsitionFromAll;  // offset: 0x48
    u32 mConditionTrainsitionFromAllId;  // offset: 0x4c
public:
    static const u32 SETTING_BIT_NUM = 4;
    static MyDTI DTI;
};

class cAIFSMNodeProcess : public cAIUserProcessReference
{
    friend class cAIFSM;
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
    cAIFSMNodeProcess(MT_CTSTR pname);
    virtual ~cAIFSMNodeProcess();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setup();
    void setParameter(cAICopiableParameter*);
    cAICopiableParameter* getParameter();
    virtual void copy(cAIFSMNodeProcess* pProcess);  // vtable slot 6
    cAIUserProcess* getUpdateProcess();
    cAIUserProcess* getStateProcess();
    cAIUserProcess* getExitProcess();
    cAIUserProcess* getStatusChangeProcess();
    cAIUserProcess* getExportProcess();
    cAIUserProcess* getImportProcess();
    cAICopiableParameter* createParameter();
    void convertResourceParameter();
    bool openEdit();
    bool closeEdit(bool useVirtual);
    cAIFSMNodeProcess* createClone();
protected:
    void destroyParameter();
    void convertResourceParameter(MtObject* pObject);
protected:
    cAICopiableParameter* mpParameter;  // offset: 0x18
    cAIUserProcess* mpUpdateProcess;  // offset: 0x20
    cAIUserProcess* mpStateProcess;  // offset: 0x28
    cAIUserProcess* mpExitProcess;  // offset: 0x30
    cAIUserProcess* mpStatusChangeProcess;  // offset: 0x38
    cAIUserProcess* mpExportProcess;  // offset: 0x40
    cAIUserProcess* mpImportProcess;  // offset: 0x48
public:
    static MyDTI DTI;
    static const u32 PROCESS_TYPE_NUM = 6;
};

class rAIFSM : public cResource
{
    friend class cAIFSM;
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
    rAIFSM();
    virtual ~rAIFSM();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void clear();  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void copy(rAIFSM* pSource);
    virtual void setup();  // vtable slot 16
    MT_CTSTR getName();
    void setOwnerObjectName(MT_CTSTR);
    MtString& getOwnerObjectName();
    bool createRootCluster();
    cAIFSMCluster* getRootCluster();
    rAIConditionTree* createConditionTree();
    rAIConditionTree* getConditionTree();
    u32 getHierarchyDepth(MtArray* pClusterList);
    void setFSMAttribute(u32, bool);
    u32 getFSMAttribute();
protected:
    void destroyRootCluster();
    void getHierarchyDepth(cAIFSMCluster* pCluster, u32& level, MtArray* pClusterList);
protected:
    MtString mOwnerObjectName;  // offset: 0x70
    cAIFSMCluster* mpRootCluster;  // offset: 0x78
    rAIConditionTree* mpConditionTree;  // offset: 0x80
    u32 mFSMAttribute;  // offset: 0x88
public:
    static const u32 DATA_VERSION = 2;
    static const u32 FSM_ATTR_UID_NODE = 1;
    static const u32 FSM_ATTR_UID_CLUSTER = 2;
    static MyDTI DTI;
};

class rAIFSMList : public cResource
{
public:
    class MyDTI;
    class Info;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Info : public MtObject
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
        Info(MT_CTSTR n);
        virtual ~Info();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool createFSM();
        void destroyFSM();
        rAIFSM* getFSM();
    public:
        MtString mName;  // offset: 0x8
        u32 mAttribute;  // offset: 0x10
        rAIFSM* mpFSM;  // offset: 0x18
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
    rAIFSMList();
    virtual ~rAIFSMList();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void clear();  // vtable slot 15
    virtual void setup();  // vtable slot 16
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    Info* searchInfo(MT_CTSTR n);
protected:
    bool createInfoList(u32 num);
    void clearInfoList();
    void destroyInfoList();
    void eraseInfoAll();
    void eraseInfo(u32 index);
    u32 getInfoNum();
    void setInfoNum(u32 num);
    Info* getInfo(u32 index);
    void setInfo(Info* pInfo, u32 index);
protected:
    u32 mInfoNum;  // offset: 0x70
    Info* * mpInfoList;  // offset: 0x78
public:
    static const u32 DATA_VERSION = 2;
    static MyDTI DTI;
};

inline void* cAIFSMCluster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMCluster::cAIFSMCluster() {
    this->mId = 0;
    this->mOwnerNodeUniqueId = 0;
    this->mInitialStateId = 0xFFFFFFFF;
    this->mNodeNum = 0;
    this->mpNodeList = nullptr;
}

inline void cAIFSMCluster::setNodeNum(u32 num) {
    this->::cAIFSMCluster::createNodeList(num);
}

inline u32 cAIFSMCluster::getNodeNum() {
    return this->mNodeNum;
}

inline void* cAIFSMLink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMLink::cAIFSMLink() {
    this->mDestinationNodeId = 0;
    this->mExistCondition = false;
    this->mConditionId = 0;
}

inline void* cAIFSMNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMNode::cAIFSMNode() {
    this->mId = 0;
    this->mUniqueId = 0;
    this->mpProcessList = nullptr;
    this->mLinkNum = 0;
    this->mpLinkList = nullptr;
    this->mpSubCluster = nullptr;
    this->mProcessNum = 0;
    this->mSetting = 1;
    this->mUserAttribute = 0;
    this->mExistConditionTrainsitionFromAll = false;
    this->mConditionTrainsitionFromAllId = 0;
    this->mUIPos = 0;
    this->mColorType = 0;
}

inline void cAIFSMNode::setLinkNum(u32 num) {
    this->::cAIFSMNode::createLinkList(num);
}

inline u32 cAIFSMNode::getLinkNum() {
    return this->mLinkNum;
}

inline void cAIFSMNode::setProcessNum(u32 num) {
    this->::cAIFSMNode::createProcessList(num);
}

inline u32 cAIFSMNode::getProcessNum() {
    return this->mProcessNum;
}

inline void* cAIFSMNodeProcess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMNodeProcess::~cAIFSMNodeProcess() {
    delete mpParameter;
    mpParameter = nullptr;
}

inline cAICopiableParameter* cAIFSMNodeProcess::getParameter() {
    return this->mpParameter;
}

inline void* rAIFSM::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIFSM::rAIFSM() {
    this->::cResource::mAttr = 18;
    this->mFSMAttribute = 0;
    this->mpConditionTree = nullptr;
    this->mpRootCluster = nullptr;
}

inline void* rAIFSMList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIFSMList::rAIFSMList() {
    this->::cResource::mAttr = 18;
    this->mInfoNum = 0;
    this->mpInfoList = nullptr;
}

inline void* rAIFSMList::Info::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* cAIFSMCluster::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline u32 cAIFSMCluster::getInitialStateId() {
    return mInitialStateId;
}

inline u32 cAIFSMCluster::getOwnerNodeUniqueId() {
    return mOwnerNodeUniqueId;
}

inline bool cAIFSMLink::existCondition() {
    // unproven
    return mExistCondition;
}

inline u32 cAIFSMLink::getConditionId() {
    // unproven
    return mConditionId;
}

inline u32 cAIFSMLink::getDestinationNodeId() {
    // unproven
    return mDestinationNodeId;
}

inline u32 cAIFSMNode::checkSetting(u32 s) {
    return mSetting & s;
}

inline bool cAIFSMNode::existConditionTrainsitionFromAll() {
    return mExistConditionTrainsitionFromAll;
}

inline MtAllocator* cAIFSMNode::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline u32 cAIFSMNode::getConditionTrainsitionFromAllId() {
    return mConditionTrainsitionFromAllId;
}

inline cAIFSMCluster* cAIFSMNode::getSubCluster() {
    // unproven
    return mpSubCluster;
}

inline u32 cAIFSMNode::getUniqueId() {
    return mUniqueId;
}

inline cAIFSMNodeProcess::cAIFSMNodeProcess(MT_CTSTR pname) {
    mpParameter = nullptr;
    mpUpdateProcess = nullptr;
    mpStateProcess = nullptr;
    mpExitProcess = nullptr;
    mpStatusChangeProcess = nullptr;
    mpExportProcess = nullptr;
    mpImportProcess = nullptr;
    mContainerName = pname;
    mCategoryName = "cAIFSMProcessContainer";
}

inline void cAIFSMNodeProcess::destroyParameter() {
    delete mpParameter;
    mpParameter = nullptr;
}

inline rAIConditionTree* rAIFSM::getConditionTree() {
    return mpConditionTree;
}

inline u32 rAIFSM::getFSMAttribute() {
    return mFSMAttribute;
}

inline cAIFSMCluster* rAIFSM::getRootCluster() {
    return mpRootCluster;
}

inline MtAllocator* rAIFSMList::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline rAIFSMList::Info::Info(MT_CTSTR n) : mName(n), mAttribute(0), mpFSM(nullptr) {
}

inline MtAllocator* rAIFSMList::Info::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIFSMList::Info::DTI);
}

inline void* cAIFSMCluster::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMCluster::DTI)->memAlloc(sz, align, ::cAIFSMCluster::DTI.::MtDTI::mID);
}

inline void cAIFSMCluster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMCluster::DTI)->memFree(p_addr);
}

inline void* cAIFSMLink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMLink::DTI)->memAlloc(sz, align, ::cAIFSMLink::DTI.::MtDTI::mID);
}

inline void cAIFSMLink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMLink::DTI)->memFree(p_addr);
}

inline void* cAIFSMNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMNode::DTI)->memAlloc(sz, align, ::cAIFSMNode::DTI.::MtDTI::mID);
}

inline void cAIFSMNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMNode::DTI)->memFree(p_addr);
}

inline void cAIFSMNodeProcess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMNodeProcess::DTI)->memFree(p_addr);
}

inline void* rAIFSM::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIFSM::DTI)->memAlloc(sz, align, ::rAIFSM::DTI.::MtDTI::mID);
}

inline void rAIFSM::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIFSM::DTI)->memFree(p_addr);
}

inline void* rAIFSMList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIFSMList::DTI)->memAlloc(sz, align, ::rAIFSMList::DTI.::MtDTI::mID);
}

inline void rAIFSMList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIFSMList::DTI)->memFree(p_addr);
}

inline void rAIFSMList::Info::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIFSMList::Info::DTI)->memFree(p_addr);
}
