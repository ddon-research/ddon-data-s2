// Reconstructed from the game's DWARF debug information.
#include <new>
#include <kernel.h>
#include "sSavedata.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "../MT/MtThread.h"
#include "cSystem.h"
#include "sUserManager.h"
#include "../generated/shared/save_data.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sSavedata::getDTI() const {
    return sSavedata::DTI;
}

sSavedata::sSavedata() {
    DDON_STUB("sSavedata::sSavedata")
    /* stub */
}

__attribute__((noinline)) sSavedata::~sSavedata() {
    DDON_STUB("sSavedata::~sSavedata")
    /* stub */
}

__attribute__((weak)) void sSavedata::move() {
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

__attribute__((weak)) sSavedata::RESULT sSavedata::beginLoad() {
    DDON_STUB("sSavedata::beginLoad")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::setDataU32(u32* data, MT_CTSTR key) {
    DDON_STUB("sSavedata::setDataU32")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::setDataBinary(void* data, size_t size, MT_CTSTR key) {
    DDON_STUB("sSavedata::setDataBinary")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::setUserHeader(void* data, size_t size) {
    DDON_STUB("sSavedata::setUserHeader")
    return {};
}

void sSavedata::clearData() {
    mKeyTableNum = 0;
}

__attribute__((weak)) void sSavedata::setCipherKey(MT_CTSTR key) {
}

__attribute__((weak)) void sSavedata::init() {
    DDON_STUB("sSavedata::init")
    /* stub */
}

__attribute__((weak)) s32 sSavedata::loadIcon(const MT_CTSTR iconPath, const MT_CTSTR newItemIconPath) {
    DDON_STUB("sSavedata::loadIcon")
    return {};
}

__attribute__((weak)) void sSavedata::setSaveDataSearchCond(const MT_CTSTR searchName, SceSaveDataSortKey sortKey, SceSaveDataSortOrder sortOrder) {
    DDON_STUB("sSavedata::setSaveDataSearchCond")
    /* stub */
}

__attribute__((weak)) void sSavedata::resetFingerprint() {
    DDON_STUB("sSavedata::resetFingerprint")
    /* stub */
}

__attribute__((weak)) sSavedata::RESULT sSavedata::beginListLoad() {
    DDON_STUB("sSavedata::beginListLoad")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::beginListSave() {
    DDON_STUB("sSavedata::beginListSave")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::beginExistCheck() {
    DDON_STUB("sSavedata::beginExistCheck")
    return {};
}

void sSavedata::initUserId() {
    // Approximate from the ELF
    if (mUserId != 0) {
        if ((sUserManager::mpInstance)->mUserNum != 0) {
            if ((sUserManager::mpInstance)->mUserNum == 1) {
                mUserId = (sUserManager::mpInstance)->sUserManager::getInitialUserId();
                return;
            } else {
                unsigned int i0_3 = 0;
                sUserManager* v0_5 = sUserManager::mpInstance;
                for (SceUserServiceUserId v0_8 = mUserId;;) {
                    if (v0_8 == v0_5->getUserId(static_cast<s32>(i0_3))) {
                        return;
                    } else {
                        if ((i0_3 + 1u) >= static_cast<unsigned int>((sUserManager::mpInstance)->mUserNum)) {
                            break;
                        } else {
                            i0_3 += 1u;
                            v0_5 = sUserManager::mpInstance;
                            v0_8 = mUserId;
                        }
                    }
                }
            }
        }
    } else {
        mUserId = (sUserManager::mpInstance)->sUserManager::getInitialUserId();
        return;
    }
    mUserId = 0;
}

__attribute__((weak)) void sSavedata::processLoad() {
    DDON_STUB("sSavedata::processLoad")
    /* stub */
}

__attribute__((weak)) void sSavedata::processSave() {
    DDON_STUB("sSavedata::processSave")
    /* stub */
}

__attribute__((weak)) void sSavedata::processDelete() {
    DDON_STUB("sSavedata::processDelete")
    /* stub */
}

__attribute__((weak)) void sSavedata::processListLoad() {
    DDON_STUB("sSavedata::processListLoad")
    /* stub */
}

__attribute__((weak)) void sSavedata::processListSave() {
    DDON_STUB("sSavedata::processListSave")
    /* stub */
}

__attribute__((weak)) void sSavedata::processListDelete() {
    DDON_STUB("sSavedata::processListDelete")
    /* stub */
}

__attribute__((weak)) void sSavedata::processExistCheck() {
    DDON_STUB("sSavedata::processExistCheck")
    /* stub */
}

__attribute__((weak)) bool sSavedata::isExistDir(MT_CTSTR name) const {
    DDON_STUB("sSavedata::isExistDir")
    return {};
}

__attribute__((weak)) void sSavedata::getNewDirName(SceSaveDataDirName* pOutDirName, const SceSaveDataDirName* pDirNames, u32 dirNamesNum) {
    DDON_STUB("sSavedata::getNewDirName")
    /* stub */
}

__attribute__((weak)) void sSavedata::saveCore(const SceSaveDataDirName* pDirName, bool isExist, bool isUpdateProgress) {
    DDON_STUB("sSavedata::saveCore")
    /* stub */
}

__attribute__((weak)) void sSavedata::writeData(MtMemoryStream& out) {
    DDON_STUB("sSavedata::writeData")
    /* stub */
}

__attribute__((weak)) void sSavedata::loadCore(const SceSaveDataDirName* pDirName, bool isUpdateProgress) {
    DDON_STUB("sSavedata::loadCore")
    /* stub */
}

__attribute__((weak)) sSavedata::RESULT sSavedata::readData(MtMemoryStream& in) {
    DDON_STUB("sSavedata::readData")
    return {};
}

__attribute__((weak)) s32 sSavedata::openDialogProgress(SceSaveDataDialogType type, const SceSaveDataDirName* pDirName, bool showNewItem) {
    DDON_STUB("sSavedata::openDialogProgress")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedata::beginSaveMain(sSavedata::cStorageThread::PROCESS_TASK task) {
    DDON_STUB("sSavedata::beginSaveMain")
    return {};
}

inline sSavedata::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSavedata::MyDTI sSavedata::DTI("sSavedata", &::cSystem::DTI, 5312ul, 0u, 0u);

sSavedata* sSavedata::mpInstance;

__attribute__((weak)) MtObject* sSavedata::MyDTI::newInstance() const {
    DDON_STUB("sSavedata::MyDTI::newInstance")
    return nullptr;
}

sSavedata::cStorageThread::~cStorageThread() {
    sceKernelDeleteSema(mEvent);
}

void sSavedata::cStorageThread::execute(void* pcontext) {
    // Approximate from the ELF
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

