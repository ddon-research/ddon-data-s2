// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "HttpPatchManager.h"
#include "../../../../../MT/MtAllocator.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtFile.h"
#include "../../../../../MT/MtMemoryAllocator.h"
#include "../../../../../MT/MtNetObject.h"
#include "../../../../../MT/MtPerformance.h"
#include "../../../../../MT/MtStream.h"
#include "../../../../../MT/MtString.h"
#include "../../../../../MT/MtSynchronize.h"
#include "../../../../../MT/MtThread.h"
#include "../../../../../generated/shared/directory.h"
#include "../../../../../generated/shared/file.h"
#include "httpPatch.h"
#include "httpPatchClient.h"
#include "httpPatchFileCtrl.h"
#include "httpPatchListener.h"
#include "httpPatchResultCtrl.h"
#include "httpPatchTypes.h"
#include "../network/networkHttpDownloadManager.h"
#include "../../xvia/path.h"
#include "utility/requestQueue.h"
#include "../../../../../generated/shared/thread.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
u32 lexical_cast_u32_16(MT_CTSTR str);

MT_CTSTR HDDVersionFilePath = "versionlist";

via::module::http_patch::HttpPatchManager* via::module::http_patch::HttpPatchManager::mpInstance;

via::module::http_patch::HttpPatchManager::HttpPatchManager() : mHttpClientInit_Count(0), mResultPtr(nullptr), mVersionResultPtr(nullptr), mhDownloadRequest(0u, 5u, "httpdl::DownloadRequest"), mFileControlMngPtr(nullptr), mRetryCount(0u), mAbortFlag(false) {
    {
        MtString path = via::path::getDrivePath(via::path::DriveType_Download, 0u);
        path += ".";
        via::path::setDrivePath(via::path::DriveType_Download, path.ptr(), false);
        path = via::path::getDrivePath(via::path::DriveType_Download, 0u);
        if (!io::directory::exist(path.ptr())) {
            io::directory::create(path.ptr());
        }
    }
    {
        MtString path = via::path::getDrivePath(via::path::DriveType_Temp, 0u);
        path += "temp";
        via::path::setDrivePath(via::path::DriveType_Temp, path.ptr(), false);
        path = via::path::getDrivePath(via::path::DriveType_Temp, 0u);
        if (io::directory::exist(path.ptr())) {
            io::directory::remove(path.ptr());
        }
        if (!io::directory::exist(path.ptr())) {
            io::directory::create(path.ptr());
        }
    }
    resetAppVersion();
    mTempDirectory = via::path::getDrivePath(via::path::DriveType_Temp, 0u).ptr();
    mDownloadDirectory = via::path::getDrivePath(via::path::DriveType_Download, 0u).ptr();
    mhDownloadRequest.setDataPushEvent(static_cast<requestparamhandle_t::RequestListUpdateEvent>(&HttpPatchManager::requestPushEvent));
    mhDownloadRequest.setDataPopEvent(static_cast<requestparamhandle_t::RequestListUpdateEvent>(&HttpPatchManager::requestPopEvent));
    mhDownloadRequest.resume(this, static_cast<requestparamhandle_t::RequestListCallback>(&HttpPatchManager::updateProc), "HttpPatchManager::updateProc", nullptr);
}

void via::module::http_patch::HttpPatchManager::setDebugDraw(bool enable) {
}

void via::module::http_patch::HttpPatchManager::requestPushEvent(via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    info.result_ptr->mPhase = ::via::module::http_patch::Phase_PushRequest;
}

void via::module::http_patch::HttpPatchManager::requestPopEvent(via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    info.result_ptr->mPhase = ::via::module::http_patch::Phase_PopRequest;
}

__attribute__((weak)) void via::module::http_patch::HttpPatchManager::updateProc(void* param, via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    DDON_STUB("via::module::http_patch::HttpPatchManager::updateProc")
    /* stub */
}

__attribute__((noinline)) via::module::http_patch::HttpPatchManager::~HttpPatchManager() {
    DDON_STUB("via::module::http_patch::HttpPatchManager::~HttpPatchManager")
    /* stub */
}

void via::module::http_patch::HttpPatchManager::finalize() {
    mhDownloadRequest.exit();
}

void via::module::http_patch::HttpPatchManager::update() {
}

__attribute__((weak)) void via::module::http_patch::HttpPatchManager::setupRequest(const via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    DDON_STUB("via::module::http_patch::HttpPatchManager::setupRequest")
    /* stub */
}

__attribute__((weak)) via::module::http_patch::Result via::module::http_patch::HttpPatchManager::exeVersionCheck(const via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    DDON_STUB("via::module::http_patch::HttpPatchManager::exeVersionCheck")
    return {};
}

__attribute__((weak)) via::module::http_patch::Result via::module::http_patch::HttpPatchManager::normalCheck(const via::module::http_patch::HttpPatchManager::RequestProcParam& info) {
    DDON_STUB("via::module::http_patch::HttpPatchManager::normalCheck")
    return {};
}

void via::module::http_patch::HttpPatchManager::setupResultPtr(via::module::http_patch::ResultBase* ptr) {
    mResultPtr = ptr;
}

via::module::http_patch::ExeVersionResult* via::module::http_patch::HttpPatchManager::exeVersionCheck(const via::module::http_patch::RequestParam* param_ptr, const u32 version_launcher, const u32 version_gameapp) {
    ExeVersionResult* result_ptr = createResult<ExeVersionResult>();
    result_ptr->setDefineVersionLauncher(version_launcher);
    result_ptr->setDefineVersionGameApp(version_gameapp);
    RequestProcParam info(RequestType_ExeVersion, result_ptr, param_ptr->getRequestParam());
    mhDownloadRequest.request(info);
    return result_ptr;
}

__attribute__((weak)) via::module::http_patch::Result via::module::http_patch::HttpPatchManager::exeVersionCheck(MT_CTSTR versionlist_name, u32& version_launcher, u32& version_gameapp, via::module::http_patch::exefileinfo_array_t& exefileinfo) {
    DDON_STUB("via::module::http_patch::HttpPatchManager::exeVersionCheck")
    return {};
}

via::module::http_patch::VersionResult* via::module::http_patch::HttpPatchManager::nomalVersionCheck(const via::module::http_patch::RequestParam* param_ptr) {
    VersionResult* result_ptr = createResult<VersionResult>();
    RequestProcParam info(RequestType_NormalCheck, result_ptr, param_ptr->getRequestParam());
    mhDownloadRequest.request(info);
    return result_ptr;
}

via::module::http_patch::Result via::module::http_patch::HttpPatchManager::normalCheck(MT_CTSTR versionlist_name, s32& app_version, via::module::http_patch::versioninfo_array_t& version_list) {
    app_version = -1;
    setPhase(Phase_Request_CalcVersion);
    resetAppVersion();
    MtThread* pTHCalcVersion = new (16u) MtThread_HttpPatchManager_calcNormalVersionProc(0x80000, nullptr, "HPM::calcNormalVersionProc");
    if (pTHCalcVersion == nullptr) {
        return Result_ErrorVersionListDL;
    }
    pTHCalcVersion->resume();
    {
        setPhase(Phase_Request_DL_VersionList);
        VersionListListener* vll = new VersionListListener(mFileControlMngPtr->getFileControlPtr(0));
        ParallelsListenerManager* pl = new ParallelsListenerManager(vll);
        MtString mb_versionlist(versionlist_name);
        Result err = mClient.request(pl, mb_versionlist.ptr());
        if (err != Result_None) {
            delete pl;
            delete vll;
            pTHCalcVersion->terminate();
            delete pTHCalcVersion;
            pTHCalcVersion = nullptr;
            return err;
        }
        setPhase(Phase_Wait_DL_VersionList);
        while (pl->getPhase() != FileListener::Phase_Finished) {
            via::Thread::msecSleep(3);
            switch (pl->getPhase()) {
            case FileListener::Phase_Failed:
                delete pl;
                delete vll;
                pTHCalcVersion->terminate();
                delete pTHCalcVersion;
                pTHCalcVersion = nullptr;
                return Result_ErrorVersionListDL;
            case FileListener::Phase_Abort:
                delete pl;
                delete vll;
                pTHCalcVersion->terminate();
                delete pTHCalcVersion;
                pTHCalcVersion = nullptr;
                return Result_Abort;
            default:
                break;
            }
            if (mResultPtr != nullptr) {
                mResultPtr->setFailedCount(pl->getFailedCount());
            }
        }
        version_list = vll->getVersionList();
        if (isAbortFlag()) {
            delete pl;
            delete vll;
            pTHCalcVersion->terminate();
            delete pTHCalcVersion;
            pTHCalcVersion = nullptr;
            return Result_Abort;
        }
        bool empty = version_list.length() == 0;
        delete pl;
        delete vll;
        if (empty) {
            pTHCalcVersion->terminate();
            delete pTHCalcVersion;
            pTHCalcVersion = nullptr;
            return Result_ErrorVersionListSize;
        }
    }
    setPhase(Phase_Wait_CalcVersion);
    pTHCalcVersion->terminate();
    delete pTHCalcVersion;
    setPhase(Phase_Cheack_Version);
    if (mAppVersion.type == RequestType_NormalCheck) {
        const u32 ver_local_hdd = mAppVersion.info.normal_version;
        app_version = ver_local_hdd;
    }
    return Result_SuccessFinish;
}

u32 via::module::http_patch::HttpPatchManager::loadNormalVersionFile() {
    MtString version_path;
    version_path.format("%s%s/%s", via::path::getDrivePath(via::path::DriveType_Download, 0).ptr(), mClient.getmSaveDirectoryName(), HDDVersionFilePath);
    resetAppVersion();
    if (io::file::exist(version_path.ptr())) {
        MtFile rf(nullptr, MtFile::MODE_UNDEFINED);
        rf.open(version_path.ptr(), MtFile::MODE_READ, false);
        MtFileStream rs;
        rs.open(rf);
        MtStream* pmts = &rs;
        const size_t file_size = pmts->getLength();
        MT_STR buffer_ptr = new MT_CHAR[file_size + 1];
        memset(buffer_ptr, 0, file_size + 1);
        pmts->read(buffer_ptr, static_cast<u32>(file_size));
        pmts->close();
        MtString sfi_str(buffer_ptr);
        delete[] buffer_ptr;
        if (sfi_str.length() == 0) {
            return 0x10000;
        }
        return ::lexical_cast_u32_16(sfi_str.ptr());
    }
    return 0x10000;
}

bool via::module::http_patch::HttpPatchManager::abort() {
    mAbortFlag = true;
    via::module::network::utility::HttpDownloadManager& man = *::via::module::network::utility::HttpDownloadManager::instance();
    if (man.isInProgress()) {
        man.abortAll();
    }
    return true;
}

void via::module::http_patch::HttpPatchManager::setResultDetail(HPDErrCategory ecType, s32 errCode) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->mEcType = ecType;
    mResultPtr->mErCode = errCode;
}

const MtString& via::module::http_patch::HttpPatchManager::getDownloadDirectory() {
    return ::via::module::http_patch::HttpPatchManager::instance()->mDownloadDirectory;
}

void via::module::http_patch::HttpPatchManager::setErrFilePath(MT_CHAR* fn) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->setErrFilePath(fn);
}

void via::module::http_patch::HttpPatchManager::setDLFilePath(MT_CHAR* fn) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->setDLFilePath(fn);
}

void via::module::http_patch::HttpPatchManager::setInsFilePath(MT_CHAR* fn) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->setInsFilePath(fn);
}

void via::module::http_patch::HttpPatchManager::setProgressDL1File(f32 per) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->mPerDL1File = per;
}

void via::module::http_patch::HttpPatchManager::setProgressFarExtract(f32 per) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->mPerFarExtract = per;
}

f32 via::module::http_patch::HttpPatchManager::getDLSpeedMbps(f32 spdLimit) {
    if (mResultPtr != nullptr) {
        return mResultPtr->getDLSpeedMbps();
    } else {
        return spdLimit;
    }
}

void via::module::http_patch::HttpPatchManager::getDLRetryParams(HTTPDL_RETRY_PARAMS* buff) {
    if (mResultPtr != nullptr) {
        mResultPtr->getDLRetryParams(buff);
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 0) = 0x25800000000;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 8) = 0x4019999A;
    }
}

void via::module::http_patch::HttpPatchManager::getDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->getDLRetryStatus(buff);
}

void via::module::http_patch::HttpPatchManager::storeDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    if (mResultPtr == nullptr) {
        return;
    }
    mResultPtr->storeDLRetryStatus(buff);
}

via::module::http_patch::RequestParam* via::module::http_patch::HttpPatchManager::createRequestParam() {
    return new ::via::module::http_patch::RequestParam;
}

void via::module::http_patch::HttpPatchManager::deleteRequestParam(via::module::http_patch::RequestParam* result) {
    mResultPtr = nullptr;
    if (result == nullptr) {
        return;
    }
    delete result;
}

const MtString& via::module::http_patch::HttpPatchManager::getTempDirectory() {
    return ::via::module::http_patch::HttpPatchManager::instance()->mTempDirectory;
}

void via::module::http_patch::MtThread_HttpPatchManager_calcNormalVersionProc::execute(void* pcontext) {
    via::module::http_patch::HttpPatchManager* t0 = ::via::module::http_patch::HttpPatchManager::instance();
    t0->mAppVersion.info.normal_version = static_cast<s32>(t0->loadNormalVersionFile());
    t0->mAppVersion.type = ::via::module::http_patch::RequestType_ResVersion;
}

void via::module::http_patch::HttpPatchManager::addFailedFileInfo(const via::module::http_patch::ParallelsFileData& info) {
    MtAutoCriticalSection am(&mFaildListMutex);
    mFaildList.add(info);
}

