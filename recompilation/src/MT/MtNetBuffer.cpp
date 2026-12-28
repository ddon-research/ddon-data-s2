// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "MtNetBuffer.h"
#include "MtCharSet.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#include "../generated/shared/np_npid.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtNetUniqueId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetUniqueId::MyDTI MtNetUniqueId::DTI("MtNetUniqueId", &::MtNetObject::DTI, 120ul, 0u, 0u);

MtNetBuffer::MtNetBuffer() {
    mBufferSize = 0;
    mDataLength = 0;
    mpBuffer = nullptr;
}

MtNetBuffer::~MtNetBuffer() {
}

void MtNetBuffer::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBufferSize", &mBufferSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDataLength", &mDataLength, 1u, 0u);
}

void MtNetBuffer::create(u8* data_buf, u32 data_buf_size) {
    mpBuffer = data_buf;
    mBufferSize = data_buf_size;
    mDataLength = 0;
    memset(static_cast<void*>(data_buf), 0, data_buf_size);
}

void MtNetBuffer::clear() {
    if (mpBuffer == nullptr) {
        return;
    }
    memset(static_cast<void*>(mpBuffer), 0, mBufferSize);
}

void MtNetBuffer::cast(u8* data_buf, u32 data_len) {
    mpBuffer = data_buf;
    mBufferSize = data_len;
    mDataLength = data_len;
}

s32 MtNetBuffer::serialize(u8* data_buf, u32 data_buf_size) const {
    if (mpBuffer != nullptr) {
        if (data_buf != nullptr) {
            if (data_buf_size >= mDataLength) {
                if (mDataLength != 0) {
                    memcpy(static_cast<void*>(data_buf), static_cast<const void*>(mpBuffer), mDataLength);
                    return static_cast<s32>(mDataLength);
                } else {
                    return 0;
                }
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

s32 MtNetBuffer::deserialize(const u8* data_buf, u32 data_size) {
    if (mpBuffer != nullptr) {
        if (data_buf != nullptr) {
            if (mBufferSize >= data_size) {
                if (data_size != 0) {
                    mDataLength = data_size;
                    memcpy(static_cast<void*>(mpBuffer), static_cast<const void*>(data_buf), data_size);
                    return static_cast<s32>(mDataLength);
                } else {
                    return 0;
                }
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

s32 MtNetBuffer::duplicate(const MtNetBuffer* obj) {
    if (mpBuffer != nullptr) {
        if (obj != nullptr) {
            if (obj->mpBuffer != nullptr) {
                if (mBufferSize >= obj->mDataLength) {
                    if (obj->mDataLength != 0) {
                        memcpy(static_cast<void*>(mpBuffer), static_cast<const void*>(obj->mpBuffer), obj->mDataLength);
                        const u32 t0 = obj->mDataLength;
                        mDataLength = t0;
                        return static_cast<s32>(t0);
                    } else {
                        return 0;
                    }
                } else {
                    return -1;
                }
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

bool MtNetBuffer::equals(const MtNetBuffer* obj) const {
    if (mpBuffer == nullptr || obj == nullptr) {
        return false;
    }
    if (obj->mpBuffer == nullptr) {
        return false;
    }
    if (obj->mDataLength != mDataLength) {
        return false;
    }
    if (obj->mDataLength == 0) {
        return true;
    }
    return MtMemory::equal(obj->mpBuffer, mpBuffer, obj->mDataLength);
}

void MtNetBuffer::encrypt(u8 key_byte, u32 offset, u32 data_len) {
    if (mpBuffer != nullptr) {
        u8 key = key_byte;
        u8* p = mpBuffer + offset;
        for (u32 i = 0; i < data_len; i++) {
            key ^= *p;
            *p = key;
            p++;
        }
    }
}

void MtNetBuffer::decrypt(u8 key_byte, u32 offset, u32 data_len) {
    if (mpBuffer != nullptr) {
        u8 key = key_byte;
        u8* p = mpBuffer + offset;
        for (u32 i = 0; i < data_len; i++) {
            u8 org = *p;
            *p = org ^ key;
            p++;
            key = org;
        }
    }
}

u16 MtNetBuffer::getCRC16(u32 data_len) const {
    static const u16 crc_xmodem_table[256] = {
        0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7,
        0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C, 0xD1AD, 0xE1CE, 0xF1EF,
        0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294, 0x72F7, 0x62D6,
        0x9339, 0x8318, 0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF, 0xE3DE,
        0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4, 0x5485,
        0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D,
        0x3653, 0x2672, 0x1611, 0x0630, 0x76D7, 0x66F6, 0x5695, 0x46B4,
        0xB75B, 0xA77A, 0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC,
        0x48C4, 0x58E5, 0x6886, 0x78A7, 0x0840, 0x1861, 0x2802, 0x3823,
        0xC9CC, 0xD9ED, 0xE98E, 0xF9AF, 0x8948, 0x9969, 0xA90A, 0xB92B,
        0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71, 0x0A50, 0x3A33, 0x2A12,
        0xDBFD, 0xCBDC, 0xFBBF, 0xEB9E, 0x9B79, 0x8B58, 0xBB3B, 0xAB1A,
        0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60, 0x1C41,
        0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49,
        0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13, 0x2E32, 0x1E51, 0x0E70,
        0xFF9F, 0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78,
        0x9188, 0x81A9, 0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F,
        0x1080, 0x00A1, 0x30C2, 0x20E3, 0x5004, 0x4025, 0x7046, 0x6067,
        0x83B9, 0x9398, 0xA3FB, 0xB3DA, 0xC33D, 0xD31C, 0xE37F, 0xF35E,
        0x02B1, 0x1290, 0x22F3, 0x32D2, 0x4235, 0x5214, 0x6277, 0x7256,
        0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F, 0xD52C, 0xC50D,
        0x34E2, 0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
        0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E, 0xC71D, 0xD73C,
        0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634,
        0xD94C, 0xC96D, 0xF90E, 0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB,
        0x5844, 0x4865, 0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3,
        0xCB7D, 0xDB5C, 0xEB3F, 0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A,
        0x4A75, 0x5A54, 0x6A37, 0x7A16, 0x0AF1, 0x1AD0, 0x2AB3, 0x3A92,
        0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA, 0xAD8B, 0x9DE8, 0x8DC9,
        0x7C26, 0x6C07, 0x5C64, 0x4C45, 0x3CA2, 0x2C83, 0x1CE0, 0x0CC1,
        0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9, 0x9FF8,
        0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0,
    };
    u16 crc = 0xFFFF;
    u8* p = mpBuffer;
    if (p != nullptr) {
        for (u32 i = 0; i < data_len; ++i, ++p) {
            crc = crc_xmodem_table[(crc >> 8) ^ *p] ^ (crc << 8);
        }
    }
    return crc;
}

void MtNetBuffer::dump(u32 offset, u32 size) {
}

MtObject* MtNetUniqueId::MyDTI::newInstance() const {
    return new (16u) MtNetUniqueId;
}

MtNetUniqueId::MtNetUniqueId() {
    mpBuffer = mData;
    mBufferSize = sizeof(mData);
    mDataLength = 0;
    memset(mData, 0, sizeof(mData));
}

MtNetUniqueId& MtNetUniqueId::operator=(const MtNetUniqueId& uniq_id) {
    if (static_cast<unsigned char>(uniq_id.mData[0] + 255) <= 20) {
        if (mpBuffer != nullptr) {
            if (uniq_id.mpBuffer != nullptr) {
                if ((uniq_id.mDataLength - 1u) < mBufferSize) {
                    memcpy(static_cast<void*>(mpBuffer), static_cast<const void*>(uniq_id.mpBuffer), uniq_id.mDataLength);
                    mDataLength = uniq_id.mDataLength;
                }
            }
        }
    }
    return *this;
}

MtNetUniqueId::~MtNetUniqueId() {
}

void MtNetUniqueId::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBufferSize", &mBufferSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDataLength", &mDataLength, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData", &mData[0], 32u, 64u);
}

MtUI* MtNetUniqueId::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool MtNetUniqueId::isValid() const {
    return static_cast<unsigned char>(mData[0] + 255) <= 20;
}

void MtNetUniqueId::importFrom(u8 target, const void* data, u32 size) {
    if (data == nullptr || size > MAX_SIZE_DATA - SIZE_HEAD || size == 0) {
        return;
    }
    memset(mData, 0, sizeof(mData));
    mData[0] = target;
    mData[1] = 0;
    mData[2] = 0;
    mData[3] = 0;
    switch (target) {
    default:
        memcpy(&mData[SIZE_HEAD], data, size);
        break;
    case TARGET_NEX:
        if (size == 16) {
            u64 n_u64[2];
            u32* n_u32 = reinterpret_cast<u32*>(&n_u64[1]);
            n_u64[0] = MtNetByteOrder::hostToNet64(static_cast<const u64*>(data)[0]);
            n_u32[0] = MtNetByteOrder::hostToNet32(static_cast<const u32*>(data)[2]);
            n_u32[1] = MtNetByteOrder::hostToNet32(static_cast<const u32*>(data)[3]);
            memcpy(&mData[SIZE_HEAD], n_u64, size);
        }
        break;
    }
    mDataLength = mBufferSize;
}

void MtNetUniqueId::exportTo(void* data, u32 size) const {
    if (data == nullptr || size > MAX_SIZE_DATA - SIZE_HEAD) {
        return;
    }
    if (mData[0] == TARGET_NEX) {
        if (size == 16) {
            u64 h_u64[2];
            u32* h_u32 = reinterpret_cast<u32*>(&h_u64[1]);
            h_u64[0] = MtNetByteOrder::netToHost64(*reinterpret_cast<const u64*>(&mData[SIZE_HEAD]));
            h_u32[0] = MtNetByteOrder::netToHost32(*reinterpret_cast<const u32*>(&mData[SIZE_HEAD + 8]));
            h_u32[1] = MtNetByteOrder::netToHost32(*reinterpret_cast<const u32*>(&mData[SIZE_HEAD + 12]));
            memcpy(data, h_u64, size);
        }
    } else {
        memcpy(data, &mData[SIZE_HEAD], size);
    }
}

void MtNetUniqueId::exportTo(MT_STR str, u32 size) const {
    if (str == nullptr || size == 0) {
        return;
    }
    u8 tempbuf[64];
    switch (mData[0]) {
    default: {
        u64 u64Data;
        exportTo(&u64Data, sizeof(u64Data));
        u64Data = MtNetByteOrder::netToHost64(u64Data);
        snprintf(reinterpret_cast<char*>(tempbuf), sizeof(tempbuf) - 1, "%016llX", u64Data);
        strcpy(str, reinterpret_cast<char*>(tempbuf));
        break;
    }
    case TARGET_PSN:
    case TARGET_PS4_PSN: {
        memcpy(tempbuf, &mData[SIZE_HEAD], 17);
        u32 t1 = static_cast<s32>(size - 1) > 16 ? 16 : size - 1;
        tempbuf[t1] = 0;
        strcpy(str, reinterpret_cast<char*>(tempbuf));
        break;
    }
    case TARGET_NEX: {
        u32 u32Data[4];
        exportTo(u32Data, sizeof(u32Data));
        snprintf(reinterpret_cast<char*>(tempbuf), sizeof(tempbuf), "%08X%08X%08X%08X", u32Data[1], u32Data[0], u32Data[2], u32Data[3]);
        strcpy(str, reinterpret_cast<char*>(tempbuf));
        break;
    }
    case TARGET_XBOXONE_LIVE: {
        wchar_t xboxLiveId[64];
        exportTo(xboxLiveId, sizeof(xboxLiveId));
        MtCharset::convertUTF16toUTF8(xboxLiveId, wcslen(xboxLiveId), tempbuf, sizeof(tempbuf), true);
        strcpy(str, reinterpret_cast<char*>(tempbuf));
        break;
    }
    }
}

bool MtNetUniqueId::equals(const MtNetBuffer* obj) const {
    return MtNetBuffer::equals(obj);
}

__attribute__((weak)) bool MtNetUniqueId::equals(const MtNetUniqueId* uniq_id) const {
    DDON_STUB("MtNetUniqueId::equals")
    return {};
}

bool MtNetUniqueId::operator==(const MtNetUniqueId& uniq_id) const {
    return this->MtNetUniqueId::equals(&uniq_id);
}

void MtNetQueue::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBufferSize", &mBufferSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDataLength", &mDataLength, 1u, 0u);
}

u32 MtNetQueue::getDataLength() {
    return mDataLength;
}

void MtNetQueue::operator<<(u16 val) {
    u16 n_u16;
    if (mDataLength + sizeof(n_u16) <= mBufferSize) {
        n_u16 = MtNetByteOrder::hostToNet16(val);
        memcpy(&mpBuffer[mDataLength], &n_u16, sizeof(n_u16));
        mDataLength += sizeof(n_u16);
    }
}

void MtNetQueue::operator<<(u8 val) {
    if (mBufferSize >= (static_cast<unsigned long>(mDataLength) + 1)) {
        mpBuffer[mDataLength] = val;
        mDataLength = mDataLength + 1u;
    }
}

void MtNetQueue::operator<<(f32 val) {
    u32 u32buf;
    if (mDataLength + sizeof(u32buf) <= mBufferSize) {
        memcpy(&u32buf, &val, sizeof(u32buf));
        u32buf = MtNetByteOrder::hostToNet32(u32buf);
        memcpy(&mpBuffer[mDataLength], &u32buf, sizeof(u32buf));
        mDataLength += sizeof(u32buf);
    }
}

void MtNetQueue::operator<<(u32 val) {
    if (mBufferSize >= (static_cast<unsigned long>(mDataLength) + 4)) {
        u32 n_u32 = MtNetByteOrder::hostToNet32(val);
        [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(n_u32, &mpBuffer[mDataLength]);
        mDataLength = mDataLength + 4u;
    }
}

void MtNetQueue::operator<<(f64 val) {
    u64 u64buf;
    if (mDataLength + sizeof(u64buf) <= mBufferSize) {
        memcpy(&u64buf, &val, sizeof(u64buf));
        u64buf = MtNetByteOrder::hostToNet64(u64buf);
        memcpy(&mpBuffer[mDataLength], &u64buf, sizeof(u64buf));
        mDataLength += sizeof(u64buf);
    }
}

void MtNetQueue::operator<<(u64 val) {
    u64 n_u64;
    if (mDataLength + sizeof(n_u64) <= mBufferSize) {
        n_u64 = MtNetByteOrder::hostToNet64(val);
        memcpy(&mpBuffer[mDataLength], &n_u64, sizeof(n_u64));
        mDataLength += sizeof(n_u64);
    }
}

void MtNetQueue::operator>>(u16& val) {
    if (mDataLength > 1u) {
        val = MtNetByteOrder::netToHost16([](const void* p) -> unsigned short { typedef const unsigned short t __attribute__((aligned(1))); return *static_cast<t*>(p); }(&(*mpBuffer)));
        u32 t0 = mDataLength;
        mDataLength = t0 - 2u;
        if (mDataLength != 0) {
            memmove(static_cast<void*>(mpBuffer), static_cast<const void*>(&mpBuffer[2]), t0 - 2u);
        }
    }
}

void MtNetQueue::operator>>(u8& val) {
    if (mDataLength == 0) {
        return;
    }
    val = *mpBuffer;
    u32 t0 = mDataLength;
    mDataLength = t0 - 1u;
    if (mDataLength == 0) {
        return;
    }
    memmove(static_cast<void*>(mpBuffer), static_cast<const void*>(&mpBuffer[1]), t0 - 1u);
}

void MtNetQueue::operator>>(f32& val) {
    u32 u32buf = 0;
    *this >> u32buf;
    val = *reinterpret_cast<f32*>(&u32buf);
}

void MtNetQueue::operator>>(u32& val) {
    if (mDataLength > 3u) {
        u32 n_u32;
        __builtin_memcpy(&n_u32, &(*mpBuffer), 4);
        val = MtNetByteOrder::netToHost32(n_u32);
        u32 t0 = mDataLength;
        mDataLength = t0 - 4u;
        if (mDataLength != 0) {
            memmove(static_cast<void*>(mpBuffer), static_cast<const void*>(&mpBuffer[4]), t0 - 4u);
        }
    }
}

void MtNetQueue::operator>>(f64& val) {
    u64 u64buf = 0;
    *this >> u64buf;
    val = *reinterpret_cast<f64*>(&u64buf);
}

void MtNetQueue::operator>>(u64& val) {
    if (mDataLength > 7u) {
        u64 n_u64;
        __builtin_memcpy(&n_u64, &(*mpBuffer), 8);
        val = MtNetByteOrder::netToHost64(n_u64);
        u32 t0 = mDataLength;
        mDataLength = t0 - 8u;
        if (mDataLength != 0) {
            memmove(static_cast<void*>(mpBuffer), static_cast<const void*>(&mpBuffer[8]), t0 - 8u);
        }
    }
}

MtNetFriendList::MtNetFriendList() {
    clear();
}

void MtNetFriendList::clear() {
    lock();
    mUserIndex = 0;
    mValidNum = 0;
    for (s32 i = 0; i < MAX_NUM_FRIEND; i++) {
        mUniqueId[i].clear();
    }
    unlock();
}

MtNetFriendList& MtNetFriendList::operator=(const MtNetFriendList& src_list) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        mLockCount = mLockCount + 1;
    }
    mUserIndex = src_list.mUserIndex;
    mValidNum = src_list.mValidNum;
    for (s32 i = 0;;) {
        if (static_cast<unsigned char>(src_list.mUniqueId[i].mData[0] + 255) <= 20) {
            if (mUniqueId[i].mpBuffer != nullptr) {
                if (src_list.mUniqueId[i].mpBuffer != nullptr) {
                    if ((src_list.mUniqueId[i].mDataLength - 1u) >= mUniqueId[i].mBufferSize) {
                    } else {
                        memcpy(static_cast<void*>(mUniqueId[i].mpBuffer), static_cast<const void*>(src_list.mUniqueId[i].mpBuffer), src_list.mUniqueId[i].mDataLength);
                        mUniqueId[i].mDataLength = src_list.mUniqueId[i].mDataLength;
                    }
                }
            }
        } else {
            mUniqueId[i].clear();
        }
        if (i != 1999) {
            i = i + 1;
        } else {
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return *this;
}

MtNetFriendList::~MtNetFriendList() {
}

void MtNetFriendList::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

MtUI* MtNetFriendList::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool MtNetFriendList::inUniqueIdList(MtNetUniqueId* uniq_id) {
    if (uniq_id == nullptr) {
        return false;
    }
    bool ret = false;
    lock();
    for (s32 i = 0; i < mValidNum; i++) {
        if (mUniqueId[i].equals(uniq_id)) {
            ret = true;
            break;
        }
    }
    unlock();
    return ret;
}

s32 MtNetFriendList::getUniqueIdList(MtNetUniqueId* uniq_id_list, s32 uniq_id_max_num) {
    unsigned int v1_8;
    if (uniq_id_list != nullptr) {
        if (uniq_id_max_num > 0) {
            if (mIsThreadSafe) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
                mLockCount = mLockCount + 1;
            }
            if (mValidNum <= 0) {
                v1_8 = 0;
            } else {
                s32 i = 1;
                MtNetUniqueId* p0_3 = &mUniqueId[0];
                for (MtNetUniqueId* p0_9 = uniq_id_list;;) {
                    if (static_cast<unsigned char>(p0_3->mData[0] + 255) <= 20) {
                        if (p0_9->mpBuffer != nullptr) {
                            if (p0_3->mpBuffer != nullptr) {
                                if ((p0_3->mDataLength - 1u) < p0_9->mBufferSize) {
                                    memcpy(static_cast<void*>(p0_9->mpBuffer), static_cast<const void*>(p0_3->mpBuffer), p0_3->mDataLength);
                                    p0_9->mDataLength = p0_3->mDataLength;
                                }
                            }
                        }
                    }
                    if (i >= uniq_id_max_num) {
                        v1_8 = i;
                        break;
                    } else {
                        if (i < mValidNum) {
                            i += 1;
                            p0_3 += 1;
                            p0_9 += 1;
                        } else {
                            v1_8 = i;
                            break;
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<s32>(v1_8);
}

void MtNetFriendList::add(MtNetUniqueId* uniq_id) {
    if (uniq_id == nullptr) {
        return;
    }
    lock();
    if (mValidNum < MAX_NUM_FRIEND && !inUniqueIdList(uniq_id)) {
        mUniqueId[mValidNum] = *uniq_id;
        mValidNum++;
    }
    unlock();
}

const MtDTI& MtNetUniqueId::getDTI() const {
    return MtNetUniqueId::DTI;
}

inline void* MtNetUniqueId::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtNetUniqueId::DTI)->memAlloc(sz, align, ::MtNetUniqueId::DTI.::MtDTI::getID());
}

