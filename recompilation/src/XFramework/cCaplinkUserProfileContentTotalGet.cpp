// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserProfileContentTotalGet.h"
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

const MtDTI& nCaplink::UserProfileContentTotalGetReqCtx::getDTI() const {
    return nCaplink::UserProfileContentTotalGetReqCtx::DTI;
}

__attribute__((weak)) void nCaplink::UserProfileContentTotalGetReqCtx::update() {
    DDON_STUB("nCaplink::UserProfileContentTotalGetReqCtx::update")
    /* stub */
}

__attribute__((weak)) void nCaplink::UserProfileContentTotalGetReqCtx::request() {
    DDON_STUB("nCaplink::UserProfileContentTotalGetReqCtx::request")
    /* stub */
}

inline nCaplink::UserProfileContentTotalGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserProfileContentTotalGetReqCtx::MyDTI nCaplink::UserProfileContentTotalGetReqCtx::DTI("UserProfileContentTotalGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::UserProfileContentTotalGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserProfileContentTotalGetReqCtx;
}

void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "code") != 0) {
            int t0 = ::strcmp(chars, "detail_message");
            mbTotal = false;
            mbCode = false;
            if (t0 == 0) {
                mbDetailMessage = true;
            } else {
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbCode = true;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::number(f64 value) {
}

