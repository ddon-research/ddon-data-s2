// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cWebsocketClient.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetResolver.h"
#include "../MT/MtNetSocket.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const char hostField[7] = {
    72,
    111,
    115,
    116,
    58,
    32,
    0,
};

static const char upgradeField[10] = {
    85,
    112,
    103,
    114,
    97,
    100,
    101,
    58,
    32,
    0,
};

static const char websocket[10] = {
    119,
    101,
    98,
    115,
    111,
    99,
    107,
    101,
    116,
    0,
};

static const char connectionField[13] = {
    67,
    111,
    110,
    110,
    101,
    99,
    116,
    105,
    111,
    110,
    58,
    32,
    0,
};

static const char upgrade2[8] = {
    85,
    112,
    103,
    114,
    97,
    100,
    101,
    0,
};

static const char keyField[20] = {
    83,
    101,
    99,
    45,
    87,
    101,
    98,
    83,
    111,
    99,
    107,
    101,
    116,
    45,
    75,
    101,
    121,
    58,
    32,
    0,
};

static const char protocolField[25] = {
    83,
    101,
    99,
    45,
    87,
    101,
    98,
    83,
    111,
    99,
    107,
    101,
    116,
    45,
    80,
    114,
    111,
    116,
    111,
    99,
    111,
    108,
    58,
    32,
    0,
};

static const char versionField[24] = {
    83,
    101,
    99,
    45,
    87,
    101,
    98,
    83,
    111,
    99,
    107,
    101,
    116,
    45,
    86,
    101,
    114,
    115,
    105,
    111,
    110,
    58,
    32,
    0,
};

static const char version[3] = {
    49,
    51,
    0,
};

const MtDTI& cWebsocketClient::getDTI() const {
    return cWebsocketClient::DTI;
}

void* cWebsocketClient::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cWebsocketClient::DTI)->memAlloc(sz, align, cWebsocketClient::DTI.mID);
}

cWebsocketClient::cWebsocketClient() : mStream(4096u, MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, nullptr) {
    mSocketLib = 8;
    mWsState = WS_STATE_NONE;
    mStateSub = 0;
    mpSocket = nullptr;
    mpResolver = nullptr;
    mpListenerArray.clear(true);
    memset(mNormalRecvBuff, 0, sizeof(mNormalRecvBuff));
    mNormalRecvSize = 0;
}

__attribute__((noinline)) cWebsocketClient::~cWebsocketClient() {
    DDON_STUB("cWebsocketClient::~cWebsocketClient")
    /* stub */
}

bool cWebsocketClient::addListener(cWebsocketClient::cListener* pListener) {
    u32 v0_0 = mpListenerArray.mLength;
    u32 v2_0;
    if (v0_0 == 0) {
        v2_0 = 0;
    } else {
        MtObject* * v0_1 = mpListenerArray.mpArray;
        for (u32 i = 0;;) {
            if (v0_1[i] == nullptr) {
                if (pListener == v0_1[i]) {
                    return false;
                } else {
                    if ((i + 1u) < v0_0) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            } else {
                return false;
            }
        }
        v2_0 = v0_0;
    }
    u32 t0 = mpListenerArray.mBufsiz;
    if (v2_0 < t0) {
        mpListenerArray.mLength = v2_0 + 1u;
        mpListenerArray.mpArray[v2_0] = static_cast<MtObject*>(pListener);
    } else {
        void* t1 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t0 + 32u) * 8, 16u);
        memset(t1, 0, static_cast<size_t>(t0 + 32u) * 8);
        memcpy(t1, static_cast<const void*>(mpListenerArray.mpArray), static_cast<size_t>(mpListenerArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mpListenerArray.mpArray));
        mpListenerArray.mpArray = static_cast<MtObject* *>(t1);
        mpListenerArray.mBufsiz = t0 + 32u;
        u32 t2 = mpListenerArray.mLength;
        mpListenerArray.mLength = t2 + 1u;
        mpListenerArray.mpArray[t2] = static_cast<MtObject*>(pListener);
    }
    return true;
}

void cWebsocketClient::removeListener(cWebsocketClient::cListener* pListener) {
    // Approximate from the ELF
    if (mpListenerArray.mLength != 0) {
        u32 v0_0 = mpListenerArray.mLength;
        unsigned int i0_8 = 0;
        unsigned int i1_2;
        u32 v4_0;
        unsigned int v5_1;
        u32 v5_2;
        unsigned int v5_3;
        u32 v7_0;
        for (;;) {
            MtObject* * v1_0 = mpListenerArray.mpArray;
            MtObject* v1_3 = v1_0[i0_8];
            if ((pListener != v1_3) && (v1_3 == nullptr)) {
                v7_0 = v0_0;
            } else {
                if (v0_0 == 0) {
                    v7_0 = v0_0;
                } else {
                    i1_2 = 0;
                    for (;;) {
                        if (v1_3 == v1_0[i1_2]) {
                            if (!mpListenerArray.mAutoDelete) {
                                v4_0 = v0_0;
                            } else {
                                if (v1_3 == nullptr) {
                                    v4_0 = v0_0;
                                } else {
                                    delete v1_3;
                                    v4_0 = mpListenerArray.mLength;
                                }
                            }
                            if ((i1_2 + 1u) < v4_0) {
                                v5_1 = i1_2 + 1u;
                                v5_2 = v4_0;
                                v5_3 = i1_2;
                                for (;;) {
                                    mpListenerArray.mpArray[v5_3] = mpListenerArray.mpArray[v5_1];
                                    if (v5_2 != (v5_1 + 1u)) {
                                        v5_3 = v5_1;
                                        v5_1 = v5_1 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            mpListenerArray.mLength = v4_0 - 1u;
                            v7_0 = v4_0 - 1u;
                            break;
                        } else {
                            if ((i1_2 + 1u) < v0_0) {
                                i1_2 = i1_2 + 1u;
                            } else {
                                v7_0 = v0_0;
                                break;
                            }
                        }
                    }
                }
            }
            if ((i0_8 + 1u) < v7_0) {
                v0_0 = v7_0;
                i0_8 += 1u;
            } else {
                break;
            }
        }
    }
}

void cWebsocketClient::close() {
    mWsState = WS_STATE_CLOSING;
}

__attribute__((weak)) bool cWebsocketClient::openHandshake(MT_CTSTR pUrl, MT_CTSTR key) {
    DDON_STUB("cWebsocketClient::openHandshake")
    return {};
}

__attribute__((weak)) void cWebsocketClient::freeHandshake() {
    DDON_STUB("cWebsocketClient::freeHandshake")
    /* stub */
}

__attribute__((weak)) bool cWebsocketClient::send(char* pBuffer, size_t length, cWebsocketClient::wsFrameType frameType) {
    DDON_STUB("cWebsocketClient::send")
    return {};
}

__attribute__((weak)) void cWebsocketClient::move() {
    DDON_STUB("cWebsocketClient::move")
    /* stub */
}

cWebsocketClient::wsFrameType cWebsocketClient::wsParseInputFrame(char* inputFrame, size_t inputLength, char* * dataPtr, size_t* dataLength) {
    if (inputLength < 2) {
        return WS_INCOMPLETE_FRAME;
    }
    const auto t0 = [](const char* t1, size_t t2, char* t3) -> s64 {
        size_t t4 = static_cast<u8>(t1[1]);
        *t3 = 0;
        if ((t4 == 0x7E && t2 < 4) || (t4 == 0x7F && t2 < 10)) {
            return -1;
        }
        if (t4 == 0x7F && (t1[3] & 0x80) != 0) {
            return -2;
        }
        if (t4 == 0x7E) {
            *t3 = 2;
            return MtNetByteOrder::netToHost16(*reinterpret_cast<const u16*>(&t1[2]));
        }
        if (t4 == 0x7F) {
            u64 t5 = *reinterpret_cast<const u64*>(&t1[2]);
            if ((t5 >> 32) != 0) {
                return -2;
            }
            *t3 = 8;
            return MtNetByteOrder::netToHost64(t5);
        }
        return t4;
    };
    wsFrameType frameType = WS_ERROR_FRAME;
    char payloadFieldExtraBytes;
    s64 ret64 = t0(inputFrame, inputLength, &payloadFieldExtraBytes);
    if (ret64 < 0) {
        if (ret64 == -1) {
            frameType = WS_INCOMPLETE_FRAME;
        }
        return frameType;
    }
    size_t payloadLength = ret64;
    if (inputLength - 2 - payloadFieldExtraBytes < payloadLength) {
        return WS_INCOMPLETE_FRAME;
    }
    *dataPtr = &inputFrame[2 + payloadFieldExtraBytes];
    *dataLength = payloadLength;
    if ((static_cast<u8>(inputFrame[0]) & 0xF0) != 0x80) {
        return WS_EMPTY_FRAME;
    }
    if ((inputFrame[1] & 0x80) != 0) {
        return WS_EMPTY_FRAME;
    }
    char opcode = inputFrame[0] & 0x0F;
    if (opcode == WS_TEXT_FRAME || opcode == WS_BINARY_FRAME || opcode == WS_CLOSING_FRAME || opcode == WS_PING_FRAME || opcode == WS_PONG_FRAME) {
        return static_cast<wsFrameType>(opcode);
    }
    return WS_EMPTY_FRAME;
}

bool cWebsocketClient::parseUrl(MT_CTSTR pUrl) {
    u16 port = 8088;
    if (strncmp(pUrl, "ws://", 5) != 0) {
        return false;
    }
    if (strchr(pUrl + 7, ':') != nullptr) {
        sscanf(pUrl, "ws://%[^:]:%hd/%s", mHostName, &port, mPath);
    } else {
        sscanf(pUrl, "ws://%s", mHostName);
    }
    mServerAddr.mPort.mData = port;
    mpSocket = MtNetCore::getInstance()->newSocket(mSocketLib, MtNetSocket::TYPE_TCP, 0);
    if (mpSocket == nullptr) {
        return false;
    }
    mpResolver = new (16u) MtNetResolver(mHostName);
    if (mpResolver == nullptr) {
        if (mpSocket != nullptr) {
            delete mpSocket;
            mpSocket = nullptr;
        }
        return false;
    }
    return true;
}

s32 cWebsocketClient::parseResponseHeader(MT_CTSTR pBuffer, cWebsocketClient::Handshake* pHeader) {
    MT_CTSTR pTop = strstr(pBuffer, "\r\n\r\n");
    if (pTop == nullptr) {
        return -1;
    }
    s32 size = pTop + 4 - pBuffer;
    MT_STR pEnd = const_cast<MT_STR>(strstr(pBuffer, "\r\n"));
    if (pEnd == nullptr) {
        return -1;
    }
    *pEnd = '\0';
    if (sscanf(pBuffer, "HTTP/1.1 %d Switching Protocols", &pHeader->mStatusCode) != 1) {
        return -1;
    }
    MT_CTSTR pParse = pEnd + 2;
    pParse = strstr(pParse, "Sec-WebSocket-Accept: ");
    if (pParse != nullptr) {
        pEnd = const_cast<MT_STR>(strstr(pParse, "\r\n"));
        if (pEnd == nullptr) {
            return -1;
        }
        *pEnd = '\0';
        if (sscanf(pParse, "Sec-WebSocket-Accept: %s", pHeader->mSecWebSocketAccept) != 1) {
            return -1;
        }
    }
    return size;
}

void cWebsocketClient::connect() {
    s32 ret;
    switch (mStateSub) {
    case 0:
        ret = mpResolver->check();
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            mpResolver->get(0, &mServerAddr.mIpAddress);
        }
        if (mpResolver != nullptr) {
            delete mpResolver;
            mpResolver = nullptr;
        }
        if (ret < 0) {
            changeState(WS_STATE_FATAL);
            error(ret);
            break;
        }
        mpSocket->startConnect(&mServerAddr);
        mStateSub = 1;
        break;
    case 1:
        ret = mpSocket->pollConnect();
        if (ret == 0) {
            break;
        }
        if (ret < 0) {
            changeState(WS_STATE_FATAL);
            error(ret);
            break;
        }
        changeState(WS_STATE_HANDSHAKE);
        mStateSub = 0;
        break;
    }
}

void cWebsocketClient::handshake() {
    s32 ret = mpSocket->send(&mServerAddr, mHeader.ptr(), mHeader.length());
    if (ret < 0) {
        changeState(WS_STATE_FATAL);
        error(ret);
        return;
    }
    if (ret >= static_cast<s32>(mHeader.length())) {
        changeState(WS_STATE_HANDSHAKE_WAIT);
        mTimeOut = 0.0f;
        memset(mNormalRecvBuff, 0, sizeof(mNormalRecvBuff));
        mNormalRecvSize = 0;
    } else {
        changeState(WS_STATE_FATAL);
        error(MtNetError::SOCKET_GENERAL);
    }
}

void cWebsocketClient::message(MT_CTSTR message) {
    for (u32 i = 0; i < mpListenerArray.size(); i++) {
        cListener* listener = static_cast<cListener*>(mpListenerArray[i]);
        if (listener != nullptr) {
            listener->onMessage(message);
        }
    }
}

inline cWebsocketClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWebsocketClient::MyDTI cWebsocketClient::DTI("cWebsocketClient", &::MtObject::DTI, 16856ul, 0u, 0u);

MtObject* cWebsocketClient::MyDTI::newInstance() const {
    return new (16u) cWebsocketClient;
}

inline void cWebsocketClient::changeState(cWebsocketClient::wsState state) {
    mWsState = state;
}

inline void cWebsocketClient::error(s32 err_code) {
    for (u32 i = 0; i < mpListenerArray.size(); i++) {
        cListener* listener = static_cast<cListener*>(mpListenerArray[i]);
        if (listener != nullptr) {
            listener->onError(err_code);
        }
    }
}

