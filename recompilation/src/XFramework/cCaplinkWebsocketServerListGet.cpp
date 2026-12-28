// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkWebsocketServerListGet.h"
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

inline nCaplink::WebsocketServerListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::WebsocketServerListGetReqCtx::MyDTI nCaplink::WebsocketServerListGetReqCtx::DTI("WebsocketServerListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 144ul, 0u, 0u);

MtObject* nCaplink::WebsocketServerListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::WebsocketServerListGetReqCtx;
}

void* nCaplink::WebsocketServerListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::WebsocketServerListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::WebsocketServerListGetReqCtx::DTI.mID);
}

nCaplink::WebsocketServerListGetReqCtx::WebsocketServerListGetReqCtx() : nCaplink::HttpRequestContext(70) {
    mWebsocketServerInfoTbl.mAutoDelete = true;
}

void nCaplink::WebsocketServerListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::WebsocketServerListGetAns* pListener = static_cast<nCaplink::WebsocketServerListGetAns*>(mpListener);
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
            nCaplink::WebsocketServerListGetAns* pListener = static_cast<nCaplink::WebsocketServerListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setWebsocketServerInfoTbl(&mWebsocketServerInfoTbl);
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
        nCaplink::WebsocketServerListGetAns* pListener = static_cast<nCaplink::WebsocketServerListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::WebsocketServerListGetAns* pListener = static_cast<nCaplink::WebsocketServerListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::WebsocketServerListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/resource/wsserver/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::WebsocketServerListGetAns* pListener = static_cast<nCaplink::WebsocketServerListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        nCaplink::cWebsocketServerInfo* info = new (16u) nCaplink::cWebsocketServerInfo(mHostname, mPort, mPath, mLoadaverage, mConnections, mLastLifeDatetime);
        if (info != nullptr) {
            mpParent->mWebsocketServerInfoTbl.add(info);
        }
    }
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "host") != 0) {
            if (::strcmp(chars, "port") != 0) {
                if (::strcmp(chars, "path") != 0) {
                    if (::strcmp(chars, "loadaverage") != 0) {
                        if (::strcmp(chars, "connections") != 0) {
                            if (::strcmp(chars, "last_life_datetime") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbTotal = false;
                                    mbHostname = false;
                                    mbPort = false;
                                    mbPath = false;
                                    mbLoadaverage = false;
                                    mbConnections = false;
                                    mbLastLifeDatetime = false;
                                    mbCode = false;
                                    if (t0 == 0) {
                                        mbDetailMessage = true;
                                    } else {
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbLastLifeDatetime = false;
                                    mbLoadaverage = false;
                                    mbConnections = false;
                                    mbTotal = false;
                                    mbHostname = false;
                                    mbPort = false;
                                    mbPath = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbLoadaverage = false;
                                mbConnections = false;
                                mbTotal = false;
                                mbHostname = false;
                                mbPort = false;
                                mbPath = false;
                                mbLastLifeDatetime = true;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbLoadaverage = false;
                            mbTotal = false;
                            mbHostname = false;
                            mbPort = false;
                            mbPath = false;
                            mbConnections = true;
                            mbLastLifeDatetime = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbHostname = false;
                        mbPort = false;
                        mbPath = false;
                        mbLoadaverage = true;
                        mbConnections = false;
                        mbLastLifeDatetime = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbHostname = false;
                    mbPort = false;
                    mbPath = true;
                    mbDetailMessage = false;
                    mbLoadaverage = false;
                    mbConnections = false;
                    mbLastLifeDatetime = false;
                    mbCode = false;
                }
            } else {
                mbTotal = false;
                mbHostname = false;
                mbPort = true;
                mbCode = false;
                mbDetailMessage = false;
                mbPath = false;
                mbLoadaverage = false;
                mbConnections = false;
                mbLastLifeDatetime = false;
            }
        } else {
            mbTotal = false;
            mbHostname = true;
            mbDetailMessage = false;
            mbLastLifeDatetime = false;
            mbCode = false;
            mbPort = false;
            mbPath = false;
            mbLoadaverage = false;
            mbConnections = false;
        }
    } else {
        mbTotal = true;
        mbHostname = false;
        mbPort = false;
        mbPath = false;
        mbLoadaverage = false;
        mbConnections = false;
        mbLastLifeDatetime = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbHostname) {
        mHostname = chars;
    } else if (mbPath) {
        mPath = chars;
    } else if (mbLastLifeDatetime) {
        mLastLifeDatetime = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbPort) {
            mPort = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbLoadaverage) {
                mLoadaverage = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbConnections) {
                    mConnections = static_cast<s32>(static_cast<unsigned int>(value));
                } else {
                    if (mbCode) {
                        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                    }
                }
            }
        }
    }
}

void nCaplink::WebsocketServerListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::WebsocketServerListGetReqCtx::getDTI() const {
    return nCaplink::WebsocketServerListGetReqCtx::DTI;
}

