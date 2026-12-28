// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "cSeedServerConnection.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetCore.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtNetResolver.h"
#include "../../MT/MtNetSocket.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtThread.h"
#include "../../Middleware/Camellia/cCamellia.h"
#include "cPacket.h"
#include "../../generated/shared/nGUIExt.constants.h"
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

MtObject* cSeedServerStream::MyDTI::newInstance() const {
    return new (16u) cSeedServerStream(4096u, MODE_WRITE | MODE_EXPAND, nullptr);
}

MtObject* cSeedServerConnection::MyDTI::newInstance() const {
    return nullptr;
}

cSeedServerConnection::cSeedServerConnection() : mIsExit(false), mIsReadStreamHalf(false), mReadStreamHalfTimer(0.0f), mpSocket(nullptr), mpReadStream(nullptr), mPendingStream(32768u, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr), mpResolver(nullptr), mPeerAddress(), mConnStatus(CONN_NONE), mSendBlockStartTime(0u) {
    setEnableCipherPrivate(false);
    initialize();
    MT_CHAR InitKey[49] = {};
    setCommonKey(InitKey);
}

cSeedServerConnection::~cSeedServerConnection() {
    if (mpReadStream != nullptr) {
        delete mpReadStream;
        mpReadStream = nullptr;
    }
    if (mpSocket != nullptr) {
        delete mpSocket;
        mpSocket = nullptr;
    }
    if (mpResolver != nullptr) {
        delete mpResolver;
        mpResolver = nullptr;
    }
}

void cSeedServerConnection::initialize() {
    if (mpSocket != nullptr) {
        delete mpSocket;
        mpSocket = nullptr;
    }
    mpSocket = MtNetCore::getInstance()->newSocket(MtNetCore::SOCKET_LIB_PS4_PSN, MtNetSocket::TYPE_TCP, MtNetSocket::OPTION_TCP_NO_DELAY);
    if (mpReadStream != nullptr) {
        delete mpReadStream;
        mpReadStream = nullptr;
    }
    mpReadStream = new (16u) cSeedServerStream(4096, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr);
    mpReadStream->seekp(0);
    mPendingStream.seekp(0);
    if (mpResolver != nullptr) {
        delete mpResolver;
        mpResolver = nullptr;
    }
    memset(&mPeerAddress, 0, sizeof(mPeerAddress));
    setStatus(CONN_NONE);
    clearCommonKey();
}

void cSeedServerConnection::connect(MT_CTSTR peerAddr, u16 port) {
    setStatus(static_cast<cSeedServerConnection::eConnStatus>(1));
    mpResolver = new (16u) seedResolverThread(this, peerAddr);
    mpResolver->resume();
    mPeerAddress.mPort.mData = port;
}

void cSeedServerConnection::disconnect(cSeedServerConnection::eConnStatus aNextStatus) {
    MtAutoCriticalSection scopedLock(&mCS);
    if (mpSocket != nullptr) {
        delete mpSocket;
        mpSocket = nullptr;
    }
    setStatus(aNextStatus);
}

__attribute__((weak)) void cSeedServerConnection::onResolved(bool result, MtNetIpAddress& ipAddress) {
    MtAutoCriticalSection scopedLock(&mCS);
    mPeerAddress.mIpAddress = ipAddress;
    if (result) {
        s32 ans = mpSocket->startConnect(&mPeerAddress);
        if (ans >= 0) {
            setStatus(CONN_CONNECTING);
            return;
        }
        onHandshakeDone(false);
        onConnected(false);
        if (mpSocket->isFatal()) {
            MtNetError err;
            mpSocket->getFatal(&err);
        }
    }
    disconnect(CONN_ERROR);
}

void cSeedServerConnection::move() {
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

void cSeedServerConnection::moveNone() {
}

void cSeedServerConnection::moveResolving() {
}

void cSeedServerConnection::moveConnecting() {
    s32 result = mpSocket->pollConnect();
    if (result == 0) {
        return;
    }
    if (result > 0) {
        onConnected(true);
        setStatus(CONN_HANDSHAKING);
    } else {
        onHandshakeDone(false);
        onConnected(false);
        if (mpSocket->isFatal()) {
            MtNetError err;
            mpSocket->getFatal(&err);
        }
        disconnect(CONN_ERROR);
    }
}

void cSeedServerConnection::moveHandShaking() {
    onHandshakeDone(true);
    
    sceAtomicExchange32(reinterpret_cast<s32*>(&mConnStatus), CONN_CONNECTED);
}

__attribute__((weak)) s32 cSeedServerConnection::analyzePacket(s32 totalRead) {
    DDON_STUB("cSeedServerConnection::analyzePacket")
    return {};
}

void cSeedServerConnection::sendBuffer() {
    // Approximate from the ELF
    if ((&mPendingStream)->getPosition() != 0) {
        MtNetSocket* t1 = mpSocket;
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 0);
        unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t2) + 192);
        void* t4 = (&mPendingStream)->getBuffer();
        u32 t6 = (&mPendingStream)->getPosition();
        s32 bytesWritten = t1->send(&mPeerAddress, t4, static_cast<s32>(t6));
        if (bytesWritten > -1) {
            sMain* t9 = sMain::getInstance();
            f32 t10 = mSendBps.mTime;
            f32 t11 = t9->mDeltaTime;
            mSendBps.mTime = t10 - t11;
            if (0.0f > mSendBps.mTime) {
                f32 t12 = t9->getFps();
                mSendBps.mTime = t12;
                s32 t13 = mSendBps.mCurrentIndex;
                mSendBps.mCurrentIndex = static_cast<s32>((t13 <= 8) ? static_cast<unsigned int>(t13 + 1) : 0u);
                mSendBps.mTotalByte[static_cast<int>((t13 <= 8) ? static_cast<unsigned int>(t13 + 1) : 0u)] = 0;
                s32 t14 = mSendBps.mCurrentIndex;
                int t15 = mSendBps.mTotalByte[t14];
                mSendBps.mTotalByte[t14] = t15 + bytesWritten;
                s32 position = (&mPendingStream)->getPosition();
                if (bytesWritten != 0) {
                    mSendBlockStartTime = 0;
                    if (bytesWritten < position) {
                        u8* pBuffer = static_cast<u8*>((&mPendingStream)->getBuffer());
                        memmove(static_cast<void*>(pBuffer), static_cast<const void*>(&pBuffer[bytesWritten]), position - bytesWritten);
                        (&mPendingStream)->seek(-bytesWritten, MtStream::ORG_CURRENT);
                    } else {
                        (&mPendingStream)->seek(0, MtStream::ORG_BEGIN);
                    }
                } else {
                    MtNetTime::Total t25 = mSendBlockStartTime;
                    MtNetTime::Total t26 = MtNetTime::mInstance.getTotalTime();
                    if (t25 != 0) {
                        MtNetTime::Total t28 = mSendBlockStartTime;
                        if ((t28 + 20000ul) < t26) {
                            mSendBlockStartTime = 0;
                            unsigned long t29 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t31 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 176);
                            onSocketError(-2147418112);
                            disconnect(CONN_ERROR);
                        }
                    } else {
                        mSendBlockStartTime = t26;
                    }
                }
            } else {
                s32 t14 = mSendBps.mCurrentIndex;
                int t15 = mSendBps.mTotalByte[t14];
                mSendBps.mTotalByte[t14] = t15 + bytesWritten;
                s32 position = (&mPendingStream)->getPosition();
                if (bytesWritten != 0) {
                    mSendBlockStartTime = 0;
                    if (bytesWritten < position) {
                        u8* pBuffer = static_cast<u8*>((&mPendingStream)->getBuffer());
                        memmove(static_cast<void*>(pBuffer), static_cast<const void*>(&pBuffer[bytesWritten]), position - bytesWritten);
                        (&mPendingStream)->seek(-bytesWritten, MtStream::ORG_CURRENT);
                    } else {
                        (&mPendingStream)->seek(0, MtStream::ORG_BEGIN);
                    }
                } else {
                    MtNetTime::Total t25 = mSendBlockStartTime;
                    MtNetTime::Total t26 = MtNetTime::mInstance.getTotalTime();
                    if (t25 != 0) {
                        MtNetTime::Total t28 = mSendBlockStartTime;
                        if ((t28 + 20000ul) < t26) {
                            mSendBlockStartTime = 0;
                            unsigned long t29 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t31 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 176);
                            onSocketError(-2147418112);
                            disconnect(CONN_ERROR);
                        }
                    } else {
                        mSendBlockStartTime = t26;
                    }
                }
            }
        } else {
            unsigned long t24 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t31 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 176);
            onSocketError(bytesWritten);
            disconnect(CONN_ERROR);
        }
    } else {
        sMain* t19 = sMain::getInstance();
        f32 t20 = mSendBps.mTime;
        f32 t21 = t19->mDeltaTime;
        mSendBps.mTime = t20 - t21;
        if (0.0f > mSendBps.mTime) {
            f32 t22 = t19->getFps();
            mSendBps.mTime = t22;
            s32 t23 = mSendBps.mCurrentIndex;
            mSendBps.mCurrentIndex = static_cast<s32>((t23 <= 8) ? static_cast<unsigned int>(t23 + 1) : 0u);
            mSendBps.mTotalByte[static_cast<int>((t23 <= 8) ? static_cast<unsigned int>(t23 + 1) : 0u)] = 0;
        }
    }
}

void cSeedServerConnection::cCalcBps::update(s32 byte, s32 sec) {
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

__attribute__((weak)) void cSeedServerConnection::moveConnected() {
    DDON_STUB("cSeedServerConnection::moveConnected")
    /* stub */
}

cSeedServerStream* cSeedServerConnection::moveConnected_decrypt(u32 aReadSize) {
    return mpReadStream;
}

void cSeedServerConnection::moveDisconnecting() {
}

void cSeedServerConnection::moveDisconnected() {
    if (mpReadStream->getLength() > 4096u) {
        garbageReadStream(false);
    }
}

bool cSeedServerConnection::garbageReadStream(bool isHalf) {
    u32 size = isHalf ? mpReadStream->getLength() / 2 : 4096;
    if (mpReadStream->getPosition() > size) {
        return false;
    }
    cSeedServerStream* pNewStream = new (16u) cSeedServerStream(size, 6, nullptr);
    if (pNewStream == nullptr) {
        return false;
    }
    if (mpReadStream->getPosition() != 0) {
        pNewStream->write(mpReadStream->getBuffer(), mpReadStream->getPosition());
    }
    if (mpReadStream != nullptr) {
        delete mpReadStream;
        mpReadStream = nullptr;
    }
    mpReadStream = pNewStream;
    return true;
}

void cSeedServerConnection::moveError() {
    mSendBlockStartTime = 0;
    if (mpReadStream->getLength() > 4096u) {
        garbageReadStream(false);
    }
}

__attribute__((weak)) void cSeedServerConnection::Send(char* pBuf, DWORD dwSize) {
    DDON_STUB("cSeedServerConnection::Send")
    /* stub */
}

__attribute__((weak)) u32 cSeedServerConnection::cryptCamellia(u8* dst, u8* src, u32 size, char* pKey) {
    DDON_STUB("cSeedServerConnection::cryptCamellia")
    return {};
}

void cSeedServerConnection::onConnected(bool result) {
}

void cSeedServerConnection::onHandshakeDone(bool result) {
}

const MtDTI& cSeedServerConnection::getDTI() const {
    return cSeedServerConnection::DTI;
}

BOOL cSeedServerConnection::callOnPacketFunc(u32 index, CPacket* pPacket) {
    return 0;
}

u32 cSeedServerConnection::getOnPacketFuncNum() {
    return 0;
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

void seedResolverThread::execute(void* pcontext) {
    MtNetResolver resolver(&mHostname[0]);
    if (resolver.check() > 0) {
        resolver.get(0, &mIpAddress);
        mResult = true;
        mpConnection->onResolved(true, mIpAddress);
    } else {
        mResult = false;
        mpConnection->onResolved(false, mIpAddress);
    }
}

void cSeedServerConnection::cCalcBps::init() {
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

s32 cSeedServerConnection::cCalcBps::getBps(s32 value) {
    return (value * (((((((((mTotalByte[1] + mTotalByte[0]) + mTotalByte[2]) + mTotalByte[3]) + mTotalByte[4]) + mTotalByte[5]) + mTotalByte[6]) + mTotalByte[7]) + mTotalByte[8]) + mTotalByte[9])) / 10;
}

s32 cSeedServerConnection::cCalcBps::getNowSize() {
    return mTotalByte[mCurrentIndex];
}

const MtDTI& cSeedServerStream::getDTI() const {
    return cSeedServerStream::DTI;
}

inline cSeedServerStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedServerStream::MyDTI cSeedServerStream::DTI("cSeedServerStream", &::MtMemoryStream::DTI, 40ul, 0u, 0u);

inline cSeedServerConnection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedServerConnection::MyDTI cSeedServerConnection::DTI("cSeedServerConnection", &::MtObject::DTI, 280ul, 0u, 1u);

