// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "httpPatchListener.h"
#include "HttpPatchManager.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtFile.h"
#include "../../../../../MT/MtStream.h"
#include "../../../../../MT/MtString.h"
#include "../../../../../MT/MtSynchronize.h"
#include "../../xvia/atomic.h"
#include "../../xXFramework/cHttpClient_C.h"
#include "../../../../../generated/shared/directory.h"
#include "../../../../../generated/shared/file.h"
#include "utility/hash.h"
#include "httpPatch.h"
#include "httpPatchFileCtrl.h"
#include "httpPatchTypes.h"
#include "../network/networkHttpDownloadManager.h"
#include "../../xvia/path.h"
#include "../../../../../generated/shared/thread.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MT_CTSTR TempFileExtension = ".temp";

__attribute__((weak)) bool via::module::http_patch::ExeVersionListener::secceedAfter() {
    DDON_STUB("via::module::http_patch::ExeVersionListener::secceedAfter")
    return {};
}

via::module::http_patch::FileListener::FileListener(via::module::http_patch::FileController* controller_ptr) : mPhase(Phase_None), mSaveType(PacketSaveType_None), mDirectHash(false), mFileControllerPtr(controller_ptr), mhTempFile(nullptr, MtFile::MODE_UNDEFINED), mDownloadSplit(false), mDownloadSize(0u), mDownloadFileSize(0u), mTempBufferBlockPtr(nullptr), mDownloadSplitSize(0u) {
    mTempPath = HttpPatchManager::getTempDirectory();
    mTempPath += "dl_file.tmp";
    mCopyFileName = "";
    mEcType = HPDE_None;
    mErCode = 0;
}

bool via::module::http_patch::FileListener::secceedAfter() {
    return true;
}

void via::module::http_patch::FileListener::reset() {
}

__attribute__((weak)) void via::module::http_patch::FileListener::onReceiveHeader(const HttpClient::ResponseHeader& header, const u32 attribute, HttpClient::RecvBuf& next_buf) {
    DDON_STUB("via::module::http_patch::FileListener::onReceiveHeader")
    /* stub */
}

void via::module::http_patch::FileListener::onReceiveData(const void* data_ptr, size_t data_size, HttpClient::RecvBuf& next_buf) {
    if (mPhase != Phase_Running) {
        setPhase(Phase_Abort);
        via::module::http_patch::HttpPatchManager::instance()->abort();
        return;
    }
    s32 res = mHash.update(data_ptr, data_size);
    if (res != 0) {
        setPhase(Phase_Abort);
        via::module::http_patch::HttpPatchManager::instance()->abort();
        via::module::http_patch::HttpPatchManager::instance()->setResultDetail(HPDE_Hash, 0);
        return;
    }
    size_t w_size = data_size;
    if (isCopy()) {
        getFileControllerPtr()->reauestCommand(data_ptr, w_size);
        getFileControllerPtr()->getTempBlockBuffer(next_buf.ptr, next_buf.size);
        mTempBufferBlockPtr = next_buf.ptr;
    } else if (mSaveType == PacketSaveType_Memory) {
        if (mStoreOffset + w_size <= mStoreMaxSize) {
            memcpy(mStoreBufferPtr + mStoreOffset, data_ptr, w_size);
            mStoreOffset += w_size;
        }
    } else if (mSaveType == PacketSaveType_Temp) {
        while (mhTempFileStream.write(data_ptr, w_size) == 0) {
            via::Thread::msecSleep(10);
        }
    }
    {
        MtAutoCriticalSection am(&via::module::http_patch::HttpPatchManager::instance()->mMutex_Download_Size);
        mDownloadSize += data_size;
        mDownloadSplitSize += data_size;
    }
    if (isCopy()) {
        if (isAppendFile()) {
            if (mDownloadSplitSize > 0x8000000) {
                getFileControllerPtr()->reauestCommand();
                getFileControllerPtr()->reauestCommand(getTempPath(), mCopyFileName, mDownloadSplitSize, true, true);
                getFileControllerPtr()->reauestCommand(getTempPath(), 0, 0);
                mDownloadSplitSize = 0;
            }
        }
    }
}

__attribute__((weak)) bool via::module::http_patch::FileListener::onSucceed() {
    DDON_STUB("via::module::http_patch::FileListener::onSucceed")
    return {};
}

void via::module::http_patch::FileListener::onFail(HPDErrCategory ecType, s32 error) {
    getFileControllerPtr()->returnTempBlockBuffer(mTempBufferBlockPtr);
    if ((static_cast<unsigned int>(mSaveType) & 0xFFFFFFFEu) == 2) {
        getFileControllerPtr()->reauestCommand();
        getFileControllerPtr()->reauestCommand(&mTempPath.mStr[0]);
    } else {
        if (getSaveType() == ::via::module::http_patch::PacketSaveType_Memory) {
            ::memset(static_cast<void*>(mStoreBufferPtr), 0, getMemoryStoreMaxSize());
        } else {
            if (getSaveType() == ::via::module::http_patch::PacketSaveType_Temp) {
                mhTempFileStream.::MtFileStream::close();
                ::io::file::remove(&mTempPath.mStr[0]);
            }
        }
    }
    if (ecType != ::HPDE_HttpDlNotAll) {
        if (ecType == ::HPDE_Http) {
            if (error != 404) {
                mPhase = Phase_Failed;
            }
        } else {
            mPhase = Phase_Failed;
        }
    }
    mEcType = ecType;
    mErCode = error;
}

via::module::http_patch::ParallelsListenerManager::ParallelsListenerManager(via::module::http_patch::FileListener* listener_ptr) : mListenerPtr(), mPhase(), mCreateListenerEventMutex(), mDownloadFileNum(0), mDownloadSize(0), mFailedCount(0), AuthorizationOutside(true), MaxTaskCount(1u) {
    mListenerPtr = new via::module::http_patch::FileListener*[2];
    mListenerPtr[0] = nullptr;
    mListenerPtr[1] = listener_ptr;
    mEcType = HPDE_None;
    mErCode = 0;
}

via::module::http_patch::ParallelsListenerManager::~ParallelsListenerManager() {
    DDON_STUB("via::module::http_patch::ParallelsListenerManager::~ParallelsListenerManager")
    /* stub */
}

void via::module::http_patch::ParallelsListenerManager::onSucceedAll() {
    mPhase = ::via::module::http_patch::FileListener::Phase_Finished;
}

void via::module::http_patch::ParallelsListenerManager::onFailAll(s32 error) {
    mPhase = ::via::module::http_patch::FileListener::Phase_Failed;
}

__attribute__((weak)) void via::module::http_patch::ParallelsListenerManager::onStart(size_t task_index, size_t uri_index, const MtString& uri_path_str) {
    DDON_STUB("via::module::http_patch::ParallelsListenerManager::onStart")
    /* stub */
}

void via::module::http_patch::ParallelsListenerManager::onReceiveHeader(size_t task_index, size_t uri_index, const MtString& uri_path_str, const HttpClient::ResponseHeader& header, HttpClient::RecvBuf& next_buf) {
    mListenerPtr[task_index]->onReceiveHeader(header, 0u, next_buf);
}

void via::module::http_patch::ParallelsListenerManager::onReceiveData(size_t task_index, size_t uri_index, const MtString& uri_path_str, const void* data_ptr, size_t data_size, HttpClient::RecvBuf& next_buf) {
    via::module::http_patch::FileListener& listener = *mListenerPtr[task_index];
    listener.onReceiveData(data_ptr, data_size, next_buf);
    listener.getFileControllerPtr()->reauestCommand(&::via::module::http_patch::ParallelsListenerManager::addDownloadSizeProc, static_cast<void*>(this), static_cast<const s64>(data_size));
}

void via::module::http_patch::ParallelsListenerManager::onSucceed(size_t task_index, size_t uri_index, const MtString& uri_path_str) {
    onSucceedCore(task_index, uri_index, uri_path_str);
    if (!AuthorizationOutside) {
        if (mListenerPtr[task_index] != nullptr) {
            delete mListenerPtr[task_index];
            mListenerPtr[task_index] = nullptr;
        }
    }
    mListenerPtr[task_index] = nullptr;
}

bool via::module::http_patch::ParallelsListenerManager::onSucceedCore(size_t task_index, size_t uri_index, const MtString& uri_path_str) {
    return mListenerPtr[task_index]->onSucceed();
}

void via::module::http_patch::ParallelsListenerManager::onFail(size_t task_index, size_t uri_index, const MtString& uri_path_str, HPDErrCategory ecType, s32 error) {
    ::via::module::http_patch::HttpPatchManager::instance()->setResultDetail(ecType, error);
    via::module::http_patch::FileListener* t1 = mListenerPtr[task_index];
    if (t1 != nullptr) {
        t1->onFail(ecType, error);
        if ((static_cast<unsigned int>(t1->mSaveType) & 0xFFFFFFFEu) == 2) {
            t1->getFileControllerPtr()->reauestCommand(&::via::module::http_patch::ParallelsListenerManager::subDownloadSizeProc, static_cast<void*>(this), static_cast<const s64>(t1->getDownloadSize()));
        }
    }
    if (!AuthorizationOutside) {
        if (mListenerPtr[task_index] != nullptr) {
            delete mListenerPtr[task_index];
            mListenerPtr[task_index] = nullptr;
        }
    }
    mListenerPtr[task_index] = nullptr;
    ::via::Atomic::inc(&mFailedCount);
}

bool via::module::http_patch::ParallelsListenerManager::isAbortFlagInCB() {
    return ::via::module::http_patch::HttpPatchManager::instance()->isAbortFlag();
}

void via::module::http_patch::ParallelsListenerManager::setProgressDL1File(f32 per) {
    ::via::module::http_patch::HttpPatchManager::instance()->setProgressDL1File(per);
}

void via::module::http_patch::ParallelsListenerManager::getDLRetryParams(HTTPDL_RETRY_PARAMS* buff) {
    ::via::module::http_patch::HttpPatchManager::instance()->getDLRetryParams(buff);
}

void via::module::http_patch::ParallelsListenerManager::getDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    ::via::module::http_patch::HttpPatchManager::instance()->getDLRetryStatus(buff);
}

void via::module::http_patch::ParallelsListenerManager::storeDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    ::via::module::http_patch::HttpPatchManager::instance()->storeDLRetryStatus(buff);
}

void via::module::http_patch::ParallelsListenerManager::addDownloadSizeProc(void* this_ptr, const s64 size) {
    via::module::http_patch::HttpPatchManager* t0 = ::via::module::http_patch::HttpPatchManager::instance();
    if (::scePthreadMutexLock(&t0->mMutex_Download_Size.mCSection) != 0) {
        ::abort();
    }
    via::module::http_patch::ParallelsListenerManager& pfm = *static_cast<via::module::http_patch::ParallelsListenerManager*>(this_ptr);
    pfm.mDownloadSize = size + pfm.mDownloadSize;
    if (::scePthreadMutexUnlock(&t0->mMutex_Download_Size.mCSection) != 0) {
        ::abort();
    }
}

void via::module::http_patch::ParallelsListenerManager::subDownloadSizeProc(void* this_ptr, const s64 size) {
    via::module::http_patch::HttpPatchManager* t0 = ::via::module::http_patch::HttpPatchManager::instance();
    if (::scePthreadMutexLock(&t0->mMutex_Download_Size.mCSection) != 0) {
        ::abort();
    }
    via::module::http_patch::ParallelsListenerManager& pfm = *static_cast<via::module::http_patch::ParallelsListenerManager*>(this_ptr);
    pfm.mDownloadSize = pfm.mDownloadSize - size;
    if (::scePthreadMutexUnlock(&t0->mMutex_Download_Size.mCSection) != 0) {
        ::abort();
    }
}

via::module::http_patch::VersionListListener::VersionListListener(via::module::http_patch::FileController* controller_ptr) : via::module::http_patch::FileListener(controller_ptr) {
    setCopyFileName("", false);
    mVersions.clear();
}

__attribute__((weak)) bool via::module::http_patch::VersionListListener::secceedAfter() {
    DDON_STUB("via::module::http_patch::VersionListListener::secceedAfter")
    return {};
}

template void MtCollisionUtil::MtArrayTemplate<MtString, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<via::module::http_patch::ExeFileInfo, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<via::module::http_patch::VersionInfo, true, 1>::clear();

template MtCollisionUtil::MtArrayTemplate<MtString, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<via::module::http_patch::ExeFileInfo, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<via::module::http_patch::VersionInfo, true, 1>::~MtArrayTemplate();

template const char* MtStringEx<16>::format(const char*, ...);

template MtCollisionUtil::MtArrayTemplateEx<MtString, true, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<via::module::http_patch::ExeFileInfo, true, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<via::module::http_patch::VersionInfo, true, 1>::~MtArrayTemplateEx();

