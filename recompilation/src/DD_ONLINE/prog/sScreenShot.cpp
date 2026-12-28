// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sScreenShot.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cHttpClient.h"
#include "cNetGameServer.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/rTextureJpeg.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sResource.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MT_CHAR headerFormat[108] = {
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    84,
    121,
    112,
    101,
    58,
    32,
    109,
    117,
    108,
    116,
    105,
    112,
    97,
    114,
    116,
    47,
    102,
    111,
    114,
    109,
    45,
    100,
    97,
    116,
    97,
    59,
    32,
    98,
    111,
    117,
    110,
    100,
    97,
    114,
    121,
    61,
    72,
    84,
    84,
    80,
    67,
    76,
    73,
    69,
    78,
    84,
    95,
    66,
    67,
    68,
    66,
    65,
    56,
    49,
    51,
    65,
    48,
    57,
    69,
    68,
    68,
    53,
    56,
    68,
    66,
    53,
    70,
    69,
    68,
    70,
    50,
    56,
    66,
    48,
    55,
    55,
    67,
    48,
    48,
    13,
    10,
    80,
    114,
    97,
    103,
    109,
    97,
    58,
    32,
    110,
    111,
    45,
    99,
    97,
    99,
    104,
    101,
    13,
    10,
    0,
};

static const MT_CHAR tokenKeyHeaderFormat[131] = {
    13,
    10,
    45,
    45,
    72,
    84,
    84,
    80,
    67,
    76,
    73,
    69,
    78,
    84,
    95,
    66,
    67,
    68,
    66,
    65,
    56,
    49,
    51,
    65,
    48,
    57,
    69,
    68,
    68,
    53,
    56,
    68,
    66,
    53,
    70,
    69,
    68,
    70,
    50,
    56,
    66,
    48,
    55,
    55,
    67,
    48,
    48,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    68,
    105,
    115,
    112,
    111,
    115,
    105,
    116,
    105,
    111,
    110,
    58,
    32,
    102,
    111,
    114,
    109,
    45,
    100,
    97,
    116,
    97,
    59,
    32,
    110,
    97,
    109,
    101,
    61,
    34,
    115,
    115,
    95,
    116,
    111,
    107,
    101,
    110,
    95,
    107,
    101,
    121,
    34,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    84,
    121,
    112,
    101,
    58,
    32,
    116,
    101,
    120,
    116,
    47,
    112,
    108,
    97,
    105,
    110,
    13,
    10,
    13,
    10,
    0,
};

static const MT_CHAR jpegDataHeaderFormat[137] = {
    13,
    10,
    45,
    45,
    72,
    84,
    84,
    80,
    67,
    76,
    73,
    69,
    78,
    84,
    95,
    66,
    67,
    68,
    66,
    65,
    56,
    49,
    51,
    65,
    48,
    57,
    69,
    68,
    68,
    53,
    56,
    68,
    66,
    53,
    70,
    69,
    68,
    70,
    50,
    56,
    66,
    48,
    55,
    55,
    67,
    48,
    48,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    68,
    105,
    115,
    112,
    111,
    115,
    105,
    116,
    105,
    111,
    110,
    58,
    32,
    102,
    111,
    114,
    109,
    45,
    100,
    97,
    116,
    97,
    59,
    32,
    110,
    97,
    109,
    101,
    61,
    34,
    100,
    97,
    116,
    97,
    34,
    59,
    32,
    102,
    105,
    108,
    101,
    110,
    97,
    109,
    101,
    61,
    34,
    45,
    34,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    84,
    121,
    112,
    101,
    58,
    32,
    105,
    109,
    97,
    103,
    101,
    47,
    106,
    112,
    101,
    103,
    13,
    10,
    13,
    10,
    0,
};

static const MT_CHAR descriptionHeaderFormat[136] = {
    13,
    10,
    45,
    45,
    72,
    84,
    84,
    80,
    67,
    76,
    73,
    69,
    78,
    84,
    95,
    66,
    67,
    68,
    66,
    65,
    56,
    49,
    51,
    65,
    48,
    57,
    69,
    68,
    68,
    53,
    56,
    68,
    66,
    53,
    70,
    69,
    68,
    70,
    50,
    56,
    66,
    48,
    55,
    55,
    67,
    48,
    48,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    68,
    105,
    115,
    112,
    111,
    115,
    105,
    116,
    105,
    111,
    110,
    58,
    32,
    102,
    111,
    114,
    109,
    45,
    100,
    97,
    116,
    97,
    59,
    32,
    110,
    97,
    109,
    101,
    61,
    34,
    100,
    101,
    115,
    99,
    114,
    105,
    112,
    116,
    105,
    111,
    110,
    34,
    13,
    10,
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    84,
    121,
    112,
    101,
    58,
    32,
    97,
    112,
    112,
    108,
    105,
    99,
    97,
    116,
    105,
    111,
    110,
    47,
    106,
    115,
    111,
    110,
    13,
    10,
    13,
    10,
    0,
};

static const MT_CHAR headerFormatKey[70] = {
    67,
    111,
    110,
    116,
    101,
    110,
    116,
    45,
    116,
    121,
    112,
    101,
    58,
    32,
    97,
    112,
    112,
    108,
    105,
    99,
    97,
    116,
    105,
    111,
    110,
    47,
    120,
    45,
    119,
    119,
    119,
    45,
    102,
    111,
    114,
    109,
    45,
    117,
    114,
    108,
    101,
    110,
    99,
    111,
    100,
    101,
    100,
    13,
    10,
    80,
    114,
    97,
    103,
    109,
    97,
    58,
    32,
    110,
    111,
    45,
    99,
    97,
    99,
    104,
    101,
    13,
    10,
    13,
    10,
    0,
};

sScreenShot* sScreenShot::mpInstance;

inline sScreenShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScreenShot::MyDTI sScreenShot::DTI("sScreenShot", &::cSystem::DTI, 4896ul, 0u, 0u);

MtObject* sScreenShot::MyDTI::newInstance() const {
    return new (16u) sScreenShot;
}

void* sScreenShot::operator new(size_t sz, u32 align) {
    return sScreenShot::getAllocator()->memAlloc(sz, align, sScreenShot::DTI.getID());
}

sScreenShot::sScreenShot() {
    sScreenShot::mpInstance = this;
    init();
}

void sScreenShot::init() {
    mIsSetup = false;
    mRno = 0;
    mIsSShotReq = false;
    mJpg_size = 0;
    mCnt = 0;
    mpJpg = nullptr;
    mShotStageNo = -1;
    mShotPos.x = MtVector3::Zero.x;
    mShotPos.y = MtVector3::Zero.y;
    mShotPos.z = MtVector3::Zero.z;
    mShotCategory = 0;
    mShotWeather = 0;
    mShotHard = 0;
    mShotPos.pad_ = 0.0f;
    mShotTime = 0;
    mShotComment.format("");
    mScreenShotJpgSize = 0;
    mpScreenShotJpg = nullptr;
    mpGMDRes = nullptr;
    mReqDeleteScreenShot = false;
    mpScreenShotTexture = nullptr;
    mScreenShotHandle = 0;
    initUpload();
}

sScreenShot::~sScreenShot() {
    finishScreenShot();
    releaseScreenShot();
    releaseScreenShotTexture();
    if (mpScreenShotTexture != nullptr) {
        sMain::getInstance()->breakJob(mScreenShotHandle);
        rTextureJpeg::deleteTextureJpeg(mpScreenShotTexture);
        mpScreenShotTexture = nullptr;
        mScreenShotHandle = 0;
    }
    releaseUpload();
}

void sScreenShot::releaseScreenShotTexture() {
    if (mpScreenShotTexture == nullptr) {
        return;
    }
    if (mScreenShotHandle != 0) {
        mReqDeleteScreenShot = true;
    } else {
        rTextureJpeg::deleteTextureJpeg(mpScreenShotTexture);
        mpScreenShotTexture = nullptr;
    }
}

void sScreenShot::releaseUpload() {
    cHttpClient* v2_4;
    if (mpHttpClient == nullptr) {
        return;
    } else {
        if (!mpHttpClient->isDone()) {
            v2_4 = mpHttpClient;
        } else {
            cHttpClient* v0_4 = mpHttpClient;
            cHttpClient* v1_4;
            for (;;) {
                v0_4->move();
                sceKernelUsleep(10000u);
                v1_4 = mpHttpClient;
                if (v1_4->mState != 0) {
                    v0_4 = v1_4;
                } else {
                    break;
                }
            }
            if (v1_4 != nullptr) {
                v2_4 = v1_4;
            } else {
                if (mpContentData != nullptr) {
                    MtMemoryAllocator::getAllocator(sScreenShot::DTI)->memFree(static_cast<void*>(mpContentData));
                    mpContentData = nullptr;
                }
                if (mJpegInfo.mpDataBuf != nullptr) {
                    MtMemoryAllocator::getAllocator(sScreenShot::DTI)->memFree(static_cast<void*>(mJpegInfo.mpDataBuf));
                    mJpegInfo.mpDataBuf = nullptr;
                    mJpegInfo.mDataSize = 0;
                }
                return;
            }
        }
    }
    delete v2_4;
    mpHttpClient = nullptr;
    if (mpContentData != nullptr) {
        MtMemoryAllocator::getAllocator(sScreenShot::DTI)->memFree(static_cast<void*>(mpContentData));
        mpContentData = nullptr;
    }
    if (mJpegInfo.mpDataBuf != nullptr) {
        MtMemoryAllocator::getAllocator(sScreenShot::DTI)->memFree(static_cast<void*>(mJpegInfo.mpDataBuf));
        mJpegInfo.mpDataBuf = nullptr;
        mJpegInfo.mDataSize = 0;
    }
}

void sScreenShot::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetup", &mIsSetup, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno", &mRno, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSShotReq", &mIsSShotReq, 1u, 0u);
}

void sScreenShot::reset() {
    if (!mIsSShotReq) {
        if (mIsSetup) {
            if (mpJpg != nullptr) {
                MtMemory::mpAllocatorType[7]->memFree(mpJpg);
            }
            mpJpg = nullptr;
            mJpg_size = 0;
            mIsSetup = false;
        }
    }
    if (mpScreenShotJpg != nullptr) {
        MtMemoryAllocator::getAllocator(sScreenShot::DTI)->memFree(mpScreenShotJpg);
    }
    mpScreenShotJpg = nullptr;
    mScreenShotJpgSize = 0;
    if (mpScreenShotTexture != nullptr) {
        if (mScreenShotHandle != 0) {
            mReqDeleteScreenShot = true;
        } else {
            rTextureJpeg::deleteTextureJpeg(mpScreenShotTexture);
            mpScreenShotTexture = nullptr;
        }
    }
    releaseUpload();
}

void sScreenShot::requestKill() {
    if (mIsSShotReq) {
        return;
    }
    if (!mIsSetup) {
        return;
    }
    if (mpJpg != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(mpJpg);
    }
    mpJpg = nullptr;
    mJpg_size = 0;
    mIsSetup = false;
}

void sScreenShot::move() {
    if (!sArea::getInstance()->getArea(2)->isInit()) {
        return;
    }
    move_main();
    JOBHANDLE t0 = mScreenShotHandle;
    if (t0 != 0) {
        if (!sMain::getInstance()->checkJob(t0)) {
            mScreenShotHandle = 0;
            t0 = 0;
        }
    }
    if (mReqDeleteScreenShot) {
        if (mpScreenShotTexture != nullptr) {
            if (t0 == 0) {
                rTextureJpeg::deleteTextureJpeg(mpScreenShotTexture);
                mpScreenShotTexture = nullptr;
                mScreenShotHandle = 0;
                mReqDeleteScreenShot = false;
            }
        } else {
            mReqDeleteScreenShot = false;
        }
    }
    move_upload();
}

void sScreenShot::move_main() {
    if (!mIsSetup) {
        return;
    }
    switch (mRno) {
    case RNO_REQ_WAIT:
        if (mIsSShotReq) {
            mRno = RNO_START;
        }
        break;
    case RNO_START:
        if (sRender::getInstance()->beginScreenShot()) {
            mRno = RNO_TRIGGER;
        } else {
            mIsSShotReq = false;
            mRno = RNO_REQ_WAIT;
        }
        break;
    case RNO_TRIGGER:
        sRender::getInstance()->setScreenShotTrigger();
        mRno = RNO_RESULT_WAIT;
        break;
    case RNO_RESULT_WAIT: {
        sRender::SCREENSHOT_RESULT result = sRender::getInstance()->screenShotResult();
        if (result == sRender::SCREENSHOT_OK) {
            saveShotInfo();
            mRno = RNO_JPG_OUT;
        } else if (result == sRender::SCREENSHOT_FAILED) {
            mRno = RNO_END;
        }
        break;
    }
    case RNO_JPG_OUT:
        releaseJpg();
        mJpg_size = sRender::getInstance()->getJpgSize();
        mpJpg = MtMemory::getAllocator(7u)->memAlloc(mJpg_size, 16u);
        sRender::getInstance()->outputJpg(mpJpg);
        mRno = RNO_END;
        break;
    case RNO_END:
        sRender::getInstance()->endScreenShot();
        mRno = RNO_EXPORT;
        break;
    case RNO_EXPORT: {
        MtString jpg_path;
        jpg_path.format("%s\\ss\\Dragon'sDogmaOnline_%d.jpg", sResource::getInstance()->getResourcePath(), MtTime::getCurrent().getTime());
        MtFile::createDirectoryEx(jpg_path.ptr());
        MtFile bjpg(jpg_path, MtFile::MODE_WRITE);
        bjpg.write(mpJpg, mJpg_size);
        bjpg.close();
        if (mpGMDRes != nullptr) {
            MT_CTSTR mPt = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12u);
            MT_CTSTR mGt = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 13u);
            MT_CTSTR mCm = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 14u);
            sRender::getInstance()->setPhotoExportParam(mPt, mGt, mCm);
        }
        sRender::getInstance()->setPhotoExportTriggerFromMemory(mpJpg, mJpg_size);
        mRno = RNO_RELEASE_TEX;
        break;
    }
    case RNO_RELEASE_TEX:
        if (sRender::getInstance()->photoExportResult() == sRender::EXPORT_PROCESSED) {
            break;
        }
        if (mpJpg != nullptr) {
            createScreenShot(mpJpg, mJpg_size);
            releaseJpg();
        }
        finishScreenShot();
        mIsSShotReq = false;
        mRno = RNO_REQ_WAIT;
        break;
    }
}

__attribute__((weak)) void sScreenShot::move_upload() {
    DDON_STUB("sScreenShot::move_upload")
    /* stub */
}

__attribute__((weak)) void sScreenShot::initUpload() {
    DDON_STUB("sScreenShot::initUpload")
    /* stub */
}

void sScreenShot::requestScreenShot() {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    }
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRnoMain()) {
        return;
    }
    if (mIsSShotReq) {
        return;
    }
    mIsSShotReq = true;
    startScreenShot();
}

bool sScreenShot::createScreenShotTexture() {
    rTextureJpeg* v0_1;
    if (mpScreenShotTexture == nullptr) {
        v0_1 = nullptr;
    } else {
        if (mScreenShotHandle != 0) {
            mReqDeleteScreenShot = true;
            v0_1 = mpScreenShotTexture;
        } else {
            rTextureJpeg::deleteTextureJpeg(mpScreenShotTexture);
            mpScreenShotTexture = nullptr;
            v0_1 = nullptr;
        }
    }
    if (mpScreenShotJpg != nullptr) {
        if (mScreenShotJpgSize != 0) {
            if (!isCreateScreenShotTexture()) {
                if (v0_1 == nullptr) {
                    rTextureJpeg* t0 = rTextureJpeg::createTextureJpeg(mpScreenShotJpg, mScreenShotJpgSize, mScreenShotHandle);
                    mpScreenShotTexture = t0;
                    return t0 != nullptr;
                }
            }
        }
    }
    return false;
}

rTexture* sScreenShot::getScreenShotTexture() {
    if (sMain::getInstance()->checkJob(mScreenShotHandle)) {
        return nullptr;
    }
    if (mReqDeleteScreenShot) {
        return nullptr;
    }
    rTextureJpeg* t0 = mpScreenShotTexture;
    if (t0->mIsJpegDecodedFailed) {
        return nullptr;
    }
    return t0->isUsage() ? t0 : nullptr;
}

bool sScreenShot::isExistsScreenShot() {
    if (mpScreenShotJpg != nullptr) {
        return mScreenShotJpgSize != 0;
    } else {
        return false;
    }
}

bool sScreenShot::analyzeMessage(MtString& dst, MtString key, u8* src, u32 size) {
    if (size > 1024) {
        return false;
    }
    dst = "";
    MT_CHAR msg[1024];
    strncpy(msg, reinterpret_cast<MT_CTSTR>(mListener.mHttpResult.mResultBuf), mListener.mHttpResult.mResultSize);
    MT_CTSTR ps = strstr(msg, key.ptr());
    if (ps == nullptr) {
        return false;
    }
    ps += key.length();
    MT_CTSTR pe = strchr(ps, '"');
    if (pe == nullptr) {
        return false;
    }
    *const_cast<MT_STR>(pe) = '\0';
    dst.copy(ps);
    return true;
}

u32 sScreenShot::uploadScreenShot() {
    return uploadScreenShot(mpScreenShotJpg, mScreenShotJpgSize);
}

u32 sScreenShot::uploadScreenShot(void* jpg_ptr, u32 jpg_size) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return RET_NOT_LOGIN;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return RET_NOT_STAGE;
    }
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRnoMain()) {
        return RET_NOT_GAME;
    }
    if (jpg_ptr == nullptr || jpg_size == 0) {
        return RET_NO_SSHOT;
    }
    if (!mIsGetTokenKey) {
        return RET_NG_UPLOAD_URL;
    }
    if (isGetToken()) {
        return RET_GET_TOKEN_NOW;
    }
    if (isUpload()) {
        return RET_UPLOAD_NOW;
    }
    releaseUploadData();
    mResult = RESULT_NONE;
    mHttpType = TYPE_UPLOAD;
    mpHttpClient = new (16u) cHttpClient;
    if (mpHttpClient == nullptr) {
        return RET_NOT_CLIENT;
    }
    MtString body[3];
    if (!createScreenShotData(jpg_ptr, jpg_size)) {
        return RET_NOT_BUFF;
    }
    createTextData();
    mListener.mHttpResult.clear();
    mpHttpClient->setRedirectPolicy();
    mpHttpClient->setUserAgent(mUserAgent);
    mpHttpClient->setTimeout();
    mHeader.format(headerFormat);
    body[0].format(tokenKeyHeaderFormat);
    body[1].format(jpegDataHeaderFormat);
    body[2].format(descriptionHeaderFormat);
    u32 contentSize = body[0].length() + mTokenKey.length() + body[1].length() + mJpegInfo.mDataSize + body[2].length() + mDescription.length() + 51;
    mpContentData = static_cast<MT_CHAR*>(getAllocator()->memAlloc(contentSize, 16u));
    if (mpContentData == nullptr) {
        releaseUploadData();
        return RET_FAILED;
    }
    u32 curSize = 0;
    MtMemory::copy(mpContentData + curSize, body[0], body[0].length());
    curSize += body[0].length();
    MtMemory::copy(mpContentData + curSize, mTokenKey, mTokenKey.length());
    curSize += mTokenKey.length();
    MtMemory::copy(mpContentData + curSize, body[1], body[1].length());
    curSize += body[1].length();
    MtMemory::copy(mpContentData + curSize, mJpegInfo.mpDataBuf, mJpegInfo.mDataSize);
    curSize += mJpegInfo.mDataSize;
    MtMemory::copy(mpContentData + curSize, body[2], body[2].length());
    curSize += body[2].length();
    MtMemory::copy(mpContentData + curSize, mDescription, mDescription.length());
    curSize += mDescription.length();
    MtMemory::copy(mpContentData + curSize, "\r\n--HTTPCLIENT_BCDBA813A09EDD58DB5FEDF28B077C00--\r\n", 51);
    s32 ret = mpHttpClient->sendRequest(&mListener, mUrnStr, mUrlStr, cHttpClient::METHOD_POST, mHeader, mpContentData, contentSize);
    if (ret < 0) {
        return RET_FAILED;
    }
    mIsGetTokenKey = false;
    return RET_SUCCESS;
}

bool sScreenShot::isGetToken() {
    return (mHttpType == 1) && (mpHttpClient != nullptr);
}

bool sScreenShot::isUpload() {
    return (mHttpType == 2) && (mpHttpClient != nullptr);
}

u32 sScreenShot::getTokenKey() {
    mIsGetTokenKey = false;
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return RET_NOT_LOGIN;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return RET_NOT_STAGE;
    }
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRnoMain()) {
        return RET_NOT_GAME;
    }
    if (!mIsGetAuthAddr) {
        return RET_NOT_GET_TOKEN;
    }
    if (isGetToken()) {
        return RET_GET_TOKEN_NOW;
    }
    if (isUpload()) {
        return RET_UPLOAD_NOW;
    }
    releaseUploadData();
    mResult = RESULT_NONE;
    mHttpType = TYPE_GET_KEY;
    MtString body;
    u32 contentSize;
    mListener.mHttpResult.clear();
    mpHttpClient = new (16u) cHttpClient;
    mpHttpClient->setRedirectPolicy(cHttpClient::REDIRECT_POLICY_ALWAYS);
    mpHttpClient->setUserAgent(mUserAgent);
    mpHttpClient->setTimeout(30000);
    mHeader.format(headerFormatKey);
    body.format("token=%s", static_cast<MT_CTSTR>(mGetToken));
    contentSize = body.length();
    mpContentData = static_cast<MT_CHAR*>(getAllocator()->memAlloc(contentSize, 16u));
    if (mpContentData == nullptr) {
        releaseUploadData();
        return RET_FAILED;
    }
    MtMemory::copy(mpContentData, static_cast<MT_CTSTR>(body), body.length());
    s32 ret = mpHttpClient->sendRequest(&mListener, mGetUrnStr, mGetUrlStr, cHttpClient::METHOD_POST, mHeader, mpContentData, contentSize);
    if (ret < 0) {
        return RET_FAILED;
    }
    return RET_SUCCESS;
}

void sScreenShot::tokenSplit(MT_CTSTR in_key, MT_CTSTR in_addr) {
    if (in_key == nullptr || in_addr == nullptr) {
        return;
    }
        MtString addr(in_addr);
        MT_CHAR urn[256] = {};
        MT_CHAR url[256] = {};
        u32 slash = 0;
        u32 url_index = 0;
        for (u32 i = 0; i < addr.length(); i++) {
            if (slash < 3) {
                if (addr[i] == '/') {
                    slash++;
                    if (slash == 3) {
                        url[url_index++] = '/';
                        continue;
                    }
                }
                urn[i] = addr[i];
            } else {
                url[url_index++] = addr[i];
            }
        }
        mIsGetAuthAddr = true;
        setTokenParam(in_key, urn, url);
}

void sScreenShot::setTokenParam(MtString key, MtString urn, MtString url) {
    mGetToken = key;
    mGetUrnStr = urn;
    mGetUrlStr = url;
}

const MtDTI& sScreenShot::getDTI() const {
    return sScreenShot::DTI;
}

void sScreenShot::HttpListener::onReceiveHeader(const cHttpClient::ResponseHeader* head_ptr) {
    if (static_cast<unsigned int>(head_ptr->mStatusCode - 200) > 99) {
        mHttpResult.mIsError = true;
    }
}

void sScreenShot::HttpListener::onReceiveData(void* data_ptr, s32 data_size) {
    s32 t0 = 4096 - mHttpResult.mResultSize;
    if (mHttpResult.mResultSize + data_size <= 4096) {
        t0 = data_size;
    }
    if (t0 > 0) {
        memcpy(mHttpResult.mResultBuf + mHttpResult.mResultSize, data_ptr, static_cast<size_t>(t0));
        mHttpResult.mResultSize += t0;
    }
}

void sScreenShot::HttpListener::onErrorEncounterd(s32 error_code) {
    mHttpResult.mIsError = true;
}

template const char* MtStringEx<512>::format(const char*, ...);

