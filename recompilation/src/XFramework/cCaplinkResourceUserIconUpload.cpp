// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkResourceUserIconUpload.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::ResourceUserIconUploadReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ResourceUserIconUploadReqCtx::MyDTI nCaplink::ResourceUserIconUploadReqCtx::DTI("ResourceUserIconUploadReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ResourceUserIconUploadReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ResourceUserIconUploadReqCtx;
}

void nCaplink::ResourceUserIconUploadReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ResourceUserIconUploadAns* pListener = static_cast<nCaplink::ResourceUserIconUploadAns*>(mpListener);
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
            nCaplink::ResourceUserIconUploadAns* pListener = static_cast<nCaplink::ResourceUserIconUploadAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setIconId(mIconId);
                    pListener->setIconUrl(mIconUrl.ptr());
                    pListener->setIcon_s_Id(mIcon_s_Id);
                    pListener->setIcon_s_Url(mIcon_s_Url.ptr());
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
        nCaplink::ResourceUserIconUploadAns* pListener = static_cast<nCaplink::ResourceUserIconUploadAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ResourceUserIconUploadAns* pListener = static_cast<nCaplink::ResourceUserIconUploadAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ResourceUserIconUploadReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("data=%s&data_s=%s", mData.ptr(), mData_s.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/resource/user/upload/icon", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ResourceUserIconUploadAns* pListener = static_cast<nCaplink::ResourceUserIconUploadAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "icon_id") != 0) {
        if (::strcmp(chars, "icon_url") != 0) {
            if (::strcmp(chars, "icon_s_id") != 0) {
                if (::strcmp(chars, "icon_s_url") != 0) {
                    if (::strcmp(chars, "code") != 0) {
                        int t0 = ::strcmp(chars, "detail_message");
                        mbCode = false;
                        mbIconId = false;
                        mbIconUrl = false;
                        mbIcon_s_Id = false;
                        mbIcon_s_Url = false;
                        if (t0 != 0) {
                            mbDetailMessage = false;
                        } else {
                            mbDetailMessage = true;
                        }
                    } else {
                        mbIconId = false;
                        mbIconUrl = false;
                        mbIcon_s_Id = false;
                        mbIcon_s_Url = false;
                        mbCode = true;
                        mbDetailMessage = false;
                    }
                } else {
                    mbIconId = false;
                    mbIconUrl = false;
                    mbIcon_s_Id = false;
                    mbIcon_s_Url = true;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbIconId = false;
                mbIconUrl = false;
                mbIcon_s_Id = true;
                mbIcon_s_Url = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbIconId = false;
            mbIconUrl = true;
            mbIcon_s_Id = false;
            mbIcon_s_Url = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbIconId = true;
        mbDetailMessage = false;
        mbIconUrl = false;
        mbIcon_s_Id = false;
        mbIcon_s_Url = false;
        mbCode = false;
    }
}

void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbIconUrl) {
        mpParent->setIconUrl(chars);
    } else if (mbIcon_s_Url) {
        mpParent->setIcon_s_Url(chars);
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::number(s64 value) {
    if (mbIconId) {
        mpParent->mIconId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbIcon_s_Id) {
            mpParent->mIcon_s_Id = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ResourceUserIconUploadReqCtx::getDTI() const {
    return nCaplink::ResourceUserIconUploadReqCtx::DTI;
}

