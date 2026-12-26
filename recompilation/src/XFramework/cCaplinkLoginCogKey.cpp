// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "cCaplinkLoginCogKey.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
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

void nCaplink::LoginCogKeyAns::init() {
    this->::nCaplink::ContextListener::init();
    mIsLogin = false;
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

const MtDTI& nCaplink::LoginCogKeyReqCtx::getDTI() const {
    return nCaplink::LoginCogKeyReqCtx::DTI;
}

void* nCaplink::LoginCogKeyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::LoginCogKeyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::LoginCogKeyReqCtx::DTI.mID);
}

nCaplink::LoginCogKeyReqCtx::LoginCogKeyReqCtx(MT_CTSTR content_user_id, s32 platform_id) : nCaplink::HttpRequestContext(1) {
    mContentUserId = content_user_id;
    nCaplink::Object::setPlatformId(platform_id);
    mPhase = 0;
    mResultCode = 0;
}

__attribute__((weak)) void nCaplink::LoginCogKeyReqCtx::update() {
    DDON_STUB("nCaplink::LoginCogKeyReqCtx::update")
    /* stub */
}

void nCaplink::LoginCogKeyReqCtx::reqCommonKey() {
    if (mpHttpClient == nullptr) {
        return;
    }
    MtString path;
    path.format("%s/crypt/commonkey/https?device_id=%s&platform_id=%d&content_id=%s&server_version=%s&client_version=%s", nCaplink::Object::sCaplinkPath.ptr(), nCaplink::Object::sDeviceId.ptr(), nCaplink::Object::sPlatformId, nCaplink::Object::sContentId.ptr(), nCaplink::Object::sServerVersion.ptr(), nCaplink::Object::sClientVersion.ptr());
    s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrls, path, 0, nullptr, nullptr, 0);
    if (ret != 0) {
        nCaplink::LoginCogKeyAns* pListener = static_cast<nCaplink::LoginCogKeyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, ret, "http send error.");
        }
        mPhase = 5;
    }
}

void nCaplink::LoginCogKeyReqCtx::reqReauth() {
    if (mpHttpClient == nullptr) {
        return;
    }
    MtString data, tmp;
    data.format("cog_key=%s&device_id=%s&platform_id=%d&content_id=%s&server_version=%s&client_version=%s", nCaplink::Object::getCogKey().ptr(), nCaplink::Object::sDeviceId.ptr(), nCaplink::Object::sPlatformId, nCaplink::Object::sContentId.ptr(), nCaplink::Object::sServerVersion.ptr(), nCaplink::Object::sClientVersion.ptr());
    if (mContentUserId.length() != 0) {
        data += tmp.format("&content_user_id=%s", mContentUserId.ptr());
    }
    MtString str, path;
    s32 ret = nCaplink::Object::encryptString(path, data, nCaplink::Object::getCommonKey());
    str.format("%s/account/reauth?temp_key=%s&e=%s", nCaplink::Object::sCaplinkPath.ptr(), nCaplink::Object::getTempKey().ptr(), path.ptr());
    ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, str, 0, nullptr, nullptr, 0);
    if (ret != 0) {
        nCaplink::LoginCogKeyAns* pListener = static_cast<nCaplink::LoginCogKeyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, ret, "http send error.");
        }
        mPhase = 5;
    }
}

inline nCaplink::LoginCogKeyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::LoginCogKeyReqCtx::MyDTI nCaplink::LoginCogKeyReqCtx::DTI("LoginCogKeyReqCtx", &::nCaplink::HttpRequestContext::DTI, 144ul, 0u, 0u);

MtObject* nCaplink::LoginCogKeyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::LoginCogKeyReqCtx;
}

void nCaplink::LoginCogKeyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "temp_key") != 0) {
        if (::strcmp(chars, "common_key") != 0) {
            if (::strcmp(chars, "unique_id") != 0) {
                if (::strcmp(chars, "nickname") != 0) {
                    if (::strcmp(chars, "key") != 0) {
                        if (::strcmp(chars, "message") != 0) {
                            if (::strcmp(chars, "code") != 0) {
                                int t0 = ::strcmp(chars, "detail_message");
                                mCode = false;
                                mbNickname = false;
                                mbMessage = false;
                                mbTempKey = false;
                                mbCommonKey = false;
                                mbKey = false;
                                mbUniqueId = false;
                                if (t0 == 0) {
                                    mDetailMessage = true;
                                } else {
                                    mDetailMessage = false;
                                }
                            } else {
                                mbNickname = false;
                                mbMessage = false;
                                mbTempKey = false;
                                mbCommonKey = false;
                                mbKey = false;
                                mbUniqueId = false;
                                mCode = true;
                                mDetailMessage = false;
                            }
                        } else {
                            mbNickname = false;
                            mbTempKey = false;
                            mbCommonKey = false;
                            mbKey = false;
                            mbUniqueId = false;
                            mbMessage = true;
                            mCode = false;
                            mDetailMessage = false;
                        }
                    } else {
                        mbTempKey = false;
                        mbCommonKey = false;
                        mbKey = true;
                        mDetailMessage = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbMessage = false;
                        mCode = false;
                    }
                } else {
                    mbTempKey = false;
                    mbCommonKey = false;
                    mbKey = false;
                    mbUniqueId = false;
                    mbNickname = true;
                    mbMessage = false;
                    mCode = false;
                    mDetailMessage = false;
                }
            } else {
                mbTempKey = false;
                mbCommonKey = false;
                mbKey = false;
                mbUniqueId = true;
                mbNickname = false;
                mbMessage = false;
                mCode = false;
                mDetailMessage = false;
            }
        } else {
            mbTempKey = false;
            mbCommonKey = true;
            mCode = false;
            mDetailMessage = false;
            mbKey = false;
            mbUniqueId = false;
            mbNickname = false;
            mbMessage = false;
        }
    } else {
        mbTempKey = true;
        mDetailMessage = false;
        mbMessage = false;
        mCode = false;
        mbCommonKey = false;
        mbKey = false;
        mbUniqueId = false;
        mbNickname = false;
    }
}

void nCaplink::LoginCogKeyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    nCaplink::LoginCogKeyReqCtx* t1 = mpParent;
    if (t1 != nullptr) {
        if (mbTempKey) {
            nCaplink::Object::setTempKey(chars);
        } else if (mbCommonKey) {
            nCaplink::Object::setCommonKey(chars);
        } else if (mbUniqueId) {
            t1->mUniqueId = chars;
        } else if (mbNickname) {
            t1->mNickname = chars;
        } else if (mbKey) {
            nCaplink::Object::setAccessKey(chars);
        } else if (mbMessage) {
            t1->mMessage = chars;
        } else if (mDetailMessage) {
            char t0[256];
            MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
            t1->mDetailMessage = t0;
        }
    }
}

void nCaplink::LoginCogKeyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::LoginCogKeyReqCtx::JsonParser::number(s64 value) {
    if (!mCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::LoginCogKeyReqCtx::JsonParser::number(f64 value) {
}

