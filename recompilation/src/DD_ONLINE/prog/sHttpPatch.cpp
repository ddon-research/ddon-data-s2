// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sHttpPatch.h"
#include "HttpPatchDL/modules/httpPatch/HttpPatchManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollisionUtil.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cSystem.h"
#include "HttpPatchDL/modules/httpPatch/httpPatch.h"
#include "HttpPatchDL/modules/httpPatch/httpPatchClient.h"
#include "HttpPatchDL/modules/httpPatch/httpPatchEntry.h"
#include "HttpPatchDL/modules/httpPatch/httpPatchResultCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sDDOMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sHttpPatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sHttpPatch::MyDTI sHttpPatch::DTI("sHttpPatch", &::cSystem::DTI, 168ul, 0u, 0u);

sHttpPatch* sHttpPatch::mpInstance;

MtObject* sHttpPatch::MyDTI::newInstance() const {
    return new (16u) sHttpPatch;
}

void* sHttpPatch::operator new(size_t sz, u32 align) {
    return sHttpPatch::getAllocator()->memAlloc(sz, align, sHttpPatch::DTI.getID());
}

sHttpPatch::sHttpPatch() {
    sHttpPatch::mpInstance = this;
    mModuleLoaded = false;
    mRnoCSE = 0;
    mSetuped = false;
    mpHPModule = nullptr;
    mpHPManager = nullptr;
    abort = false;
    abortLock = false;
    detailedMode = false;
    forceMatchedMode = false;
    selectServer = 0;
    phase = static_cast<sHttpPatch::Phase>(0);
    phaseNext = static_cast<sHttpPatch::Phase>(0);
    threadNum = 1;
    _UpdateResultCtrl = nullptr;
    _VersionResultCtrl = nullptr;
    _ExeVersionResultCtrl = nullptr;
    _ResultCtrl = nullptr;
    _Param = nullptr;
    forceMatchedVersionNo = 0;
    _SelectServer = static_cast<sHttpPatch::ServerType>(0);
    mExeVerCheckRno = 99;
    mNormalVerCheckRno = 99;
    mErrorCode = 0;
    mIsError = false;
    mIsAbort = false;
    mDLParam.lsrValid = 0;
    mDLParam.lsrTimeLimit = 600;
    mDLParam.lsrAveMbps = 2.4f;
    mDLParam.maxRtCount = 0u;
}

sHttpPatch::~sHttpPatch() {
    if (mpHPManager != nullptr) {
        mpHPManager->deleteResult(_ExeVersionResultCtrl);
        mpHPManager->deleteResult(_VersionResultCtrl);
        mpHPManager->deleteResult(_UpdateResultCtrl);
        mpHPManager->deleteRequestParam(_Param);
    }
    _ExeVersionResultCtrl = nullptr;
    _VersionResultCtrl = nullptr;
    _UpdateResultCtrl = nullptr;
    _Param = nullptr;
    mSetuped = false;
    mpInstance = nullptr;
    if (mpHPModule != nullptr) {
        delete mpHPModule;
    }
}

bool sHttpPatch::checkSetupEnable() {
    if (mSetuped) {
        return true;
    }
    if (mpHPModule == nullptr) {
        mpHPModule = new via::HttpPatchModule;
    }
    if (mpHPModule->initialize() != via::module::ModuleError_None) {
        return false;
    }
    mpHPManager = via::module::http_patch::HttpPatchManager::instance();
    selectServer = 0;
    _Param = mpHPManager->createRequestParam();
    _SelectServer = Local_VersionUp_010001;
    _Param->setParamRetryCount(3);
    _Param->setDownloadFileListName("filelist");
    _Param->setUserAgent("Capcom Web Client/2.0 (generic)");
    _Param->setUriAuthorityStr("");
    _Param->setParamDownloadFileListNameStr(MtString("filelist"));
    _Param->setParamDownloadVersionListNameStr(MtString("versionlist"));
    _Param->setParamSaveDirectoryNameStr(MtString("dlinfo"));
    _Param->mParam.mAllowInsecure = true;
    _Param->setParamRedirectPolicy(via::module::http_patch::RedirectPolicy_Always);
    _Param->mParam.mExecThreadNum = 1;
    mpHPManager->setDebugDraw(false);
    mSetuped = true;
    return true;
}

MtUI* sHttpPatch::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sHttpPatch::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sHttpPatch::move() {
    if (!checkSetupEnable()) {
        return;
    }
    mpHPModule->update();
    moveExeVerCheck();
    moveNormalVerCheck();
}

void sHttpPatch::moveExeVerCheck() {
    switch (mExeVerCheckRno) {
        case 0:
        {
            if (_ExeVersionResultCtrl != nullptr) {
                delete _ExeVersionResultCtrl;
                _ExeVersionResultCtrl = nullptr;
                mpHPManager->setupResultPtr(static_cast<via::module::http_patch::ResultBase*>(nullptr));
                mExeVerCheckRno = 1;
                via::module::http_patch::ExeVersionResult* t0 = mpHPManager->exeVersionCheck(_Param, 0x2020005u, 0x2020005u);
                _ExeVersionResultCtrl = t0;
                mDLParam.lsrValid = 0;
                mDLParam.lsrTimeLimit = 600;
                mDLParam.lsrAveMbps = 2.4f;
                mDLParam.maxRtCount = 0;
                if (_ExeVersionResultCtrl != nullptr) {
                    t0->setDLRetryParams(&mDLParam);
                    mExeVerCheckRno = 2;
                } else {
                    mExeVerCheckRno = 2;
                }
            } else {
                _ExeVersionResultCtrl = nullptr;
                mpHPManager->setupResultPtr(static_cast<via::module::http_patch::ResultBase*>(nullptr));
                mExeVerCheckRno = 1;
                via::module::http_patch::ExeVersionResult* t0 = mpHPManager->exeVersionCheck(_Param, 0x2020005u, 0x2020005u);
                _ExeVersionResultCtrl = t0;
                mDLParam.lsrValid = 0;
                mDLParam.lsrTimeLimit = 600;
                mDLParam.lsrAveMbps = 2.4f;
                mDLParam.maxRtCount = 0;
                if (_ExeVersionResultCtrl != nullptr) {
                    t0->setDLRetryParams(&mDLParam);
                    mExeVerCheckRno = 2;
                } else {
                    mExeVerCheckRno = 2;
                }
            }
            break;
        }
        case 1:
        {
            via::module::http_patch::ExeVersionResult* t0 = mpHPManager->exeVersionCheck(_Param, 0x2020005u, 0x2020005u);
            _ExeVersionResultCtrl = t0;
            mDLParam.lsrValid = 0;
            mDLParam.lsrTimeLimit = 600;
            mDLParam.lsrAveMbps = 2.4f;
            mDLParam.maxRtCount = 0;
            if (_ExeVersionResultCtrl != nullptr) {
                t0->setDLRetryParams(&mDLParam);
                mExeVerCheckRno = 2;
            } else {
                mExeVerCheckRno = 2;
            }
            break;
        }
        case 2:
        {
            if (_ExeVersionResultCtrl->mPhase == via::module::http_patch::Phase_Failed) {
                mExeVerCheckRno = 4;
                if (_ExeVersionResultCtrl != nullptr) {
                    if (_ExeVersionResultCtrl->mEcType == HPDE_Http) {
                        s32 t1 = _ExeVersionResultCtrl->mErCode;
                        mIsError = true;
                        if (isAbort()) {
                            mErrorCode = -1;
                        } else {
                            mErrorCode = t1;
                        }
                    } else {
                        mIsError = true;
                        if (isAbort()) {
                            mErrorCode = -1;
                        } else {
                            mErrorCode = static_cast<s32>(_ExeVersionResultCtrl->mEcType);
                        }
                    }
                } else {
                    mIsError = true;
                    if (isAbort()) {
                        mErrorCode = -1;
                    } else {
                        mErrorCode = 0;
                    }
                }
            } else {
                if (_ExeVersionResultCtrl->mPhase == via::module::http_patch::Phase_Finish) {
                    mExeVerCheckRno = 3;
                }
            }
            break;
        }
        case 3:
        {
            mExeVerCheckRno = 5;
            break;
        }
        case 4:
        {
            mExeVerCheckRno = 99;
            break;
        }
        case 5:
        {
            mExeVerCheckRno = 99;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sHttpPatch::moveNormalVerCheck() {
    switch (mNormalVerCheckRno) {
        case 0:
        {
            if (_VersionResultCtrl != nullptr) {
                delete _VersionResultCtrl;
                _VersionResultCtrl = nullptr;
                mpHPManager->setupResultPtr(static_cast<via::module::http_patch::ResultBase*>(nullptr));
                mNormalVerCheckRno = 1;
                via::module::http_patch::VersionResult* t0 = mpHPManager->nomalVersionCheck(_Param);
                _VersionResultCtrl = t0;
                mDLParam.lsrValid = 0;
                mDLParam.lsrTimeLimit = 600;
                mDLParam.lsrAveMbps = 2.4f;
                mDLParam.maxRtCount = 0;
                if (_VersionResultCtrl != nullptr) {
                    t0->setDLRetryParams(&mDLParam);
                    mNormalVerCheckRno = 2;
                } else {
                    mNormalVerCheckRno = 2;
                }
            } else {
                _VersionResultCtrl = nullptr;
                mpHPManager->setupResultPtr(static_cast<via::module::http_patch::ResultBase*>(nullptr));
                mNormalVerCheckRno = 1;
                via::module::http_patch::VersionResult* t0 = mpHPManager->nomalVersionCheck(_Param);
                _VersionResultCtrl = t0;
                mDLParam.lsrValid = 0;
                mDLParam.lsrTimeLimit = 600;
                mDLParam.lsrAveMbps = 2.4f;
                mDLParam.maxRtCount = 0;
                if (_VersionResultCtrl != nullptr) {
                    t0->setDLRetryParams(&mDLParam);
                    mNormalVerCheckRno = 2;
                } else {
                    mNormalVerCheckRno = 2;
                }
            }
            break;
        }
        case 1:
        {
            via::module::http_patch::VersionResult* t0 = mpHPManager->nomalVersionCheck(_Param);
            _VersionResultCtrl = t0;
            mDLParam.lsrValid = 0;
            mDLParam.lsrTimeLimit = 600;
            mDLParam.lsrAveMbps = 2.4f;
            mDLParam.maxRtCount = 0;
            if (_VersionResultCtrl != nullptr) {
                t0->setDLRetryParams(&mDLParam);
                mNormalVerCheckRno = 2;
            } else {
                mNormalVerCheckRno = 2;
            }
            break;
        }
        case 2:
        {
            if (_VersionResultCtrl->mPhase == via::module::http_patch::Phase_Failed) {
                mNormalVerCheckRno = 3;
                if (_VersionResultCtrl != nullptr) {
                    if (_VersionResultCtrl->mEcType == HPDE_Http) {
                        s32 t1 = _VersionResultCtrl->mErCode;
                        mIsError = true;
                        if (isAbort()) {
                            mErrorCode = -1;
                        } else {
                            mErrorCode = t1;
                        }
                    } else {
                        mIsError = true;
                        if (isAbort()) {
                            mErrorCode = -1;
                        } else {
                            mErrorCode = static_cast<s32>(_VersionResultCtrl->mEcType);
                        }
                    }
                } else {
                    mIsError = true;
                    if (isAbort()) {
                        mErrorCode = -1;
                    } else {
                        mErrorCode = 0;
                    }
                }
            } else {
                if (_VersionResultCtrl->mPhase == via::module::http_patch::Phase_Finish) {
                    mNormalVerCheckRno = 4;
                    forceMatchedVersionNo = static_cast<s32>(_VersionResultCtrl->mVersionList.mThis.length() - 1u);
                }
            }
            break;
        }
        case 3:
        {
            mNormalVerCheckRno = 99;
            break;
        }
        case 4:
        {
            mNormalVerCheckRno = 99;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sHttpPatch::abortUpdate() {
    if (mExeVerCheckRno != 2) {
        if (mNormalVerCheckRno == 2) {
            if (mpHPManager != nullptr) {
                mpHPManager->abort();
                mIsAbort = true;
            }
        }
    } else {
        if (mpHPManager != nullptr) {
            mpHPManager->abort();
            mIsAbort = true;
        }
    }
}

void sHttpPatch::registDLServer() {
    MtString url;
    MT_CHAR DLServerURL[256];
    cCmdLineLoginInfo::getDownloadServerURL(DLServerURL);
    url = DLServerURL;
    if (url.length() == 0) {
        url = "";
    }
    _Param->setUriAuthorityStr(url.ptr());
}

void sHttpPatch::reqExeVerCheck() {
    mErrorCode = 0;
    mIsError = false;
    mIsAbort = false;
    registDLServer();
    mExeVerCheckRno = 0;
}

bool sHttpPatch::isUpdateExeLauncher() {
    if (_ExeVersionResultCtrl != nullptr) {
        return !_ExeVersionResultCtrl->isMatchLauncher();
    } else {
        return false;
    }
}

bool sHttpPatch::isUpdateExeGameApp() {
    if (_ExeVersionResultCtrl != nullptr) {
        return !_ExeVersionResultCtrl->isMatchGameApp();
    } else {
        return false;
    }
}

void sHttpPatch::reqNormalVerCheck() {
    mErrorCode = 0;
    mIsError = false;
    mNormalVerCheckRno = 0;
}

bool sHttpPatch::isUpdate() {
    if (_VersionResultCtrl != nullptr) {
        return _VersionResultCtrl->isUpdate();
    } else {
        return false;
    }
}

void sHttpPatch::clearResult() {
    if (_ExeVersionResultCtrl != nullptr) {
        delete _ExeVersionResultCtrl;
    }
    if (_VersionResultCtrl != nullptr) {
        delete _VersionResultCtrl;
    }
    _VersionResultCtrl = nullptr;
    _ExeVersionResultCtrl = nullptr;
    mpHPManager->setupResultPtr(static_cast<via::module::http_patch::ResultBase*>(nullptr));
}

const MtDTI& sHttpPatch::getDTI() const {
    return sHttpPatch::DTI;
}

