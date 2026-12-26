// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkResourceUserUpload.h"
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

const MtDTI& nCaplink::ResourceUserUploadReqCtx::getDTI() const {
    return nCaplink::ResourceUserUploadReqCtx::DTI;
}

__attribute__((weak)) void nCaplink::ResourceUserUploadReqCtx::update() {
    DDON_STUB("nCaplink::ResourceUserUploadReqCtx::update")
    /* stub */
}

__attribute__((weak)) void nCaplink::ResourceUserUploadReqCtx::request() {
    DDON_STUB("nCaplink::ResourceUserUploadReqCtx::request")
    /* stub */
}

inline nCaplink::ResourceUserUploadReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ResourceUserUploadReqCtx::MyDTI nCaplink::ResourceUserUploadReqCtx::DTI("ResourceUserUploadReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::ResourceUserUploadReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ResourceUserUploadReqCtx;
}

void nCaplink::ResourceUserUploadReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "resource_id") != 0) {
        if (::strcmp(chars, "resource_url") != 0) {
            if (::strcmp(chars, "code") != 0) {
                int t0 = ::strcmp(chars, "detail_message");
                mbResourceId = false;
                mbResourceUrl = false;
                mbCode = false;
                if (t0 != 0) {
                    mbDetailMessage = false;
                } else {
                    mbDetailMessage = true;
                }
            } else {
                mbResourceId = false;
                mbResourceUrl = false;
                mbCode = true;
                mbDetailMessage = false;
            }
        } else {
            mbResourceId = false;
            mbResourceUrl = true;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbResourceId = true;
        mbResourceUrl = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ResourceUserUploadReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbResourceUrl) {
        mpParent->setResourceUrl(chars);
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ResourceUserUploadReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ResourceUserUploadReqCtx::JsonParser::number(s64 value) {
    if (mbResourceId) {
        mpParent->mResourceId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ResourceUserUploadReqCtx::JsonParser::number(f64 value) {
}

