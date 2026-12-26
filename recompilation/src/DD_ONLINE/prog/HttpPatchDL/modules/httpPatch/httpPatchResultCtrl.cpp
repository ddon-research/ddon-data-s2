// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <string.h>
#include "httpPatchResultCtrl.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtPerformance.h"
#include "../../../../../MT/MtSynchronize.h"
#include "httpPatch.h"
#include "httpPatchTypes.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

via::module::http_patch::ExeVersionResult::ExeVersionResult() : via::module::http_patch::ResultBase(nullptr), mServerVersionLauncher(0), mServerVersionGameApp(0), mDefineVersionLauncher(0), mDefineVersionGameApp(0) {
}

f64 via::module::http_patch::ExeVersionResult::getProgress() const {
    return 0.0;
}

bool via::module::http_patch::ExeVersionResult::isMatchLauncher() const {
    return getServerVersionLauncher() == mDefineVersionLauncher;
}

bool via::module::http_patch::ExeVersionResult::isMatchGameApp() const {
    return getServerVersionGameApp() == mDefineVersionGameApp;
}

void via::module::http_patch::ResultBase::setDLRetryParams(HTTPDL_RETRY_PARAMS* buff) {
    setDLRetryParams(buff->lsrValid, buff->lsrTimeLimit, buff->lsrAveMbps, buff->maxRtCount);
}

void via::module::http_patch::ResultBase::getDLRetryParams(HTTPDL_RETRY_PARAMS* buff) {
    // Approximate from the ELF
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 8) = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 0) = t0;
}

void via::module::http_patch::ResultBase::storeDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    mRetryInfo.state = *buff;
}

void via::module::http_patch::ResultBase::getDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    *buff = mRetryInfo.state;
}

f32 via::module::http_patch::ResultBase::getDLSpeedMbps() {
    return mDLSpeedUR;
}

void via::module::http_patch::ResultBase::setDLFilePath(MT_CHAR* fn) {
    setFilePath(fn, &mDwnFPath);
    if (mDwnFPath.toName > 0) {
        int i;
        for (i = 0; i < mDwnFPath.toName; i++) {
            mErrF_URL.fnPath[i] = mDwnFPath.fnPath[i];
        }
        mErrF_URL.toName = mDwnFPath.toName;
    }
}

void via::module::http_patch::ResultBase::setInsFilePath(MT_CHAR* fn) {
    setFilePath(fn, &mInsFPath);
}

void via::module::http_patch::ResultBase::setErrFilePath(MT_CHAR* fn) {
    setFilePath(fn, &mErrFPath);
    int i;
    for (i = 0; mErrFPath.fnPath[mErrFPath.toName + i] != '\0'; i++) {
        if (mErrF_URL.toName + i >= 123) {
            i = 123 - mErrF_URL.toName;
            break;
        }
        mErrF_URL.fnPath[mErrF_URL.toName + i] = mErrFPath.fnPath[mErrFPath.toName + i];
    }
    mErrF_URL.fnPath[mErrF_URL.toName + i] = '\0';
}

void via::module::http_patch::ResultBase::startTotalPerfCounter() {
    mTotalPC.mPerfTime.last_ticks = static_cast<unsigned int>(::sceKernelGetProcessTime() / 1000ul);
    mTotalPC.mPerfTime.app_ticks = mTotalPC.mPerfTime.last_ticks;
    mTotalPC.mPerfTime.app_d_ticks = 0;
    mTotalPC.mStartTicks = 0;
    mTotalPC.mEndTicks = 0;
    mTotalPC.start();
}

via::module::http_patch::VersionResult::VersionResult() : via::module::http_patch::ResultBase(nullptr), mCheckLength(0), mCheckCount(0) {
    mAppVersion.normal_version = 0;
    mVersionList.clear();
}

bool via::module::http_patch::VersionResult::isUpdate() const {
    if (mVersionList.mThis.length() != 0) {
        return mAppVersion.normal_version < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 816)) + (static_cast<unsigned long>(mVersionList.mThis.length() - 1u) * 4)) + 0));
    } else {
        return mAppVersion.normal_version <= -1;
    }
}

f64 via::module::http_patch::VersionResult::getProgress() const {
    if (mCheckLength == 0) {
        return 0.0;
    }
    return static_cast<f64>(mCheckCount) / static_cast<f32>(mCheckLength);
}

u64 via::module::http_patch::VersionResult::getCheckLength() const {
    return mCheckLength;
}

u64 via::module::http_patch::VersionResult::getCheckCount() const {
    return mCheckCount;
}

