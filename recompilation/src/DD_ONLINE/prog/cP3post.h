#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cHttpClient.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtFile;
class MtString;
class cHttpClient;

// Declarations
class cP3post;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cP3post : public cHttpClient::Listener, public MtObject
{
public:
    enum
    {
        STATUS_NONE = 0,
        STATUS_UPLOAD_BINARY = 1,
        STATUS_UPLOAD_BINARY_WAIT = 2,
        STATUS_UPLOAD_FILE = 3,
        STATUS_UPLOAD_FILE_WAIT = 4,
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
    cP3post();
    virtual ~cP3post();
    s32 move();
    s32 uploadBinary(MT_CTSTR urn, MT_CTSTR urlpath, MT_CTSTR serverfilename, void* pData, u32 cSize);
    s32 uploadFile(MT_CTSTR filename, MT_CTSTR urn, MT_CTSTR urlpath, MT_CTSTR serverfilename);
    virtual void onReceiveHeader(const cHttpClient::ResponseHeader* pHeader);  // vtable slot 2
    virtual void onReceiveData(void* pData, s32 cData);  // vtable slot 3
    virtual void onErrorEncounterd(s32 error);  // vtable slot 4
    void setUploadMaxFilesize(u64);
    s32 getUploadMaxFilesize();
    void setAllowSplitUpload(bool);
    bool getAllowSplitUpload();
private:
    void uploadBinaryPart();
    void uploadFilePart();
    s32 getNonce();
    void setState(u32 state);
    u32 getState();
private:
    cHttpClient* mpHttp;  // offset: 0x10
    u32 mState;  // offset: 0x18
    s32 mResult;  // offset: 0x1c
    MT_CHAR* mpData;  // offset: 0x20
    MtFile* mpFile;  // offset: 0x28
    u32 mDataLength;  // offset: 0x30
    MtString mServerfilename;  // offset: 0x38
    u32 mPartCount;  // offset: 0x40
    u32 mContentDataLength;  // offset: 0x44
    MT_CHAR* mpContentData;  // offset: 0x48
    MtString mHeader;  // offset: 0x50
    MtString mUrn;  // offset: 0x58
    MtString mUrlPath;  // offset: 0x60
    u32 mUploadMaxFilesize;  // offset: 0x68
    bool mIsSplit;  // offset: 0x6c
    bool mIsAllowSplitUpload;  // offset: 0x6d
public:
    static MyDTI DTI;
private:
    static const u32 DEFAULT_UPLOAD_MAX_FILESIZE = 1073741824;
    static const bool DEFAULT_ALLOW_SPLIT_UPLOAD = 0;
};

inline void* cP3post::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cP3post::getState() {
    return this->mState;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cP3post::getAllocator() {
    return MtMemoryAllocator::getAllocator(cP3post::DTI);
}

inline void* cP3post::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cP3post::DTI.::MtDTI::getID());
}

inline void cP3post::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cP3post::DTI)->memFree(p_addr);
}
