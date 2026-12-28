// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtStream.h"
#include "MtAllocator.h"
#include "MtCipher.h"
#include "MtDTI.h"
#include "MtFile.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtMemoryCachedStream* MtClipboardStream::mMCStream;

MtObject* MtStream::MyDTI::newInstance() const {
    return new (16u) MtStream;
}

void* MtStream::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtStream::DTI)->memAlloc(sz, align, MtStream::DTI.mID);
}

void MtStream::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtStream::DTI)->memFree(p_addr);
}

void MtStream::skip(u32 size) {
    s32 ssize = size;
    if (ssize <= 0) {
        return;
    }
    if (isSeekable()) {
        seek(ssize, ORG_CURRENT);
        return;
    }
    u32 temp[256];
    while (ssize > 0) {
        read(temp, ssize > sizeof(temp) ? sizeof(temp) : ssize);
        ssize -= sizeof(temp);
    }
}

MtObject* MtFileStream::MyDTI::newInstance() const {
    return new (16u) MtFileStream;
}

void* MtFileStream::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtFileStream::DTI)->memAlloc(sz, align, MtFileStream::DTI.mID);
}

void* MtFileStream::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtFileStream::DTI)->memAlloc(sz, align, MtFileStream::DTI.mID);
}

void MtFileStream::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(MtFileStream::DTI)->memFree(p_addr);
}

MtFileStream::MtFileStream() {
    mpFile = nullptr;
}

MtFileStream::MtFileStream(MtFile& file) {
    mpFile = &file;
}

MtFileStream::~MtFileStream() {
}

void MtFileStream::open(MtFile& file) {
    mpFile = &file;
}

bool MtFileStream::isReadable() {
    if (mpFile != nullptr) {
        return mpFile->isReadable();
    } else {
        return false;
    }
}

u32 MtFileStream::readAsync(void* buf, u32 bufsize) {
    if (mpFile != nullptr) {
        return mpFile->readAsync(buf, bufsize);
    } else {
        return 0;
    }
}

void MtFileStream::readWait() {
    if (mpFile == nullptr) {
        return;
    }
    mpFile->readWait();
}

bool MtFileStream::isAsyncReading() const {
    if (mpFile != nullptr) {
        return mpFile->isAsyncReading();
    } else {
        return false;
    }
}

bool MtFileStream::isAsyncReadable() {
    if (mpFile != nullptr) {
        return mpFile->isAsyncReadable();
    } else {
        return false;
    }
}

bool MtFileStream::isWritable() {
    if (mpFile != nullptr) {
        return mpFile->isWritable();
    } else {
        return false;
    }
}

bool MtFileStream::isSeekable() {
    if (mpFile != nullptr) {
        if (!mpFile->isReadable()) {
            return mpFile->isWritable();
        } else {
            return true;
        }
    } else {
        return false;
    }
}

u32 MtFileStream::getPosition() {
    if (mpFile != nullptr) {
        return mpFile->getPosition();
    } else {
        return 0;
    }
}

void MtFileStream::close() {
    if (mpFile == nullptr) {
        return;
    }
    mpFile->close();
    mpFile = nullptr;
}

void MtFileStream::flush() {
}

u32 MtFileStream::read(void* buf, u32 bufsiz) {
    if (mpFile != nullptr) {
        if (isReadable()) {
            return mpFile->read(buf, bufsiz);
        }
    }
    return 0;
}

u32 MtFileStream::write(const void* buf, u32 bufsiz) {
    if (mpFile != nullptr) {
        if (isWritable()) {
            return mpFile->write(buf, bufsiz);
        }
    }
    return 0;
}

void MtFileStream::setLength(u32) {
}

u32 MtFileStream::getLength() {
    if (mpFile != nullptr) {
        return mpFile->length();
    } else {
        return 0;
    }
}

u32 MtFileStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    if (mpFile != nullptr) {
        if (origin != ORG_END) {
            if (origin == ORG_CURRENT) {
                return mpFile->seek(offset, MtFile::SEEKBASE_CUR);
            } else {
                if (origin == ORG_BEGIN) {
                    return mpFile->seek(offset, MtFile::SEEKBASE_SET);
                } else {
                    return 0;
                }
            }
        } else {
            return mpFile->seek(offset, MtFile::SEEKBASE_END);
        }
    } else {
        return 0;
    }
}

MtObject* MtClipboardStream::MyDTI::newInstance() const {
    return new (16u) MtClipboardStream;
}

MtClipboardStream::~MtClipboardStream() {
}

bool MtClipboardStream::isReadable() {
    return mMode == MODE_READ;
}

bool MtClipboardStream::isWritable() {
    return mMode == MODE_WRITE;
}

bool MtClipboardStream::isSeekable() {
    return true;
}

u32 MtClipboardStream::getPosition() {
    return (MtClipboardStream::mMCStream)->getPosition();
}

void MtClipboardStream::close() {
}

void MtClipboardStream::flush() {
}

u32 MtClipboardStream::read(void* buf, u32 bufsiz) {
    if (isReadable()) {
        return (MtClipboardStream::mMCStream)->read(buf, bufsiz);
    } else {
        return 0;
    }
}

u32 MtClipboardStream::write(const void* buf, u32 bufsiz) {
    if (isWritable()) {
        u32 size = (MtClipboardStream::mMCStream)->write(buf, bufsiz);
        MtMemoryCachedStream* t0 = MtClipboardStream::mMCStream;
        t0->setLength(t0->getPosition());
        return size;
    } else {
        return 0;
    }
}

void MtClipboardStream::setLength(u32) {
}

u32 MtClipboardStream::getLength() {
    return (MtClipboardStream::mMCStream)->getPosition();
}

u32 MtClipboardStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    return (MtClipboardStream::mMCStream)->seek(offset, origin);
}

MtObject* MtMemoryStream::MyDTI::newInstance() const {
    return new (16u) MtMemoryStream(4096u, MODE_WRITE | MODE_EXPAND, nullptr);
}

void* MtMemoryStream::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtMemoryStream::DTI)->memAlloc(sz, align, MtMemoryStream::DTI.mID);
}

MtMemoryStream::MtMemoryStream(u32 bufsiz, u32 mode, MtAllocator* pallocator) {
    mpAllocator = pallocator;
    if (mpAllocator == nullptr) {
        mpAllocator = MtMemory::mpAllocatorType[7];
    }
    mMode = mode;
    mLength = bufsiz;
    mSeekPt = 0;
    mBuffer = static_cast<u8*>(mpAllocator->memAlloc(mLength, 16u));
    mBufferOverflow = 0;
}

MtMemoryStream::MtMemoryStream(void* pbuf, u32 bufsiz, u32 mode) {
    mMode = ((((mode & 4u) == 0) || (bufsiz == 0)) == false) ? (mode & 0xFFFFFFFBu) : mode;
    mSeekPt = 0;
    mBuffer = static_cast<u8*>(pbuf);
    mLength = bufsiz;
    mBufferOverflow = 0;
}

MtMemoryStream::~MtMemoryStream() {
    if ((mMode & 4u) != 0) {
        mpAllocator->memFree(static_cast<void*>(mBuffer));
    }
    mBuffer = nullptr;
    mSeekPt = 0;
    mLength = 0;
}

bool MtMemoryStream::isReadable() {
    return ((mMode & 1u) != 0) && ((mBuffer != nullptr) && (mLength != 0));
}

bool MtMemoryStream::isWritable() {
    return ((mMode & 6u) != 0) && (mBuffer != nullptr);
}

bool MtMemoryStream::isSeekable() {
    return true;
}

u32 MtMemoryStream::getPosition() {
    return mSeekPt;
}

void MtMemoryStream::close() {
    if ((mMode & 4u) != 0) {
        mpAllocator->memFree(static_cast<void*>(mBuffer));
    }
    mBuffer = nullptr;
    mSeekPt = 0;
    mLength = 0;
}

void MtMemoryStream::flush() {
}

u32 MtMemoryStream::read(void* ptr, u32 bytes) {
    if (isReadable()) {
        u32 t0 = mSeekPt;
        u32 t1 = mLength;
        memcpy(ptr, static_cast<const void*>(&mBuffer[t0]), (t1 < (bytes + t0)) ? (t1 - t0) : bytes);
        mSeekPt = mSeekPt + ((t1 < (bytes + t0)) ? (t1 - t0) : bytes);
        return (t1 < (bytes + t0)) ? (t1 - t0) : bytes;
    } else {
        return 0;
    }
}

u32 MtMemoryStream::readAsync(void* ptr, u32 bytes) {
    if (isReadable()) {
        u32 t0 = mSeekPt;
        u32 t1 = mLength;
        memcpy(ptr, static_cast<const void*>(&mBuffer[t0]), (t1 < (bytes + t0)) ? (t1 - t0) : bytes);
        mSeekPt = mSeekPt + ((t1 < (bytes + t0)) ? (t1 - t0) : bytes);
        return (t1 < (bytes + t0)) ? (t1 - t0) : bytes;
    } else {
        return 0;
    }
}

u32 MtMemoryStream::write(const void* ptr, u32 bytes) {
    u32 v3_10;
    if (!isWritable()) {
        v3_10 = 0;
    } else {
        u32 v2_0;
        u32 v2_3;
        if ((mMode & 4u) != 0) {
            u32 v0_0 = mSeekPt;
            u32 v0_1 = bytes + mSeekPt;
            for (u32 v0_3 = mLength;;) {
                if (v0_3 >= v0_1) {
                    v2_0 = v0_0;
                    v2_3 = v0_3;
                    break;
                } else {
                    void* t0 = mpAllocator->memAlloc(v0_3 * 2u, 16u);
                    if (t0 != nullptr) {
                        memcpy(t0, static_cast<const void*>(mBuffer), mSeekPt);
                        mLength = v0_3 * 2u;
                        mpAllocator->memFree(static_cast<void*>(mBuffer));
                        mBuffer = static_cast<u8*>(t0);
                    }
                }
                v0_0 = mSeekPt;
                v0_1 = bytes + mSeekPt;
                v0_3 = mLength;
            }
        } else {
            v2_0 = mSeekPt;
            v2_3 = mLength;
        }
        if (v2_3 < (bytes + v2_0)) {
            mBufferOverflow = 1;
            v3_10 = 0;
        } else {
            memcpy(static_cast<void*>(&mBuffer[v2_0]), ptr, bytes);
            mSeekPt = bytes + mSeekPt;
            v3_10 = bytes;
        }
    }
    return v3_10;
}

void MtMemoryStream::setLength(u32 length) {
    if ((mMode & 4u) == 0) {
        return;
    }
    if (mLength < length) {
        void* t0 = mpAllocator->memAlloc(length, 16u);
        if (t0 != nullptr) {
            memcpy(t0, static_cast<const void*>(mBuffer), mSeekPt);
            mLength = length;
            mpAllocator->memFree(static_cast<void*>(mBuffer));
            mBuffer = static_cast<u8*>(t0);
        }
    }
}

u32 MtMemoryStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    if (origin != ORG_END) {
        if (origin == ORG_CURRENT) {
            mSeekPt = (mLength < (offset + mSeekPt)) ? mLength : (offset + mSeekPt);
            return mSeekPt;
        } else {
            if (origin == ORG_BEGIN) {
                mSeekPt = (mLength < static_cast<unsigned int>(offset)) ? mLength : static_cast<unsigned int>(offset);
                return mSeekPt;
            } else {
                return 0;
            }
        }
    } else {
        mSeekPt = (static_cast<int>(mLength) < offset) ? 0u : (mLength - offset);
        return mSeekPt;
    }
}

MtObject* MtMemoryCachedStream::MyDTI::newInstance() const {
    return new (16u) MtMemoryCachedStream;
}

MtMemoryCachedStream::~MtMemoryCachedStream() {
    this->MtMemoryCachedStream::flush();
    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mBuffer));
    if (mpFile != nullptr) {
        delete mpFile;
    }
    mBuffer = nullptr;
    mSeekPt = 0;
    mWindowPos = 0;
    mEndPos = 0;
}

bool MtMemoryCachedStream::isReadable() {
    if (mpFile != nullptr) {
        return mpFile->isReadable();
    } else {
        return true;
    }
}

bool MtMemoryCachedStream::isWritable() {
    if (mpFile != nullptr) {
        return mpFile->isWritable();
    } else {
        return true;
    }
}

bool MtMemoryCachedStream::isSeekable() {
    if (mpFile != nullptr) {
        return mpFile->isReadable();
    } else {
        return true;
    }
}

u32 MtMemoryCachedStream::getPosition() {
    return mSeekPt;
}

void MtMemoryCachedStream::close() {
    flush();
    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mBuffer));
    if (mpFile != nullptr) {
        delete mpFile;
    }
    mBuffer = nullptr;
    mSeekPt = 0;
    mWindowPos = 0;
    mEndPos = 0;
}

u32 MtMemoryCachedStream::read(void* ptr, u32 bytes) {
    if (!isReadable()) {
        return 0;
    }
    if (mBuffer == nullptr) {
        return 0;
    }
    bytes = (mSeekPt + bytes > mEndPos) ? mEndPos - mSeekPt : bytes;
    u8* dst = static_cast<u8*>(ptr);
    u32 remains = bytes;
    while (mSeekPt + remains >= mWindowPos + mLength) {
        u32 pos = mSeekPt - mWindowPos;
        u32 size = mLength - pos;
        memcpy(dst, mBuffer + pos, size);
        dst += size;
        remains -= size;
        seek(size, ORG_CURRENT);
    }
    if (remains != 0) {
        memcpy(dst, mBuffer + (mSeekPt - mWindowPos), remains);
        seek(remains, ORG_CURRENT);
    }
    return bytes;
}

u32 MtMemoryCachedStream::write(const void* ptr, u32 bytes) {
    if (!isWritable()) {
        return 0;
    }
    if (mBuffer == nullptr) {
        mBuffer = static_cast<u8*>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(mLength, 16u));
        seek(0, ORG_CURRENT);
    }
    u8* src = static_cast<u8*>(const_cast<void*>(ptr));
    u32 remains = bytes;
    while (mSeekPt + remains >= mWindowPos + mLength) {
        u32 pos = mSeekPt - mWindowPos;
        u32 size = mLength - pos;
        memcpy(mBuffer + pos, src, size);
        src += size;
        remains -= size;
        mEndPos = (mSeekPt + size > mEndPos) ? mSeekPt + size : mEndPos;
        seek(size, ORG_CURRENT);
    }
    if (remains != 0) {
        memcpy(mBuffer + (mSeekPt - mWindowPos), src, remains);
        mEndPos = (mSeekPt + remains > mEndPos) ? mSeekPt + remains : mEndPos;
        seek(remains, ORG_CURRENT);
    }
    return bytes;
}

__attribute__((weak)) void MtMemoryCachedStream::flush() {
    if (!isWritable()) {
        return;
    }
    if (mBuffer == nullptr) {
        return;
    }
    if (mpFile == nullptr) {
        mpFile = new (16u) MtFile(mFilename, MtFile::MODE_READ_WRITE);
        if (!mpFile->isWritable()) {
            return;
        }
    }
    mpFile->seek(mWindowPos, MtFile::SEEKBASE_SET);
    mpFile->write(mBuffer, mLength);
}

u32 MtMemoryCachedStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    if (!isSeekable()) {
        return 0;
    }
    u32 new_pos = 0;
    switch (origin) {
    case ORG_BEGIN:
        new_pos = offset;
        break;
    case ORG_END:
        new_pos = mEndPos - offset;
        break;
    case ORG_CURRENT:
        new_pos = mSeekPt + offset;
        break;
    }
    if (new_pos <= mEndPos) {
        if (new_pos < mWindowPos || new_pos >= mWindowPos + mLength) {
            if (mpFile == nullptr) {
                mpFile = new (16u) MtFile(mFilename, MtFile::MODE_READ_WRITE);
                if (!mpFile->isWritable()) {
                    return 0;
                }
            }
            mpFile->seek(mWindowPos, MtFile::SEEKBASE_SET);
            mpFile->write(mBuffer, mLength);
            mWindowPos = new_pos - new_pos % mLength;
            mpFile->seek(mWindowPos, MtFile::SEEKBASE_SET);
            u32 remains = mpFile->length() - mWindowPos;
            mpFile->read(mBuffer, mLength < remains ? mLength : remains);
        }
        mSeekPt = new_pos;
        return new_pos;
    }
    return mSeekPt;
}

void MtMemoryCachedStream::setLength(u32 length) {
    mEndPos = (mEndPos < length) ? mEndPos : length;
}

u32 MtMemoryCachedStream::getLength() {
    return mEndPos;
}

MtObject* MtCipherStream::MyDTI::newInstance() const {
    return new (16u) MtCipherStream;
}

MtCipherStream::~MtCipherStream() {
    if (mpStream != nullptr) {
        this->MtCipherStream::flush();
        mpStream->close();
    }
    if (mpBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
        mpBuffer = nullptr;
    }
    mCurrentPos = 0;
    mEndPos = 0;
    mWindowPos = 0;
}

bool MtCipherStream::isReadable() {
    if ((mMode & 1u) != 0) {
        if ((mpStream != nullptr) && mpStream->isReadable()) {
            return true;
        }
    }
    return false;
}

bool MtCipherStream::isWritable() {
    if ((mMode & 2u) != 0) {
        if ((mpStream != nullptr) && mpStream->isWritable()) {
            return true;
        }
    }
    return false;
}

bool MtCipherStream::isSeekable() {
    if ((mpStream != nullptr) && mpStream->isSeekable()) {
        return true;
    }
    return false;
}

bool MtCipherStream::isAsyncReadable() {
    return false;
}

u32 MtCipherStream::getPosition() {
    return mCurrentPos;
}

void MtCipherStream::close() {
    if (mpStream != nullptr) {
        flush();
        mpStream->close();
    }
    if (mpBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
        mpBuffer = nullptr;
    }
    mCurrentPos = 0;
    mEndPos = 0;
    mWindowPos = 0;
}

void MtCipherStream::flush() {
    if (!isWritable()) {
        return;
    }
    if (mpStream == nullptr) {
        return;
    }
    if (mWindowPos < mEndPos) {
        u32 local_size = (mEndPos > mWindowPos + mWindowSize) ? mWindowSize : (mEndPos - mWindowPos);
        if (local_size != 0 && mpBuffer != nullptr) {
            u32 encrypted_size = mCipher.encryptBF(mpBuffer, mpBuffer, local_size);
            mpStream->write(mpBuffer, encrypted_size);
        }
    }
    if (mpBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(mpBuffer);
        mpBuffer = nullptr;
    }
    mpStream->flush();
    mCurrentPos = mpStream->getPosition();
    mWindowPos = mCurrentPos;
    mCipher.initializeBF();
}

u32 MtCipherStream::read(void* buf, u32 bufsize) {
    if (!isReadable()) {
        return 0;
    }
    if (mpStream == nullptr) {
        return 0;
    }
    if (mpBuffer == nullptr) {
        mpBuffer = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(mWindowSize, 16u));
        u32 rsz = mpStream->read(mpBuffer, mWindowSize);
        mCipher.decryptBF(mpBuffer, mpBuffer, rsz);
    }
    u8* dst = static_cast<u8*>(buf);
    u32 read_size = mEndPos < bufsize + mCurrentPos ? mEndPos - mCurrentPos : bufsize;
    u32 remains = read_size;
    while (mCurrentPos + remains >= mWindowPos + mWindowSize) {
        u32 local_pos = mCurrentPos - mWindowPos;
        u32 local_remains = mWindowSize - local_pos;
        memcpy(dst, mpBuffer + local_pos, local_remains);
        dst += local_remains;
        remains -= local_remains;
        mCurrentPos += local_remains;
        mWindowPos += mWindowSize;
        u32 rsz = mpStream->read(mpBuffer, mWindowSize);
        mCipher.decryptBF(mpBuffer, mpBuffer, rsz);
    }
    if (remains != 0) {
        memcpy(dst, mpBuffer + (mCurrentPos - mWindowPos), remains);
        mCurrentPos += remains;
    }
    return read_size;
}

u32 MtCipherStream::readAsync(void* buf, u32 bufsize) {
    return read(buf, bufsize);
}

void MtCipherStream::readWait() {
}

u32 MtCipherStream::write(const void* buf, u32 bufsize) {
    if (!isWritable()) {
        return 0;
    }
    if (mpStream == nullptr) {
        return 0;
    }
    if (mpBuffer == nullptr) {
        mpBuffer = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(mWindowSize, 16u));
        memset(mpBuffer, 0, mWindowSize);
        if (mWindowPos < mEndPos && mpStream->isReadable() && mpStream->isSeekable()) {
            u32 rsz = mpStream->read(mpBuffer, mWindowSize);
            mCipher.decryptBF(mpBuffer, mpBuffer, rsz);
            mpStream->seek(-static_cast<s32>(rsz), ORG_CURRENT);
        }
    }
    u8* src = static_cast<u8*>(const_cast<void*>(buf));
    u32 remains = bufsize;
    u32 local_pos = mCurrentPos - mWindowPos;
    u32 local_remains = mWindowSize - local_pos;
    while (remains >= local_remains) {
        memcpy(mpBuffer + local_pos, src, local_remains);
        mCipher.encryptBF(mpBuffer, mpBuffer, mWindowSize);
        mpStream->write(mpBuffer, mWindowSize);
        src += local_remains;
        remains -= local_remains;
        mCurrentPos += local_remains;
        mWindowPos += mWindowSize;
        memset(mpBuffer, 0, mWindowSize);
        if (mWindowPos < mEndPos && mpStream->isReadable() && mpStream->isSeekable()) {
            u32 rsz = mpStream->read(mpBuffer, mWindowSize);
            mCipher.decryptBF(mpBuffer, mpBuffer, rsz);
            mpStream->seek(-static_cast<s32>(rsz), ORG_CURRENT);
        }
        local_pos = mCurrentPos - mWindowPos;
        local_remains = mWindowSize - local_pos;
    }
    if (remains != 0) {
        memcpy(mpBuffer + local_pos, src, remains);
        mCurrentPos += remains;
    }
    if (mCurrentPos > mEndPos) {
        mEndPos = mCurrentPos;
    }
    return bufsize;
}

void MtCipherStream::setLength(u32 length) {
    if (length < mEndPos) {
        mEndPos = length;
        if (mpStream != nullptr) {
            mpStream->setLength(length);
        }
    } else {
        if (mpStream != nullptr) {
            mpStream->setLength(mEndPos);
        }
    }
}

u32 MtCipherStream::getLength() {
    return mEndPos;
}

u32 MtCipherStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    if (!isSeekable()) {
        return 0;
    }
    if (!mpStream) {
        return 0;
    }
    s32 new_pos = 0;
    switch (origin) {
    case ORG_BEGIN:
        new_pos = offset;
        break;
    case ORG_END:
        new_pos = mEndPos - offset;
        break;
    case ORG_CURRENT:
        new_pos = mCurrentPos + offset;
        break;
    }
    if (new_pos < 0) {
        new_pos = 0;
    }
    if (static_cast<u32>(new_pos) >= mWindowPos && mWindowPos + mWindowSize > static_cast<u32>(new_pos)) {
        mCurrentPos = new_pos;
        return new_pos;
    } else {
        if (mMode == MODE_READ) {
            if (mpBuffer) {
                MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mpBuffer);
                mpBuffer = nullptr;
            }
        } else if (mMode == MODE_WRITE) {
            flush();
        }
        mWindowPos = new_pos - static_cast<u32>(new_pos) % mWindowSize;
        mpStream->seek(mWindowPos, ORG_BEGIN);
    }
    mCurrentPos = new_pos;
    return new_pos;
}

void MtCipherStream::skip(u32 size) {
    if (mpStream == nullptr) {
        return;
    }
    u32 new_pos = size + mCurrentPos;
    if (mWindowPos + mWindowSize < new_pos) {
        if (mMode == MODE_READ) {
            if (mpBuffer != nullptr) {
                MtMemory::mpAllocatorType[7]->memFree(mpBuffer);
                mpBuffer = nullptr;
            }
        } else if (mMode == MODE_WRITE) {
            flush();
        }
        mWindowPos = new_pos - (new_pos % mWindowSize);
        mpStream->skip(mWindowPos - mpStream->getPosition());
    }
    mCurrentPos = new_pos;
}

const MtDTI& MtStream::getDTI() const {
    return MtStream::DTI;
}

bool MtStream::isReadable() {
    return false;
}

bool MtStream::isWritable() {
    return false;
}

bool MtStream::isSeekable() {
    return false;
}

bool MtStream::isAsyncReadable() {
    return false;
}

u32 MtStream::getPosition() {
    return 0;
}

u32 MtStream::read(void*, u32) {
    return 0;
}

u32 MtStream::readAsync(void* buf, u32 bufsize) {
    return 0;
}

bool MtStream::isAsyncReading() const {
    return false;
}

u32 MtStream::write(const void*, u32) {
    return 0;
}

u32 MtStream::getLength() {
    return 0;
}

u32 MtStream::seek(s32, MtStream::SEEK_ORIGIN) {
    return 0;
}

bool MtStream::isAsyncOperationSucceeded() const {
    return true;
}

const MtDTI& MtClipboardStream::getDTI() const {
    return MtClipboardStream::DTI;
}

const MtDTI& MtCipherStream::getDTI() const {
    return MtCipherStream::DTI;
}

const MtDTI& MtFileStream::getDTI() const {
    return MtFileStream::DTI;
}

const MtDTI& MtMemoryCachedStream::getDTI() const {
    return MtMemoryCachedStream::DTI;
}

const MtDTI& MtMemoryStream::getDTI() const {
    return MtMemoryStream::DTI;
}

u32 MtMemoryStream::getLength() {
    return mLength;
}

bool MtMemoryStream::isBufferOverflowed() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 28)) & 1u);
}

inline MtStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtStream::MyDTI MtStream::DTI("MtStream", &::MtObject::DTI, 8ul, 0u, 0u);

inline MtFileStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtFileStream::MyDTI MtFileStream::DTI("MtFileStream", &::MtStream::DTI, 16ul, 0u, 0u);

inline MtClipboardStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtClipboardStream::MyDTI MtClipboardStream::DTI("MtClipboardStream", &::MtStream::DTI, 16ul, 0u, 0u);

inline MtMemoryStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtMemoryStream::MyDTI MtMemoryStream::DTI("MtMemoryStream", &::MtStream::DTI, 40ul, 0u, 0u);

inline MtMemoryCachedStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtMemoryCachedStream::MyDTI MtMemoryCachedStream::DTI("MtMemoryCachedStream", &::MtStream::DTI, 48ul, 0u, 0u);

inline MtCipherStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCipherStream::MyDTI MtCipherStream::DTI("MtCipherStream", &::MtStream::DTI, 7576ul, 0u, 0u);

