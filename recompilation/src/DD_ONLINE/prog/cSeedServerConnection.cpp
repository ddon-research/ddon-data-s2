// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "cSeedServerConnection.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetCore.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtThread.h"
#include "../../Middleware/Camellia/cCamellia.h"
#include "cPacket.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static u8 iv[16] = {
    36,
    99,
    98,
    77,
    54,
    87,
    80,
    41,
    97,
    88,
    61,
    37,
    74,
    94,
    122,
    65,
};

const MtDTI& cSeedServerConnection::getDTI() const {
    return cSeedServerConnection::DTI;
}

cSeedServerConnection::~cSeedServerConnection() {
    DDON_STUB("cSeedServerConnection::~cSeedServerConnection")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::initialize() {
    DDON_STUB("cSeedServerConnection::initialize")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::connect(MT_CTSTR peerAddr, u16 port) {
    DDON_STUB("cSeedServerConnection::connect")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::disconnect(cSeedServerConnection::eConnStatus aNextStatus) {
    DDON_STUB("cSeedServerConnection::disconnect")
    /* stub */
}

void cSeedServerConnection::move() {
    // Approximate from the ELF
    switch (static_cast<unsigned int>(getStatus() - 1)) {
        case 0:
        {
            moveResolving();
            break;
        }
        case 1:
        {
            moveConnecting();
            break;
        }
        case 2:
        {
            moveHandShaking();
            break;
        }
        case 3:
        {
            moveConnected();
            break;
        }
        case 4:
        {
            moveDisconnecting();
            break;
        }
        case 5:
        {
            moveDisconnected();
            break;
        }
        case 6:
        {
            moveError();
            break;
        }
        default:
        {
            moveNone();
            break;
        }
    }
}

__attribute__((weak)) void cSeedServerConnection::moveNone() {
}

__attribute__((weak)) void cSeedServerConnection::moveResolving() {
}

__attribute__((weak)) void cSeedServerConnection::moveConnecting() {
    DDON_STUB("cSeedServerConnection::moveConnecting")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::moveHandShaking() {
    onHandshakeDone(true);
    
    sceAtomicExchange32(reinterpret_cast<s32*>(&mConnStatus), CONN_CONNECTED);
}

__attribute__((weak)) void cSeedServerConnection::moveConnected() {
    DDON_STUB("cSeedServerConnection::moveConnected")
    /* stub */
}

cSeedServerStream* cSeedServerConnection::moveConnected_decrypt(u32 aReadSize) {
    return mpReadStream;
}

__attribute__((weak)) void cSeedServerConnection::moveDisconnecting() {
}

void cSeedServerConnection::moveDisconnected() {
    if (mpReadStream->getLength() > 4096u) {
        garbageReadStream(false);
    }
}

void cSeedServerConnection::moveError() {
    mSendBlockStartTime = 0;
    if (mpReadStream->getLength() > 4096u) {
        garbageReadStream(false);
    }
}

__attribute__((weak)) s32 cSeedServerConnection::analyzePacket(s32 totalRead) {
    DDON_STUB("cSeedServerConnection::analyzePacket")
    return {};
}

BOOL cSeedServerConnection::callOnPacketFunc(u32 index, CPacket* pPacket) {
    return 0;
}

u32 cSeedServerConnection::getOnPacketFuncNum() {
    return 0;
}

__attribute__((weak)) void cSeedServerConnection::sendBuffer() {
    DDON_STUB("cSeedServerConnection::sendBuffer")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::onResolved(bool result, MtNetIpAddress& ipAddress) {
    DDON_STUB("cSeedServerConnection::onResolved")
    /* stub */
}

__attribute__((weak)) void cSeedServerConnection::onConnected(bool result) {
}

__attribute__((weak)) void cSeedServerConnection::onHandshakeDone(bool result) {
}

__attribute__((weak)) void cSeedServerConnection::Send(char* pBuf, DWORD dwSize) {
    DDON_STUB("cSeedServerConnection::Send")
    /* stub */
}

__attribute__((weak)) bool cSeedServerConnection::garbageReadStream(bool isHalf) {
    DDON_STUB("cSeedServerConnection::garbageReadStream")
    return {};
}

__attribute__((weak)) u32 cSeedServerConnection::cryptCamellia(u8* dst, u8* src, u32 size, char* pKey) {
    DDON_STUB("cSeedServerConnection::cryptCamellia")
    return {};
}

bool cSeedServerConnection::isNoCipher(u16 command) {
    return false;
}

u32 cSeedServerConnection::getHandShakeSendCommandNo() {
    return 0;
}

u32 cSeedServerConnection::getHandShakeRecvCommandNo() {
    return 0;
}

u32 cSeedServerConnection::getLogoutRecvCommandNo() {
    return 0;
}

bool cSeedServerConnection::isCarryOver(u32 command) {
    return false;
}

inline cSeedServerConnection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedServerConnection::MyDTI cSeedServerConnection::DTI("cSeedServerConnection", &::MtObject::DTI, 280ul, 0u, 1u);

MtObject* cSeedServerConnection::MyDTI::newInstance() const {
    return nullptr;
}

void cSeedServerConnection::cCalcBps::init() {
    // Approximate from the ELF
    mTotalByte[9] = 0;
    mTotalByte[7] = 0;
    mTotalByte[8] = 0;
    mTotalByte[5] = 0;
    mTotalByte[6] = 0;
    mTotalByte[3] = 0;
    mTotalByte[4] = 0;
    mTotalByte[1] = 0;
    mTotalByte[2] = 0;
    mCurrentIndex = 0;
    mTotalByte[0] = 0;
    mTime = -1.0f;
}

void cSeedServerConnection::cCalcBps::update(s32 byte, s32 sec) {
    // Approximate from the ELF
    mTime = mTime - sMain::getInstance()->mDeltaTime;
    if (0.0f > mTime) {
        mTime = sMain::getInstance()->mFps * static_cast<float>(sec);
        s32 t0 = mCurrentIndex;
        mCurrentIndex = static_cast<s32>((t0 <= 8) ? static_cast<unsigned int>(t0 + 1) : 0u);
        mTotalByte[static_cast<int>((t0 <= 8) ? static_cast<unsigned int>(t0 + 1) : 0u)] = 0;
        mTotalByte[mCurrentIndex] = byte + mTotalByte[mCurrentIndex];
    } else {
        mTotalByte[mCurrentIndex] = byte + mTotalByte[mCurrentIndex];
    }
}

s32 cSeedServerConnection::cCalcBps::getBps(s32 value) {
    // Approximate from the ELF
    return static_cast<s32>(static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(value * (((((((((mTotalByte[1] + mTotalByte[0]) + mTotalByte[2]) + mTotalByte[3]) + mTotalByte[4]) + mTotalByte[5]) + mTotalByte[6]) + mTotalByte[7]) + mTotalByte[8]) + mTotalByte[9])) * 1717986919) >> 63) + ((static_cast<long>(value * (((((((((mTotalByte[1] + mTotalByte[0]) + mTotalByte[2]) + mTotalByte[3]) + mTotalByte[4]) + mTotalByte[5]) + mTotalByte[6]) + mTotalByte[7]) + mTotalByte[8]) + mTotalByte[9])) * 1717986919) >> 34)));
}

s32 cSeedServerConnection::cCalcBps::getNowSize() {
    return mTotalByte[mCurrentIndex];
}

const MtDTI& cSeedServerStream::getDTI() const {
    return cSeedServerStream::DTI;
}

inline cSeedServerStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedServerStream::MyDTI cSeedServerStream::DTI("cSeedServerStream", &::MtMemoryStream::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cSeedServerStream::MyDTI::newInstance() const {
    DDON_STUB("cSeedServerStream::MyDTI::newInstance")
    return nullptr;
}

