// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkMember.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Member::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Member::MyDTI nNetwork::Member::DTI("nNetwork::Member", &::MtObject::DTI, 272ul, 0u, 0u);

MtObject* nNetwork::Member::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(nNetwork::Member::DTI)->memAlloc(sizeof(nNetwork::Member), 16u, nNetwork::Member::DTI.getID())) nNetwork::Member;
}

nNetwork::Member::Member() {
    ::MtNetSession::clearMember(&mInfo);
    mId = 0;
    mTag = 0;
    mRouteIndex = -1;
    this->mConfiguration = 0;
    mConfig[56] = 0;
    mConfig[57] = 0;
    mConfig[58] = 0;
    mConfig[59] = 0;
    mConfig[60] = 0;
    mConfig[61] = 0;
    mConfig[62] = 0;
    mConfig[63] = 0;
    mConfig[48] = 0;
    mConfig[49] = 0;
    mConfig[50] = 0;
    mConfig[51] = 0;
    mConfig[52] = 0;
    mConfig[53] = 0;
    mConfig[54] = 0;
    mConfig[55] = 0;
    mConfig[40] = 0;
    mConfig[41] = 0;
    mConfig[42] = 0;
    mConfig[43] = 0;
    mConfig[44] = 0;
    mConfig[45] = 0;
    mConfig[46] = 0;
    mConfig[47] = 0;
    mConfig[32] = 0;
    mConfig[33] = 0;
    mConfig[34] = 0;
    mConfig[35] = 0;
    mConfig[36] = 0;
    mConfig[37] = 0;
    mConfig[38] = 0;
    mConfig[39] = 0;
    mConfig[24] = 0;
    mConfig[25] = 0;
    mConfig[26] = 0;
    mConfig[27] = 0;
    mConfig[28] = 0;
    mConfig[29] = 0;
    mConfig[30] = 0;
    mConfig[31] = 0;
    mConfig[16] = 0;
    mConfig[17] = 0;
    mConfig[18] = 0;
    mConfig[19] = 0;
    mConfig[20] = 0;
    mConfig[21] = 0;
    mConfig[22] = 0;
    mConfig[23] = 0;
    mConfig[8] = 0;
    mConfig[9] = 0;
    mConfig[10] = 0;
    mConfig[11] = 0;
    mConfig[12] = 0;
    mConfig[13] = 0;
    mConfig[14] = 0;
    mConfig[15] = 0;
    mConfig[0] = 0;
    mConfig[1] = 0;
    mConfig[2] = 0;
    mConfig[3] = 0;
    mConfig[4] = 0;
    mConfig[5] = 0;
    mConfig[6] = 0;
    mConfig[7] = 0;
}

void nNetwork::Member::clear() {
    ::MtNetSession::clearMember(&mInfo);
    mId = 0;
    mTag = 0;
    mRouteIndex = -1;
    this->mConfiguration = 0;
    mConfig[56] = 0;
    mConfig[57] = 0;
    mConfig[58] = 0;
    mConfig[59] = 0;
    mConfig[60] = 0;
    mConfig[61] = 0;
    mConfig[62] = 0;
    mConfig[63] = 0;
    mConfig[48] = 0;
    mConfig[49] = 0;
    mConfig[50] = 0;
    mConfig[51] = 0;
    mConfig[52] = 0;
    mConfig[53] = 0;
    mConfig[54] = 0;
    mConfig[55] = 0;
    mConfig[40] = 0;
    mConfig[41] = 0;
    mConfig[42] = 0;
    mConfig[43] = 0;
    mConfig[44] = 0;
    mConfig[45] = 0;
    mConfig[46] = 0;
    mConfig[47] = 0;
    mConfig[32] = 0;
    mConfig[33] = 0;
    mConfig[34] = 0;
    mConfig[35] = 0;
    mConfig[36] = 0;
    mConfig[37] = 0;
    mConfig[38] = 0;
    mConfig[39] = 0;
    mConfig[24] = 0;
    mConfig[25] = 0;
    mConfig[26] = 0;
    mConfig[27] = 0;
    mConfig[28] = 0;
    mConfig[29] = 0;
    mConfig[30] = 0;
    mConfig[31] = 0;
    mConfig[16] = 0;
    mConfig[17] = 0;
    mConfig[18] = 0;
    mConfig[19] = 0;
    mConfig[20] = 0;
    mConfig[21] = 0;
    mConfig[22] = 0;
    mConfig[23] = 0;
    mConfig[8] = 0;
    mConfig[9] = 0;
    mConfig[10] = 0;
    mConfig[11] = 0;
    mConfig[12] = 0;
    mConfig[13] = 0;
    mConfig[14] = 0;
    mConfig[15] = 0;
    mConfig[0] = 0;
    mConfig[1] = 0;
    mConfig[2] = 0;
    mConfig[3] = 0;
    mConfig[4] = 0;
    mConfig[5] = 0;
    mConfig[6] = 0;
    mConfig[7] = 0;
}

void nNetwork::Member::createProperty(MtPropertyList& s) {
    s << MtProperty(this, MtProperty::TYPE_CSTRING, "Name", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::getName), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setName), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "RouteIndex", &mRouteIndex, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Id", &mId, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Tag", &mTag, MtProperty::ATTR_READONLY, 0);
    
    s << MtProperty(this, "Valid", &mInfo.mIsValid, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Private", &mInfo.mIsPrivate, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Host", &mInfo.mIsHost, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Self", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isSelf), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setSelf), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Entry", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isEntry), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setEntry), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Match", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isMatch), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setMatch), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Terminate", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isTerminate), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setTerminate), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Mute", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isMute), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setMute), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Talking", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isTalking), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setTalking), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Restrict", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isRestrict), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setRestrict), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Newbie", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::isNewbie), reinterpret_cast<MT_MFUNC>(&nNetwork::Member::setNewbie), MtProperty::ATTR_READONLY | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, MtProperty::TYPE_U32, "GROUP", reinterpret_cast<MT_MFUNC>(&nNetwork::Member::getGroup), reinterpret_cast<MT_MFUNC>(static_cast<void (nNetwork::Member::*)(u32)>(&nNetwork::Member::setGroup)), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

static auto ddon_emit_0x01b864f0 __attribute__((used)) = &nNetwork::Member::getName;

void nNetwork::Member::setName(MT_CTSTR name) {
}

bool nNetwork::Member::isSelf() const {
    return static_cast<bool>(this->mConfiguration & 1u);
}

static auto ddon_emit_0x01b86520 __attribute__((used)) = &nNetwork::Member::setSelf;

bool nNetwork::Member::isEntry() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 20)) & 2) >> 1);
}

static auto ddon_emit_0x01b86550 __attribute__((used)) = &nNetwork::Member::setEntry;

bool nNetwork::Member::isMatch() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 20)) & 4) >> 2);
}

static auto ddon_emit_0x01b86580 __attribute__((used)) = &nNetwork::Member::setMatch;

bool nNetwork::Member::isTerminate() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 20)) & 8) >> 3);
}

static auto ddon_emit_0x01b865b0 __attribute__((used)) = &nNetwork::Member::setTerminate;

bool nNetwork::Member::isMute() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 20)) & 16) >> 4);
}

static auto ddon_emit_0x01b865e0 __attribute__((used)) = &nNetwork::Member::setMute;

bool nNetwork::Member::isTalking() const {
    if ((this->mConfiguration & 32u) != 0) {
        MtNetTime::Total t0 = ::MtNetTime::mInstance.getTotalTime();
        return t0 < mTalkTime;
    } else {
        return false;
    }
}

void nNetwork::Member::setTalking(bool f) {
    if (f) {
        this->mConfiguration = this->mConfiguration | 32u;
        mTalkTime = ::MtNetTime::mInstance.getTotalTime() + 250ul;
    } else {
        this->mConfiguration = this->mConfiguration & 0xFFFFFFDFu;
    }
}

bool nNetwork::Member::isRestrict() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 20)) & 64) >> 6);
}

static auto ddon_emit_0x01b86680 __attribute__((used)) = &nNetwork::Member::setRestrict;

bool nNetwork::Member::isNewbie() const {
    if (mInfo.mIsValid) {
        MtNetTime::Total t0 = ::MtNetTime::mInstance.getTotalTime();
        return mJoinTime == t0;
    } else {
        return false;
    }
}

void nNetwork::Member::setNewbie(bool f) {
    if (f) {
        mJoinTime = ::MtNetTime::mInstance.getTotalTime();
    } else {
        mJoinTime = 0xFFFFFFFFFFFFFFFFul;
    }
}

void nNetwork::Member::setGroup(u32 group_attr) {
    this->mGroup = group_attr;
}

static auto ddon_emit_0x01b86710 __attribute__((used)) = &nNetwork::Member::getGroup;

MtUI* nNetwork::Member::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

const MtDTI& nNetwork::Member::getDTI() const {
    return nNetwork::Member::DTI;
}

