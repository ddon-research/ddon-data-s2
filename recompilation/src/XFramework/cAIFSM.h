#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cAIConditionTree.h"
#include "cAIObject.h"
#include "cAIUserProcess.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cAIConditionTree;
class cAICopiableParameter;
class cAIFSMCluster;
class cAIFSMNode;
class cAIUserProcess;
class cFSMCore;
class rAIFSM;

// Declarations
class cAIFSM;
class cAIFSMData;
class cAIFSMProcessContainer;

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

class cAIFSMData : public cAIObject
{
public:
    class MyDTI;
    class Core;
    class Cluster;
    class ClusterLog;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Core : public MtObject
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
        Core();
        Core(const cAIFSMData::Core& c);
        virtual ~Core();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool createClusterList(u32 num);
        void destroyClusterList();
        u32 getClusterNum() const;
        void setClusterNum(u32 num);
        cAIFSMData::Cluster* getCluster(u32 index) const;
        void setCluster(cAIFSMData::Cluster* pCluster, u32 index);
        bool createClusterLogList(u32 num);
        void destroyClusterLogList();
        u32 getClusterLogNum() const;
        void setClusterLogNum(u32 num);
        cAIFSMData::ClusterLog* getClusterLog(u32 index) const;
        void setClusterLog(cAIFSMData::ClusterLog* pCluster, u32 index);
        u32 calcStreamDataSize();
        u32 covertToStreamData(u32* stream);
        u32 covertFromStreamData(const u32* stream);
        void copy(const cAIFSMData::Core& source);
    public:
        u64 mResourceId;  // offset: 0x8
        s32 mIFree[8];  // offset: 0x10
        f32 mFFree[8];  // offset: 0x30
        u32 mClusterNum;  // offset: 0x50
        cAIFSMData::Cluster* * mpCluster;  // offset: 0x58
        u32 mClusterLogNum;  // offset: 0x60
        cAIFSMData::ClusterLog* * mpClusterLog;  // offset: 0x68
        static MyDTI DTI;
    };
public:
    class Cluster : public MtObject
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
        Cluster();
        Cluster(const cAIFSMData::Cluster& c);
        virtual ~Cluster() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void copy(const cAIFSMData::Cluster& source);
    public:
        u32 mId;  // offset: 0x8
        u32 mNextId;  // offset: 0xc
        u32 mStatus;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class ClusterLog : public MtObject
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
        ClusterLog();
        ClusterLog(const cAIFSMData::ClusterLog& c);
        virtual ~ClusterLog();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        bool createTransitionOnceStateList(u32 num);
        void destroyTransitionOnceStateList();
        u32 getTransitionOnceState(u32 index);
        void setTransitionOnceState(u32 id, u32 index);
        u32 getTransitionOnceStateNum() const;
        void setTransitionOnceStateNum(u32 num);
        void copy(const cAIFSMData::ClusterLog& source);
    public:
        u32 mClusterId;  // offset: 0x8
        u32 mTransitionOnceStateNum;  // offset: 0xc
        u32* mTransitionOnceStateList;  // offset: 0x10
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
    cAIFSMData();
    cAIFSMData(const cAIFSMData& c);
    virtual ~cAIFSMData();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void clear();
    bool createCoreList(u32 num);
    void destroyCoreList();
    u32 covertToStreamData();
    bool covertFromStreamData(const u32* stream);
    void destroyStreamData();
    Core* getCore(u32 index) const;
    u32 getCoreNum() const;
    void setCoreNum(u32 num);
    void setCore(Core* pCore, u32 index);
    u32 getStreamDataSize() const;
    const u32* getStreamData();
    void copyStreamData(u32* buf);
    void copy(const cAIFSMData& source);
    const cAIFSMData& operator=(const cAIFSMData&);
public:
    s32 mIFree[8];  // offset: 0x8
    f32 mFFree[8];  // offset: 0x28
    u32 mCoreNum;  // offset: 0x48
    Core* * mpCore;  // offset: 0x50
    u32 mStreamDataSize;  // offset: 0x58
    u32* mStreamData;  // offset: 0x60
    static const u32 ST_TRANSITION_OCCUR = 1;
    static const u32 STRM_SIZE_BASE = 18;
    static const u32 STRM_SIZE_CORE_BASE = 3;
    static const u32 STRM_SIZE_CLUSTER = 3;
    static const u32 STRM_SIZE_TRANSITION_ONCE = 1;
    static MyDTI DTI;
};

class cAIFSMProcessContainer : public cAIUserProcessContainer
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
    cAIFSMProcessContainer();
    cAIFSMProcessContainer(MT_CTSTR n, const MtDTI* pFuncDTI, MT_CTSTR funcOwnerName, const MtDTI* pParamDTI, cAIUserProcessCallback::CALLBACK_FUNC pUpdateFunc, cAIUserProcessCallback::CALLBACK_FUNC pStateFunc, cAIUserProcessCallback::CALLBACK_FUNC pExitFunc, cAIUserProcessCallback::CALLBACK_FUNC pChangeFunc, cAIUserProcessCallback::CALLBACK_FUNC pExportFunc, cAIUserProcessCallback::CALLBACK_FUNC pImportFunc);
    cAIFSMProcessContainer(MT_CTSTR n, MT_CTSTR toolname, const MtDTI* pFuncDTI, MT_CTSTR funcOwnerName, const MtDTI* pParamDTI, cAIUserProcessCallback::CALLBACK_FUNC pUpdateFunc, cAIUserProcessCallback::CALLBACK_FUNC pStateFunc, cAIUserProcessCallback::CALLBACK_FUNC pExitFunc, cAIUserProcessCallback::CALLBACK_FUNC pChangeFunc, cAIUserProcessCallback::CALLBACK_FUNC pExportFunc, cAIUserProcessCallback::CALLBACK_FUNC pImportFunc);
    cAIFSMProcessContainer(MT_CTSTR n, const MtDTI* pFuncDTI, cAIUserProcessCallback::CALLBACK_FUNC pUpdateFunc, cAIUserProcessCallback::CALLBACK_FUNC pStateFunc, const MtDTI* pParamDTI, MT_CTSTR funcOwnerName);
    cAIFSMProcessContainer(MT_CTSTR n, const MtDTI* pFuncDTI, cAIUserProcessCallback::CALLBACK_FUNC pUpdateFunc, cAIUserProcessCallback::CALLBACK_FUNC pStateFunc, cAIUserProcessCallback::CALLBACK_FUNC pExitFunc, const MtDTI* pParamDTI, MT_CTSTR funcOwnerName);
    cAIFSMProcessContainer(MT_CTSTR n, cAIUserProcess* pUpdateObj, cAIUserProcess* pStateObj, const MtDTI* pParamDTI);
    cAIFSMProcessContainer(MT_CTSTR n, cAIUserProcess* pUpdateObj, cAIUserProcess* pStateObj, cAIUserProcess* pExitObj, const MtDTI* pParamDTI);
    virtual ~cAIFSMProcessContainer();
protected:
    void setProcessFunc(const MtDTI* pFuncDTI, MT_CTSTR funcOwnerName, const MtDTI* pParamDTI, cAIUserProcessCallback::CALLBACK_FUNC pUpdateFunc, cAIUserProcessCallback::CALLBACK_FUNC pStateFunc, cAIUserProcessCallback::CALLBACK_FUNC pExitFunc, cAIUserProcessCallback::CALLBACK_FUNC pChangeFunc, cAIUserProcessCallback::CALLBACK_FUNC pExportFunc, cAIUserProcessCallback::CALLBACK_FUNC pImportFunc);
public:
    static MyDTI DTI;
};

class cAIFSM : public cAIObject
{
    friend class cFSMCore;
public:
    class MyDTI;
    class Core;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Core : public MtObject
    {
        friend class cAIFSM;
    public:
        enum STATUS
        {
            ST_WORK = 0,
            ST_SLEEP = 1,
        };
    public:
        class MyDTI;
        class ClusterDriveInfo;
        class ClusterWork;
        class ClearTransitionFromAllOnceParam;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class ClusterDriveInfo : public cAIObject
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
            ClusterDriveInfo();
            void clear();
            u32 getNodeIndex();
        public:
            cAIFSMCluster* mpCluster;  // offset: 0x8
            cAIFSM::Core::ClusterWork* mpClusterWork;  // offset: 0x10
            cAIFSMNode* mpNode;  // offset: 0x18
            cAIFSMNode* mpNextNode;  // offset: 0x20
            bool mOccurTransition;  // offset: 0x28
            bool mIsTransitionFromAll;  // offset: 0x29
            bool mPassTransitionCheck;  // offset: 0x2a
            bool mRequestUpdateProcess;  // offset: 0x2b
            bool mIsUpdated;  // offset: 0x2c
            s32 mConditionWaitFlag;  // offset: 0x30
            f32 mConditionWaitTime;  // offset: 0x34
            u32 mDepth;  // offset: 0x38
            u32 mCurrentProcessNo;  // offset: 0x3c
            static MyDTI DTI;
        };
    public:
        class ClusterWork : public cAIObject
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
            ClusterWork();
            virtual ~ClusterWork();
            void clear();
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
            bool setCluster(cAIFSMCluster* pCluster);
            cAIFSMCluster* getCluster();
            bool existsTransitionOnceState(u32 id);
            void registerTransitionOnceState(u32 id);
            bool clearTransitionOnceState(u32 id);
            void clearTransitionOnceStateAll();
            u32 getTransitionOnceStateNum();
            u32 getTransitionOnceState(u32 index);
        private:
            bool createTransitionOnceStateList(u32 len);
            void destroyTransitionOnceStateList();
        private:
            cAIFSMCluster* mpCluster;  // offset: 0x8
            u32 mTransitionOnceStateListLength;  // offset: 0x10
            u32 mTransitionOnceStateNum;  // offset: 0x14
            u32* mTransitionOnceStateList;  // offset: 0x18
        public:
            static MyDTI DTI;
        };
    public:
        class ClearTransitionFromAllOnceParam : public cAICopiableParameter
        {
        public:
            enum CLEAR_TYPE
            {
                CT_ALL = 0,
                CT_CLUSTER = 1,
                CT_CLUSTER_ALL = 2,
                CT_DIRECT = 3,
                CT_DIRECT_ALL = 4,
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
            ClearTransitionFromAllOnceParam();
            virtual ~ClearTransitionFromAllOnceParam() {}
            virtual void copy(cAICopiableParameter* pParam);  // vtable slot 6
            virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        public:
            u32 mType;  // offset: 0x8
            u32 mStateID;  // offset: 0xc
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
        Core(cAIFSM* pOwner);
        virtual ~Core();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void createCoreProperty(MtPropertyList& s, bool withViewer);
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void reset();
        void exit();
        void move();
        void setResource(rAIFSM* pRes);
        rAIFSM* getResource();
        void releaseResource();
        bool isResourceUpdate();
        void reloadResource();
        void setReset(bool flag);
        bool isReset();
        void setUpdateNode(bool flag);
        bool isUpdateState();
        bool createClusterStack(u32 size);
        void setOwner(cAIFSM* po);
        cAIFSM* getOwner();
        void setId(u32 id);
        u32 getId();
        u32 getCurrentNodeList(cAIFSMNode* * pList, u32 listLength);
        cAIFSMNode* getCurrentNode();
        void setDefaultUpdateFunc(cAIUserProcessCallback::CALLBACK_FUNC f);
        void setConditionOperatorOwner(MtObject*);
        void waitConditionCheck();
        void permitConditionCheck();
        void setStatus(u32 st);
        u32 getStatus();
        void setAttribute(u32 attr, bool flg);
        void setIFree(s32 value, u32 index);
        s32 getIFree(u32 index);
        void setFFree(f32 value, u32 index);
        f32 getFFree(u32 index);
        s32 getCurrentActionNo();
        s32 getCurrentClusterDepth();
        bool exportWorkData(cAIFSMData::Core& outdata);
        bool importWorkData(const cAIFSMData::Core& indata);
        u32 queryCurrentNodeIDList(u32* list, u32 length);
        u32 queryCurrentNodeIndexList(u32* list, u32 length);
        u32 getCurrentNodeID();
        u32 getCurrentNodeIndex();
        void changeCurrentNode(u32 id);
        void changeCurrentNodeByIndex(u32 index);
        bool createClusterWorkList(u32 num);
        void clearClusterWork();
        u32 stateUpdate_ClearTransitionFromAllOnce(MtObject* pParam, MtObject* pCaller);
    protected:
        void createInfoFromResource(rAIFSM* pRes);
        bool checkTransition(ClusterDriveInfo* pInfo);
        cAIFSMNode* checkNodeTransition(cAIFSMCluster* pCluster, cAIFSMNode* pNode);
        void evStateUpdate(ClusterDriveInfo* pInfo);
        void evState(ClusterDriveInfo* pInfo);
        void evStateExit(u32 index);
        void evStatusChange();
        void evExport(ClusterDriveInfo* pInfo);
        void evImport(ClusterDriveInfo* pInfo);
        void callProcessUpdate(ClusterDriveInfo* pInfo);
        void callProcessState(ClusterDriveInfo* pInfo);
        void callProcessExit(ClusterDriveInfo* pInfo);
        void callProcessStatusChange(ClusterDriveInfo* pInfo);
        void callProcessExport(ClusterDriveInfo* pInfo);
        void callProcessImport(ClusterDriveInfo* pInfo);
        void destroyClusterStack();
        void clearClusterStack();
        bool pushCluster(cAIFSMCluster* pCluster);
        bool updateNodeInClusterStack(cAIFSMNode* pNode, u32 index, bool mustUpdate);
        u32 getCurrentClusterID();
        void destroyClusterWorkList();
        u32 getClusterWorkNum();
        void setClusterWorkNum(u32);
        ClusterWork* getClusterWork(u32 index);
        void setClusterWork(ClusterWork*, u32);
        ClusterWork* searchClusterWork(u32 id);
        void clearTransitionOnceStateAll();
        void clearTransitionOnceState(u32 clusterID, bool withSubCluster);
        void clearTransitionOnceState(u32 clusterID, u32 nodeID, bool withSubCluster);
        void clearTransitionOnceState(ClusterWork* pClusterWork, u32 nodeID, bool withSubCluster);
        void clearTransitionOnceStateByID(u32 stateID, bool withSubCluster);
    protected:
        u32 mId;  // offset: 0x8
        rAIFSM* mpResource;  // offset: 0x10
        bool mIsReset;  // offset: 0x18
        bool mIsUpdateNode;  // offset: 0x19
        bool mIsImported;  // offset: 0x1a
        u32 mClusterStackSize;  // offset: 0x1c
        ClusterDriveInfo* mClusterStack;  // offset: 0x20
        u32 mClusterStackBottom;  // offset: 0x28
        ClusterDriveInfo* mpCurrentClusterStack;  // offset: 0x30
        u32 mClusterWorkNum;  // offset: 0x38
        ClusterWork* mClusterWorkList;  // offset: 0x40
        cAIFSM* mpOwner;  // offset: 0x48
        cAIConditionTree mConditionOperator;  // offset: 0x50
        cAIUserProcessCallback::CALLBACK_FUNC mpDefaultUpdateFunc;  // offset: 0xc0
        u32 mStatus;  // offset: 0xd0
        u32 mAttribute;  // offset: 0xd4
        s32 mIFree[8];  // offset: 0xd8
        f32 mFFree[8];  // offset: 0xf8
    public:
        static const u32 ATTR_ENABLE_TRANSITION = 1;
        static const u32 ATTR_ENABLE_TRANSITION_FROM_ALL = 2;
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
    cAIFSM();
    virtual ~cAIFSM();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool createCore(u32 num);
    bool setResource(rAIFSM* pRes, u32 index);
    rAIFSM* getResource(u32 index);
    void releaseResource();
    void releaseResource(u32 index);
    bool isResourceUpdate(u32 index);
    bool isResourceUpdate();
    void reloadResource(u32 index);
    void reloadResource();
    void checkResourceUpdateAndReload();
    bool setup(MtObject* po, MT_CTSTR resPath, u32 index, u32 coreStatus);
    bool setup(MtObject* po, rAIFSM* pRes, u32 index, u32 coreStatus);
    u32 getCoreNum();
    Core* getCore(u32 index);
    void resetCore(u32 index);
    u32 getCurrentNodeList(cAIFSMNode* * pList, u32 listLength, u32 index);
    cAIFSMNode* getCurrentNode(u32 index);
    void setDefaultUpdateFunc(cAIUserProcessCallback::CALLBACK_FUNC func, u32 index);
    void setCoreStatus(u32 status, u32 index);
    u32 getCoreStatus(u32 index);
    void setCoreAttribute(u32 attr, bool flg, u32 index);
    void exit();
    void exit(u32 index);
    void setOwner(MtObject* po);
    MtObject* getOwner();
    void setConditionWaitTime(f32);
    f32 getConditionWaitTime();
    bool isConditionCheckWait();
    bool isConditionCheckWaitTimeOut();
    void clearConditionCheckWaitTimeOut();
    void setIFree(s32 value, u32 index);
    s32 getIFree(u32 index);
    void setFFree(f32 value, u32 index);
    f32 getFFree(u32 index);
    bool exportWorkData(cAIFSMData& outdata);
    bool importWorkData(const cAIFSMData& indata);
    u32 queryCurrentNodeIDList(u32* list, u32 length, u32 index);
    u32 getCurrentNodeID(u32 index);
    u32 getCurrentNodeIndex(u32 index);
    void changeCurrentNode(u32 id, u32 index);
    void changeCurrentNodeByIndex(u32 nodeIndex, u32 index);
    Core* getCurrentCore();
    virtual void reset();  // vtable slot 6
    virtual void reset(u32 index);  // vtable slot 7
    virtual void move();  // vtable slot 8
    static void registerSystemAction();
protected:
    void destroyCore();
    void resetCore();
    void moveCore();
    virtual void beginCore(Core* pCore) {}  // vtable slot 9
    virtual void endCore(Core* pCore) {}  // vtable slot 10
    void setCoreNum(u32 num);
    void setCore(Core* pc, u32 index);
    void setStatus(u32 status, bool flag);
protected:
    MtObject* mpOwner;  // offset: 0x8
    u32 mCoreNum;  // offset: 0x10
    Core* mCoreList;  // offset: 0x18
    Core* mpCurrentCore;  // offset: 0x20
    f32 mConditionWaitTime;  // offset: 0x28
    u32 mStatus;  // offset: 0x2c
    s32 mIFree[8];  // offset: 0x30
    f32 mFFree[8];  // offset: 0x50
public:
    static const u32 ST_CONDITION_CHECK_WAIT = 1;
    static const u32 ST_CONDITION_CHECK_WAIT_TIMEOUT = 2;
    static MyDTI DTI;
};

inline void* cAIFSM::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cAIFSM::getCoreNum() {
    return this->mCoreNum;
}

inline void* cAIFSM::Core::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cAIFSM::Core::getStatus() {
    return this->mStatus;
}

inline void* cAIFSM::Core::ClusterDriveInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSM::Core::ClusterDriveInfo::ClusterDriveInfo() {
    this->mConditionWaitFlag = 0;
    this->mIsUpdated = false;
    this->mOccurTransition = false;
    this->mIsTransitionFromAll = false;
    this->mPassTransitionCheck = false;
    this->mRequestUpdateProcess = false;
    this->mpNextNode = nullptr;
    this->mpNode = nullptr;
    this->mpClusterWork = nullptr;
    this->mpCluster = nullptr;
    this->mConditionWaitTime = -1.0f;
    this->mDepth = 0;
    this->mCurrentProcessNo = 0;
}

inline void* cAIFSM::Core::ClusterWork::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSM::Core::ClusterWork::ClusterWork() {
    this->mTransitionOnceStateList = nullptr;
    this->mTransitionOnceStateListLength = 0;
    this->mTransitionOnceStateNum = 0;
    this->mpCluster = nullptr;
}

inline void* cAIFSM::Core::ClearTransitionFromAllOnceParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cAIFSMData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMData::cAIFSMData() {
    this->mpCore = nullptr;
    this->mStreamDataSize = 0;
    this->mStreamData = nullptr;
    this->mCoreNum = 0;
    this->mFFree[6] = 0.0f;
    this->mFFree[7] = 0.0f;
    this->mFFree[4] = 0.0f;
    this->mFFree[5] = 0.0f;
    this->mFFree[2] = 0.0f;
    this->mFFree[3] = 0.0f;
    this->mFFree[0] = 0.0f;
    this->mFFree[1] = 0.0f;
    this->mIFree[6] = 0;
    this->mIFree[7] = 0;
    this->mIFree[4] = 0;
    this->mIFree[5] = 0;
    this->mIFree[2] = 0;
    this->mIFree[3] = 0;
    this->mIFree[0] = 0;
    this->mIFree[1] = 0;
}

inline u32 cAIFSMData::getCoreNum() const {
    return this->mCoreNum;
}

inline void* cAIFSMData::Core::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMData::Core::Core() {
    this->mpCluster = nullptr;
    this->mClusterLogNum = 0;
    this->mpClusterLog = nullptr;
    this->mClusterNum = 0;
    this->mFFree[6] = 0.0f;
    this->mFFree[7] = 0.0f;
    this->mFFree[4] = 0.0f;
    this->mFFree[5] = 0.0f;
    this->mFFree[2] = 0.0f;
    this->mFFree[3] = 0.0f;
    this->mFFree[0] = 0.0f;
    this->mFFree[1] = 0.0f;
    this->mIFree[6] = 0;
    this->mIFree[7] = 0;
    this->mIFree[4] = 0;
    this->mIFree[5] = 0;
    this->mIFree[2] = 0;
    this->mIFree[3] = 0;
    this->mIFree[0] = 0;
    this->mIFree[1] = 0;
    this->mResourceId = 0;
}

inline u32 cAIFSMData::Core::getClusterNum() const {
    return this->mClusterNum;
}

inline u32 cAIFSMData::Core::getClusterLogNum() const {
    return this->mClusterLogNum;
}

inline void cAIFSMData::Core::setClusterLogNum(u32 num) {
    this->::cAIFSMData::Core::createClusterLogList(num);
}

inline void* cAIFSMData::Cluster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMData::Cluster::Cluster() {
    this->mId = 0;
    this->mNextId = 0;
    this->mStatus = 0;
}

inline void* cAIFSMData::ClusterLog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIFSMData::ClusterLog::ClusterLog() {
    this->mTransitionOnceStateList = nullptr;
    this->mClusterId = 0;
    this->mTransitionOnceStateNum = 0;
}

inline u32 cAIFSMData::ClusterLog::getTransitionOnceStateNum() const {
    return this->mTransitionOnceStateNum;
}

inline void* cAIFSMProcessContainer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtObject* cAIFSM::getOwner() {
    return mpOwner;
}

inline void cAIFSM::Core::setDefaultUpdateFunc(cAIUserProcessCallback::CALLBACK_FUNC f) {
    mpDefaultUpdateFunc = f;
}

inline void cAIFSM::Core::ClusterDriveInfo::clear() {
    mIsUpdated = false;
    mConditionWaitFlag = 0;
    mPassTransitionCheck = false;
    mIsTransitionFromAll = false;
    mOccurTransition = false;
    mpNextNode = nullptr;
    mpNode = nullptr;
    mpClusterWork = nullptr;
    mpCluster = nullptr;
    mConditionWaitTime = -1.0f;
    mCurrentProcessNo = 0;
}

inline cAIFSMCluster* cAIFSM::Core::ClusterWork::getCluster() {
    // unproven
    return mpCluster;
}

inline MtAllocator* cAIFSMData::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtAllocator* cAIFSMData::Core::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void cAIFSM::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSM::DTI)->memFree(p_addr);
}

inline void cAIFSM::Core::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::DTI)->memFree(p_addr);
}

inline void* cAIFSM::Core::ClusterDriveInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::ClusterDriveInfo::DTI)->memAlloc(sz, align, ::cAIFSM::Core::ClusterDriveInfo::DTI.::MtDTI::mID);
}

inline void cAIFSM::Core::ClusterDriveInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::ClusterDriveInfo::DTI)->memFree(p_addr);
}

inline void* cAIFSM::Core::ClusterWork::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::ClusterWork::DTI)->memAlloc(sz, align, ::cAIFSM::Core::ClusterWork::DTI.::MtDTI::mID);
}

inline void cAIFSM::Core::ClusterWork::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::ClusterWork::DTI)->memFree(p_addr);
}

inline void cAIFSM::Core::ClearTransitionFromAllOnceParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSM::Core::ClearTransitionFromAllOnceParam::DTI)->memFree(p_addr);
}

inline void* cAIFSMData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMData::DTI)->memAlloc(sz, align, ::cAIFSMData::DTI.::MtDTI::mID);
}

inline void cAIFSMData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMData::DTI)->memFree(p_addr);
}

inline void* cAIFSMData::Core::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMData::Core::DTI)->memAlloc(sz, align, ::cAIFSMData::Core::DTI.::MtDTI::mID);
}

inline void cAIFSMData::Core::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMData::Core::DTI)->memFree(p_addr);
}

inline void* cAIFSMData::Cluster::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMData::Cluster::DTI)->memAlloc(sz, align, ::cAIFSMData::Cluster::DTI.::MtDTI::mID);
}

inline void cAIFSMData::Cluster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMData::Cluster::DTI)->memFree(p_addr);
}

inline void* cAIFSMData::ClusterLog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIFSMData::ClusterLog::DTI)->memAlloc(sz, align, ::cAIFSMData::ClusterLog::DTI.::MtDTI::mID);
}

inline void cAIFSMData::ClusterLog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMData::ClusterLog::DTI)->memFree(p_addr);
}

inline void cAIFSMProcessContainer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIFSMProcessContainer::DTI)->memFree(p_addr);
}
