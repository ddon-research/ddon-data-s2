// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkProtocol.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "nNetworkCoder.h"
#include "nNetworkDatabase.h"
#include "nNetworkPacket.h"
#include "nNetworkQueue.h"
#include "nNetworkRoute.h"
#include "nNetworkSession.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nNetwork::Protocol::createProperty(MtPropertyList& s) {
}

void nNetwork::Protocol::setup(nNetwork::Session* ps) {
    mpSession = ps;
}

void nNetwork::Protocol::move() {
}

void nNetwork::Protocol::create(s32 index) {
}

void nNetwork::Protocol::remove(s32 index) {
}

void nNetwork::Protocol::dbgGetSummary(s32 index, MtString& sum) {
}

MtObject* nNetwork::Protocol::MyDTI::newInstance() const {
    return nullptr;
}

nNetwork::ProtocolBroadcast::~ProtocolBroadcast() {
    clear();
}

const MtDTI& nNetwork::ProtocolBroadcast::getDTI() const {
    return nNetwork::ProtocolBroadcast::DTI;
}

void nNetwork::ProtocolBroadcast::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mProgress", &mProgress, 1u, 0u);
}

__attribute__((weak)) void nNetwork::ProtocolBroadcast::move() {
    DDON_STUB("nNetwork::ProtocolBroadcast::move")
    /* stub */
}

bool nNetwork::ProtocolBroadcast::put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag) {
    if (mpSendBuffer == nullptr) {
        if (data_size <= 0x1C00000u) {
            if ((param & 16u) != 0) {
                void* t0 = ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolBroadcast::DTI)->memAlloc(data_size, 16u);
                if ((mpSendBuffer = static_cast<u8*>(t0)) != nullptr) {
                    mIndex = callback;
                    mParam = param;
                    mSendSize = data_size;
                    mSendSequence = mSendSequence + 1u;
                    ::memcpy(t0, data_ptr, data_size);
                }
                return true;
            }
            if (data_size <= 448u) {
                mIndex = callback;
                mParam = param;
                mUnrelSize = data_size;
                ::memcpy(static_cast<void*>(&mUnrelBuffer[0]), data_ptr, data_size);
            }
        }
    }
    return true;
}

__attribute__((weak)) bool nNetwork::ProtocolBroadcast::get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route) {
    DDON_STUB("nNetwork::ProtocolBroadcast::get")
    return {};
}

__attribute__((weak)) void nNetwork::ProtocolBroadcast::receive(s32 index, nNetwork::PacketReader& packet) {
    DDON_STUB("nNetwork::ProtocolBroadcast::receive")
    /* stub */
}

__attribute__((weak)) MtObject* nNetwork::ProtocolBroadcast::MyDTI::newInstance() const {
    DDON_STUB("nNetwork::ProtocolBroadcast::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nNetwork::ProtocolMinimum::getDTI() const {
    return nNetwork::ProtocolMinimum::DTI;
}

void nNetwork::ProtocolMinimum::remove(s32 index) {
    mBuffer[index].mLength = 0;
}

bool nNetwork::ProtocolMinimum::put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag) {
    if (data_size > 255u) {
        return false;
    } else {
        mBuffer[index].mFlag = static_cast<u8>(callback & 15u);
        mBuffer[index].mLength = static_cast<unsigned char>(data_size);
        ::memcpy(static_cast<void*>(&mBuffer[index].mBuffer[0]), data_ptr, data_size);
        return true;
    }
}

__attribute__((weak)) bool nNetwork::ProtocolMinimum::get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route) {
    DDON_STUB("nNetwork::ProtocolMinimum::get")
    return {};
}

__attribute__((weak)) void nNetwork::ProtocolMinimum::receive(s32 index, nNetwork::PacketReader& packet) {
    DDON_STUB("nNetwork::ProtocolMinimum::receive")
    /* stub */
}

void nNetwork::ProtocolMinimum::dbgGetSummary(s32 index, MtString& sum) {
}

__attribute__((weak)) MtObject* nNetwork::ProtocolMinimum::MyDTI::newInstance() const {
    DDON_STUB("nNetwork::ProtocolMinimum::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nNetwork::ProtocolStandard::getDTI() const {
    return nNetwork::ProtocolStandard::DTI;
}

void* nNetwork::ProtocolStandard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::ProtocolStandard::DTI)->memAlloc(sz, align, ::nNetwork::ProtocolStandard::DTI.mID);
}

nNetwork::ProtocolStandard::ProtocolStandard(MT_CTSTR name, bool system) : nNetwork::Protocol(name, system, false) {
    mRedundancy = 1;
}

nNetwork::ProtocolStandard::~ProtocolStandard() {
    for (s32 i = 0; i < 16; i++) {
        mQueue[i].clear();
        mBuffer[i].clear();
    }
}

void nNetwork::ProtocolStandard::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mRedundancy", &mRedundancy, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mQueue", static_cast<MtObject*>(&mQueue[0]), 32u, 16u);
}

MtUI* nNetwork::ProtocolStandard::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::ProtocolStandard::move() {
    for (s32 i = 0; i < 16; i++) {
        QHeader qh;
        u32 temp_size = 0;
        for (;;) {
            if (!mQueue[i].seek(0, qh, temp_size)) {
                recQueueDelay(i, 0);
                break;
            }
            if (qh.mFlag & FLAG_RELIABLE) {
                recQueueDelay(i, MtNetTime::getInstance()->getTotalTime() - qh.mPutTime);
                break;
            }
            if (qh.mSend == 0) {
                recQueueDelay(i, MtNetTime::getInstance()->getTotalTime() - qh.mPutTime);
                break;
            }
            mQueue[i].shift();
        }
    }
}

void nNetwork::ProtocolStandard::create(s32 index) {
    nNetwork::Session* j0;
    nNetwork::Session* t0 = mpSession;
    if (t0 == nullptr) {
        return;
    }
    if (mQueue[index].mpPool == nullptr) {
        mQueue[index].::nNetwork::BlockBuffer::init(t0->mpPool, 128u, &mQueue[index].mBlockList[0]);
        j0 = mpSession;
    } else {
        j0 = t0;
    }
    mBuffer[index].mpBlock = static_cast<u8*>(j0->mpPool->allocate());
    mBuffer[index].mFatal = false;
}

void nNetwork::ProtocolStandard::remove(s32 index) {
    mQueue[index].::nNetwork::BlockQueue::clear();
    mQueue[index].mHeadSequence = 1;
    mQueue[index].mTailSequence = 1;
    mQueue[index].mSendSequence = 0;
    mQueue[index].mRecvSequence = 0;
    mQueue[index].mAckTime = 0;
    mQueue[index].mCutoff = 0;
    mQueue[index].mSmoothedSpace = 512;
    mQueue[index].mSmoothedUnrel = 256;
    mQueue[index].mCutoffTime = 0;
    mQueue[index].mTotal[14] = 0;
    mQueue[index].mTotal[15] = 0;
    mQueue[index].mTotal[12] = 0;
    mQueue[index].mTotal[13] = 0;
    mQueue[index].mTotal[10] = 0;
    mQueue[index].mTotal[11] = 0;
    mQueue[index].mTotal[8] = 0;
    mQueue[index].mTotal[9] = 0;
    mQueue[index].mTotal[6] = 0;
    mQueue[index].mTotal[7] = 0;
    mQueue[index].mTotal[4] = 0;
    mQueue[index].mTotal[5] = 0;
    mQueue[index].mTotal[2] = 0;
    mQueue[index].mTotal[3] = 0;
    mQueue[index].mTotal[0] = 0;
    mQueue[index].mTotal[1] = 0;
    if (mBuffer[index].mpExtra != nullptr) {
        ::MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mBuffer[index].mpExtra));
        mBuffer[index].mpExtra = nullptr;
    }
    mBuffer[index].mLength = 0;
    mBuffer[index].mSequence = 0;
    mBuffer[index].mTag = 0;
    if (mBuffer[index].mpBlock == nullptr) {
        return;
    }
    mpSession->mpPool->free(static_cast<void*>(mBuffer[index].mpBlock));
    mBuffer[index].mpBlock = nullptr;
}

__attribute__((weak)) bool nNetwork::ProtocolStandard::put(const void* data_ptr, u32 data_size, s32 index, u32 param, u32 callback, s32 tag) {
    DDON_STUB("nNetwork::ProtocolStandard::put")
    return {};
}

__attribute__((weak)) bool nNetwork::ProtocolStandard::get(s32 index, nNetwork::PacketWriter& packet, u32 target, const nNetwork::Route* route) {
    DDON_STUB("nNetwork::ProtocolStandard::get")
    return {};
}

void nNetwork::ProtocolStandard::receive(s32 index, nNetwork::PacketReader& packet) {
    Queue& queue = mQueue[index];
    nNetwork::Decoder dec_g(packet.getGameStream());
    nNetwork::Decoder dec_v(packet.getVoiceStream());
    FHeader fh;
    fh.seq = dec_g.readU16();
    fh.ack = dec_g.readU16();
    fh.idle = dec_g.readU8();
    fh.unit = dec_g.readU8();
    u32 pos_last = queue.pos(queue.mTailSequence);
    u32 pos_send = queue.pos(queue.mSendSequence);
    u32 pos_ack = queue.pos(fh.ack);
    if (pos_ack < pos_last && !queue.empty()) {
        if (fh.idle != 0xff || pos_send <= pos_ack) {
            queue.mSendSequence = queue.mTailSequence;
        }
        do {
            QHeader qh;
            u32 temp_size = 0;
            queue.seek(0, qh, temp_size);
            queue.shift();
            if ((qh.mFlag & 0x10) && queue.mHeadSequence++ == fh.ack) {
                if (fh.idle != 0xff) {
                    s32 rtt = static_cast<u32>(MtNetTime::getInstance()->getTotalTime() - qh.mPutTime) - qh.m1stElapse - fh.idle * 16;
                    if (rtt > 0) {
                        recRtt(index, rtt);
                    }
                }
                break;
            }
            if (qh.mSend == 0) {
                break;
            }
        } while (!queue.empty());
    }
    for (; fh.unit != 0; fh.unit--) {
        UHeader uh;
        uh.flag = dec_g.readU8();
        uh.length = dec_g.readU8();
        nNetwork::Decoder* pdec = (uh.flag & 0x80) == 0 ? &dec_g : &dec_v;
        if ((uh.flag & 0x10) && queue.mAckTime == 0) {
            queue.mAckTime = 1;
        }
        if (static_cast<u16>(queue.mRecvSequence + 1) == fh.seq) {
            bool complete = false;
            if (uh.length == 0xff) {
                u32 temp;
                pdec->read(&temp, sizeof(temp));
                mBuffer[index].mTag = MtNetByteOrder::netToHost32(temp);
            }
            if (uh.length == 0xfe) {
                u32 temp;
                pdec->read(&temp, sizeof(temp));
                u32 total = MtNetByteOrder::netToHost32(temp);
                if (mBuffer[index].mLength == total && (mBuffer[index].mSequence == fh.seq || mBuffer[index].mSequence == 0)) {
                    complete = true;
                } else {
                    mBuffer[index].clear();
                }
            }
            if (uh.length <= 0xc0) {
                mBuffer[index].write(pdec, uh.length, (uh.flag & 0x10) ? 0 : fh.seq);
                if ((uh.flag & 0x40) == 0) {
                    complete = true;
                }
            }
            if (uh.flag & 0x10) {
                if (uh.flag & 0x20) {
                    queue.mAckTime = MtNetTime::getInstance()->getTotalTime();
                } else {
                    queue.mAckTime = 1;
                }
                queue.mRecvSequence++;
            }
            if (complete) {
                u32 callback = uh.flag & 0xf;
                if (mBuffer[index].mTag != 0) {
                    recTag(index, mBuffer[index].mTag);
                }
                process(callback, index, mBuffer[index].getBuffer(), mBuffer[index].getLength());
                mBuffer[index].clear();
            }
        } else {
            if (uh.length == 0xff) {
                pdec->seek(4);
            }
            if (uh.length == 0xfe) {
                pdec->seek(4);
            }
            if (uh.length <= 0xc0) {
                pdec->seek(uh.length);
            }
        }
        if (uh.flag & 0x10) {
            fh.seq++;
        }
    }
}

void nNetwork::ProtocolStandard::dbgGetSummary(s32 index, MtString& sum) {
}

MtObject* nNetwork::ProtocolStandard::MyDTI::newInstance() const {
    return new (16u) nNetwork::ProtocolStandard(nullptr, false);
}

const MtDTI& nNetwork::ProtocolStandard::Queue::getDTI() const {
    return nNetwork::ProtocolStandard::Queue::DTI;
}

void nNetwork::ProtocolStandard::Queue::createProperty(MtPropertyList& s) {
    this->::nNetwork::BlockQueue::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mHeadSequence", &mHeadSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTailSequence", &mTailSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSendSequence", &mSendSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRecvSequence", &mRecvSequence, 0u, 0u);
}

MtObject* nNetwork::ProtocolStandard::Queue::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::ProtocolStandard::Queue;
}

void nNetwork::ProtocolStandard::Buffer::write(nNetwork::Decoder* pdec, u32 data_size, u16 seq) {
    if (mFatal || mpBlock == nullptr) {
        return;
    }
    if (mSequence != 0 && mSequence != seq) {
        clear();
    }
    mSequence = seq;
    if (mpExtra == nullptr && mLength + data_size > 1024) {
        mpExtra = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(DATA_SIZE, 32u));
        if (mpExtra == nullptr) {
            mFatal = true;
            return;
        }
        if (mLength != 0) {
            memcpy(mpExtra, mpBlock, mLength);
        }
    }
    if (mpExtra != nullptr) {
        pdec->read(mpExtra + mLength, data_size);
        mLength += data_size;
    } else {
        pdec->read(mpBlock + mLength, data_size);
        mLength += data_size;
    }
}

inline nNetwork::Protocol::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Protocol::MyDTI nNetwork::Protocol::DTI("nNetwork::Protocol", &::MtObject::DTI, 24ul, 0u, 1u);

inline nNetwork::ProtocolStandard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::ProtocolStandard::MyDTI nNetwork::ProtocolStandard::DTI("nNetwork::ProtocolStandard", &::nNetwork::Protocol::DTI, 19488ul, 0u, 0u);

inline nNetwork::ProtocolStandard::Queue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::ProtocolStandard::Queue::MyDTI nNetwork::ProtocolStandard::Queue::DTI("nNetwork::ProtocolStandard::Queue", &::nNetwork::BlockQueue::DTI, 1184ul, 0u, 0u);

inline nNetwork::ProtocolMinimum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::ProtocolMinimum::MyDTI nNetwork::ProtocolMinimum::DTI("nNetwork::ProtocolMinimum", &::nNetwork::Protocol::DTI, 4136ul, 0u, 0u);

inline nNetwork::ProtocolBroadcast::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::ProtocolBroadcast::MyDTI nNetwork::ProtocolBroadcast::DTI("nNetwork::ProtocolBroadcast", &::nNetwork::Protocol::DTI, 4768ul, 0u, 0u);

inline nNetwork::Protocol::Protocol(MT_CTSTR name, bool system, bool broadcast) : mpSession(nullptr) {
    // unproven
    mSystem = system;
    mBroadcast = broadcast;
}

inline void nNetwork::Protocol::process(u32 callback, s32 index, const void* data_ptr, u32 data_size) {
    if (!mpSession->callback(callback, index, data_ptr, data_size)) {
        nNetwork::Route& route = mpSession->getRoute(index);
        MtNetError err;
        err.mNo = MtNetError::P2P_NO_ENOUGH_MEMORY;
        err.mCause = MtNetError::ECAUSE_NONE;
        err.mNative = MtNetError::GENERAL;
        route.setFatal(err);
    }
}

inline void nNetwork::Protocol::recQueueDelay(s32 route_index, u32 delay) {
    mpSession->mpDatabase->mRouteList[route_index].recQueueDelay(delay);
}

inline void nNetwork::Protocol::recRtt(s32 route_index, u32 rtt) {
    mpSession->getRoute(route_index).recRtt(rtt);
}

inline void nNetwork::Protocol::recTag(s32 route_index, u32 tag) {
    mpSession->mpDatabase->setTag(mpSession->getRoute(route_index).getMemberIndex(), tag);
}

inline void nNetwork::ProtocolBroadcast::clear() {
    if (mpSendBuffer != nullptr) {
        getAllocator()->memFree(mpSendBuffer);
        mpSendBuffer = nullptr;
    }
    if (mpRecvBuffer != nullptr) {
        getAllocator()->memFree(mpRecvBuffer);
        mpRecvBuffer = nullptr;
    }
    if (mState != STATE_NONE) {
        mSendStart = 0;
        mRecvSize = 0;
        mSrcKey = 0;
        mState = STATE_NONE;
        mProgress = 0;
        mIndex = 0;
        mParam = 0;
        mSendPos = 0;
        mSendSize = 0;
        memset(mRecvPos, 0, sizeof(mRecvPos));
        memset(mRecvAck, 0, sizeof(mRecvAck));
    }
    mLastSec = 0;
    mUnrelSize = 0;
    mSendSequence = 0;
    memset(mRecvSequence, 0, sizeof(mRecvSequence));
}

inline void nNetwork::ProtocolStandard::Buffer::clear() {
    if (mpExtra != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(mpExtra);
        mpExtra = nullptr;
    }
    mLength = 0;
    mSequence = 0;
    mTag = 0;
}

inline void nNetwork::ProtocolStandard::Queue::clear() {
    nNetwork::BlockQueue::clear();
    mHeadSequence = 1;
    mTailSequence = 1;
    mSendSequence = 0;
    mRecvSequence = 0;
    mAckTime = 0;
    mCutoff = 0;
    mSmoothedSpace = 512;
    mSmoothedUnrel = 256;
    for (u32 i = 0; i < 16; i++) {
        mTotal[i] = 0;
    }
    mCutoffTime = 0;
}

