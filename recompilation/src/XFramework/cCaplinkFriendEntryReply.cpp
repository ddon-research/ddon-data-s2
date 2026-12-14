// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendEntryReply.h"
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

void nCaplink::FriendEntryReplyAns::init() {
    this->::nCaplink::ContextListener::init();
}

const MtDTI& nCaplink::FriendEntryReplyReqCtx::getDTI() const {
    return nCaplink::FriendEntryReplyReqCtx::DTI;
}

void* nCaplink::FriendEntryReplyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendEntryReplyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendEntryReplyReqCtx::DTI.mID);
}

nCaplink::FriendEntryReplyReqCtx::FriendEntryReplyReqCtx(MT_CTSTR uniqueId, s32 reply) : nCaplink::HttpRequestContext(16) {
    // Approximate from the ELF
    mUniqueId.value = nullptr;
    if (uniqueId != "") {
        if (uniqueId != nullptr) {
            size_t t0 = ::strlen(uniqueId);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mUniqueId.value = static_cast<MtString::STRING*>(t1);
                mUniqueId.value->ref = 1;
                mUniqueId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mUniqueId.value->str), uniqueId);
                mReply = reply;
            } else {
                mUniqueId.value = nullptr;
                mReply = reply;
            }
        } else {
            mUniqueId.value = nullptr;
            mReply = reply;
        }
    } else {
        mReply = reply;
    }
}

__attribute__((weak)) void nCaplink::FriendEntryReplyReqCtx::update() {
    DDON_STUB("nCaplink::FriendEntryReplyReqCtx::update")
    /* stub */
}

__attribute__((weak)) void nCaplink::FriendEntryReplyReqCtx::request() {
    DDON_STUB("nCaplink::FriendEntryReplyReqCtx::request")
    /* stub */
}

inline nCaplink::FriendEntryReplyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendEntryReplyReqCtx::MyDTI nCaplink::FriendEntryReplyReqCtx::DTI("FriendEntryReplyReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::FriendEntryReplyReqCtx::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nCaplink::FriendEntryReplyReqCtx;
}

void nCaplink::FriendEntryReplyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

__attribute__((weak)) void nCaplink::FriendEntryReplyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::FriendEntryReplyReqCtx* t2 = mpParent;
        char t1[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t1, 256);
        t2->mDetailMessage = t1;
    }
}

__attribute__((weak)) void nCaplink::FriendEntryReplyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendEntryReplyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

__attribute__((weak)) void nCaplink::FriendEntryReplyReqCtx::JsonParser::number(f64 value) {
}

