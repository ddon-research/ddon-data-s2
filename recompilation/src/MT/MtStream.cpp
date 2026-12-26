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

const MtDTI& MtCipherStream::getDTI() const {
    return MtCipherStream::DTI;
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
    // Approximate from the ELF
    if (!isWritable()) {
        return;
    }
    if (mpStream == nullptr) {
        return;
    }
    if (mWindowPos < mEndPos) {
        if ((((mWindowPos + mWindowSize) < mEndPos) ? mWindowSize : (mEndPos - mWindowPos)) != 0) {
            if (mpBuffer != nullptr) {
                u32 encrypted_size = mCipher.encryptBF(mpBuffer, mpBuffer, ((mWindowPos + mWindowSize) < mEndPos) ? mWindowSize : (mEndPos - mWindowPos));
                mpStream->write(static_cast<const void*>(mpBuffer), encrypted_size);
                if (mpBuffer != nullptr) {
                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
                    mpBuffer = nullptr;
                    mpStream->flush();
                    u32 t0 = mpStream->getPosition();
                    mCurrentPos = t0;
                    mWindowPos = mCurrentPos;
                    mCipher.initializeBF();
                } else {
                    mpStream->flush();
                    u32 t0 = mpStream->getPosition();
                    mCurrentPos = t0;
                    mWindowPos = mCurrentPos;
                    mCipher.initializeBF();
                }
            } else {
                if (mpBuffer != nullptr) {
                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
                    mpBuffer = nullptr;
                    mpStream->flush();
                    u32 t0 = mpStream->getPosition();
                    mCurrentPos = t0;
                    mWindowPos = mCurrentPos;
                    mCipher.initializeBF();
                } else {
                    mpStream->flush();
                    u32 t0 = mpStream->getPosition();
                    mCurrentPos = t0;
                    mWindowPos = mCurrentPos;
                    mCipher.initializeBF();
                }
            }
        } else {
            if (mpBuffer != nullptr) {
                MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
                mpBuffer = nullptr;
                mpStream->flush();
                u32 t0 = mpStream->getPosition();
                mCurrentPos = t0;
                mWindowPos = mCurrentPos;
                mCipher.initializeBF();
            } else {
                mpStream->flush();
                u32 t0 = mpStream->getPosition();
                mCurrentPos = t0;
                mWindowPos = mCurrentPos;
                mCipher.initializeBF();
            }
        }
    } else {
        if (mpBuffer != nullptr) {
            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
            mpBuffer = nullptr;
            mpStream->flush();
            u32 t0 = mpStream->getPosition();
            mCurrentPos = t0;
            mWindowPos = mCurrentPos;
            mCipher.initializeBF();
        } else {
            mpStream->flush();
            u32 t0 = mpStream->getPosition();
            mCurrentPos = t0;
            mWindowPos = mCurrentPos;
            mCipher.initializeBF();
        }
    }
}

u32 MtCipherStream::read(void* buf, u32 bufsize) {
    // Approximate from the ELF
    u32 v2_0;
    if (!isReadable()) {
        v2_0 = 0;
    } else {
        if (mpStream == nullptr) {
            v2_0 = 0;
        } else {
            if (mpBuffer == nullptr) {
                void* t0 = MtMemory::mpAllocatorType[7]->memAlloc(mWindowSize, 16u);
                mpBuffer = static_cast<u8*>(t0);
                u32 t1 = mpStream->read(t0, mWindowSize);
                mCipher.decryptBF(mpBuffer, mpBuffer, t1);
            }
            u32 v1_0;
            u32 v1_4;
            u32 v1_11;
            void* v1_12;
            if ((mCurrentPos + ((mEndPos < (bufsize + mCurrentPos)) ? (mEndPos - mCurrentPos) : bufsize)) < (mWindowPos + mWindowSize)) {
                v1_0 = mWindowPos;
                v1_4 = mCurrentPos;
                v1_11 = (mEndPos < (bufsize + mCurrentPos)) ? (mEndPos - mCurrentPos) : bufsize;
                v1_12 = buf;
            } else {
                u32 v0_0 = mWindowPos;
                u32 v0_3 = mWindowSize;
                u32 v0_4 = mCurrentPos;
                u32 v0_10 = (mEndPos < (bufsize + mCurrentPos)) ? (mEndPos - mCurrentPos) : bufsize;
                for (void* v0_11 = buf;;) {
                    memcpy(v0_11, static_cast<const void*>(&mpBuffer[v0_4 - v0_0]), ((v0_0 * 1u) + v0_3) - v0_4);
                    mCurrentPos = ((v0_0 + v0_3) - v0_4) + mCurrentPos;
                    mWindowPos = mWindowSize + mWindowPos;
                    u32 t2 = mpStream->read(static_cast<void*>(mpBuffer), mWindowSize);
                    mCipher.decryptBF(mpBuffer, mpBuffer, t2);
                    if (((((v0_4 - v0_0) - v0_3) + v0_10) + mCurrentPos) >= (mWindowPos + mWindowSize)) {
                        v0_10 = (((v0_4 * 1u) - v0_0) - v0_3) + v0_10;
                        v0_11 = static_cast<char*>(v0_11) + (((v0_0 * 1u) + v0_3) - v0_4);
                        v0_0 = mWindowPos;
                        v0_3 = mWindowSize;
                        v0_4 = mCurrentPos;
                    } else {
                        v1_0 = mWindowPos;
                        v1_4 = mCurrentPos;
                        v1_11 = (((v0_4 * 1u) - v0_0) - v0_3) + v0_10;
                        v1_12 = static_cast<char*>(v0_11) + (((v0_0 * 1u) + v0_3) - v0_4);
                        break;
                    }
                }
            }
            if (v1_11 != 0) {
                memcpy(v1_12, static_cast<const void*>(&mpBuffer[v1_4 - v1_0]), v1_11);
                mCurrentPos = v1_11 + mCurrentPos;
            }
            v2_0 = (mEndPos < (bufsize + mCurrentPos)) ? (mEndPos - mCurrentPos) : bufsize;
        }
    }
    return v2_0;
}

u32 MtCipherStream::readAsync(void* buf, u32 bufsize) {
    return read(buf, bufsize);
}

void MtCipherStream::readWait() {
}

__attribute__((weak)) u32 MtCipherStream::write(const void* buf, u32 bufsize) {
    DDON_STUB("MtCipherStream::write")
    return {};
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

__attribute__((weak)) u32 MtCipherStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    DDON_STUB("MtCipherStream::seek")
    return {};
}

void MtCipherStream::skip(u32 size) {
    // Approximate from the ELF
    if (mpStream == nullptr) {
        return;
    }
    u32 t0 = mCurrentPos;
    if ((mWindowSize + mWindowPos) < (size + t0)) {
        if (mMode == 2) {
            flush();
            u32 t1 = mWindowSize;
            mWindowPos = (size + t0) - ((size + t0) % t1);
            MtStream* t2 = mpStream;
            t2->skip(((size + t0) - t2->getPosition()) - ((size + t0) % t1));
        } else {
            if (mMode == 1) {
                if (mpBuffer != nullptr) {
                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpBuffer));
                    mpBuffer = nullptr;
                    u32 t1 = mWindowSize;
                    mWindowPos = (size + t0) - ((size + t0) % t1);
                    MtStream* t2 = mpStream;
                    t2->skip(((size + t0) - t2->getPosition()) - ((size + t0) % t1));
                } else {
                    u32 t1 = mWindowSize;
                    mWindowPos = (size + t0) - ((size + t0) % t1);
                    MtStream* t2 = mpStream;
                    t2->skip(((size + t0) - t2->getPosition()) - ((size + t0) % t1));
                }
            } else {
                u32 t1 = mWindowSize;
                mWindowPos = (size + t0) - ((size + t0) % t1);
                MtStream* t2 = mpStream;
                t2->skip(((size + t0) - t2->getPosition()) - ((size + t0) % t1));
            }
        }
    }
    mCurrentPos = size + t0;
}

MtObject* MtCipherStream::MyDTI::newInstance() const {
    return new (16u) MtCipherStream;
}

const MtDTI& MtClipboardStream::getDTI() const {
    return MtClipboardStream::DTI;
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

MtMemoryCachedStream* MtClipboardStream::mMCStream;

MtObject* MtClipboardStream::MyDTI::newInstance() const {
    return new (16u) MtClipboardStream;
}

const MtDTI& MtFileStream::getDTI() const {
    return MtFileStream::DTI;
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

bool MtFileStream::isAsyncReadable() {
    if (mpFile != nullptr) {
        return mpFile->isAsyncReadable();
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

MtObject* MtFileStream::MyDTI::newInstance() const {
    return new (16u) MtFileStream;
}

const MtDTI& MtMemoryCachedStream::getDTI() const {
    return MtMemoryCachedStream::DTI;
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

__attribute__((weak)) void MtMemoryCachedStream::flush() {
    DDON_STUB("MtMemoryCachedStream::flush")
    /* stub */
}

u32 MtMemoryCachedStream::read(void* ptr, u32 bytes) {
    // Approximate from the ELF
    u32 v2_0;
    if (!isReadable()) {
        v2_0 = 0;
    } else {
        if (mBuffer == nullptr) {
            v2_0 = 0;
        } else {
            u32 remains;
            u32 v1_0;
            u32 v1_4;
            void* v1_10;
            u32 v1_11;
            if ((mSeekPt + ((mEndPos < (bytes + mSeekPt)) ? (mEndPos - mSeekPt) : bytes)) >= (mLength + mWindowPos)) {
                u32 v0_0 = mWindowPos;
                u8* v0_1 = mBuffer;
                u32 v0_3 = mLength;
                u32 v0_4 = mSeekPt;
                void* v0_10 = ptr;
                u32 v0_11 = (mEndPos < (bytes + mSeekPt)) ? (mEndPos - mSeekPt) : bytes;
                remains = (mEndPos < (bytes + mSeekPt)) ? (mEndPos - mSeekPt) : bytes;
                for (;;) {
                    memcpy(v0_10, static_cast<const void*>(&v0_1[v0_4 - v0_0]), ((v0_0 * 1u) + v0_3) - v0_4);
                    seek(static_cast<s32>((v0_0 + v0_3) - v0_4), ORG_CURRENT);
                    if (((((v0_4 - v0_0) - v0_3) + v0_11) + mSeekPt) < (mLength + mWindowPos)) {
                        v1_0 = mWindowPos;
                        v1_4 = mSeekPt;
                        v1_10 = static_cast<char*>(v0_10) + (((v0_0 * 1u) + v0_3) - v0_4);
                        v1_11 = (((v0_4 * 1u) - v0_0) - v0_3) + v0_11;
                        break;
                    } else {
                        v0_1 = mBuffer;
                        v0_10 = static_cast<char*>(v0_10) + (((v0_0 * 1u) + v0_3) - v0_4);
                        v0_11 = (((v0_4 * 1u) - v0_0) - v0_3) + v0_11;
                        v0_0 = mWindowPos;
                        v0_3 = mLength;
                        v0_4 = mSeekPt;
                    }
                }
            } else {
                v1_0 = mWindowPos;
                v1_4 = mSeekPt;
                v1_10 = ptr;
                v1_11 = (mEndPos < (bytes + mSeekPt)) ? (mEndPos - mSeekPt) : bytes;
                remains = (mEndPos < (bytes + mSeekPt)) ? (mEndPos - mSeekPt) : bytes;
            }
            if (v1_11 != 0) {
                memcpy(v1_10, static_cast<const void*>(&mBuffer[v1_4 - v1_0]), v1_11);
                seek(static_cast<s32>(v1_11), ORG_CURRENT);
            }
            v2_0 = remains;
        }
    }
    return v2_0;
}

u32 MtMemoryCachedStream::write(const void* ptr, u32 bytes) {
    // Approximate from the ELF
    u32 v2_0;
    if (!isWritable()) {
        v2_0 = 0;
    } else {
        if (mBuffer == nullptr) {
            mBuffer = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(mLength, 16u));
            seek(0, ORG_CURRENT);
        }
        u32 v0_0 = mWindowPos;
        u32 v0_1 = bytes + mSeekPt;
        u32 v0_2 = mLength + mWindowPos;
        u32 v0_3 = mLength;
        u32 v0_5 = mSeekPt;
        u32 v0_10 = bytes;
        const void* v0_11 = ptr;
        for (;;) {
            if (v0_1 < v0_2) {
                break;
            } else {
                memcpy(static_cast<void*>(&mBuffer[v0_5 - v0_0]), v0_11, ((v0_0 * 1u) + v0_3) - v0_5);
                mEndPos = (mEndPos < (((v0_0 + v0_3) - v0_5) + mSeekPt)) ? (((v0_0 + v0_3) - v0_5) + mSeekPt) : mEndPos;
                seek(static_cast<s32>((v0_0 + v0_3) - v0_5), ORG_CURRENT);
                v0_1 = (((v0_5 - v0_0) - v0_3) + v0_10) + mSeekPt;
                v0_2 = mLength + mWindowPos;
                v0_10 = (((v0_5 * 1u) - v0_0) - v0_3) + v0_10;
                v0_11 = static_cast<const char*>(v0_11) + (((v0_0 * 1u) + v0_3) - v0_5);
                v0_0 = mWindowPos;
                v0_3 = mLength;
                v0_5 = mSeekPt;
            }
        }
        if (v0_10 != 0) {
            memcpy(static_cast<void*>(&mBuffer[v0_5 - v0_0]), v0_11, v0_10);
            mEndPos = (mEndPos < (v0_10 + mSeekPt)) ? (v0_10 + mSeekPt) : mEndPos;
            seek(static_cast<s32>(v0_10), ORG_CURRENT);
        }
        v2_0 = bytes;
    }
    return v2_0;
}

__attribute__((weak)) u32 MtMemoryCachedStream::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    DDON_STUB("MtMemoryCachedStream::seek")
    return {};
}

void MtMemoryCachedStream::setLength(u32 length) {
    mEndPos = (mEndPos < length) ? mEndPos : length;
}

u32 MtMemoryCachedStream::getLength() {
    return mEndPos;
}

MtObject* MtMemoryCachedStream::MyDTI::newInstance() const {
    return new (16u) MtMemoryCachedStream;
}

const MtDTI& MtMemoryStream::getDTI() const {
    return MtMemoryStream::DTI;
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

u32 MtMemoryStream::getLength() {
    return mLength;
}

void* MtMemoryStream::getBuffer() {
    return static_cast<void*>(mBuffer);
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

bool MtMemoryStream::isBufferOverflowed() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 28)) & 1u);
}

MtObject* MtMemoryStream::MyDTI::newInstance() const {
    return new (16u) MtMemoryStream(4096u, MODE_WRITE | MODE_EXPAND, nullptr);
}

const MtDTI& MtStream::getDTI() const {
    return MtStream::DTI;
}

void* MtStream::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtStream::DTI)->memAlloc(sz, align, MtStream::DTI.mID);
}

void MtStream::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtStream::DTI)->memFree(p_addr);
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

bool MtStream::isAsyncOperationSucceeded() const {
    return true;
}

MtObject* MtStream::MyDTI::newInstance() const {
    return new (16u) MtStream;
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

