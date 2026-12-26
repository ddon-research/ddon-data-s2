// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkNotifyDeviceSettingModify.h"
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

void nCaplink::NotifyDeviceSettingModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

const MtDTI& nCaplink::NotifyDeviceSettingModifyReqCtx::getDTI() const {
    return nCaplink::NotifyDeviceSettingModifyReqCtx::DTI;
}

void* nCaplink::NotifyDeviceSettingModifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyDeviceSettingModifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::NotifyDeviceSettingModifyReqCtx::DTI.mID);
}

nCaplink::NotifyDeviceSettingModifyReqCtx::NotifyDeviceSettingModifyReqCtx(s8 all, s8 profile, s8 fri, s8 timeline, s8 chat, s8 game) : nCaplink::HttpRequestContext(75) {
    mAll = all;
    mProfile = profile;
    mFriend = fri;
    mTimeline = timeline;
    mChat = chat;
    mGame = game;
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::NotifyDeviceSettingModifyAns* pListener = static_cast<nCaplink::NotifyDeviceSettingModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::NotifyDeviceSettingModifyAns* pListener = static_cast<nCaplink::NotifyDeviceSettingModifyAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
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
        nCaplink::NotifyDeviceSettingModifyAns* pListener = static_cast<nCaplink::NotifyDeviceSettingModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::NotifyDeviceSettingModifyAns* pListener = static_cast<nCaplink::NotifyDeviceSettingModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("all=%d&profile=%d&friend=%d&timeline=%d&chat=%d&game=%d", mAll, mProfile, mFriend, mTimeline, mChat, mGame);
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/notify/device/setting/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::NotifyDeviceSettingModifyAns* pListener = static_cast<nCaplink::NotifyDeviceSettingModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::NotifyDeviceSettingModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::NotifyDeviceSettingModifyReqCtx::MyDTI nCaplink::NotifyDeviceSettingModifyReqCtx::DTI("NotifyDeviceSettingModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::NotifyDeviceSettingModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::NotifyDeviceSettingModifyReqCtx;
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "code") != 0) {
        int t0 = ::strcmp(chars, "detail_message");
        mbCode = false;
        if (t0 != 0) {
            mbDetailMessage = false;
        } else {
            mbDetailMessage = true;
        }
    } else {
        mbCode = true;
        mbDetailMessage = false;
    }
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (!mbDetailMessage) {
        return;
    }
    
    NotifyDeviceSettingModifyReqCtx* t1 = mpParent;
    char t2[256];
    MtCharset::convertUTF8toSJIS(chars, -1, t2, sizeof(t2));
    t1->mDetailMessage = t2;
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::NotifyDeviceSettingModifyReqCtx::JsonParser::number(f64 value) {
}

