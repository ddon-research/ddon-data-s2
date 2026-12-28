// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "cCaplinkReauth.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cCaplinkDataDef.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::ReauthReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ReauthReqCtx::MyDTI nCaplink::ReauthReqCtx::DTI("ReauthReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::ReauthReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ReauthReqCtx;
}

__attribute__((weak)) void nCaplink::ReauthReqCtx::update() {
    DDON_STUB("nCaplink::ReauthReqCtx::update")
    /* stub */
}

void nCaplink::ReauthReqCtx::request() {
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("temp_key=%s&cog_key=%s&device_id=%s&platform_id=%d&content_id=%s&server_version=%s&client_version=%s",
                    nCaplink::Object::getTempKey().ptr(),
                    nCaplink::Object::getCogKey().ptr(),
                    nCaplink::Object::sDeviceId.ptr(),
                    nCaplink::Object::sPlatformId,
                    nCaplink::Object::sContentId.ptr(),
                    nCaplink::Object::sServerVersion.ptr(),
                    nCaplink::Object::sClientVersion.ptr());
        if (mContentUserId.length() != 0) {
            data += tmp.format("&content_user_id=%s", mContentUserId.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/account/reauth", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ReauthAns* pListener = static_cast<nCaplink::ReauthAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ReauthReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "key") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "message") != 0) {
                    if (::strcmp(chars, "code") != 0) {
                        int t0 = ::strcmp(chars, "detail_message");
                        mCode = false;
                        mbKey = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbMessage = false;
                        if (t0 != 0) {
                            mDetailMessage = false;
                        } else {
                            mDetailMessage = true;
                        }
                    } else {
                        mbKey = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbMessage = false;
                        mCode = true;
                        mDetailMessage = false;
                    }
                } else {
                    mbKey = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbMessage = true;
                    mCode = false;
                    mDetailMessage = false;
                }
            } else {
                mbKey = false;
                mbUniqueId = false;
                mbNickname = true;
                mbMessage = false;
                mCode = false;
                mDetailMessage = false;
            }
        } else {
            mbKey = false;
            mbUniqueId = true;
            mbNickname = false;
            mbMessage = false;
            mCode = false;
            mDetailMessage = false;
        }
    } else {
        mbKey = true;
        mDetailMessage = false;
        mbUniqueId = false;
        mbNickname = false;
        mbMessage = false;
        mCode = false;
    }
}

void nCaplink::ReauthReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mpParent != nullptr) {
        if (mbKey) {
            nCaplink::Object::setAccessKey(chars);
        } else if (mbUniqueId) {
            mpParent->setUniqueId(chars);
        } else if (mbNickname) {
            mpParent->setNickname(chars);
        } else if (mbMessage) {
            mpParent->setMessage(chars);
        } else if (mDetailMessage) {
            mpParent->setDetailMessage(chars);
        }
    }
}

void nCaplink::ReauthReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ReauthReqCtx::JsonParser::number(s64 value) {
    if (!mCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::ReauthReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ReauthReqCtx::getDTI() const {
    return nCaplink::ReauthReqCtx::DTI;
}

void nCaplink::ReauthAns::init() {
    this->::nCaplink::ContextListener::init();
    ::memset(static_cast<void*>(&mMyInfo), 0, 640ul);
    if (mMessage.value == nullptr) {
        return;
    }
    if ("" == mMessage.ptr()) {
        return;
    }
    if (::sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) == 1) {
        (::MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
    }
    mMessage.value = nullptr;
}

