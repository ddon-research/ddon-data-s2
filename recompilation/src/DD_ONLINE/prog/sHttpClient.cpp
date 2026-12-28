// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sHttpClient.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtJsonReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cHttpClient.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sHttpClient* sHttpClient::mpInstance;

MtObject* sHttpClient::MyDTI::newInstance() const {
    return new (16u) sHttpClient;
}

void* sHttpClient::operator new(size_t sz, u32 align) {
    return sHttpClient::getAllocator()->memAlloc(sz, align, sHttpClient::DTI.getID());
}

MtObject* cGameHttpClient::MyDTI::newInstance() const {
    return new (16u) cGameHttpClient;
}

MtObject* cGameHttpClient::cServerEnvironmentInfo::MyDTI::newInstance() const {
    return new (16u) cGameHttpClient::cServerEnvironmentInfo;
}

MtObject* cGameHttpClient::cLoginBackDoorInfo::MyDTI::newInstance() const {
    return new (16u) cLoginBackDoorInfo;
}

void cGameHttpClient::init() {
    mUrn = "http://localhost";
    mStsAppliesToUri = "";
    mPort = 0;
    mUrl = "/";
    mVerb = 0;
    mpAddHeader = nullptr;
    mRequestData = "";
    mIsUseToken = false;
    mIsSaveToken = false;
    mUserIndex = 0;
    mStatusCode = 0;
    mContentLength = 0;
    mReqElapsedTime = 0.0f;
    mReqStartTime = 0;
    mUserAgent.format("DDO-Main HttpClient/%s", sMain::getBuildVersion());
    mpCurrent = static_cast<MT_CTSTR>(mStream.getBuffer());
    mRno = 8;
    mAddHeader = "";
    mListener.setOwner(this);
    mpOutputSize = nullptr;
    mpOutputPtr = nullptr;
    pAnalyzeFunc = nullptr;
}

cGameHttpClient::~cGameHttpClient() {
}

void cGameHttpClient::createProperty(MtPropertyList& s) {
}

MtUI* cGameHttpClient::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cGameHttpClient::openingServerFlow() {
    DDON_STUB("cGameHttpClient::openingServerFlow")
    /* stub */
}

void cGameHttpClient::abort() {
    mRno = 5;
}

void cGameHttpClient::sendReq() {
    if (mPort != 0) {
        mServerUrn.format("%s:%hd", static_cast<MT_CTSTR>(mUrn), mPort);
    } else {
        mServerUrn.format("%s", static_cast<MT_CTSTR>(mUrn));
    }
    setAllowInsecure(false);
    setRedirectPolicy();
    setUserAgent(mUserAgent);
    setTimeout(30000);
    s32 ret = sendRequest(&mListener, mServerUrn.ptr(), mUrl.ptr(), mVerb, mpAddHeader, mRequestData.ptr(), mRequestData.length());
    if (ret < 0) {
        mListener.getOwner()->setErrorCode(ret == -1 ? 268435508 : ret);
    } else {
        mRequestResult = "Succeed";
        mReqStartTime = MtNetTime::getInstance()->getTotalTime();
        mReqElapsedTime = 0.0f;
    }
}

void cGameHttpClient::MyListener::onErrorEncounterd(s32 error) {
    s32 code = 0x10000034;
    switch (error) {
    case -1:
        break;
    case 0:
        return;
    default:
        if (error < 0) {
            code = error;
        } else {
            code = error | 0x10000000;
        }
        break;
    }
    getOwner()->setErrorCode(code);
}

void cGameHttpClient::MyListener::onReceiveHeader(const cHttpClient::ResponseHeader* pHeader) {
    getOwner()->mStatusCode = static_cast<u32>(pHeader->mStatusCode);
    getOwner()->mContentLength = pHeader->mContentLength;
    (&getOwner()->mStream)->seek(0, MtStream::ORG_BEGIN);
    if (pHeader->mStatusCode > 399) {
        if (getOwner()->mHandle <= 8u) {
            sHttpClient::getInstance()->mClientList[getOwner()->mHandle].mErrorCode = pHeader->mStatusCode | 268435456;
        }
    }
}

void cGameHttpClient::MyListener::onReceiveData(void* pData, s32 cData) {
    if (cData > 0) {
        (&getOwner()->mStream)->write(pData, static_cast<u32>(cData));
    } else {
        MT_CHAR term = 0;
        (&getOwner()->mStream)->write(static_cast<const void*>(&term), 1u);
    }
}

void cGameHttpClient::separateURI(MT_CTSTR uri, MtString& urn, MtString& url) {
    MT_STR ptr = const_cast<MT_STR>(MtString::strstr(uri, "//"));
    if (ptr == nullptr) {
        return;
    }
    ptr += 2;
    ptr = const_cast<MT_STR>(MtString::strstr(ptr, "/"));
    if (ptr == nullptr) {
        return;
    }
    *ptr = '\0';
    urn = uri;
    *ptr = '/';
    url = ptr;
}

void cGameHttpClient::setDownloadPic(MT_CTSTR addr, void* * ptr, u32* size) {
    mStsAppliesToUri = "";
    mPort = 0;
    mUrn = "";
    mUrl = "";
    if (addr != nullptr) {
        separateURI(addr, mUrn, mUrl);
        mVerb = 0;
        mpAddHeader = nullptr;
        mRequestData = "";
        mIsUseToken = false;
        mIsSaveToken = false;
        mUserIndex = 0;
        mpOutputPtr = ptr;
        mpOutputSize = size;
        pAnalyzeFunc = &cGameHttpClient::analyzeDownloadPic;
    }
}

s32 cGameHttpClient::analyzeDownloadPic() {
    if (mStream.MtMemoryStream::getPosition() <= 1u) {
        if (mHandle <= 8u) {
            sHttpClient::getInstance()->mClientList[mHandle].mErrorCode = 268435506;
        }
        return 4;
    } else {
        *mpOutputSize = mStream.mLength;
        void* t0 = MtMemoryAllocator::getAllocator(cResource::DTI)->memAlloc(mStream.mLength, 16u);
        *mpOutputPtr = t0;
        if ((*mpOutputPtr) != nullptr) {
            memcpy(*mpOutputPtr, static_cast<const void*>(mStream.mBuffer), mStream.mLength);
        }
        return 2;
    }
}

sHttpClient::sHttpClient() {
    setThreadSafe(true);
    mpInstance = this;
    mServerEnvironmentIndex = 0;
}

sHttpClient::~sHttpClient() {
    mpInstance = nullptr;
    for (u32 i = 0; i < 9; i++) {
        mClientList[i].release();
    }
}

void sHttpClient::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mServerEnvironmentIndex", &mServerEnvironmentIndex, 0u, 0u);
}

MtUI* sHttpClient::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sHttpClient::reset() {
}

void sHttpClient::move() {
    for (u32 i = 0; i < 8; i++) {
        cGameHttpClient* pClient = getClient(i + 1);
        if (pClient != nullptr) {
            pClient->move();
            if (pClient->mRno == 8) {
                mClientList[i + 1].release();
            }
        }
    }
}

u32 sHttpClient::getConnectServerNo() {
    return 1;
}

u32 sHttpClient::createClient() {
    lock();
    for (u32 i = 1; i < 9; i++) {
        if (getClient(i) == nullptr) {
            if (mClientList[i].createClient(i)) {
                unlock();
                return i;
            }
        }
    }
    unlock();
    return 0;
}

u32 sHttpClient::reqDownloadPic(MT_CTSTR addr, void* * ptr, u32* size) {
    u32 handle = createClient();
    if (handle - 1 < 8) {
        if (getClient(handle)) {
            getClient(handle)->reqDownloadPic(addr, ptr, size);
        }
    }
    return handle;
}

const MtDTI& cGameHttpClient::getDTI() const {
    return cGameHttpClient::DTI;
}

const MtDTI& sHttpClient::getDTI() const {
    return sHttpClient::DTI;
}

const MtDTI& cGameHttpClient::cLoginBackDoorInfo::getDTI() const {
    return cGameHttpClient::cLoginBackDoorInfo::DTI;
}

const MtDTI& cGameHttpClient::cServerEnvironmentInfo::getDTI() const {
    return cGameHttpClient::cServerEnvironmentInfo::DTI;
}

inline sHttpClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sHttpClient::MyDTI sHttpClient::DTI("sHttpClient", &::cSystem::DTI, 248ul, 0u, 0u);

inline cGameHttpClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGameHttpClient::MyDTI cGameHttpClient::DTI("cGameHttpClient", &::cHttpClient::DTI, 33232ul, 0u, 0u);

inline cGameHttpClient::cServerEnvironmentInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGameHttpClient::cServerEnvironmentInfo::MyDTI cGameHttpClient::cServerEnvironmentInfo::DTI("cGameHttpClient::cServerEnvironmentInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline cGameHttpClient::cLoginBackDoorInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGameHttpClient::cLoginBackDoorInfo::MyDTI cGameHttpClient::cLoginBackDoorInfo::DTI("cGameHttpClient::cLoginBackDoorInfo", &::MtObject::DTI, 40ul, 0u, 0u);

template MtTypedArray<cGameHttpClient::cServerEnvironmentInfo>::~MtTypedArray();

