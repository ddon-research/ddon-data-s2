#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtJsonReader.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cHttpClient.h"
#include "../../XFramework/cSystem.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMemoryStream;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class sCaplinkManager;
class uGUIBase;

// Declarations
class cGameHttpClient;
class sHttpClient;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_STR = MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f32 = float;
using f64 = double;
using s32 = int;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;

class cGameHttpClient : public cHttpClient
{
    friend class sCaplinkManager;
    friend class sHttpClient;
public:
    enum
    {
        FLOW_INIT = 0,
        FLOW_REQ = 1,
        FLOW_WAIT = 2,
        FLOW_ANALYZE = 3,
        FLOW_ERROR = 4,
        FLOW_ABORT_REQ = 5,
        FLOW_ABORT = 6,
        FLOW_EXIT = 7,
        FLOW_SUSPEND = 8,
    };
public:
    class MyDTI;
    class cLoginBackDoorInfo;
    class MyListener;
    class cServerEnvironmentInfo;
    class hDDO;
    class hServerEnvironmentList;
    class hLoginBackDoor;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cLoginBackDoorInfo : public MtObject
    {
    public:
        class MyDTI;
        struct stLoginServer;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct stLoginServer
        {
        public:
            stLoginServer();
        public:
            MtString mHost;  // offset: 0x0
            u32 mPort;  // offset: 0x8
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
        cLoginBackDoorInfo();
        virtual ~cLoginBackDoorInfo();
    public:
        u32 mState;  // offset: 0x8
        u32 mMode;  // offset: 0xc
        MtString mOneTime;  // offset: 0x10
        stLoginServer mLoginServer;  // offset: 0x18
        static MyDTI DTI;
    };
public:
    class MyListener : public cHttpClient::Listener
    {
    public:
        MyListener();
        virtual ~MyListener() {}
        virtual void onReceiveHeader(const cHttpClient::ResponseHeader* pHeader);  // vtable slot 2
        virtual void onReceiveData(void* pData, s32 cData);  // vtable slot 3
        virtual void onErrorEncounterd(s32 error);  // vtable slot 4
        cGameHttpClient* getOwner();
        void setOwner(cGameHttpClient* pOwner);
    private:
        cGameHttpClient* mpOwner;  // offset: 0x8
    };
public:
    class cServerEnvironmentInfo : public MtObject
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
        cServerEnvironmentInfo();
        virtual ~cServerEnvironmentInfo();
    public:
        MtString mInfo;  // offset: 0x8
        MtString mUraguchiURN;  // offset: 0x10
        MtString mUraguchiURL;  // offset: 0x18
        u32 mRomVersion;  // offset: 0x20
        static MyDTI DTI;
    };
public:
    class hDDO : public MtJsonReader::Handler
    {
    public:
        hDDO();
        virtual void beginArray();  // vtable slot 2
        virtual void endArray();  // vtable slot 3
        virtual void beginObject();  // vtable slot 4
        virtual void endObject();  // vtable slot 5
        bool isArray();
    protected:
        MtString mFieldName;  // offset: 0x10
        MtString mObjectName;  // offset: 0x18
        MtString mArrayName;  // offset: 0x20
    };
public:
    class hServerEnvironmentList : public cGameHttpClient::hDDO
    {
    public:
        hServerEnvironmentList();
        virtual void beginObject();  // vtable slot 4
        virtual void fieldName(MT_CTSTR chars, const u32);  // vtable slot 6
        virtual void string(MT_CTSTR chars, const u32);  // vtable slot 7
        virtual void number(u64 num);  // vtable slot 8
        virtual void number(s64);  // vtable slot 9
        virtual void number(f64);  // vtable slot 10
    private:
        u32 mIndex;  // offset: 0x28
    };
public:
    class hLoginBackDoor : public cGameHttpClient::hDDO
    {
    public:
        hLoginBackDoor();
        hLoginBackDoor(u32 handle);
        virtual void beginObject();  // vtable slot 4
        virtual void fieldName(MT_CTSTR chars, const u32);  // vtable slot 6
        virtual void string(MT_CTSTR chars, const u32);  // vtable slot 7
        virtual void number(u64 num);  // vtable slot 8
        virtual void number(s64);  // vtable slot 9
        virtual void number(f64);  // vtable slot 10
    private:
        u32 mHandle;  // offset: 0x28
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
    cGameHttpClient();
    cGameHttpClient(u32 handle);
    virtual ~cGameHttpClient();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void reset();
    void init();
    void move();
    void final();
    void abort();
    void sendReq();
    s32 getLineNum();
    bool getDrawNext(MT_STR buf_ptr, s32 buf_size);
    void resetDraw();
    void separateURI(MT_CTSTR uri, MtString& urn, MtString& url);
    u32 getHandle();
    u32& getStatusCodeRef();
    void setStatusCode(u32 value);
    s32& getContentLengthRef();
    void setContentLength(s32 value);
    MtMemoryStream& getStreamRef();
    void setErrorCode(s32 error);
    void openingServerFlow();
    bool isExecOpeningServerFlow();
    void setServerEnvironmentList(u32 count);
    bool reqServerEnvironmentList(u32 count);
    s32 analyzeServerEnvironmentList();
    void setLoginBackDoor(MT_CTSTR pAccount, MT_CTSTR pHost);
    bool reqLoginBackDoor(MT_CTSTR pAccount, MT_CTSTR pHost);
    s32 analyzeLoginBackDoor();
    void setDownloadPic(MT_CTSTR addr, void* * ptr, u32* size);
    bool reqDownloadPic(MT_CTSTR addr, void* * ptr, u32* size);
    s32 analyzeDownloadPic();
    cLoginBackDoorInfo& getLoginBackDoorInfoRef();
public:
    cLoginBackDoorInfo mLoginBackDoorInfo;  // offset: 0x80c8
private:
    MyListener mListener;  // offset: 0x80f0
    MT_CHAR* mpAddHeader;  // offset: 0x8100
    u32 mUserIndex;  // offset: 0x8108
    bool mIsUseToken;  // offset: 0x810c
    bool mIsSaveToken;  // offset: 0x810d
    u32 mStatusCode;  // offset: 0x8110
    s32 mContentLength;  // offset: 0x8114
    s32 mVerb;  // offset: 0x8118
    MtNetTime::Total mReqStartTime;  // offset: 0x8120
    f32 mReqElapsedTime;  // offset: 0x8128
    MtString mUserAgent;  // offset: 0x8130
    MtString mUrn;  // offset: 0x8138
    MtString mUrl;  // offset: 0x8140
    MtString mServerUrn;  // offset: 0x8148
    MtString mStsAppliesToUri;  // offset: 0x8150
    u16 mPort;  // offset: 0x8158
    MtString mRequestData;  // offset: 0x8160
    MtString mRequestResult;  // offset: 0x8168
    MtMemoryStream mStream;  // offset: 0x8170
    MT_CTSTR mpCurrent;  // offset: 0x8198
    MtString mAddHeader;  // offset: 0x81a0
    s32 mRno;  // offset: 0x81a8
    u32 mHandle;  // offset: 0x81ac
    s32(cGameHttpClient::*pAnalyzeFunc)();  // offset: 0x81b0
    void* * mpOutputPtr;  // offset: 0x81c0
    u32* mpOutputSize;  // offset: 0x81c8
public:
    static MyDTI DTI;
};

class sHttpClient : public cSystem
{
    friend class cGameHttpClient;
    friend class sCaplinkManager;
    friend class uGUIBase;
public:
    class MyDTI;
    class cGameHttpClientInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cGameHttpClientInfo
    {
        friend class cGameHttpClient;
        friend class sCaplinkManager;
    public:
        cGameHttpClientInfo();
        ~cGameHttpClientInfo();
        void release();
        void setErrorCode(s32 error);
        s32 getErrorCode();
        bool isError();
        cGameHttpClient* getClient();
        bool createClient(u32 handle);
    private:
        cGameHttpClient* mpHttp;  // offset: 0x0
        s32 mErrorCode;  // offset: 0x8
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
    static sHttpClient* getInstance();
    sHttpClient();
    virtual ~sHttpClient();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void reset();  // vtable slot 6
    void init();
    virtual void move();  // vtable slot 7
    void final();
    void startBrowser(MtString& url);
    u32 getConnectServerNo();
    void setErrorCode(u32 handle, s32 error);
    s32 getErrorCode(u32 handle);
    bool isError(u32 handle);
    void openingServerFlow(u32);
    bool isExecOpeningServerFlow(u32 handle);
    void abort(u32 handle);
    u32 reqServerEnvironmentList(u32 count);
    u32 reqLoginBackDoor(MT_CTSTR pAccount, MT_CTSTR pHost);
    u32 reqDownloadPic(MT_CTSTR addr, void* * ptr, u32* size);
    MtTypedArray<cGameHttpClient::cServerEnvironmentInfo>& getServerEnvironmentInfoListRef();
    void setServerEnvironmentIndex(u32);
    u32 getServerEnvironmentIndex();
    cGameHttpClient::cLoginBackDoorInfo& getLoginBackDoorInfoRef();
    cGameHttpClient* getClient(u32 handle);
    cGameHttpClientInfo* getClientInfo(u32 handle);
    u32 createClient();
public:
    MtTypedArray<cGameHttpClient::cServerEnvironmentInfo> mServerEnvironmentInfoList;  // offset: 0x18
    u32 mServerEnvironmentIndex;  // offset: 0x38
    cGameHttpClient::cLoginBackDoorInfo mLoginBackDoorInfo;  // offset: 0x40
private:
    cGameHttpClientInfo mClientList[9];  // offset: 0x68
public:
    static MyDTI DTI;
    static const u32 HTTP_CLIENT_MAX_NUM = 9;
    static sHttpClient* mpInstance;
};

inline void* cGameHttpClient::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cGameHttpClient::setStatusCode(u32 value) {
    this->mStatusCode = value;
}

inline void cGameHttpClient::setContentLength(s32 value) {
    this->mContentLength = value;
}

inline bool cGameHttpClient::isExecOpeningServerFlow() {
    return this->mRno == 8;
}

inline void* cGameHttpClient::cLoginBackDoorInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGameHttpClient::cLoginBackDoorInfo::~cLoginBackDoorInfo() {
}

inline cGameHttpClient* cGameHttpClient::MyListener::getOwner() {
    return this->mpOwner;
}

inline void* cGameHttpClient::cServerEnvironmentInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGameHttpClient::cServerEnvironmentInfo::cServerEnvironmentInfo() {
    this->mRomVersion = 0;
}

inline cGameHttpClient::cServerEnvironmentInfo::~cServerEnvironmentInfo() {
}

inline cGameHttpClient::hLoginBackDoor::hLoginBackDoor() {
}

inline void* sHttpClient::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sHttpClient* sHttpClient::getInstance() {
    return ::sHttpClient::mpInstance;
}

inline cGameHttpClient* sHttpClient::cGameHttpClientInfo::getClient() {
    return this->mpHttp;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cGameHttpClient::cGameHttpClient() : mStream(4096u, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr) {
    // unproven
    mHandle = 0;
    init();
}

inline cGameHttpClient::cGameHttpClient(u32 handle) : mStream(4096u, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr) {
    // unproven
    mHandle = handle;
    init();
}

inline MtAllocator* cGameHttpClient::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGameHttpClient::DTI);
}

inline void cGameHttpClient::move() {
    cHttpClient::move();
    mReqElapsedTime = static_cast<f32>(static_cast<s32>((static_cast<u32>(MtNetTime::mInstance.getTotalTime()) - static_cast<u32>(mReqStartTime)) / 1000));
    openingServerFlow();
}

inline void* cGameHttpClient::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cGameHttpClient::DTI.getID());
}

inline bool cGameHttpClient::reqDownloadPic(MT_CTSTR addr, void* * ptr, u32* size) {
    setDownloadPic(addr, ptr, size);
    mRno = 0;
    return true;
}

inline void cGameHttpClient::setErrorCode(s32 error) {
    sHttpClient::getInstance()->setErrorCode(mHandle, error);
}

inline cGameHttpClient::MyListener::MyListener() : mpOwner(nullptr) {
}

inline void cGameHttpClient::MyListener::setOwner(cGameHttpClient* pOwner) {
    mpOwner = pOwner;
}

inline cGameHttpClient::cLoginBackDoorInfo::cLoginBackDoorInfo() : mState(0u), mMode(0u) {
}

inline MtAllocator* cGameHttpClient::cLoginBackDoorInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGameHttpClient::cLoginBackDoorInfo::DTI);
}

inline void* cGameHttpClient::cLoginBackDoorInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cGameHttpClient::cLoginBackDoorInfo::DTI.getID());
}

inline cGameHttpClient::cLoginBackDoorInfo::stLoginServer::stLoginServer() : mPort(0u) {
}

inline void sHttpClient::abort(u32 handle) {
    cGameHttpClient* pClient = getClient(handle);
    if (pClient != nullptr) {
        pClient->abort();
    }
}

inline cGameHttpClient* sHttpClient::getClient(u32 handle) {
    return mClientList[handle].getClient();
}

inline sHttpClient::cGameHttpClientInfo* sHttpClient::getClientInfo(u32 handle) {
    return &mClientList[handle];
}

inline bool sHttpClient::isExecOpeningServerFlow(u32 handle) {
    // unproven
    cGameHttpClient* pClient = getClient(handle);
    return pClient != nullptr ? !pClient->isExecOpeningServerFlow() : false;
}

inline void sHttpClient::setErrorCode(u32 handle, s32 error) {
    if (handle < HTTP_CLIENT_MAX_NUM) {
        getClientInfo(handle)->setErrorCode(error);
    }
}

inline sHttpClient::cGameHttpClientInfo::cGameHttpClientInfo() : mpHttp(nullptr), mErrorCode(0) {
}

inline bool sHttpClient::cGameHttpClientInfo::createClient(u32 handle) {
    mpHttp = new (16u) cGameHttpClient(handle);
    return mpHttp != nullptr;
}

inline void sHttpClient::cGameHttpClientInfo::release() {
    if (mpHttp != nullptr) {
        delete mpHttp;
        mpHttp = nullptr;
    }
}

inline void sHttpClient::cGameHttpClientInfo::setErrorCode(s32 error) {
    mErrorCode = error;
}

inline sHttpClient::cGameHttpClientInfo::~cGameHttpClientInfo() {
    release();
}

inline void cGameHttpClient::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGameHttpClient::DTI)->memFree(p_addr);
}

inline void cGameHttpClient::cLoginBackDoorInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGameHttpClient::cLoginBackDoorInfo::DTI)->memFree(p_addr);
}

inline void* cGameHttpClient::cServerEnvironmentInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGameHttpClient::cServerEnvironmentInfo::DTI)->memAlloc(sz, align, ::cGameHttpClient::cServerEnvironmentInfo::DTI.::MtDTI::getID());
}

inline void cGameHttpClient::cServerEnvironmentInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGameHttpClient::cServerEnvironmentInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* sHttpClient::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sHttpClient::DTI);
}

inline void sHttpClient::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sHttpClient::DTI)->memFree(p_addr);
}
