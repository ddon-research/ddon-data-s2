// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkResourcePresetListGet.h"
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

inline nCaplink::ResourcePresetListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ResourcePresetListGetReqCtx::MyDTI nCaplink::ResourcePresetListGetReqCtx::DTI("ResourcePresetListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ResourcePresetListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ResourcePresetListGetReqCtx;
}

void* nCaplink::ResourcePresetListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ResourcePresetListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ResourcePresetListGetReqCtx::DTI.mID);
}

nCaplink::ResourcePresetListGetReqCtx::ResourcePresetListGetReqCtx(s8 resource_type, s32 offset, s32 count) : nCaplink::HttpRequestContext(66) {
    mResourceType = resource_type;
    mOffset = offset;
    mCount = count;
    mResourceInfoTbl.mAutoDelete = true;
}

void nCaplink::ResourcePresetListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ResourcePresetListGetAns* pListener = static_cast<nCaplink::ResourcePresetListGetAns*>(mpListener);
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
            nCaplink::ResourcePresetListGetAns* pListener = static_cast<nCaplink::ResourcePresetListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setResourceInfoTbl(mResourceInfoTbl);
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
        nCaplink::ResourcePresetListGetAns* pListener = static_cast<nCaplink::ResourcePresetListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ResourcePresetListGetAns* pListener = static_cast<nCaplink::ResourcePresetListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ResourcePresetListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        if (mResourceType >= 0) {
            data += tmp.format("resource_type=%d", mResourceType);
            index_num++;
        }
        if (mOffset >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/resource/preset/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ResourcePresetListGetAns* pListener = static_cast<nCaplink::ResourcePresetListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cResourceInfo* info = new (16u) cResourceInfo(mResourceId, mResourceCategoryId, mResourceType, mResourceTag, mResourceUrl, mAlive);
        if (info != nullptr) {
            mpParent->mResourceInfoTbl.add(info);
        }
    }
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "resource_id") != 0) {
            if (::strcmp(chars, "resource_category_id") != 0) {
                if (::strcmp(chars, "resource_type") != 0) {
                    if (::strcmp(chars, "resource_tag") != 0) {
                        if (::strcmp(chars, "resource_url") != 0) {
                            if (::strcmp(chars, "alive") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbTotal = false;
                                    mbResourceId = false;
                                    mbResourceCategoryId = false;
                                    mbResourceType = false;
                                    mbResourceTag = false;
                                    mbResourceUrl = false;
                                    mbAlive = false;
                                    mbCode = false;
                                    if (t0 == 0) {
                                        mbDetailMessage = true;
                                    } else {
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbAlive = false;
                                    mbResourceTag = false;
                                    mbResourceUrl = false;
                                    mbTotal = false;
                                    mbResourceId = false;
                                    mbResourceCategoryId = false;
                                    mbResourceType = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbResourceTag = false;
                                mbResourceUrl = false;
                                mbTotal = false;
                                mbResourceId = false;
                                mbResourceCategoryId = false;
                                mbResourceType = false;
                                mbAlive = true;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbResourceTag = false;
                            mbTotal = false;
                            mbResourceId = false;
                            mbResourceCategoryId = false;
                            mbResourceType = false;
                            mbResourceUrl = true;
                            mbAlive = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbResourceId = false;
                        mbResourceCategoryId = false;
                        mbResourceType = false;
                        mbResourceTag = true;
                        mbResourceUrl = false;
                        mbAlive = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbResourceId = false;
                    mbResourceCategoryId = false;
                    mbResourceType = true;
                    mbDetailMessage = false;
                    mbResourceTag = false;
                    mbResourceUrl = false;
                    mbAlive = false;
                    mbCode = false;
                }
            } else {
                mbTotal = false;
                mbResourceId = false;
                mbResourceCategoryId = true;
                mbCode = false;
                mbDetailMessage = false;
                mbResourceType = false;
                mbResourceTag = false;
                mbResourceUrl = false;
                mbAlive = false;
            }
        } else {
            mbTotal = false;
            mbResourceId = true;
            mbDetailMessage = false;
            mbAlive = false;
            mbCode = false;
            mbResourceCategoryId = false;
            mbResourceType = false;
            mbResourceTag = false;
            mbResourceUrl = false;
        }
    } else {
        mbTotal = true;
        mbResourceId = false;
        mbResourceCategoryId = false;
        mbResourceType = false;
        mbResourceTag = false;
        mbResourceUrl = false;
        mbAlive = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbResourceTag) {
        mResourceTag = chars;
    } else if (mbResourceUrl) {
        mResourceUrl = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbResourceId) {
            mResourceId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbResourceCategoryId) {
                mResourceCategoryId = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbResourceType) {
                    mResourceType = static_cast<s8>(static_cast<unsigned char>(value));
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
    }
}

void nCaplink::ResourcePresetListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ResourcePresetListGetReqCtx::getDTI() const {
    return nCaplink::ResourcePresetListGetReqCtx::DTI;
}

