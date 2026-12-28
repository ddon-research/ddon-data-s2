// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <_kernel.h>
#include <algorithm>
#include <common_dialog.h>
#include <kernel.h>
#include <libsysmodule.h>
#include <save_data/save_data_error.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sSavedata.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "../MT/MtThread.h"
#include "cSystem.h"
#include "sUserManager.h"
#include "../generated/shared/save_data.h"
#include "../generated/shared/save_data_dialog.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sSavedata::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSavedata::MyDTI sSavedata::DTI("sSavedata", &::cSystem::DTI, 5312ul, 0u, 0u);

sSavedata* sSavedata::mpInstance;

MtObject* sSavedata::MyDTI::newInstance() const {
    return new (16u) sSavedata;
}

sSavedata::sSavedata() {
    mpInstance = this;
    mOpMode = OPMODE_NONE;
    mState = STATE_IDLE;
    mResult = RESULT_OK;
    mpData = nullptr;
    mDataSize = 0;
    mHdr.systemVersion = SYSTEM_VERSION;
    mHdr.appVersion = 0;
    mHdr.labelSize = 0;
    mHdr.reserved = 0;
    mSavedataVersion = INVALID_VERSION;
    mKeyTableNum = 0;
    mThroughRunning = false;
    mOverWrite = false;
    init();
}

void sSavedata::init() {
    extern s32 saveDataInitialize(const void*) __asm__("sceSaveDataInitialize");
    saveDataInitialize(nullptr);
    sceSysmoduleLoadModule(SCE_SYSMODULE_SAVE_DATA_DIALOG);
    sceCommonDialogInitialize();
    mIconPath = "\\icon\\PS4\\save_data\\icon.png";
    mNewItemIconPath = "\\icon\\PS4\\save_data\\new_icon.png";
    mUserId = 0;
    mTitleId = nullptr;
    mFingerprint = nullptr;
    mSaveDataDirName = "SAVEDATA";
    mSaveDataFileName = "SYSTEM.DAT";
    mParamTitle = "save data title";
    mParamSubTitle = "save data subtitle";
    mParamDetail = "save data detail";
    mNewItemTitle = "new save data title";
    mIcon.buf = nullptr;
    mIcon.bufSize = 0;
    mIcon.dataSize = 0;
    mNewItemIcon.buf = nullptr;
    mNewItemIcon.bufSize = 0;
    mNewItemIcon.dataSize = 0;
    mStorageThread.resume();
    mListSaveCanCreateNum = 1023u;
}

sSavedata::~sSavedata() {
    while (mState != STATE_IDLE) {
        sceKernelUsleep(1000);
    }
    mStorageThread.setTask(cStorageThread::T_TERMINATE);
    final();
    mpInstance = nullptr;
}

void sSavedata::move() {
}

void sSavedata::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sSavedata::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

sSavedata::RESULT sSavedata::beginSave() {
    if (mState != 0) {
        return 8;
    } else {
        return beginSaveMain(sSavedata::cStorageThread::T_SAVE);
    }
}

sSavedata::RESULT sSavedata::beginSaveMain(sSavedata::cStorageThread::PROCESS_TASK task) {
    RESULT b5_7;
    if (mThroughRunning) {
        mResult = 0;
        b5_7 = 0;
    } else {
        mState = 1;
        mResult = 0;
        mHdr.labelSize = static_cast<u32>(mKeyTableNum * 8);
        unsigned int v2_0;
        if (mKeyTableNum == 0) {
            v2_0 = (mKeyTableNum * 8) + 16;
        } else {
            unsigned int v0_0 = (mKeyTableNum * 8) + 16;
            s32 v0_1 = mKeyTableNum;
            KEYTABLE* p0_2 = &mKeyTable[0];
            unsigned int v1_0;
            for (;;) {
                if (p0_2->type != 12) {
                    v1_0 = v0_0 + 16u;
                } else {
                    v1_0 = (v0_0 + (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p0_2) + 8))) + 16u;
                }
                if ((v0_1 - 1) != 0) {
                    v0_0 = v1_0;
                    v0_1 += -1;
                    p0_2 += 1;
                } else {
                    v2_0 = v1_0;
                    break;
                }
            }
        }
        mDataSize = v2_0;
        void* t0 = MtMemory::mpAllocatorType[7]->memAlloc((sSavedata::mpInstance)->mDataSize, 16u);
        if ((mpData = t0) != nullptr) {
            memset(t0, 0, mDataSize);
            for (;;) {
                if (mStorageThread.mTask == 0) {
                    break;
                } else {
                    sceKernelUsleep(1000u);
                }
            }
            mStorageThread.mTask = static_cast<u32>(task);
            sceKernelSignalSema(mStorageThread.mEvent, 1);
            mOpMode = 2;
            b5_7 = 0;
        } else {
            mDataSize = 0;
            b5_7 = 8;
        }
    }
    return b5_7;
}

sSavedata::RESULT sSavedata::beginLoad() {
    RESULT b3_0;
    if (mState != 0) {
        b3_0 = 8;
    } else {
        if (mThroughRunning) {
            mResult = 0;
        } else {
            mState = 1;
            mResult = 0;
            for (;;) {
                if (mStorageThread.mTask == 0) {
                    break;
                } else {
                    sceKernelUsleep(1000u);
                }
            }
            mStorageThread.mTask = 1;
            sceKernelSignalSema(mStorageThread.mEvent, 1);
            mOpMode = 3;
        }
        b3_0 = 0;
    }
    return b3_0;
}

sSavedata::RESULT sSavedata::setDataU32(u32* data, MT_CTSTR key) {
    return setData(data, sizeof(u32), TYPE_U32, key);
}

sSavedata::RESULT sSavedata::setDataBinary(void* data, size_t size, MT_CTSTR key) {
    return setData(data, size, TYPE_BINARY, key);
}

sSavedata::RESULT sSavedata::setUserHeader(void* data, size_t size) {
    const u32 hash = MtCRC::getCRC("_UserHeader_", 0xFFFFFFFF);
    if (findKeyTable(hash, true) == nullptr) {
        return setData(data, size, TYPE_BINARY, "_UserHeader_");
    }
    return setKeyTableData(data, size, hash) ? RESULT_OK : RESULT_ERR;
}

void sSavedata::clearData() {
    mKeyTableNum = 0;
}

void sSavedata::setCipherKey(MT_CTSTR key) {
}

s32 sSavedata::loadIcon(const MT_CTSTR iconPath, const MT_CTSTR newItemIconPath) {
    unloadIcon();
    mIconPath = iconPath;
    memset(&mIcon, 0, sizeof(mIcon));
    mIcon.bufSize = 116736u;
    mIcon.buf = MtMemoryAllocator::getAllocator(DTI)->memAlloc(mIcon.bufSize, 16u);
    s32 ret = readFile(mIconPath, mIcon.buf, mIcon.bufSize);
    if (ret < 0) {
        return ret;
    }
    mIcon.dataSize = ret;
    if (newItemIconPath != nullptr) {
        mNewItemIconPath = newItemIconPath;
        memset(&mNewItemIcon, 0, sizeof(mNewItemIcon));
        mNewItemIcon.bufSize = 116736u;
        mNewItemIcon.buf = MtMemoryAllocator::getAllocator(DTI)->memAlloc(mNewItemIcon.bufSize, 16u);
        ret = readFile(mNewItemIconPath, mNewItemIcon.buf, mNewItemIcon.bufSize);
        if (ret < 0) {
            return ret;
        }
        mNewItemIcon.dataSize = ret;
    }
    return 0;
}

sSavedata::RESULT sSavedata::beginListLoad() {
    RESULT b3_0;
    if (mState != 0) {
        b3_0 = 8;
    } else {
        if (mThroughRunning) {
            mResult = 0;
        } else {
            mState = 1;
            mResult = 0;
            for (;;) {
                if (mStorageThread.mTask == 0) {
                    break;
                } else {
                    sceKernelUsleep(1000u);
                }
            }
            mStorageThread.mTask = 4;
            sceKernelSignalSema(mStorageThread.mEvent, 1);
            mOpMode = 3;
        }
        b3_0 = 0;
    }
    return b3_0;
}

sSavedata::RESULT sSavedata::beginListSave() {
    RESULT b5_7;
    if (mState != 0) {
        b5_7 = 8;
    } else {
        if (mThroughRunning) {
            mResult = 0;
            b5_7 = 0;
        } else {
            if (mNewItemIcon.buf == nullptr) {
                b5_7 = 8;
            } else {
                mState = 1;
                mResult = 0;
                mHdr.labelSize = static_cast<u32>(mKeyTableNum * 8);
                unsigned int v2_0;
                if (mKeyTableNum == 0) {
                    v2_0 = (mKeyTableNum * 8) + 16;
                } else {
                    unsigned int v0_0 = (mKeyTableNum * 8) + 16;
                    s32 v0_1 = mKeyTableNum;
                    KEYTABLE* p0_2 = &mKeyTable[0];
                    unsigned int v1_0;
                    for (;;) {
                        if (p0_2->type != 12) {
                            v1_0 = v0_0 + 16u;
                        } else {
                            v1_0 = (v0_0 + (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p0_2) + 8))) + 16u;
                        }
                        if ((v0_1 - 1) != 0) {
                            v0_0 = v1_0;
                            v0_1 += -1;
                            p0_2 += 1;
                        } else {
                            v2_0 = v1_0;
                            break;
                        }
                    }
                }
                mDataSize = v2_0;
                void* t0 = MtMemory::mpAllocatorType[7]->memAlloc((sSavedata::mpInstance)->mDataSize, 16u);
                if ((mpData = t0) != nullptr) {
                    memset(t0, 0, mDataSize);
                    for (;;) {
                        if (mStorageThread.mTask == 0) {
                            break;
                        } else {
                            sceKernelUsleep(1000u);
                        }
                    }
                    mStorageThread.mTask = 5;
                    sceKernelSignalSema(mStorageThread.mEvent, 1);
                    mOpMode = 2;
                    b5_7 = 0;
                } else {
                    mDataSize = 0;
                    b5_7 = 8;
                }
            }
        }
    }
    return b5_7;
}

sSavedata::RESULT sSavedata::beginExistCheck() {
    RESULT b3_0;
    if (mState != 0) {
        b3_0 = 8;
    } else {
        if (mThroughRunning) {
            mResult = 0;
        } else {
            mState = 1;
            mResult = 0;
            for (;;) {
                if (mStorageThread.mTask == 0) {
                    break;
                } else {
                    sceKernelUsleep(1000u);
                }
            }
            mStorageThread.mTask = 7;
            sceKernelSignalSema(mStorageThread.mEvent, 1);
            mOpMode = 3;
        }
        b3_0 = 0;
    }
    return b3_0;
}

void sSavedata::initUserId() {
    if (mUserId == 0 || sUserManager::getInstance()->getUserNum() == 1) {
        mUserId = sUserManager::getInstance()->getInitialUserId();
        return;
    }
    bool isLogin = false;
    for (u32 loginUser = 0; loginUser < sUserManager::getInstance()->getUserNum(); loginUser++) {
        if (mUserId == sUserManager::getInstance()->getUserId(loginUser)) {
            isLogin = true;
            break;
        }
    }
    if (!isLogin) {
        mUserId = 0;
    }
}

void sSavedata::setSaveDataSearchCond(const MT_CTSTR searchName, SceSaveDataSortKey sortKey, SceSaveDataSortOrder sortOrder) {
    mSaveDataDirSearchCond = searchName;
    mSortKey = sortKey;
    mSortOrder = sortOrder;
}

static auto ddon_emit_0x00e4bcf0 __attribute__((used)) = &sSavedata::resetFingerprint;

void sSavedata::processLoad() {
    initUserId();
    SceSaveDataDirName dirName;
    snprintf(dirName.data, sizeof(dirName.data), "%s%04d", mSaveDataDirName.ptr(), 0);
    loadCore(&dirName, false);
    mOpMode = OPMODE_NONE;
    mState = STATE_IDLE;
}

void sSavedata::loadCore(const SceSaveDataDirName* pDirName, bool isUpdateProgress) {
    extern s32 saveDataMount(const SceSaveDataMount*, SceSaveDataMountResult*) __asm__("sceSaveDataMount");
    extern s32 saveDataUmount(const SceSaveDataMountPoint*) __asm__("sceSaveDataUmount");
    extern s32 saveDataDialogProgressBarSetValue(s32, u32) __asm__("sceSaveDataDialogProgressBarSetValue");
    u32 dataSize = calcDataSize();
    void* data = MtMemory::mpAllocatorType[7]->memAlloc(dataSize, 16u);
    if (isUpdateProgress) {
        saveDataDialogProgressBarSetValue(0, 10);
    }
    SceSaveDataMount mount;
    memset(&mount, 0, sizeof(mount));
    mount.userId = sSavedata::getInstance()->getUserId();
    mount.titleId = sSavedata::getInstance()->getTitleId();
    mount.dirName = pDirName;
    mount.mountMode = 1u;
    if (sSavedata::getInstance()->getFingerprint() != nullptr) {
        mount.fingerprint = sSavedata::getInstance()->getFingerprint();
        sSavedata::getInstance()->resetFingerprint();
    }
    SceSaveDataMountResult mountResult;
    memset(&mountResult, 0, sizeof(mountResult));
    s32 ret = saveDataMount(&mount, &mountResult);
    if (ret < 0) {
        MtMemory::mpAllocatorType[7]->memFree(data);
        if (ret == SCE_SAVE_DATA_ERROR_NOT_FOUND) {
            mResult = RESULT_NODATA;
        } else if (ret == SCE_SAVE_DATA_ERROR_PARAMETER || ret == SCE_SAVE_DATA_ERROR_NOT_INITIALIZED) {
            mResult = RESULT_INVALID;
        } else if (ret == SCE_SAVE_DATA_ERROR_BROKEN) {
            mResult = RESULT_BROKEN;
        } else if (ret == SCE_SAVE_DATA_ERROR_FINGERPRINT_MISMATCH) {
            mResult = RESULT_ANYONE;
        } else {
            mResult = RESULT_ERR;
        }
        return;
    }
    if (isUpdateProgress) {
        saveDataDialogProgressBarSetValue(0, 30);
    }
    MT_CHAR filepath[80];
    snprintf(filepath, sizeof(filepath), "%s/%s", mountResult.mountPoint.data, static_cast<MT_CTSTR>(mSaveDataFileName));
    SceKernelStat stat;
    ret = sceKernelStat(filepath, &stat);
    if (ret < 0) {
        if (ret == SCE_KERNEL_ERROR_ENOENT) {
            mResult = RESULT_NODATA;
        } else {
            mResult = RESULT_ERR;
        }
    } else {
        if (stat.st_size > dataSize) {
            MtMemory::mpAllocatorType[7]->memFree(data);
            data = MtMemory::mpAllocatorType[7]->memAlloc(stat.st_size, 16u);
            dataSize = stat.st_size;
        }
        s32 fd = sceKernelOpen(filepath, SCE_KERNEL_O_RDONLY, 0);
        if (fd < 0) {
            mResult = RESULT_ERR;
        } else {
            if (isUpdateProgress) {
                saveDataDialogProgressBarSetValue(0, 40);
            }
            s32 readSize = sceKernelRead(fd, data, stat.st_size);
            if (readSize != stat.st_size) {
                mResult = RESULT_ERR;
            } else {
                mResult = RESULT_OK;
            }
            if (isUpdateProgress) {
                saveDataDialogProgressBarSetValue(0, 80);
            }
            sceKernelClose(fd);
        }
    }
    saveDataUmount(&mountResult.mountPoint);
    if (isUpdateProgress) {
        saveDataDialogProgressBarSetValue(0, 90);
    }
    if (mResult == RESULT_OK) {
        MtMemoryStream in(data, dataSize, 1u);
        mResult = readData(in);
    }
    MtMemory::mpAllocatorType[7]->memFree(data);
    if (isUpdateProgress) {
        saveDataDialogProgressBarSetValue(0, 100);
    }
}

__attribute__((weak)) void sSavedata::processSave() {
    DDON_STUB("sSavedata::processSave")
    /* stub */
}

bool sSavedata::isExistDir(MT_CTSTR name) const {
    bool ret = false;
    SceSaveDataDirName dirName;
    snprintf(dirName.data, sizeof(dirName.data), name);
    SceSaveDataDirNameSearchCond cond;
    memset(&cond, 0, sizeof(cond));
    cond.userId = sSavedata::getInstance()->getUserId();
    cond.titleId = sSavedata::getInstance()->getTitleId();
    cond.dirName = &dirName;
    cond.key = 0;
    cond.order = 0;
    SceSaveDataDirNameSearchResult result;
    memset(&result, 0, sizeof(result));
    result.dirNames = static_cast<SceSaveDataDirName*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(SceSaveDataDirName) * 1024, 16));
    result.dirNamesNum = 1024;
    extern s32 saveDataDirNameSearch(const SceSaveDataDirNameSearchCond*, SceSaveDataDirNameSearchResult*) __asm__("sceSaveDataDirNameSearch");
    s32 res = saveDataDirNameSearch(&cond, &result);
    if (res >= SCE_OK) {
        for (u32 i = 0; i < result.hitNum; i++) {
            if (strcmp(name, result.dirNames[i].data) == 0) {
                ret = true;
                break;
            }
        }
    }
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(result.dirNames);
    return ret;
}

__attribute__((weak)) void sSavedata::saveCore(const SceSaveDataDirName* pDirName, bool isExist, bool isUpdateProgress) {
    DDON_STUB("sSavedata::saveCore")
    /* stub */
}

void sSavedata::processDelete() {
    initUserId();
    SceSaveDataDirName dirName;
    snprintf(dirName.data, sizeof(dirName.data), "%s%04d", mSaveDataDirName.ptr(), 0);
    deleteCore(&dirName, false);
    mOpMode = OPMODE_NONE;
    mState = STATE_IDLE;
}

__attribute__((weak)) void sSavedata::processListLoad() {
    DDON_STUB("sSavedata::processListLoad")
    /* stub */
}

__attribute__((weak)) s32 sSavedata::openDialogProgress(SceSaveDataDialogType type, const SceSaveDataDirName* pDirName, bool showNewItem) {
    DDON_STUB("sSavedata::openDialogProgress")
    return {};
}

__attribute__((weak)) void sSavedata::processListSave() {
    DDON_STUB("sSavedata::processListSave")
    /* stub */
}

void sSavedata::getNewDirName(SceSaveDataDirName* pOutDirName, const SceSaveDataDirName* pDirNames, u32 dirNamesNum) {
    const u32 flagNum = 32;
    u32 bitFlag[flagNum];
    memset(bitFlag, 0, sizeof(bitFlag));
    for (u32 i = 0; i < dirNamesNum; i++) {
        u32 len = strlen(pDirNames[i].data);
        MT_CTSTR str = pDirNames[i].data + (len - 4);
        s32 no = strtoul(str, nullptr, 10);
        if (no > 0x3ff) {
            continue;
        }
        u32 idx = no / 32;
        u32 shift = no % 32;
        bitFlag[idx] |= 1 << shift;
    }
    s32 findNo = -1;
    for (u32 i = 0; i < flagNum; i++) {
        if (bitFlag[i] != 0xffffffff) {
            for (u32 j = 0; j < 32; j++) {
                if ((bitFlag[i] & (1 << j)) == 0) {
                    findNo = i * 32 + j;
                    break;
                }
            }
            break;
        }
    }
    if (findNo >= 0) {
        snprintf(pOutDirName->data, sizeof(pOutDirName->data), "%s%04d", mSaveDataDirName.ptr(), findNo);
    } else {
        pOutDirName->data[0] = '\0';
    }
}

__attribute__((weak)) void sSavedata::processListDelete() {
    DDON_STUB("sSavedata::processListDelete")
    /* stub */
}

__attribute__((weak)) void sSavedata::processExistCheck() {
    DDON_STUB("sSavedata::processExistCheck")
    /* stub */
}

__attribute__((weak)) void sSavedata::writeData(MtMemoryStream& out) {
    DDON_STUB("sSavedata::writeData")
    /* stub */
}

sSavedata::RESULT sSavedata::readData(MtMemoryStream& in) {
    MtDataReader r(in, 4096);
    HEADER h;
    r.read(&h, sizeof(h));
    if (h.systemVersion != 0) {
        return 6;
    }
    if (h.appVersion != sSavedata::mpInstance->mHdr.appVersion) {
        return 7;
    }
    sSavedata::mpInstance->mSavedataVersion = h.appVersion;
    u32 keyNum = h.labelSize / 8;
    r.skip(h.labelSize);
    for (u32 i = 0; i < keyNum; i++) {
        DATA_HEADER dh;
        r.read(&dh, sizeof(dh));
        KEYTABLE* pkey = findKeyTable(dh.hash, false);
        if (pkey != nullptr) {
            switch (dh.type) {
            case TYPE_U8:
            case TYPE_S8:
                *static_cast<u8*>(pkey->buf) = dh.u8data;
                break;
            case TYPE_U16:
            case TYPE_S16:
                *static_cast<u16*>(pkey->buf) = dh.u16data;
                break;
            case TYPE_U32:
            case TYPE_S32:
                *static_cast<u32*>(pkey->buf) = dh.u32data;
                break;
            case TYPE_U64:
            case TYPE_S64:
                *static_cast<u64*>(pkey->buf) = dh.u64data;
                break;
            case TYPE_F32:
                *static_cast<f32*>(pkey->buf) = dh.f32data;
                break;
            case TYPE_F64:
                *static_cast<f64*>(pkey->buf) = dh.f64data;
                break;
            case TYPE_BINARY:
                r.read(pkey->buf, dh.size);
                break;
            default:
                break;
            }
        }
    }
    return 0;
}

sSavedata::cStorageThread::~cStorageThread() {
    sceKernelDeleteSema(mEvent);
}

void sSavedata::cStorageThread::execute(void* pcontext) {
    for (;;) {
        sceKernelWaitSema(mEvent, 1, static_cast<SceKernelUseconds*>(nullptr));
        switch (mTask - 1u) {
            case 0:
            {
                (sSavedata::mpInstance)->sSavedata::processLoad();
                mTask = 0;
                break;
            }
            case 1:
            {
                (sSavedata::mpInstance)->sSavedata::processSave();
                mTask = 0;
                break;
            }
            case 2:
            {
                (sSavedata::mpInstance)->sSavedata::processDelete();
                mTask = 0;
                break;
            }
            case 3:
            {
                (sSavedata::mpInstance)->sSavedata::processListLoad();
                mTask = 0;
                break;
            }
            case 4:
            {
                (sSavedata::mpInstance)->sSavedata::processListSave();
                mTask = 0;
                break;
            }
            case 5:
            {
                (sSavedata::mpInstance)->sSavedata::processListDelete();
                mTask = 0;
                break;
            }
            case 6:
            {
                (sSavedata::mpInstance)->sSavedata::processExistCheck();
                mTask = 0;
                break;
            }
            case 7:
            {
                goto loop_e4fbe7_end;
            }
            default:
            {
                mTask = 0;
                break;
            }
        }
    }
    loop_e4fbe7_end:;
}

const MtDTI& sSavedata::getDTI() const {
    return sSavedata::DTI;
}

inline u32 sSavedata::calcDataSize() {
    u32 dataSize = 16u + mKeyTableNum * 8u;
    for (u32 i = 0; i < static_cast<u32>(mKeyTableNum); i++) {
        dataSize += 16u;
        if (mKeyTable[i].type == 12) {
            dataSize += mKeyTable[i].size;
        }
    }
    return dataSize;
}

inline void sSavedata::deleteCore(const SceSaveDataDirName* pDirName, bool isUpdateProgress) {
    // unproven
    extern s32 saveDataDelete(const SceSaveDataDelete*) __asm__("sceSaveDataDelete");
    SceSaveDataDelete del;
    memset(&del, 0, sizeof(del));
    del.userId = sSavedata::getInstance()->getUserId();
    del.titleId = sSavedata::getInstance()->getTitleId();
    del.dirName = pDirName;
    s32 ret = saveDataDelete(&del);
    mResult = ret < 0 ? RESULT_ERR : RESULT_OK;
}

inline void sSavedata::final() {
    if (mIcon.buf != nullptr) {
        getAllocator()->memFree(mIcon.buf);
        mIcon.buf = nullptr;
    }
    if (mNewItemIcon.buf != nullptr) {
        getAllocator()->memFree(mNewItemIcon.buf);
        mNewItemIcon.buf = nullptr;
    }
    sceSysmoduleUnloadModule(SCE_SYSMODULE_SAVE_DATA_DIALOG);
    extern s32 saveDataTerminate() __asm__("sceSaveDataTerminate");
    saveDataTerminate();
}

inline sSavedata::KEYTABLE* sSavedata::findKeyTable(u32 hash, bool IsFindFailedToNULL) {
    KEYTABLE key;
    key.hash = hash;
    if (IsFindFailedToNULL) {
        KEYTABLE* pFindResult = std::lower_bound(&mKeyTable[0], &mKeyTable[mKeyTableNum], key, LessKey());
        if (pFindResult < &mKeyTable[mKeyTableNum]) {
            return pFindResult;
        }
        return nullptr;
    }
    return std::lower_bound(&mKeyTable[0], &mKeyTable[mKeyTableNum], key, LessKey());
}

inline void* sSavedata::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sSavedata::DTI)->memAlloc(sz, align, ::sSavedata::DTI.mID);
}

inline s32 sSavedata::readFile(MT_CTSTR path, void* buf, u32 bufSize) {
    MtFile::RealPath realPath(path);
    SceKernelStat stat;
    s32 ret = sceKernelStat(realPath, &stat);
    if (ret < 0) {
        return ret;
    }
    if (stat.st_size > bufSize) {
        return -1;
    }
    s32 fd = sceKernelOpen(realPath, SCE_KERNEL_O_RDONLY, 0);
    if (fd < 0) {
        return fd;
    }
    ret = sceKernelRead(fd, buf, stat.st_size);
    sceKernelClose(fd);
    return ret;
}

inline sSavedata::RESULT sSavedata::setData(void* data, size_t size, s32 type, MT_CTSTR key) {
    if (mState != STATE_IDLE || mKeyTableNum >= KEYTABLE_SIZE) {
        return RESULT_INVALID;
    }
    u32 hash = MtCRC::getCRC(key, 0xFFFFFFFF);
    KEYTABLE* pkey = findKeyTable(hash, false);
    if (pkey != &mKeyTable[mKeyTableNum]) {
        if (pkey->hash == hash) {
            return RESULT_INVALID;
        }
        memmove(pkey + 1, pkey, reinterpret_cast<uintptr_t>(&mKeyTable[mKeyTableNum]) - reinterpret_cast<uintptr_t>(pkey));
    }
    pkey->buf = data;
    pkey->size = size;
    pkey->type = type;
    pkey->hash = hash;
    mKeyTableNum++;
    return RESULT_OK;
}

inline bool sSavedata::setKeyTableData(void* data, size_t size, u32 hash) {
    KEYTABLE* pkey = findKeyTable(hash, false);
    if (pkey == &mKeyTable[mKeyTableNum] || pkey->hash != hash || pkey->size != size) {
        return false;
    }
    memcpy(pkey->buf, data, size);
    return true;
}

inline void sSavedata::unloadIcon() {
    if (mIcon.buf != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mIcon.buf);
        memset(&mIcon, 0, sizeof(mIcon));
    }
    if (mNewItemIcon.buf != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mNewItemIcon.buf);
        memset(&mNewItemIcon, 0, sizeof(mNewItemIcon));
    }
}

inline sSavedata::cStorageThread::cStorageThread() : MtThread(0x100000, nullptr, "Storage access thread"), mTask(T_WAIT) {
    // unproven
    setPriority(0x28A);
    sceKernelCreateSema(&mEvent, "Storage access event", 0, 0, 1, nullptr);
}

inline void sSavedata::cStorageThread::setTask(sSavedata::cStorageThread::PROCESS_TASK task) {
    while (mTask != T_WAIT) {
        sceKernelUsleep(1000);
    }
    mTask = task;
    sceKernelSignalSema(mEvent, 1);
}

