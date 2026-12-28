// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetDevice.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtNetObject.h"
#include "MtObject.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtNetServiceError::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetServiceError::MyDTI MtNetServiceError::DTI("MtNetServiceError", &::MtNetObject::DTI, 360ul, 0u, 0u);

MtNetServiceError* MtNetServiceError::mpInstance;

MtNetTime::~MtNetTime() {
}

void MtNetTime::updateTime() {
    mCS.lock();
    SceKernelTimespec tp;
    sceKernelClockGettime(4, &tp);
    time_t now_time = tp.tv_sec * 1000 + tp.tv_nsec / u64(1000000);
    time_t diff_time = now_time - mBaseMsecs;
    if (diff_time > 0) {
        mTotalTime += diff_time;
    }
    mBaseMsecs = now_time;
    mCS.unlock();
}

MtNetTime::Total MtNetTime::getTotalTime() const {
    return mTotalTime;
}

MtNetRandom::~MtNetRandom() {
    DDON_STUB("MtNetRandom::~MtNetRandom")
    /* stub */
}

u16 MtNetByteOrder::netToHost16(u16 net_u16) {
    return __builtin_bswap16(static_cast<unsigned short>(net_u16));
}

u16 MtNetByteOrder::hostToNet16(u16 host_u16) {
    return __builtin_bswap16(static_cast<unsigned short>(host_u16));
}

u32 MtNetByteOrder::netToHost32(u32 net_u32) {
    return ((((net_u32 & 255u) * 0x1000000u) | (((net_u32 >> 8) & 255u) * 0x10000u)) | (((net_u32 >> 16) & 255u) * 256u)) | ((net_u32 >> 24) & 255u);
}

u32 MtNetByteOrder::hostToNet32(u32 host_u32) {
    return ((((host_u32 & 255u) * 0x1000000u) | (((host_u32 >> 8) & 255u) * 0x10000u)) | (((host_u32 >> 16) & 255u) * 256u)) | ((host_u32 >> 24) & 255u);
}

u64 MtNetByteOrder::netToHost64(u64 net_u64) {
    return ((((((((net_u64 & 255ul) * 0x100000000000000ul) | (((net_u64 >> 8) & 255ul) * 0x1000000000000ul)) | (((net_u64 >> 16) & 255ul) * 0x10000000000ul)) | (((net_u64 >> 24) & 255ul) * 0x100000000ul)) | (((net_u64 >> 32) & 255ul) * 0x1000000ul)) | (((net_u64 >> 40) & 255ul) * 0x10000ul)) | (((net_u64 >> 48) & 255ul) * 256ul)) | ((net_u64 >> 56) & 255ul);
}

u64 MtNetByteOrder::hostToNet64(u64 host_u64) {
    return ((((((((host_u64 & 255ul) * 0x100000000000000ul) | (((host_u64 >> 8) & 255ul) * 0x1000000000000ul)) | (((host_u64 >> 16) & 255ul) * 0x10000000000ul)) | (((host_u64 >> 24) & 255ul) * 0x100000000ul)) | (((host_u64 >> 32) & 255ul) * 0x1000000ul)) | (((host_u64 >> 40) & 255ul) * 0x10000ul)) | (((host_u64 >> 48) & 255ul) * 256ul)) | ((host_u64 >> 56) & 255ul);
}

MtNetLog::~MtNetLog() {
}

void MtNetLog::setLevel(s32 level) {
    mLevel = level;
}

s32 MtNetLog::getLevel() {
    return mLevel;
}

s32 MtNetBase64::encode(const void* pIn, u32 cIn, void* pOut, u32 cOut) {
    static const u8 base64trans[65] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (pIn == nullptr || cIn == 0) {
        return -1;
    }
    u8* pIn8 = static_cast<u8*>(const_cast<void*>(pIn));
    u8* pOut8 = static_cast<u8*>(pOut);
    u32 ri = 0;
    u32 wi = 0;
    do {
        u8 tmpIn[3];
        u8 tmpOut[4];
        for (u32 i = 0; i < 3; i++) {
            tmpIn[i] = ri + i < cIn ? pIn8[ri + i] : 0;
        }
        tmpOut[0] = base64trans[tmpIn[0] >> 2];
        tmpOut[1] = base64trans[((tmpIn[0] & 0x3) << 4) | (tmpIn[1] >> 4)];
        tmpOut[2] = ri + 1 < cIn ? base64trans[((tmpIn[1] & 0xf) << 2) | (tmpIn[2] >> 6)] : '=';
        tmpOut[3] = ri + 2 < cIn ? base64trans[tmpIn[2] & 0x3f] : '=';
        for (u32 i = 0; i < 4; i++) {
            if (pOut != nullptr && wi + i < cOut) {
                pOut8[wi + i] = tmpOut[i];
            }
        }
        ri += 3;
        wi += 4;
    } while (ri < cIn);
    return wi;
}

s32 MtNetBase64Url::encode(const void* pIn, u32 cIn, void* pOut, u32 cOut) {
    if (pIn == nullptr || cIn == 0) {
        return -1;
    }
    
    static const u8 base64trans[65] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    const u8* pIn8 = static_cast<const u8*>(pIn);
    u8* pOut8 = static_cast<u8*>(pOut);
    u32 ri = 0;
    u32 wi = 0;
    s32 size = 0;
    do {
        u8 tmpIn[3] = {};
        u8 tmpOut[4] = {};
        u32 bytes = 4;
        for (u32 i = 0; i < 3; ++i) {
            if (ri + i < cIn) {
                tmpIn[i] = pIn8[ri + i];
            } else {
                --bytes;
            }
        }
        if (bytes >= 1) {
            tmpOut[0] = base64trans[tmpIn[0] >> 2];
        }
        if (bytes >= 2) {
            tmpOut[1] = base64trans[((tmpIn[0] << 4) & 0x30) | (tmpIn[1] >> 4)];
        }
        if (bytes >= 3) {
            tmpOut[2] = base64trans[((tmpIn[1] << 2) & 0x3c) | (tmpIn[2] >> 6)];
        }
        if (bytes >= 4) {
            tmpOut[3] = base64trans[tmpIn[2] & 0x3f];
        }
        for (u32 i = 0; i < bytes; ++i) {
            if (pOut8 != nullptr && wi + i < cOut) {
                pOut8[wi + i] = tmpOut[i];
            }
            ++size;
        }
            ri += 3;
        wi += 4;
    } while (ri < cIn);
    return size;
}

s32 MtNetBase64Url::decode(const void* pIn, u32 cIn, void* pOut, u32 cOut) {
    if (pIn == nullptr || cIn == 0) {
        return -1;
    }
    
    const u8* pIn8 = static_cast<const u8*>(pIn);
    u8* pOut8 = static_cast<u8*>(pOut);
    u32 ri = 0;
    u32 wi = 0;
    s32 size = 0;
    do {
        u8 tmpIn[4] = {};
        u8 tmpOut[3] = {};
        u32 bytes = 3;
        for (u8 i = 0; i < 4; ++i) {
            if (ri + i < cIn) {
                u8 c = pIn8[ri + i];
                u8 code;
                if (c >= 'A' && c <= 'Z') {
                    code = c - 'A';
                } else if (c >= 'a' && c <= 'z') {
                    code = c - 'a' + 26;
                } else if (c >= '0' && c <= '9') {
                    code = c - '0' + 52;
                } else if (c == '-') {
                    code = 62;
                } else if (c == '_') {
                    code = 63;
                } else {
                    code = 0xff;
                }
                tmpIn[i] = code;
            } else {
                --bytes;
            }
            if (tmpIn[i] == 0xff) {
                return -1;
            }
        }
        if (bytes >= 1) {
            tmpOut[0] = (tmpIn[0] << 2) | (tmpIn[1] >> 4);
        }
        if (bytes >= 2) {
            tmpOut[1] = (tmpIn[1] << 4) | (tmpIn[2] >> 2);
        }
        if (bytes >= 3) {
            tmpOut[2] = (tmpIn[2] << 6) | tmpIn[3];
        }
        for (u32 i = 0; i < bytes; ++i) {
            if (pOut8 != nullptr && wi + i < cOut) {
                pOut8[wi + i] = tmpOut[i];
            }
            ++size;
        }
            ri += 4;
        wi += 3;
    } while (ri < cIn);
    return size;
}

MtObject* MtNetServiceError::MyDTI::newInstance() const {
    return new (16u) MtNetServiceError;
}

void* MtNetServiceError::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtNetServiceError::DTI)->memAlloc(sz, align, MtNetServiceError::DTI.mID);
}

MtNetServiceError::MtNetServiceError() {
    mpInstance = this;
    mSupportService = 0xffffffff;
    memset(mInfo, 0, sizeof(mInfo));
    for (s32 idx = 0; idx < MAX_NUM_TARGET; idx++) {
        mTarget[idx].mpObject = nullptr;
        mTarget[idx].mIndex = -1;
    }
    clearInternalError();
}

MtNetServiceError::~MtNetServiceError() {
    MtNetServiceError::mpInstance = nullptr;
}

void MtNetServiceError::add(s32 level, MtNetError* err, const void* obj) {
    if (err == nullptr || level == LEVEL_NONE || obj == nullptr) {
        return;
    }
    Target* tgt = nullptr;
    if (obj != TARGET_ANYBODY) {
        for (s32 idx = 0; idx < MAX_NUM_TARGET; idx++) {
            if (mTarget[idx].mpObject == obj) {
                tgt = &mTarget[idx];
                break;
            }
        }
        if (tgt == nullptr) {
            return;
        }
    }
    switch (err->mNo & 0xff0000) {
    case 0x0:
        if ((mSupportService & SERVICE_CONTEXT) == 0) {
            return;
        }
        break;
    case 0x50000:
        if ((mSupportService & SERVICE_SESSION) == 0) {
            return;
        }
        break;
    case 0x90000:
        if ((mSupportService & SERVICE_RANKING) == 0) {
            return;
        }
        break;
    default:
        return;
    }
    lock();
    for (s32 i = 0; i < MAX_NUM_INFO; i++) {
        s32 infoLv = mInfo[i].mLevel;
        if (infoLv >= level) {
            break;
        }
        if (!mInfo[i].mIsGot) {
            mInfo[i].mLevel = level;
            mInfo[i].mError = *err;
            mInfo[i].mIndex = tgt != nullptr ? tgt->mIndex : -1;
            break;
        }
    }
    unlock();
}

bool MtNetServiceError::isExist() {
    return mInfo[0].mLevel != 0;
}

s32 MtNetServiceError::get(MtNetError* err, s32* index) {
    s32 level = LEVEL_NONE;
    lock();
    if (mInfo[0].mLevel != LEVEL_NONE) {
        mInfo[0].mIsGot = true;
        if (err != nullptr) {
            *err = mInfo[0].mError;
        }
        level = mInfo[0].mLevel;
        if (index != nullptr) {
            *index = mInfo[0].mIndex;
        }
    }
    unlock();
    return level;
}

void MtNetServiceError::clear() {
    lock();
    if (mInfo[0].mLevel != LEVEL_NONE) {
        for (s32 i = 0; i < MAX_NUM_INFO; i++) {
            if (i == MAX_NUM_INFO - 1) {
                mInfo[i].mIsGot = false;
                mInfo[i].mLevel = LEVEL_NONE;
                mInfo[i].mError.mNo = 0;
                mInfo[i].mError.mCause = 0;
                mInfo[i].mError.mNative = 0;
                mInfo[i].mIndex = -1;
            } else {
                mInfo[i].mIsGot = mInfo[i + 1].mIsGot;
                mInfo[i].mLevel = mInfo[i + 1].mLevel;
                mInfo[i].mError = mInfo[i + 1].mError;
                mInfo[i].mIndex = mInfo[i + 1].mIndex;
            }
        }
    }
    unlock();
}

void MtNetServiceError::addTarget(const void* obj) {
    for (s32 idx = 0; idx < MAX_NUM_TARGET; idx++) {
        if (mTarget[idx].mpObject == nullptr) {
            mTarget[idx].mpObject = obj;
            mTarget[idx].mIndex = -1;
            break;
        }
    }
}

void MtNetServiceError::removeTarget(const void* obj) {
    for (s32 idx = 0; idx < MAX_NUM_TARGET; idx++) {
        if (mTarget[idx].mpObject == obj) {
            mTarget[idx].mpObject = nullptr;
            mTarget[idx].mIndex = -1;
            break;
        }
    }
}

const MtDTI& MtNetServiceError::getDTI() const {
    return MtNetServiceError::DTI;
}

inline void MtNetServiceError::clearInternalError() {
    lock();
    memset(&mInternalError, 0, sizeof(mInternalError));
    unlock();
}

