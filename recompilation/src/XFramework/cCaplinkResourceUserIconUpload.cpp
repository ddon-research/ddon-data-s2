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

const MtDTI& nCaplink::ResourceUserIconUploadReqCtx::getDTI() const {
    return nCaplink::ResourceUserIconUploadReqCtx::DTI;
}

__attribute__((weak)) void nCaplink::ResourceUserIconUploadReqCtx::update() {
    DDON_STUB("nCaplink::ResourceUserIconUploadReqCtx::update")
    /* stub */
}

__attribute__((weak)) void nCaplink::ResourceUserIconUploadReqCtx::request() {
    DDON_STUB("nCaplink::ResourceUserIconUploadReqCtx::request")
    /* stub */
}

inline nCaplink::ResourceUserIconUploadReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ResourceUserIconUploadReqCtx::MyDTI nCaplink::ResourceUserIconUploadReqCtx::DTI("ResourceUserIconUploadReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ResourceUserIconUploadReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ResourceUserIconUploadReqCtx;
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

