// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkTagVisibleListGet.h"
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

inline nCaplink::TagVisibleListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::TagVisibleListGetReqCtx::MyDTI nCaplink::TagVisibleListGetReqCtx::DTI("TagVisibleListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 144ul, 0u, 0u);

MtObject* nCaplink::TagVisibleListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) nCaplink::TagVisibleListGetReqCtx;
}

void nCaplink::TagVisibleListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::TagVisibleListGetAns* pListener = static_cast<nCaplink::TagVisibleListGetAns*>(mpListener);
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
            nCaplink::TagVisibleListGetAns* pListener = static_cast<nCaplink::TagVisibleListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setTagVisibleInfoTbl(mTagVisibleInfoTbl);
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
        nCaplink::TagVisibleListGetAns* pListener = static_cast<nCaplink::TagVisibleListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::TagVisibleListGetAns* pListener = static_cast<nCaplink::TagVisibleListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::TagVisibleListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/tag/visible/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::TagVisibleListGetAns* pListener = static_cast<nCaplink::TagVisibleListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        nCaplink::cTagVisibleInfo* info = new (16u) nCaplink::cTagVisibleInfo(mTagId, mTagName.ptr(), mVisible);
        if (info != nullptr) {
            mpParent->addTagVisibleInfo(info);
        }
    }
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "tag_id") != 0) {
            if (::strcmp(chars, "tag_name") != 0) {
                if (::strcmp(chars, "own_visible") != 0) {
                    if (::strcmp(chars, "code") != 0) {
                        int t0 = ::strcmp(chars, "detail_message");
                        mbCode = false;
                        mbTotal = false;
                        mbTagId = false;
                        mbTagName = false;
                        mbVisible = false;
                        if (t0 != 0) {
                            mbDetailMessage = false;
                        } else {
                            mbDetailMessage = true;
                        }
                    } else {
                        mbTotal = false;
                        mbTagId = false;
                        mbTagName = false;
                        mbVisible = false;
                        mbCode = true;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbTagId = false;
                    mbTagName = false;
                    mbVisible = true;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbTagId = false;
                mbTagName = true;
                mbVisible = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbTagId = true;
            mbTagName = false;
            mbVisible = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbDetailMessage = false;
        mbTagId = false;
        mbTagName = false;
        mbVisible = false;
        mbCode = false;
    }
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbTagName) {
        mTagName = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbTagId) {
            mTagId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbVisible) {
                mVisible = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbCode) {
                    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                }
            }
        }
    }
}

void nCaplink::TagVisibleListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::TagVisibleListGetReqCtx::getDTI() const {
    return nCaplink::TagVisibleListGetReqCtx::DTI;
}

void nCaplink::TagVisibleListGetAns::init() {
    this->::nCaplink::ContextListener::init();
    mTagVisibleInfoTbl.mAutoDelete = true;
    if (mTagVisibleInfoTbl.mLength != 0) {
        u32 v0_0 = mTagVisibleInfoTbl.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTagVisibleInfoTbl.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTagVisibleInfoTbl.mpArray[i0_3];
                v1_0 = mTagVisibleInfoTbl.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTagVisibleInfoTbl.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mTagVisibleInfoTbl.mpArray));
    }
    mTagVisibleInfoTbl.mpArray = nullptr;
    mTagVisibleInfoTbl.mBufsiz = 0;
    mTagVisibleInfoTbl.mLength = 0;
    mTotal = 0;
}

inline nCaplink::TagVisibleListGetReqCtx::TagVisibleListGetReqCtx() : nCaplink::HttpRequestContext(30) {
    mTagVisibleInfoTbl.setAutoDelete(true);
}

inline void* nCaplink::TagVisibleListGetReqCtx::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nCaplink::TagVisibleListGetReqCtx::DTI.::MtDTI::getID());
}

