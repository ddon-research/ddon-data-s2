// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkNotifyTimeGet.h"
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
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::NotifyTimeGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::NotifyTimeGetReqCtx::MyDTI nCaplink::NotifyTimeGetReqCtx::DTI("NotifyTimeGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::NotifyTimeGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::NotifyTimeGetReqCtx;
}

void* nCaplink::NotifyTimeGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyTimeGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::NotifyTimeGetReqCtx::DTI.mID);
}

nCaplink::NotifyTimeGetReqCtx::NotifyTimeGetReqCtx() : nCaplink::HttpRequestContext(76) {
}

void nCaplink::NotifyTimeGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::NotifyTimeGetAns* pListener = static_cast<nCaplink::NotifyTimeGetAns*>(mpListener);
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
            nCaplink::NotifyTimeGetAns* pListener = static_cast<nCaplink::NotifyTimeGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setParam(mMorning, mAfternoon, mMidnight, mEvening);
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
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
        nCaplink::NotifyTimeGetAns* pListener = static_cast<nCaplink::NotifyTimeGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::NotifyTimeGetAns* pListener = static_cast<nCaplink::NotifyTimeGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::NotifyTimeGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/notify/time/get", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::NotifyTimeGetAns* pListener = static_cast<nCaplink::NotifyTimeGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::NotifyTimeGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "morning") != 0) {
        if (::strcmp(chars, "afternoon") != 0) {
            if (::strcmp(chars, "midnight") != 0) {
                if (::strcmp(chars, "evening") != 0) {
                    if (::strcmp(chars, "code") != 0) {
                        int t0 = ::strcmp(chars, "detail_message");
                        mbCode = false;
                        mbMorning = false;
                        mbAfternoon = false;
                        mbMidnight = false;
                        mbEvening = false;
                        if (t0 != 0) {
                            mbDetailMessage = false;
                        } else {
                            mbDetailMessage = true;
                        }
                    } else {
                        mbMorning = false;
                        mbAfternoon = false;
                        mbMidnight = false;
                        mbEvening = false;
                        mbCode = true;
                        mbDetailMessage = false;
                    }
                } else {
                    mbMorning = false;
                    mbAfternoon = false;
                    mbMidnight = false;
                    mbEvening = true;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbMorning = false;
                mbAfternoon = false;
                mbMidnight = true;
                mbEvening = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbMorning = false;
            mbAfternoon = true;
            mbMidnight = false;
            mbEvening = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbMorning = true;
        mbDetailMessage = false;
        mbAfternoon = false;
        mbMidnight = false;
        mbEvening = false;
        mbCode = false;
    }
}

void nCaplink::NotifyTimeGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::NotifyTimeGetReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::NotifyTimeGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::NotifyTimeGetReqCtx::JsonParser::number(s64 value) {
    if (mbMorning) {
        mpParent->mMorning = static_cast<s8>(static_cast<unsigned char>(value));
    } else {
        if (mbAfternoon) {
            mpParent->mAfternoon = static_cast<s8>(static_cast<unsigned char>(value));
        } else {
            if (mbMidnight) {
                mpParent->mMidnight = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbEvening) {
                    mpParent->mEvening = static_cast<s8>(static_cast<unsigned char>(value));
                } else {
                    if (mbCode) {
                        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                    }
                }
            }
        }
    }
}

void nCaplink::NotifyTimeGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::NotifyTimeGetReqCtx::getDTI() const {
    return nCaplink::NotifyTimeGetReqCtx::DTI;
}

void nCaplink::NotifyTimeGetAns::init() {
    this->::nCaplink::ContextListener::init();
}

