// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkNotifyAppListGet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtCollection.h"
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

inline nCaplink::NotifyAppListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::NotifyAppListGetReqCtx::MyDTI nCaplink::NotifyAppListGetReqCtx::DTI("NotifyAppListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::NotifyAppListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::NotifyAppListGetReqCtx;
}

void* nCaplink::NotifyAppListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyAppListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::NotifyAppListGetReqCtx::DTI.mID);
}

nCaplink::NotifyAppListGetReqCtx::NotifyAppListGetReqCtx(s32 offset, s32 count) : nCaplink::HttpRequestContext(72) {
    mOffset = offset;
    mCount = count;
    mNotifyAppInfoTbl.mAutoDelete = true;
}

void nCaplink::NotifyAppListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::NotifyAppListGetAns* pListener = static_cast<nCaplink::NotifyAppListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::NotifyAppListGetAns* pListener = static_cast<nCaplink::NotifyAppListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setNotifyAppInfoTbl(mNotifyAppInfoTbl);
                } else {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                    pListener->setError(2, mCode, mDetailMessage.ptr());
                }
            }
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_ERROR: {
        nCaplink::NotifyAppListGetAns* pListener = static_cast<nCaplink::NotifyAppListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::NotifyAppListGetAns* pListener = static_cast<nCaplink::NotifyAppListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::NotifyAppListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mOffset >= 0) {
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/notify/app/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::NotifyAppListGetAns* pListener = static_cast<nCaplink::NotifyAppListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cNotifyAppInfo* info = new (16u) cNotifyAppInfo(mNotifyId, mContentId, mMessage, mParam, mUniqueId, mNickname, mIcon, mNotifyType, mViewType, mUpdatedAt);
        if (info != nullptr) {
            mpParent->mNotifyAppInfoTbl.add(info);
        }
    }
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "notify_id") != 0) {
            if (::strcmp(chars, "content_id") != 0) {
                if (::strcmp(chars, "message") != 0) {
                    if (::strcmp(chars, "param") != 0) {
                        if (::strcmp(chars, "unique_id") != 0) {
                            if (::strcmp(chars, "nickname") != 0) {
                                if (::strcmp(chars, "icon") != 0) {
                                    if (::strcmp(chars, "notify_type") != 0) {
                                        if (::strcmp(chars, "view_type") != 0) {
                                            if (::strcmp(chars, "updated_at") != 0) {
                                                if (::strcmp(chars, "code") != 0) {
                                                    int t0 = ::strcmp(chars, "detail_message");
                                                    mbNotifyType = false;
                                                    mbViewType = false;
                                                    mbUpdatedAt = false;
                                                    mbCode = false;
                                                    mbTotal = false;
                                                    mbNotifyId = false;
                                                    mbContentId = false;
                                                    mbMessage = false;
                                                    mbParam = false;
                                                    mbUniqueId = false;
                                                    mbNickname = false;
                                                    mbIcon = false;
                                                    if (t0 == 0) {
                                                        mbDetailMessage = true;
                                                    } else {
                                                        mbDetailMessage = false;
                                                    }
                                                } else {
                                                    mbUpdatedAt = false;
                                                    mbNotifyType = false;
                                                    mbViewType = false;
                                                    mbTotal = false;
                                                    mbNotifyId = false;
                                                    mbContentId = false;
                                                    mbMessage = false;
                                                    mbParam = false;
                                                    mbUniqueId = false;
                                                    mbNickname = false;
                                                    mbIcon = false;
                                                    mbCode = true;
                                                    mbDetailMessage = false;
                                                }
                                            } else {
                                                mbNotifyType = false;
                                                mbViewType = false;
                                                mbTotal = false;
                                                mbNotifyId = false;
                                                mbContentId = false;
                                                mbMessage = false;
                                                mbParam = false;
                                                mbUniqueId = false;
                                                mbNickname = false;
                                                mbIcon = false;
                                                mbUpdatedAt = true;
                                                mbCode = false;
                                                mbDetailMessage = false;
                                            }
                                        } else {
                                            mbNotifyType = false;
                                            mbTotal = false;
                                            mbNotifyId = false;
                                            mbContentId = false;
                                            mbMessage = false;
                                            mbParam = false;
                                            mbUniqueId = false;
                                            mbNickname = false;
                                            mbIcon = false;
                                            mbViewType = true;
                                            mbUpdatedAt = false;
                                            mbCode = false;
                                            mbDetailMessage = false;
                                        }
                                    } else {
                                        mbTotal = false;
                                        mbNotifyId = false;
                                        mbContentId = false;
                                        mbMessage = false;
                                        mbParam = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbIcon = false;
                                        mbNotifyType = true;
                                        mbViewType = false;
                                        mbUpdatedAt = false;
                                        mbCode = false;
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbNickname = false;
                                    mbParam = false;
                                    mbUniqueId = false;
                                    mbTotal = false;
                                    mbNotifyId = false;
                                    mbContentId = false;
                                    mbMessage = false;
                                    mbIcon = true;
                                    mbDetailMessage = false;
                                    mbNotifyType = false;
                                    mbViewType = false;
                                    mbUpdatedAt = false;
                                    mbCode = false;
                                }
                            } else {
                                mbParam = false;
                                mbUniqueId = false;
                                mbTotal = false;
                                mbNotifyId = false;
                                mbContentId = false;
                                mbMessage = false;
                                mbNickname = true;
                                mbCode = false;
                                mbDetailMessage = false;
                                mbIcon = false;
                                mbNotifyType = false;
                                mbViewType = false;
                                mbUpdatedAt = false;
                            }
                        } else {
                            mbParam = false;
                            mbTotal = false;
                            mbNotifyId = false;
                            mbContentId = false;
                            mbMessage = false;
                            mbUniqueId = true;
                            mbDetailMessage = false;
                            mbUpdatedAt = false;
                            mbCode = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbNotifyType = false;
                            mbViewType = false;
                        }
                    } else {
                        mbTotal = false;
                        mbNotifyId = false;
                        mbContentId = false;
                        mbMessage = false;
                        mbParam = true;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        mbNotifyType = false;
                        mbViewType = false;
                        mbUpdatedAt = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbNotifyId = false;
                    mbContentId = false;
                    mbMessage = true;
                    mbDetailMessage = false;
                    mbParam = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbIcon = false;
                    mbNotifyType = false;
                    mbViewType = false;
                    mbUpdatedAt = false;
                    mbCode = false;
                }
            } else {
                mbTotal = false;
                mbNotifyId = false;
                mbContentId = true;
                mbCode = false;
                mbDetailMessage = false;
                mbMessage = false;
                mbParam = false;
                mbUniqueId = false;
                mbNickname = false;
                mbIcon = false;
                mbNotifyType = false;
                mbViewType = false;
                mbUpdatedAt = false;
            }
        } else {
            mbTotal = false;
            mbNotifyId = true;
            mbDetailMessage = false;
            mbUpdatedAt = false;
            mbCode = false;
            mbContentId = false;
            mbMessage = false;
            mbParam = false;
            mbUniqueId = false;
            mbNickname = false;
            mbIcon = false;
            mbNotifyType = false;
            mbViewType = false;
        }
    } else {
        mbTotal = true;
        mbViewType = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
        mbNotifyId = false;
        mbContentId = false;
        mbMessage = false;
        mbParam = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbNotifyType = false;
    }
}

__attribute__((weak)) void nCaplink::NotifyAppListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    DDON_STUB("nCaplink::NotifyAppListGetReqCtx::JsonParser::string")
    /* stub */
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbNotifyId) {
            mNotifyId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbNotifyType) {
                mNotifyType = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbViewType) {
                    mViewType = static_cast<s32>(static_cast<unsigned int>(value));
                } else {
                    if (mbCode) {
                        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                    }
                }
            }
        }
    }
}

void nCaplink::NotifyAppListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::NotifyAppListGetReqCtx::getDTI() const {
    return nCaplink::NotifyAppListGetReqCtx::DTI;
}

