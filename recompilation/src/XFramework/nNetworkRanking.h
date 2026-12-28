#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetRanking.h"
#include "cStateMachine.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtNetError;
class MtNetRanking;
class MtNetUniqueId;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
namespace nNetwork { class Context; }

// Declarations
namespace nNetwork { namespace nRanking { class Listener; } }
namespace nNetwork { namespace nRanking { class Object; } }
namespace nNetwork { namespace nRanking { class StateDead; } }
namespace nNetwork { namespace nRanking { class StateGetAttach; } }
namespace nNetwork { namespace nRanking { class StateGetByFriendList; } }
namespace nNetwork { namespace nRanking { class StateGetByRange; } }
namespace nNetwork { namespace nRanking { class StateGetByUniqId; } }
namespace nNetwork { namespace nRanking { class StateUpload; } }
namespace nNetwork { namespace nRanking { class StateWait; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetwork {
    namespace nRanking {
        class Listener
        {
        public:
            virtual ~Listener() {}
            virtual void onFinalize();  // vtable slot 2
            virtual void onDrop(MtNetError*);  // vtable slot 3
            virtual void onUploadComplete(MtNetError*);  // vtable slot 4
            virtual void onGetScoreComplete(MtNetRanking::ScoreList*, MtNetError*);  // vtable slot 5
            virtual void onGetAttachComplete(MtNetRanking::Attach*, MtNetError*);  // vtable slot 6
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class Object : public ::MtNetObject, public ::TStateMachine<nNetwork::nRanking::Object>
        {
            friend class nNetwork::Context;
            friend class nNetwork::nRanking::StateDead;
            friend class nNetwork::nRanking::StateGetByFriendList;
            friend class nNetwork::nRanking::StateWait;
        public:
            enum
            {
                STATE_DEAD = 0,
                STATE_WAIT = 1,
                STATE_UPLOAD = 2,
                STATE_RANGE = 3,
                STATE_UNIQ_ID = 4,
                STATE_FRIEND_LIST = 5,
                STATE_ATTACH = 6,
            };
        public:
            class MyDTI;
            class DriverListener;
            class StateBase;
        public:
            class MyDTI : public ::MtDTI
            {
            public:
                MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                virtual MtObject* newInstance() const;  // vtable slot 2
            };
        public:
            class DriverListener : public MtNetRanking::Listener
            {
                friend class nNetwork::nRanking::Object;
            public:
                DriverListener();
                virtual ~DriverListener() {}
                virtual void onNtcDestruct();  // vtable slot 2
                virtual void onNtcFinalize();  // vtable slot 3
                virtual void onNtcDrop(MtNetError* err);  // vtable slot 4
                virtual void onAnsUpdateSucceed(u32 req_seq);  // vtable slot 5
                virtual void onAnsUpdateFail(u32 req_seq, MtNetError* err);  // vtable slot 6
                virtual void onAnsGetScoreListSucceed(u32 req_seq, MtNetRanking::ScoreList* plist);  // vtable slot 7
                virtual void onAnsGetScoreListFail(u32 req_seq, MtNetError* err);  // vtable slot 8
                virtual void onAnsGetAttachSucceed(u32 req_seq, MtNetRanking::Attach* pattach);  // vtable slot 9
                virtual void onAnsGetAttachFail(u32 req_seq, MtNetError* err);  // vtable slot 10
                void setParent(nNetwork::nRanking::Object* pParent);
            private:
                nNetwork::nRanking::Object* mpParent;  // offset: 0x8
            };
        public:
            class StateBase : public TStateMachine<nNetwork::nRanking::Object>::TState
            {
            public:
                enum
                {
                    STATE_GET = 0,
                    STATE_GET_WAIT = 1,
                };
            public:
                class MyDTI;
            public:
                class MyDTI : public ::MtDTI
                {
                public:
                    MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                    virtual MtObject* newInstance() const;  // vtable slot 2
                };
            public:
                u32 getRequestSeq();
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
                MtNetRanking* getDriver();
                void setState(u32 state);
            public:
                u32 mRequestSeq;  // offset: 0x40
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
            Object();
            virtual ~Object();
            void setup();
            void move();
            void sync();
            virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            bool init();
            bool init(u32 user_index);
            void initForProperty();
            void kill();
            bool isInit();
            u32 getUserIndex() const;
            virtual void clearFatal();  // vtable slot 8
            virtual void setFatal(const MtNetError* err);  // vtable slot 9
            virtual void setFatal(s32 no, s32 cause, s32 native);  // vtable slot 10
            void notifyUploadFaild();
            bool upload(MtNetRanking::Updater* pUpdaterTbl, s32 size);
            bool getScoreByRange(u32 boardId, u32 top, u32 offset);
            bool getScoreByUniqId(u32 boardId, MtNetUniqueId* pUniqIdTbl, s32 size);
            bool getScoreByFriendList(u32 boardId, bool self, u32 offset, u32 max_num);
            bool getAttach(u32 boardId, MtNetUniqueId* pUniqId, void* pBuf, s32 buf_size);
            bool abortRequest();
            MtNetRanking::ScoreList* getScoreList();
            bool addListener(nNetwork::nRanking::Listener* p);
            void removeListener(nNetwork::nRanking::Listener* p);
            s32 getState();
            void setCurrentState(s32 state);
        private:
            void createDriver();
            void removeDriver();
            void onFinalize();
            void onDrop(MtNetError* err);
            void onUploadComplete(MtNetError* err);
            void onGetScoreComplete(MtNetRanking::ScoreList* plist, MtNetError* err);
            void onGetAttachComplete(MtNetRanking::Attach* pattach, MtNetError* err);
        private:
            MtNetRanking* mpDriver;  // offset: 0x48c8
            DriverListener mDriveListener;  // offset: 0x48d0
            u32 mUserIndex;  // offset: 0x48e0
            s32 mState;  // offset: 0x48e4
            s32 mListenerNum;  // offset: 0x48e8
            nNetwork::nRanking::Listener* mpListener[16];  // offset: 0x48f0
            bool mListenerUse[16];  // offset: 0x4970
            bool mbFinal;  // offset: 0x4980
        public:
            static const s32 MAX_NUM_LISTENER = 16;
            static const s32 MAX_NUM_FRIEND = 2000;
            static MyDTI DTI;
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateDead : public nNetwork::nRanking::Object::StateBase
        {
        public:
            virtual bool onEnter();  // vtable slot 11
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateGetAttach : public nNetwork::nRanking::Object::StateBase
        {
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
            void setParam(u32 boardId, MtNetUniqueId* pUniqId, void* pBuf, s32 buf_size);
        private:
            s32 mPhase;  // offset: 0x44
            u32 mBoardId;  // offset: 0x48
            MtNetUniqueId* mpUniqId;  // offset: 0x50
            void* mpBuf;  // offset: 0x58
            s32 mBufSize;  // offset: 0x60
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateGetByFriendList : public nNetwork::nRanking::Object::StateBase
        {
        public:
            enum
            {
                PHASE_GET = 0,
                PHASE_GET_NEXT = 1,
                PHASE_GET_WAIT = 2,
                PHASE_FRIENDLIST_WAIT = 3,
                PHASE_FATAL = 4,
            };
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
            void setParam(u32 boardId, bool self, u32 offset, u32 max_num);
        private:
            s32 mPhase;  // offset: 0x44
            u32 mBoardId;  // offset: 0x48
            bool mSelf;  // offset: 0x4c
            u32 mOffset;  // offset: 0x50
            u32 mMaxNum;  // offset: 0x54
            MtNetUniqueId mUniqIdTbl[2001];  // offset: 0x58
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateGetByRange : public nNetwork::nRanking::Object::StateBase
        {
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
            void setParam(u32 boardId, u32 top, u32 offset);
        private:
            s32 mPhase;  // offset: 0x44
            u32 mBoardId;  // offset: 0x48
            u32 mTop;  // offset: 0x4c
            u32 mOffset;  // offset: 0x50
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateGetByUniqId : public nNetwork::nRanking::Object::StateBase
        {
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
            void setParam(u32 boardId, MtNetUniqueId* pUniqIdTbl, s32 size);
        private:
            s32 mPhase;  // offset: 0x44
            u32 mBoardId;  // offset: 0x48
            MtNetUniqueId* mpUniqIdTbl;  // offset: 0x50
            s32 mSize;  // offset: 0x58
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateUpload : public nNetwork::nRanking::Object::StateBase
        {
        public:
            enum
            {
                PHASE_UPLOAD = 0,
                PHASE_UPLOAD_WAIT = 1,
            };
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
            void setUploader(MtNetRanking::Updater* pUpdater, s32 size);
            void setUploadPhase(s32);
        private:
            s32 mPhase;  // offset: 0x44
            MtNetRanking::Updater* mpUpdater;  // offset: 0x48
            s32 mUpdaterNum;  // offset: 0x50
        };
    }  // namespace nRanking
}  // namespace nNetwork

namespace nNetwork {
    namespace nRanking {
        class StateWait : public nNetwork::nRanking::Object::StateBase
        {
        public:
            virtual bool onEnter();  // vtable slot 11
            virtual void move();  // vtable slot 9
        };
    }  // namespace nRanking
}  // namespace nNetwork

inline void* nNetwork::nRanking::Object::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::nRanking::Object::StateBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nNetwork::nRanking::Object::onFinalize() {
    // unproven
    mbFinal = false;
    for (s32 i = 0; i < MAX_NUM_LISTENER; i++) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onFinalize();
        }
    }
}

inline void nNetwork::nRanking::Object::onGetScoreComplete(MtNetRanking::ScoreList* plist, MtNetError* err) {
    for (s32 i = 0; i < MAX_NUM_LISTENER; i++) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onGetScoreComplete(plist, err);
        }
    }
}

inline void nNetwork::nRanking::Object::setCurrentState(s32 state) {
    // unproven
    lock();
    mState = state;
    unlock();
}

inline nNetwork::nRanking::Object::DriverListener::DriverListener() {
    // unproven
}

inline MtNetRanking* nNetwork::nRanking::Object::StateBase::getDriver() {
    return static_cast<Object*>(getContextBase())->mpDriver;
}

inline void nNetwork::nRanking::Object::StateBase::setState(u32 state) {
    static_cast<Object*>(getContextBase())->setCurrentState(state);
}

inline void nNetwork::nRanking::Object::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::nRanking::Object::DTI)->memFree(p_addr);
}

inline void* nNetwork::nRanking::Object::StateBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::nRanking::Object::StateBase::DTI)->memAlloc(sz, align, ::nNetwork::nRanking::Object::StateBase::DTI.::MtDTI::mID);
}

inline void nNetwork::nRanking::Object::StateBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::nRanking::Object::StateBase::DTI)->memFree(p_addr);
}
