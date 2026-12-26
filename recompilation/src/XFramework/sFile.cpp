// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <sceerror.h>
#include <string.h>
#include "sFile.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../generated/shared/app_content.h"
#include "cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAppContentDownloadDataFormat(const SceAppContentMountPoint*);
using SceAppContentTemporaryDataOption = unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAppContentTemporaryDataMount2(SceAppContentTemporaryDataOption, SceAppContentMountPoint*);

const MtDTI& sFile::getDTI() const {
    return sFile::DTI;
}

void* sFile::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sFile::DTI)->memAlloc(sz, align, sFile::DTI.mID);
}

sFile::~sFile() {
}

bool sFile::mountTemp() {
    s32 ret;
    SceAppContentMountPoint mountPoint;
    ret = ::sceAppContentTemporaryDataMount2(1 << 0, &mountPoint);
    if (ret != 0) {
        return false;
    }
    ret = ::sceKernelCheckReachability(mountPoint.data);
    if (ret != 0) {
        return false;
    }
    mTempMountPath = mountPoint.data;
    return true;
}

void sFile::formatDownload() {
    if (mDownloadMount) {
        SceAppContentMountPoint mountPoint;
        strncpy(mountPoint.data, mDownloadMountPath, sizeof(mountPoint.data) - 1);
        const s32 ret = ::sceAppContentDownloadDataFormat(&mountPoint);
        if (ret == SCE_OK) {
            getDownloadFreeSize();
        }
    }
}

__attribute__((weak)) void sFile::getDriveType(MT_CTSTR path, MtFile::DRIVETYPE& dst_dtype, u32& dst_srcprefixoffset, MT_STR dest_nativemountprefix) {
    DDON_STUB("sFile::getDriveType")
    /* stub */
}

void sFile::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Export Logs", static_cast<MT_MFUNC>(&::sFile::exportLogs), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Format /download0", static_cast<MT_MFUNC>(&::sFile::formatDownload), 10u);
}

void sFile::exportLogs() {
}

bool sFile::isDownloadFile(MT_CTSTR path) {
    bool ret = false;
    if (mpInstance->mIsSwitchDownloadDrive) {
        bool isExtract = false;
        if (mpInstance->mpDownloadDriveExtractFolder != nullptr) {
            for (u32 i = 0; i < mpInstance->mDownloadDriveExtractFolderNum && !isExtract; i++) {
                if (strstr(path, mpInstance->mpDownloadDriveExtractFolder[i]) != nullptr) {
                    isExtract = true;
                }
            }
        }
        if (!isExtract && mpInstance->mpDownloadDriveFolder != nullptr) {
            for (u32 i = 0; i < mpInstance->mDownloadDriveFolderNum && !ret; i++) {
                if (strstr(path, mpInstance->mpDownloadDriveFolder[i]) != nullptr) {
                    ret = true;
                }
            }
        }
    }
    if (mpInstance->mIsDownloadAreaFilePriority) {
        if (sceKernelCheckReachability(RealPath(path).getPath()) >= SCE_OK) {
            ret = true;
        }
    }
    return ret;
}

inline sFile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sFile::MyDTI sFile::DTI("sFile", &::cSystem::DTI, 128ul, 0u, 0u);

sFile* sFile::mpInstance;

MtObject* sFile::MyDTI::newInstance() const {
    return new (16u) sFile("TEST00000");
}

sFile::RealPath::RealPath(MT_CTSTR path) {
    mNullPath = true;
    strncpy(mPath, mpInstance->mDownloadMountPath, sizeof(mPath));
    const MT_CHAR* src = path;
    MT_CHAR* dst = mPath + strlen(mPath);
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
    if (strncasecmp(mPath, "\\\\", 2) == 0) {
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

inline size_t sFile::getDownloadFreeSize() {
    // unproven
    extern s32 appContentDownloadDataGetAvailableSpaceKb(const SceAppContentMountPoint*, size_t*) __asm__("sceAppContentDownloadDataGetAvailableSpaceKb");
    if (!mDownloadMount) {
        return 0;
    }
    SceAppContentMountPoint t1;
    strncpy(t1.data, mDownloadMountPath, sizeof(t1.data) - 1);
    size_t t2 = 0;
    appContentDownloadDataGetAvailableSpaceKb(&t1, &t2);
    return t2;
}

