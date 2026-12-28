// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "cCaplinkLogin.h"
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

inline nCaplink::LoginReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::LoginReqCtx::MyDTI nCaplink::LoginReqCtx::DTI("LoginReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::LoginReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::LoginReqCtx;
}

__attribute__((weak)) void nCaplink::LoginReqCtx::update() {
    DDON_STUB("nCaplink::LoginReqCtx::update")
    /* stub */
}

void nCaplink::LoginReqCtx::reqCommonKey() {
    if (mpHttpClient == nullptr) {
        return;
    }
    MtString path;
    path.format("%s/crypt/commonkey/https?device_id=%s&platform_id=%d&content_id=%s&server_version=%s&client_version=%s",
                nCaplink::Object::sCaplinkPath.ptr(),
                nCaplink::Object::sDeviceId.ptr(),
                nCaplink::Object::sPlatformId,
                nCaplink::Object::sContentId.ptr(),
                nCaplink::Object::sServerVersion.ptr(),
                nCaplink::Object::sClientVersion.ptr());
    s32 ret = mpHttpClient->sendRequest(&mHttpClientListener,
                                        nCaplink::Object::sCaplinkUrls.ptr(),
                                        path.ptr(),
                                        cHttpClient::METHOD_GET, nullptr, nullptr, 0);
    if (ret != 0) {
        nCaplink::LoginAns* pListener = static_cast<nCaplink::LoginAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, ret, "http send error.");
        }
        mPhase = 5;
    }
}

void nCaplink::LoginReqCtx::reqAuth() {
    if (mpHttpClient == nullptr) {
        return;
    }
    MtString data, tmp;
    data.format("login_id=%s&password=%s&device_id=%s&platform_id=%d&content_id=%s&server_version=%s&client_version=%s",
                mLoginID.ptr(),
                mPassword.ptr(),
                nCaplink::Object::sDeviceId.ptr(),
                nCaplink::Object::sPlatformId,
                nCaplink::Object::sContentId.ptr(),
                nCaplink::Object::sServerVersion.ptr(),
                nCaplink::Object::sClientVersion.ptr());
    if (mContentUserId.length() != 0) {
        data += tmp.format("&content_user_id=%s", mContentUserId.ptr());
    }
    MtString path, str;
    s32 ret = nCaplink::Object::encryptString(str, data, nCaplink::Object::getCommonKey());
    path.format("%s/account/auth?temp_key=%s&e=%s",
                nCaplink::Object::sCaplinkPath.ptr(),
                nCaplink::Object::getTempKey().ptr(),
                str.ptr());
    ret = mpHttpClient->sendRequest(&mHttpClientListener,
                                    nCaplink::Object::sCaplinkUrl,
                                    path.ptr(),
                                    cHttpClient::METHOD_GET, nullptr, nullptr, 0);
    if (ret != 0) {
        nCaplink::LoginAns* pListener = static_cast<nCaplink::LoginAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, ret, "http send error.");
        }
        mPhase = 5;
    }
}

void nCaplink::LoginReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "temp_key") != 0) {
        if (::strcmp(chars, "common_key") != 0) {
            if (::strcmp(chars, "key") != 0) {
                if (::strcmp(chars, "cog_key") != 0) {
                    if (::strcmp(chars, "unique_id") != 0) {
                        if (::strcmp(chars, "nickname") != 0) {
                            if (::strcmp(chars, "message") != 0) {
                                if (::strcmp(chars, "content_id") != 0) {
                                    if (::strcmp(chars, "code") != 0) {
                                        int t0 = ::strcmp(chars, "detail_message");
                                        mCode = false;
                                        mbTempKey = false;
                                        mbCommonKey = false;
                                        mbKey = false;
                                        mbCogKey = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbMessage = false;
                                        mbContentId = false;
                                        if (t0 == 0) {
                                            mDetailMessage = true;
                                        } else {
                                            mDetailMessage = false;
                                        }
                                    } else {
                                        mbTempKey = false;
                                        mbCommonKey = false;
                                        mbKey = false;
                                        mbCogKey = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbMessage = false;
                                        mbContentId = false;
                                        mCode = true;
                                        mDetailMessage = false;
                                    }
                                } else {
                                    mbMessage = false;
                                    mbUniqueId = false;
                                    mbNickname = false;
                                    mbTempKey = false;
                                    mbCommonKey = false;
                                    mbKey = false;
                                    mbCogKey = false;
                                    mbContentId = true;
                                    mCode = false;
                                    mDetailMessage = false;
                                }
                            } else {
                                mbUniqueId = false;
                                mbNickname = false;
                                mbTempKey = false;
                                mbCommonKey = false;
                                mbKey = false;
                                mbCogKey = false;
                                mbMessage = true;
                                mbContentId = false;
                                mCode = false;
                                mDetailMessage = false;
                            }
                        } else {
                            mbUniqueId = false;
                            mbTempKey = false;
                            mbCommonKey = false;
                            mbKey = false;
                            mbCogKey = false;
                            mbNickname = true;
                            mbMessage = false;
                            mbContentId = false;
                            mCode = false;
                            mDetailMessage = false;
                        }
                    } else {
                        mbTempKey = false;
                        mbCommonKey = false;
                        mbKey = false;
                        mbCogKey = false;
                        mbUniqueId = true;
                        mDetailMessage = false;
                        mbNickname = false;
                        mbMessage = false;
                        mbContentId = false;
                        mCode = false;
                    }
                } else {
                    mbTempKey = false;
                    mbCommonKey = false;
                    mbKey = false;
                    mbCogKey = true;
                    mCode = false;
                    mDetailMessage = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbMessage = false;
                    mbContentId = false;
                }
            } else {
                mbTempKey = false;
                mbCommonKey = false;
                mbKey = true;
                mDetailMessage = false;
                mbContentId = false;
                mCode = false;
                mbCogKey = false;
                mbUniqueId = false;
                mbNickname = false;
                mbMessage = false;
            }
        } else {
            mbTempKey = false;
            mbCommonKey = true;
            mbKey = false;
            mbCogKey = false;
            mbUniqueId = false;
            mbNickname = false;
            mbMessage = false;
            mbContentId = false;
            mCode = false;
            mDetailMessage = false;
        }
    } else {
        mbTempKey = true;
        mDetailMessage = false;
        mbCommonKey = false;
        mbKey = false;
        mbCogKey = false;
        mbUniqueId = false;
        mbNickname = false;
        mbMessage = false;
        mbContentId = false;
        mCode = false;
    }
}

void nCaplink::LoginReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mpParent != nullptr) {
        if (mbTempKey) {
            nCaplink::Object::setTempKey(chars);
        } else if (mbCommonKey) {
            nCaplink::Object::setCommonKey(chars);
        } else if (mbKey) {
            nCaplink::Object::setAccessKey(chars);
        } else if (mbCogKey) {
            nCaplink::Object::setCogKey(chars);
        } else if (mbUniqueId) {
            mpParent->setUniqueId(chars);
        } else if (mbNickname) {
            mpParent->setNickname(chars);
        } else if (mbMessage) {
            mpParent->setMessage(chars);
        } else if (mbContentId) {
            mpParent->setContentId(chars);
        } else if (mDetailMessage) {
            mpParent->setDetailMessage(chars);
        }
    }
}

void nCaplink::LoginReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::LoginReqCtx::JsonParser::number(s64 value) {
    if (!mCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::LoginReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::LoginReqCtx::getDTI() const {
    return nCaplink::LoginReqCtx::DTI;
}

void nCaplink::LoginAns::init() {
    this->::nCaplink::ContextListener::init();
    mIsLogin = false;
    ::memset(static_cast<void*>(&mMyInfo), 0, 640ul);
    if (mMessage.value != nullptr) {
        if ("" != mMessage.ptr()) {
            if (::sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) == 1) {
                (::MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
            }
            mMessage.value = nullptr;
        }
    }
    if (mContentId.value == nullptr) {
        return;
    }
    if ("" == mContentId.ptr()) {
        return;
    }
    if (::sceAtomicAdd32Relaxed(&mContentId.value->ref, -1) == 1) {
        (::MtString::mpAllocator)->memFree(static_cast<void*>(mContentId.value));
    }
    mContentId.value = nullptr;
}

