// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentListGet.h"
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

const MtDTI& nCaplink::ContentListGetReqCtx::getDTI() const {
    return nCaplink::ContentListGetReqCtx::DTI;
}

void* nCaplink::ContentListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentListGetReqCtx::DTI.mID);
}

nCaplink::ContentListGetReqCtx::ContentListGetReqCtx(s32 offset, s32 count) : nCaplink::HttpRequestContext(32) {
    mOffset = offset;
    mCount = count;
    mContentInfoTbl.mAutoDelete = true;
}

void nCaplink::ContentListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentListGetAns* pListener = static_cast<nCaplink::ContentListGetAns*>(mpListener);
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
            nCaplink::ContentListGetAns* pListener = static_cast<nCaplink::ContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setContentInfoTbl(mContentInfoTbl);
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
        nCaplink::ContentListGetAns* pListener = static_cast<nCaplink::ContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentListGetAns* pListener = static_cast<nCaplink::ContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mOffset > 0) {
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount > 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentListGetAns* pListener = static_cast<nCaplink::ContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ContentListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentListGetReqCtx::MyDTI nCaplink::ContentListGetReqCtx::DTI("ContentListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ContentListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentListGetReqCtx;
}

void nCaplink::ContentListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ContentListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ContentListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ContentListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cContentInfo* info = new (16u) cContentInfo(mContentId, mContentName, mTagId, mTagName, mComment, mAppData, mAlive);
        if (info != nullptr) {
            mpParent->mContentInfoTbl.add(info);
        }
    }
}

void nCaplink::ContentListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "content_id") != 0) {
            if (::strcmp(chars, "content_name") != 0) {
                if (::strcmp(chars, "tag_id") != 0) {
                    if (::strcmp(chars, "tag_name") != 0) {
                        if (::strcmp(chars, "comment") != 0) {
                            if (::strcmp(chars, "appdata") != 0) {
                                if (::strcmp(chars, "alive") != 0) {
                                    if (::strcmp(chars, "code") != 0) {
                                        int t0 = ::strcmp(chars, "detail_message");
                                        mbCode = false;
                                        mbTotal = false;
                                        mbContentId = false;
                                        mbContentName = false;
                                        mbTagId = false;
                                        mbTagName = false;
                                        mbComment = false;
                                        mbAppData = false;
                                        mbAlive = false;
                                        if (t0 == 0) {
                                            mbDetailMessage = true;
                                        } else {
                                            mbDetailMessage = false;
                                        }
                                    } else {
                                        mbTotal = false;
                                        mbContentId = false;
                                        mbContentName = false;
                                        mbTagId = false;
                                        mbTagName = false;
                                        mbComment = false;
                                        mbAppData = false;
                                        mbAlive = false;
                                        mbCode = true;
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbAppData = false;
                                    mbTagName = false;
                                    mbComment = false;
                                    mbTotal = false;
                                    mbContentId = false;
                                    mbContentName = false;
                                    mbTagId = false;
                                    mbAlive = true;
                                    mbCode = false;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbTagName = false;
                                mbComment = false;
                                mbTotal = false;
                                mbContentId = false;
                                mbContentName = false;
                                mbTagId = false;
                                mbAppData = true;
                                mbAlive = false;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbTagName = false;
                            mbTotal = false;
                            mbContentId = false;
                            mbContentName = false;
                            mbTagId = false;
                            mbComment = true;
                            mbAppData = false;
                            mbAlive = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbContentId = false;
                        mbContentName = false;
                        mbTagId = false;
                        mbTagName = true;
                        mbDetailMessage = false;
                        mbComment = false;
                        mbAppData = false;
                        mbAlive = false;
                        mbCode = false;
                    }
                } else {
                    mbTotal = false;
                    mbContentId = false;
                    mbContentName = false;
                    mbTagId = true;
                    mbCode = false;
                    mbDetailMessage = false;
                    mbTagName = false;
                    mbComment = false;
                    mbAppData = false;
                    mbAlive = false;
                }
            } else {
                mbTotal = false;
                mbContentId = false;
                mbContentName = true;
                mbDetailMessage = false;
                mbAlive = false;
                mbCode = false;
                mbTagId = false;
                mbTagName = false;
                mbComment = false;
                mbAppData = false;
            }
        } else {
            mbTotal = false;
            mbContentId = true;
            mbContentName = false;
            mbTagId = false;
            mbTagName = false;
            mbComment = false;
            mbAppData = false;
            mbAlive = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbDetailMessage = false;
        mbContentId = false;
        mbContentName = false;
        mbTagId = false;
        mbTagName = false;
        mbComment = false;
        mbAppData = false;
        mbAlive = false;
        mbCode = false;
    }
}

void nCaplink::ContentListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbContentId) {
        mContentId = chars;
    } else if (mbContentName) {
        mContentName = chars;
    } else if (mbTagName) {
        mTagName = chars;
    } else if (mbComment) {
        mComment = chars;
    } else if (mbAppData) {
        mAppData = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ContentListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbTagId) {
            mTagId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbAlive) {
                mAlive = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbCode) {
                    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                }
            }
        }
    }
}

void nCaplink::ContentListGetReqCtx::JsonParser::number(f64 value) {
}

