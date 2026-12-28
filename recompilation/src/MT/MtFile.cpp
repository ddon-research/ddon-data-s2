// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <_pthread.h>
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MtFile.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtFilePath.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtString.h"
#include "MtSynchronize.h"
#include "MtTime.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MT_CHAR MtFile::mCurrentPath[1024];

MtFile::FileError MtFile::mLastError;

MT_CHAR MtFile::mCachePath[1024];

MtFile::DLC_CLOSE_FUNC MtFile::mpDLCcloseFunc;

MtObject* MtFile::FileInfo::MyDTI::newInstance() const {
    return new (16u) MtFile::FileInfo;
}

MtFile::FileInfo::FileInfo() {
    mLastWrite.mTime = 0;
    mLastAccess.mTime = 0;
    mCreation.mTime = 0;
    mFindHandle = -1;
    mFindReadSize = 0;
    mFindReadPos = 0;
    mLastErrorCode = 0;
    mpFindBuffer = nullptr;
    mStatBlockSize = 0;
}

MtFile::FileInfo::~FileInfo() {
    if (mFindHandle == -1) {
        return;
    }
    if (mpFindBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mpFindBuffer));
        mpFindBuffer = nullptr;
    }
    mLastErrorCode = sceKernelClose(mFindHandle);
    mFindHandle = -1;
}

MT_CTSTR MtFile::FileInfo::getFileType() const {
    if (mAttr & ATTR_DIRECTORY) {
        return "Folder";
    }
    MT_CTSTR str = mName;
    u32 len = mName.length();
    s32 p = -1;
    for (u32 i = 0; i < len; ++i) {
        if (str[i] == '.') {
            p = i;
            break;
        }
    }
    if (p > 0) {
        return str + p + 1;
    }
    return "";
}

void MtFile::FileInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSize", &mSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "Type", reinterpret_cast<MT_MFUNC>(&::MtFile::FileInfo::getFileType), reinterpret_cast<MT_MFUNC>(&::MtFile::FileInfo::setFileType), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCreation", &mCreation, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLastAccess", &mLastAccess, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLastWrite", &mLastWrite, 1u, 0u);
}

void MtFile::FileInfo::setFileType(MT_CTSTR) {
}

MtUI* MtFile::FileInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtFile::RealPath::RealPath(MT_CTSTR path) {
    mNullPath = true;
    u32 offset = 0;
    DRIVETYPE dtype = DRIVETYPE_HOME;
    mpPathDriveTypeFunc(path, dtype, offset, mPath);
    MT_CHAR* dst = mPath + strlen(mPath);
    const MT_CHAR* src = path + offset;
    while (*src != '\0') {
        if (*src == '\\') {
            *dst = '/';
        } else {
            *dst = *src;
        }
        src++;
        dst++;
    }
    *dst = '\0';
    MT_CTSTR pRef = mPath;
    if (strncasecmp(pRef, "\\\\", 2) == 0) {
        pRef = &mPath[2];
    }
    bool hasDuplicatedBackslash = false;
    const size_t len = strlen(pRef);
    for (size_t i = 0; i < len; i++) {
        const char c = pRef[i];
        const char cn = pRef[i + 1];
        if ((c == '\\' && cn == '\\') || (c == '\\' && cn == '/') || (c == '/' && cn == '\\') || (c == '/' && cn == '/')) {
            hasDuplicatedBackslash = true;
            break;
        }
    }
    if (hasDuplicatedBackslash) {
        mPath[0] = '\0';
    }
}

MtObject* MtFile::MyDTI::newInstance() const {
    return new (16u) MtFile(nullptr, MtFile::MODE_UNDEFINED);
}

void* MtFile::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtFile::DTI)->memAlloc(sz, align, MtFile::DTI.mID);
}

void* MtFile::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtFile::DTI)->memAlloc(sz, align, MtFile::DTI.mID);
}

void MtFile::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(MtFile::DTI)->memFree(p_addr);
}

bool MtFile::createDirectoryEx(MT_CTSTR dpath) {
    MtFilePath fpath(dpath);
    MT_CHAR path[512];
    bool cd;
    do {
        cd = false;
        strcpy(path, fpath.mDir);
        s32 len = strlen(path);
        while (len > 0) {
            if (createDirectory(path)) {
                cd = true;
                break;
            }
            while (len > 0) {
                if (path[--len] == '\\') {
                    path[len] = '\0';
                    break;
                }
            }
        }
    } while (cd);
    return true;
}

bool MtFile::createDirectory(MT_CTSTR path) {
    s32 ret = ::sceKernelMkdir(RealPath(path), SCE_KERNEL_S_IRWXU);
    mLastError = ret;
    return ret >= 0;
}

bool MtFile::removeDirectory(MT_CTSTR path) {
    s32 ret = sceKernelRmdir(RealPath(path));
    mLastError = ret;
    return ret >= 0;
}

bool MtFile::removeDirectoryEx(MT_CTSTR path) {
    MT_CHAR spath[1024];
    bool err = true;
    if (!isExist(path)) {
        return true;
    }
    MtFile::FileInfo info;
    sprintf(spath, "%s\\*", path);
    if (findFile(info, spath)) {
        MT_CTSTR name = info.getName();
        if (name[0] != '.') {
            sprintf(spath, "%s\\%s", path, name);
            if (info.isDirectory()) {
                removeDirectoryEx(spath);
            } else {
                remove(spath);
            }
        }
        while (findFile(info, nullptr)) {
            name = info.getName();
            if (name[0] != '.') {
                sprintf(spath, "%s\\%s", path, name);
                if (info.isDirectory()) {
                    removeDirectoryEx(spath);
                } else {
                    remove(spath);
                }
            }
        }
    }
    if (isExist(path)) {
        info.close();
        removeDirectory(path);
    } else {
        err = false;
    }
    return err;
}

bool MtFile::isExist(MT_CTSTR path) {
    s32 ret = sceKernelCheckReachability(RealPath(path));
    mLastError = ret;
    return ret >= 0;
}

__attribute__((weak)) bool MtFile::findFile(MtFile::FileInfo& info, MT_CTSTR start) {
    DDON_STUB("MtFile::findFile")
    return {};
}

bool MtFile::remove(MT_CTSTR path) {
    s32 ret = sceKernelUnlink(RealPath(path));
    mLastError = ret;
    return ret >= 0;
}

bool MtFile::move(MT_CTSTR srcpath, MT_CTSTR dstpath) {
    if (getDriveType(srcpath) == getDriveType(dstpath)) {
        s32 ret = sceKernelRename(RealPath(srcpath), RealPath(dstpath));
        mLastError = ret;
        if (ret < 0) {
            return false;
        }
    } else {
        if (!copy(srcpath, dstpath)) {
            return false;
        }
        if (!remove(srcpath)) {
            return false;
        }
    }
    return true;
}

u32 MtFile::getDriveType(MT_CTSTR path) {
    MtFile::DRIVETYPE type = DRIVETYPE_HOME;
    u32 offset = 0;
    u32 src_offset = 0;
    do {
        mpPathDriveTypeFunc(path + offset, type, src_offset, nullptr);
        offset += src_offset;
    } while (type == DRIVETYPE_ABS);
    return type;
}

__attribute__((weak)) bool MtFile::copy(MT_CTSTR src, MT_CTSTR dst) {
    DDON_STUB("MtFile::copy")
    return {};
}

MT_CTSTR MtFile::getCurrentPath() {
    return MtFile::mCurrentPath;
}

void MtFile::setCurrentPath(MT_CTSTR path) {
    strcpy(MtFile::mCurrentPath, path);
}

bool MtFile::isReadable() {
    return isReadableMode(mMode);
}

__attribute__((weak)) u32 MtFile::length() {
    DDON_STUB("MtFile::length")
    return {};
}

u32 MtFile::read(void* out, u32 bytes) {
    if (mMode == MODE_READ_ASYNC) {
        readWait();
        if (mSeekPt + bytes > mSize) {
            bytes = mSize - mSeekPt;
        }
        if (bytes != 0) {
            ssize_t ret = sceKernelRead(mHandle, out, bytes);
            if (ret < 0) {
                mLastError = ret;
                bytes = 0;
            } else {
                mLastError = 0;
                bytes = ret;
            }
        }
        mSeekPt += bytes;
        return bytes;
    }
    u64 readbytes = 0;
    if (mSeekPt + bytes > mSize) {
        bytes = mSize - mSeekPt;
    }
    mAsyncRequestedSize = bytes;
    if (isReadable()) {
        ssize_t ret = sceKernelRead(mHandle, out, bytes);
        if (ret < 0) {
            mLastError = ret;
        } else {
            mLastError = 0;
            readbytes = ret;
        }
        mSeekPt += readbytes;
    }
    mAsyncTransferredSize = readbytes;
    return readbytes;
}

MtFile::MtFile(MT_CTSTR path, MtFile::MODE mode) {
    mHandle = -1;
    mMode = MODE_UNDEFINED;
    mPath[0] = 0;
    mSeekPt = 0;
    mSize = 0;
    mDLCHandle = 0xFFFFFFFF;
    mAsyncExec = false;
    if (path != nullptr) {
        this->MtFile::open(path, mode, false);
    }
    mLastErrorCode = 0;
}

MtFile::~MtFile() {
    MtFile::close();
}

bool MtFile::checkAcceptableName(MT_CTSTR filename, MT_CTSTR findName) {
    if (strcmp(findName, "*") == 0) {
        return true;
    }
    MT_STR name = const_cast<MT_STR>(filename);
    MT_STR find = const_cast<MT_STR>(findName);
    if (*find == '\0' && *name == '\0') {
        return true;
    }
    switch (*find) {
    case '*':
        return checkAcceptableName(name, find + 1) || (*name != '\0' && checkAcceptableName(name + 1, find));
    case '?':
        return *name != '\0' && checkAcceptableName(name + 1, find + 1);
    default:
        return *name == *find && checkAcceptableName(name + 1, find + 1);
    }
}

bool MtFile::open(MT_CTSTR path, MtFile::MODE mode, bool interrupt) {
    close();
    s32 openflags;
    switch (mode) {
    case MODE_READ:
        openflags = SCE_KERNEL_O_RDONLY;
        break;
    case MODE_READ_ASYNC:
        openflags = SCE_KERNEL_O_RDONLY;
        break;
    case MODE_WRITE:
        openflags = SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC;
        break;
    case MODE_WRITE_APPEND:
        openflags = SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT;
        break;
    case MODE_READ_WRITE:
        openflags = SCE_KERNEL_O_RDWR | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC;
        break;
    case MODE_READ_WRITE_APPEND:
        openflags = SCE_KERNEL_O_RDWR | SCE_KERNEL_O_CREAT;
        break;
    default:
        mHandle = -1;
        return false;
    }
    strcpy(mPath, path);
    RealPath realpath(path);
    s32 ret = sceKernelOpen(realpath, openflags, openflags == SCE_KERNEL_O_RDONLY ? 0555 : 0777);
    mLastErrorCode = ret;
    if (ret < 0) {
        mHandle = -1;
        mPath[0] = '\0';
        return false;
    }
    mHandle = ret;
    mMode = mode;
    mSize = 0;
    mSeekPt = 0;
    SceKernelStat status;
    ret = sceKernelFstat(mHandle, &status);
    mLastError = ret;
    if (ret < 0) {
        return false;
    }
    mSize = status.st_size;
    return true;
}

u32 MtFile::write(const void* in, u32 bytes) {
    if (mDLCHandle == 0xFFFFFFFFu) {
        ssize_t writebytes = sceKernelWrite(mHandle, in, bytes);
        MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(writebytes & (writebytes >> 63)));
        u32 t0 = mSeekPt;
        mSeekPt = t0 + ((writebytes <= -1l) ? 0u : static_cast<unsigned int>(writebytes));
        if (mSize < mSeekPt) {
            mSize = mSeekPt;
        }
        return static_cast<unsigned int>((writebytes <= -1l) ? 0l : writebytes);
    } else {
        return 0;
    }
}

void MtFile::setLength(u32 len) {
    if (mDLCHandle != 0xFFFFFFFFu) {
        return;
    }
    mLastErrorCode = sceKernelFtruncate(mHandle, len);
}

bool MtFile::isReadableMode(MtFile::MODE mode) {
    return mode == MODE_READ || mode == MODE_READ_ASYNC || mode == MODE_READ_WRITE || mode == MODE_READ_WRITE_APPEND;
}

bool MtFile::isWritableMode(MtFile::MODE mode) {
    return static_cast<unsigned int>(mode - 19) <= 3;
}

bool MtFile::isAsyncReadableMode(MtFile::MODE mode) {
    return mode == MODE_READ_ASYNC;
}

void MtFile::close() {
    if (mDLCHandle != INVALID_DLC_HANDLE) {
        mpDLCcloseFunc(mDLCHandle);
        mDLCHandle = INVALID_DLC_HANDLE;
    }
    if (mHandle != -1) {
        readWait();
        s32 ret = sceKernelClose(mHandle);
        mLastErrorCode = ret;
    }
    mHandle = -1;
    mPath[0] = '\0';
    mMode = MODE_UNDEFINED;
    mSize = 0;
    mSeekPt = 0;
}

void MtFile::readWait() {
    if (mMode != MODE_READ_ASYNC) {
        return;
    }
    if (!mAsyncExec) {
        return;
    }
    if (static_cast<unsigned long>(mAsyncContextHandle) <= 2) {
        sceKernelWaitSema(MtFile::mAsyncThreadPool.mContext[mAsyncContextHandle].mDoneHandle, 1, static_cast<SceKernelUseconds*>(nullptr));
    }
    mAsyncExec = false;
}

bool MtFile::isAsyncReading() const {
    return mAsyncExec;
}

u32 MtFile::readAsync(void* out, u32 bytes) {
    if (mMode != MODE_READ_ASYNC) {
        mAsyncRequestedSize = bytes;
        mAsyncTransferredSize = read(out, bytes);
        return mAsyncTransferredSize;
    }
    readWait();
    if (mSeekPt + bytes > mSize) {
        u32 over = mSeekPt + bytes - mSize;
        if (over > bytes) {
            over = bytes;
        }
        bytes -= over;
    }
    if (bytes != 0) {
        mAsyncSeekPt = mSeekPt;
        mAsyncDist = out;
        mAsyncRequestedSize = bytes;
        mAsyncContextHandle = mAsyncThreadPool.requestReadAsync(this);
        mAsyncExec = true;
    }
    mSeekPt += bytes;
    return bytes;
}

u32 MtFile::seek(s32 offset, MtFile::SEEKBASE base) {
    if (base != SEEKBASE_END) {
        if (base == SEEKBASE_CUR) {
            u32 t0 = mSeekPt;
            mSeekPt = (mSize < (offset + t0)) ? mSize : (offset + t0);
            if (mMode == MODE_READ_ASYNC) {
                readWait();
                ssize_t pos = sceKernelLseek(mHandle, mSeekPt, 0);
                if (pos > -1l) {
                    MtFile::mLastError = 0;
                    return static_cast<unsigned int>(pos);
                } else {
                    MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                    return 0;
                }
            } else {
                ssize_t pos = sceKernelLseek(mHandle, (mSize < (offset + t0)) ? mSize : (offset + t0), 0);
                if (pos > -1l) {
                    MtFile::mLastError = 0;
                    return static_cast<unsigned int>(pos);
                } else {
                    MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                    return 0;
                }
            }
        } else {
            if (base == SEEKBASE_SET) {
                if (offset > -1) {
                    if (mSize >= static_cast<unsigned int>(offset)) {
                        mSeekPt = static_cast<u32>(offset);
                        if (mMode == MODE_READ_ASYNC) {
                            readWait();
                            ssize_t pos = sceKernelLseek(mHandle, mSeekPt, 0);
                            if (pos > -1l) {
                                MtFile::mLastError = 0;
                                return static_cast<unsigned int>(pos);
                            } else {
                                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                                return 0;
                            }
                        } else {
                            ssize_t pos = sceKernelLseek(mHandle, static_cast<unsigned int>(offset), 0);
                            if (pos > -1l) {
                                MtFile::mLastError = 0;
                                return static_cast<unsigned int>(pos);
                            } else {
                                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                                return 0;
                            }
                        }
                    } else {
                        mSeekPt = mSize;
                        if (mMode == MODE_READ_ASYNC) {
                            readWait();
                            ssize_t pos = sceKernelLseek(mHandle, mSeekPt, 0);
                            if (pos > -1l) {
                                MtFile::mLastError = 0;
                                return static_cast<unsigned int>(pos);
                            } else {
                                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                                return 0;
                            }
                        } else {
                            ssize_t pos = sceKernelLseek(mHandle, mSize, 0);
                            if (pos > -1l) {
                                MtFile::mLastError = 0;
                                return static_cast<unsigned int>(pos);
                            } else {
                                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                                return 0;
                            }
                        }
                    }
                } else {
                    mSeekPt = 0;
                    if (mMode == MODE_READ_ASYNC) {
                        readWait();
                        ssize_t pos = sceKernelLseek(mHandle, mSeekPt, 0);
                        if (pos > -1l) {
                            MtFile::mLastError = 0;
                            return static_cast<unsigned int>(pos);
                        } else {
                            MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                            return 0;
                        }
                    } else {
                        ssize_t pos = sceKernelLseek(mHandle, 0l, 0);
                        if (pos > -1l) {
                            MtFile::mLastError = 0;
                            return static_cast<unsigned int>(pos);
                        } else {
                            MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                            return 0;
                        }
                    }
                }
            } else {
                return 0;
            }
        }
    } else {
        mSeekPt = (static_cast<unsigned int>(offset) < mSize) ? (mSize - offset) : 0u;
        if (mMode == MODE_READ_ASYNC) {
            readWait();
            ssize_t pos = sceKernelLseek(mHandle, mSeekPt, 0);
            if (pos > -1l) {
                MtFile::mLastError = 0;
                return static_cast<unsigned int>(pos);
            } else {
                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                return 0;
            }
        } else {
            ssize_t pos = sceKernelLseek(mHandle, (static_cast<unsigned int>(offset) < mSize) ? (mSize - offset) : 0u, 0);
            if (pos > -1l) {
                MtFile::mLastError = 0;
                return static_cast<unsigned int>(pos);
            } else {
                MtFile::mLastError = static_cast<FileError>(static_cast<unsigned int>(pos));
                return 0;
            }
        }
    }
}

u32 MtFile::getPosition() {
    return mSeekPt;
}

bool MtFile::isAsyncReadable() {
    return isAsyncReadableMode(mMode);
}

bool MtFile::isWritable() {
    return isWritableMode(mMode);
}

void MtFile::setCachePath(MT_CTSTR path) {
    strcpy(MtFile::mCachePath, path);
}

MtFile::AsyncThreadPool::AsyncThreadPool() {
    ScePthreadAttr attr;
    scePthreadAttrInit(&attr);
    scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_JOINABLE);
    scePthreadAttrSetstacksize(&attr, 0x10000);
    scePthreadAttrSetaffinity(&attr, 0xe);
    for (u32 i = 0; i < PoolNum; ++i) {
        Context* pctxt = &mContext[i];
        pctxt->mbUsed = false;
        pctxt->mbExit = false;
        pctxt->mpFile = nullptr;
        sceKernelCreateSema(&pctxt->mWaitHandle, "Wait", 0, 0, 1, nullptr);
        sceKernelCreateSema(&pctxt->mDoneHandle, "Done", 0, 0, 1, nullptr);
        scePthreadCreate(&pctxt->mThreadHandle, &attr, readAsyncProc, pctxt, "readAsyncThread");
    }
    scePthreadAttrDestroy(&attr);
}

void* MtFile::AsyncThreadPool::readAsyncProc(void* pArg) {
    Context* pctxt = static_cast<Context*>(pArg);
    for (;;) {
        sceKernelWaitSema(pctxt->mWaitHandle, 1, nullptr);
        if (pctxt->mbExit) {
            break;
        }
        MtFile* pFile = pctxt->mpFile;
        void* out = pFile->mAsyncDist;
        ssize_t readbytes = sceKernelRead(pFile->mHandle, out, pFile->mAsyncRequestedSize);
        MtFile::mLastError = static_cast<FileError>(readbytes < 0 ? readbytes : 0);
        pFile->mAsyncTransferredSize = static_cast<u32>(readbytes);
        pctxt->mbUsed = false;
        sceKernelSignalSema(pctxt->mDoneHandle, 1);
    }
    scePthreadExit(nullptr);
    return nullptr;
}

MtFile::AsyncThreadPool::~AsyncThreadPool() {
    for (u32 i = 0; i < PoolNum; ++i) {
        mContext[i].mbExit = true;
        sceKernelSignalSema(mContext[i].mWaitHandle, 1);
    }
    for (u32 i = 0; i < PoolNum; ++i) {
        scePthreadJoin(mContext[i].mThreadHandle, nullptr);
    }
    for (u32 i = 0; i < PoolNum; ++i) {
        sceKernelDeleteSema(mContext[i].mWaitHandle);
        sceKernelDeleteSema(mContext[i].mDoneHandle);
    }
}

const MtDTI& MtFile::getDTI() const {
    return MtFile::DTI;
}

u32 MtFile::getAsyncTransferredSize() const {
    return mAsyncTransferredSize;
}

const MtDTI& MtFile::FileInfo::getDTI() const {
    return MtFile::FileInfo::DTI;
}

inline MtFile::FileInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtFile::FileInfo::MyDTI MtFile::FileInfo::DTI("MtFile::FileInfo", &::MtObject::DTI, 2144ul, 0u, 0u);

inline MtFile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtFile::MyDTI MtFile::DTI("MtFile", &::MtObject::DTI, 1096ul, 0u, 0u);

inline s32 MtFile::AsyncThreadPool::requestReadAsync(MtFile* pfile) {
    mCS.lock();
    s32 t1 = -1;
    for (u32 t2 = 0; t2 < PoolNum; ++t2) {
        if (!mContext[t2].mbUsed) {
            mContext[t2].mbUsed = true;
            mContext[t2].mpFile = pfile;
            sceKernelSignalSema(mContext[t2].mWaitHandle, 1);
            t1 = t2;
            break;
        }
    }
    mCS.unlock();
    return t1;
}

inline void MtFile::FileInfo::close() {
    if (mFindHandle != -1) {
        if (mpFindBuffer != nullptr) {
            MtMemory::mpAllocatorType[7]->memFree(mpFindBuffer);
            mpFindBuffer = nullptr;
        }
        mLastErrorCode = sceKernelClose(mFindHandle);
        mFindHandle = -1;
    }
}

