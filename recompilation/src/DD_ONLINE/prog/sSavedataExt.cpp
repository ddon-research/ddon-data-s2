// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include "sSavedataExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cEditParam.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSavedata.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cStorageData::getDTI() const {
    return cStorageData::DTI;
}

__attribute__((weak)) void cStorageData::save(MtDataWriter& w, u32 SaveVersion) {
    DDON_STUB("cStorageData::save")
    /* stub */
}

__attribute__((weak)) void cStorageData::load(MtDataReader& r, u32 CurrentVersion, u32 LoadVersion) {
    DDON_STUB("cStorageData::load")
    /* stub */
}

inline cStorageData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStorageData::MyDTI cStorageData::DTI("cStorageData", &::cStorageDataBase::DTI, 176ul, 0u, 0u);

__attribute__((weak)) MtObject* cStorageData::MyDTI::newInstance() const {
    DDON_STUB("cStorageData::MyDTI::newInstance")
    return nullptr;
}

void cStorageData::stOptionDataSystem::setDefault() {
    // Approximate from the ELF
    mGamma = 50;
    mVolChatRcv = 100;
    mVolSysSE = 100;
    mVolVoiceNpc = 100;
    mVolVoicePawn = 100;
    mVolVoicePl = 100;
    mVolVoicePt = 100;
    mVolVoiceEm = 100;
    mVolVoiceSCC = 100;
    mVolBGMBattle = 80;
    mVolBGMOther = 80;
    mVolSEOther = 100;
    mVolSEEnv = 100;
    mVolSEEm = 100;
    mVolSEPl = 100;
    mVolSEPt = 100;
    mPadVibration = true;
    mActPltType = 0;
    mIsDirectChat = true;
    mIsCamVRevPad = false;
    mIsCamHRevPad = false;
    mIsCamVRevKeyboard = false;
    mIsCamHRevKeyboard = false;
    mCamSpdPad = 50;
    mCamSpdMouse = 50;
    mMouseCursorSpd = 50;
    mOthersEffTrans = 0;
    mLightHardwareMode = 1;
    mFrameRate = 0;
    mTexResolution = 0;
    mAntiAliasing = 1;
    mShadowQuality = 2;
    mShadowResolution = 2;
    mShadowDistance = 1;
    mShadow00 = 0;
    mShadow01 = 0;
    mShadow02 = 0;
    mShadowVtxSmoother = 0;
    mShadowLantern = 1;
    mGrassVolume = 100;
    mGrassQuality = 0;
    mGrassDistance = 0;
    mOmDistance = 0;
    mOmLOD = 0;
    mChrDispNum = 1;
    mChrDispDistance = 1;
    mEftBGQuality = 2;
    mEftBattleTarget = 1;
    mEftResponse = 2;
    mKeyJobLinks[9] = 0;
    mKeyJobLinks[7] = 0;
    mKeyJobLinks[8] = 0;
    mUILarge = false;
    mKeyJobLinks[0] = 0;
    mKeyJobLinks[1] = 0;
    mKeyJobLinks[2] = 0;
    mKeyJobLinks[3] = 0;
    mKeyJobLinks[4] = 0;
    mKeyJobLinks[5] = 0;
    mKeyJobLinks[6] = 0;
}

__attribute__((weak)) void cStorageData::stOptionDataSystem::writeData(MtDataWriter& w, u32 SaveVersion) {
    DDON_STUB("cStorageData::stOptionDataSystem::writeData")
    /* stub */
}

__attribute__((weak)) void cStorageData::stOptionDataSystem::readData(MtDataReader& r, u32 CurrentVersion, u32 LoadVersion) {
    DDON_STUB("cStorageData::stOptionDataSystem::readData")
    /* stub */
}

bool cStorageData::stOptionDataSystem::reflectSavedGraphicOptionToGame() const {
    sRender::getInstance()->mDACGamma = 1.0f + ((0.4f * static_cast<float>(mGamma - 50)) / 100.0f);
    sRender::getInstance()->mUpdateGamma = true;
    return true;
}

void cStorageData::stTutorialGuide::readData(MtDataReader& r, u32 CurrentVersion, u32 LoadVersion) {
    // Approximate from the ELF
    mFinishTutorial[0] = r.readU32();
    mFinishTutorial[1] = r.readU32();
    mFinishTutorial[2] = r.readU32();
    mFinishTutorial[3] = r.readU32();
    mFinishTutorial[4] = r.readU32();
    mFinishTutorial[5] = r.readU32();
    mFinishTutorial[6] = r.readU32();
    mFinishTutorial[7] = r.readU32();
    if (LoadVersion <= 0x1000008u) {
        mFinishTutorial[14] = 0;
        mFinishTutorial[15] = 0;
        mFinishTutorial[12] = 0;
        mFinishTutorial[13] = 0;
        mFinishTutorial[10] = 0;
        mFinishTutorial[11] = 0;
        mFinishTutorial[8] = 0;
        mFinishTutorial[9] = 0;
    } else {
        mFinishTutorial[8] = r.readU32();
        mFinishTutorial[9] = r.readU32();
        mFinishTutorial[10] = r.readU32();
        mFinishTutorial[11] = r.readU32();
        mFinishTutorial[12] = r.readU32();
        mFinishTutorial[13] = r.readU32();
        mFinishTutorial[14] = r.readU32();
        mFinishTutorial[15] = r.readU32();
    }
    mLatestTutorial[0] = r.readU32();
    mLatestTutorial[1] = r.readU32();
    mLatestTutorial[2] = r.readU32();
    mLatestTutorial[3] = r.readU32();
    mLatestTutorial[4] = r.readU32();
}

cStorageDataEdit::~cStorageDataEdit() {
}

const MtDTI& cStorageDataBase::getDTI() const {
    return cStorageDataBase::DTI;
}

bool cStorageDataBase::isWriteUserHeader() const {
    return false;
}

bool cStorageDataBase::saveUserHeader(MtDataWriter& w) {
    return false;
}

bool cStorageDataBase::loadUserHeader(MtDataReader& r) {
    return false;
}

u32 cStorageDataBase::getUserHeaderSize() const {
    return 0;
}

inline cStorageDataBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStorageDataBase::MyDTI cStorageDataBase::DTI("cStorageDataBase", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cStorageDataBase::MyDTI::newInstance() const {
    return new (16u) cStorageDataBase;
}

__attribute__((noinline)) cStorageDataBase::UserHeader::UserHeader() {
    snprintf(playerName, sizeof(playerName), "%s", "");
    snprintf(comment, sizeof(comment), "%s", "");
    createTime = MtTime::getCurrent().getTime();
    bodyType = 0;
}

const MtDTI& cStorageDataEdit::getDTI() const {
    return cStorageDataEdit::DTI;
}

void cStorageDataEdit::save(MtDataWriter& w, u32 SaveVersion) {
    // Approximate from the ELF
    w.writeString(&mPlayerName[0]);
    w.writeString(&mComment[0]);
    u8 t0 = mBodyType;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = t0;
    w.mSeekPt = w.mSeekPt + 1u;
    w.writeS32(mHair);
    w.writeS32(mBeard);
    w.writeS32(mMakeup);
    w.writeS32(mScar);
    w.writeF32(mWrinkleValue);
    w.writeS32(mEyePresetNo);
    w.writeS32(mEyebrowTexNo);
    w.writeS32(mNosePresetNo);
    w.writeS32(mMouthPresetNo);
    w.writeF32(mSokutoubuValue);
    w.writeF32(mHitaiValue);
    w.writeF32(mMimijyougeValue);
    w.writeF32(mMabisasijyougeValue);
    w.writeF32(mHitomiookisaValue);
    w.writeF32(mMeookisaValue);
    w.writeF32(mMekaitenValue);
    w.writeF32(mKannkakuValue);
    w.writeF32(mEyebrowUVOffsetYValue);
    w.writeF32(mEyebrowUVOffsetXValue);
    w.writeF32(mMayukaitenValue);
    w.writeF32(mMikentakasaValue);
    w.writeF32(mMikenhabaValue);
    w.writeF32(mHanajyougeValue);
    w.writeF32(mHanahabaValue);
    w.writeF32(mHanatakasaValue);
    w.writeF32(mHanakakudoValue);
    w.writeF32(mHohobonejyougeValue);
    w.writeF32(mHohoboneryouValue);
    w.writeF32(mMimiookisaValue);
    w.writeF32(mMimimukiValue);
    if (SaveVersion > 0x1000015u) {
        w.writeF32(mElfmimi);
    }
    w.writeF32(mHanakuchijyougeValue);
    w.writeF32(mAgozengoValue);
    w.writeF32(mKuchihabaValue);
    w.writeF32(mKuchiatsusaValue);
    w.writeF32(mHohonikuValue);
    w.writeF32(mAgosakijyougeValue);
    w.writeF32(mAgosakihabaValue);
    w.writeF32(mErahonejyougeValue);
    w.writeF32(mErahonehabaValue);
    w.writeF32(mHeightValue);
    w.writeF32(mHeadSizeValue);
    w.writeF32(mNeckOffsetValue);
    w.writeF32(mNeckScaleValue);
    w.writeF32(mUpperBodyScaleXValue);
    w.writeF32(mBellySizeValue);
    w.writeF32(mTeatScaleValue);
    w.writeF32(mTekubiSizeValue);
    w.writeF32(mKoshiOffsetValue);
    w.writeF32(mKoshiSizeValue);
    w.writeF32(mAnkleOffsetValue);
    w.writeF32(mFatValue);
    w.writeF32(mMuscleValue);
    w.writeF32(mMotionFilterValue);
    w.writeS32(mColorSkin);
    w.writeS32(mColorHair);
    w.writeS32(mColorBeard);
    w.writeS32(mColorEyebrow);
    w.writeS32(mColorREye);
    w.writeS32(mColorLEye);
    w.writeS32(mColorMakeup);
}

void cStorageDataEdit::load(MtDataReader& r, u32 CurrentVersion, u32 LoadVererion) {
    r.readString(&mPlayerName[0], 64u);
    r.readString(&mComment[0], 64u);
    nDDOIO::readData(r, mBodyType);
    mHair = r.readS32();
    mBeard = r.readS32();
    mMakeup = r.readS32();
    mScar = r.readS32();
    mWrinkleValue = r.readF32();
    mEyePresetNo = r.readS32();
    mEyebrowTexNo = r.readS32();
    mNosePresetNo = r.readS32();
    mMouthPresetNo = r.readS32();
    mSokutoubuValue = r.readF32();
    mHitaiValue = r.readF32();
    mMimijyougeValue = r.readF32();
    mMabisasijyougeValue = r.readF32();
    mHitomiookisaValue = r.readF32();
    mMeookisaValue = r.readF32();
    mMekaitenValue = r.readF32();
    mKannkakuValue = r.readF32();
    mEyebrowUVOffsetYValue = r.readF32();
    mEyebrowUVOffsetXValue = r.readF32();
    mMayukaitenValue = r.readF32();
    mMikentakasaValue = r.readF32();
    mMikenhabaValue = r.readF32();
    mHanajyougeValue = r.readF32();
    mHanahabaValue = r.readF32();
    mHanatakasaValue = r.readF32();
    mHanakakudoValue = r.readF32();
    mHohobonejyougeValue = r.readF32();
    mHohoboneryouValue = r.readF32();
    mMimiookisaValue = r.readF32();
    mMimimukiValue = r.readF32();
    if (LoadVererion > 0x1000015u) {
        mElfmimi = r.readF32();
    } else {
        mElfmimi = 0.0f;
    }
    nDDOIO::readData(r, mHanakuchijyougeValue);
    nDDOIO::readData(r, mAgozengoValue);
    nDDOIO::readData(r, mKuchihabaValue);
    nDDOIO::readData(r, mKuchiatsusaValue);
    nDDOIO::readData(r, mHohonikuValue);
    nDDOIO::readData(r, mAgosakijyougeValue);
    nDDOIO::readData(r, mAgosakihabaValue);
    nDDOIO::readData(r, mErahonejyougeValue);
    nDDOIO::readData(r, mErahonehabaValue);
    nDDOIO::readData(r, mHeightValue);
    nDDOIO::readData(r, mHeadSizeValue);
    nDDOIO::readData(r, mNeckOffsetValue);
    nDDOIO::readData(r, mNeckScaleValue);
    nDDOIO::readData(r, mUpperBodyScaleXValue);
    nDDOIO::readData(r, mBellySizeValue);
    nDDOIO::readData(r, mTeatScaleValue);
    nDDOIO::readData(r, mTekubiSizeValue);
    nDDOIO::readData(r, mKoshiOffsetValue);
    nDDOIO::readData(r, mKoshiSizeValue);
    nDDOIO::readData(r, mAnkleOffsetValue);
    nDDOIO::readData(r, mFatValue);
    nDDOIO::readData(r, mMuscleValue);
    nDDOIO::readData(r, mMotionFilterValue);
    nDDOIO::readData(r, mColorSkin);
    nDDOIO::readData(r, mColorHair);
    nDDOIO::readData(r, mColorBeard);
    nDDOIO::readData(r, mColorEyebrow);
    nDDOIO::readData(r, mColorREye);
    nDDOIO::readData(r, mColorLEye);
    nDDOIO::readData(r, mColorMakeup);
    mPlayerName[63] = 0;
    mComment[63] = 0;
}

bool cStorageDataEdit::isWriteUserHeader() const {
    return true;
}

bool cStorageDataEdit::saveUserHeader(MtDataWriter& w) {
    w.writeU32(1u);
    w.write(static_cast<const void*>(&mUserHeader.playerName[0]), 208u);
    return true;
}

bool cStorageDataEdit::loadUserHeader(MtDataReader& r) {
    if (r.readU32() == 1) {
        r.read(static_cast<void*>(&mUserHeader.playerName[0]), 208u);
        mUserHeader.playerName[63] = 0;
        mUserHeader.comment[127] = 0;
        return true;
    } else {
        return false;
    }
}

u32 cStorageDataEdit::getUserHeaderSize() const {
    return 212;
}

inline cStorageDataEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStorageDataEdit::MyDTI cStorageDataEdit::DTI("cStorageDataEdit", &::cStorageDataBase::DTI, 624ul, 0u, 0u);

__attribute__((weak)) MtObject* cStorageDataEdit::MyDTI::newInstance() const {
    DDON_STUB("cStorageDataEdit::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sSavedataExt::getDTI() const {
    return sSavedataExt::DTI;
}

void* sSavedataExt::operator new(size_t sz, u32 align) {
    return sSavedataExt::getAllocator()->memAlloc(sz, align, sSavedataExt::DTI.getID());
}

sSavedataExt::sSavedataExt() {
    DDON_STUB("sSavedataExt::sSavedataExt")
    /* stub */
}

sSavedataExt::~sSavedataExt() {
    DDON_STUB("sSavedataExt::~sSavedataExt")
    /* stub */
}

void sSavedataExt::move() {
    this->sSavedata::move();
}

sSavedata::RESULT sSavedataExt::saveData(SAVEDATA_TYPE Type) {
    // Approximate from the ELF
    mOverWrite = false;
    setSaveInfo(Type);
    if (static_cast<int>(Type) <= 1) {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageDataEdit), false);
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageData), false);
            } else {
                return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(nullptr), false);
            }
        }
    } else {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageDataEdit), false);
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageData), false);
            } else {
                return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(nullptr), false);
            }
        }
    }
}

sSavedata::RESULT sSavedataExt::saveDataNewData(SAVEDATA_TYPE Type) {
    // Approximate from the ELF
    mOverWrite = true;
    setSaveInfo(Type);
    if (static_cast<int>(Type) <= 1) {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageDataEdit), true);
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageData), true);
            } else {
                return saveData(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(nullptr), true);
            }
        }
    } else {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageDataEdit), true);
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageData), true);
            } else {
                return saveData(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(nullptr), true);
            }
        }
    }
}

__attribute__((weak)) sSavedata::RESULT sSavedataExt::saveEditData(const cEditParam& EditParam, MT_CTSTR name, MT_CTSTR comment, MT_CTSTR sex) {
    DDON_STUB("sSavedataExt::saveEditData")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedataExt::loadData(SAVEDATA_TYPE Type) {
    DDON_STUB("sSavedataExt::loadData")
    return {};
}

sSavedata::RESULT sSavedataExt::loadDataList(SAVEDATA_TYPE Type) {
    // Approximate from the ELF
    clearData();
    if (static_cast<int>(Type) <= 1) {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return loadDataList(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageDataEdit));
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return loadDataList(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(&mStorageData));
            } else {
                return loadDataList(sSavedataExt::mSaveDataInfo[Type].mDirectoryPostfixName, static_cast<cStorageDataBase*>(nullptr));
            }
        }
    } else {
        if (Type == SAVEDATA_TYPE_EDIT) {
            return loadDataList(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageDataEdit));
        } else {
            if (Type == SAVEDATA_TYPE_MAIN) {
                return loadDataList(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(&mStorageData));
            } else {
                return loadDataList(static_cast<MT_CTSTR>(nullptr), static_cast<cStorageDataBase*>(nullptr));
            }
        }
    }
}

void sSavedataExt::settingSaveDataConfig() {
    setGameTitle();
}

__attribute__((weak)) void sSavedataExt::setLoadData(SAVEDATA_TYPE Type) {
    u32 t1 = mLoadVersion;
    if (t1 != DATA_VERSION_NODATA) {
        cStorageDataBase* t2 = nullptr;
        if (Type == SAVEDATA_TYPE_MAIN) {
            t2 = &mStorageData;
        } else if (Type == SAVEDATA_TYPE_EDIT) {
            t2 = &mStorageDataEdit;
        }
        u32 t3 = mCurrentVersion;
        MtMemoryStream t4(mpSaveBuff, SAVE_DATA_SIZE, MtMemoryStream::MODE_READ);
        MtDataReader t5(t4, MtDataReader::DEFAULT_BUFFERSIZE);
        t2->load(t5, t3, t1);
        t5.flush();
    }
}

bool sSavedataExt::isBusy() {
    return mState != 0;
}

bool sSavedataExt::beginExistCheck() {
    return this->sSavedata::beginExistCheck() == 0;
}

u32 sSavedataExt::getSavedataSize() {
    return 0x19000;
}

__attribute__((weak)) u32 sSavedataExt::getRequireSaveDataHDDSizeKB(MT_CTSTR DirName) {
    DDON_STUB("sSavedataExt::getRequireSaveDataHDDSizeKB")
    return {};
}

bool sSavedataExt::beginHddSpaceCheck(u32 SaveDataSize) {
    mState = 1;
    mResult = 0;
    mNeedHddSizeKB = 0;
    if (isCheckTrophySize()) {
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->mAchievementBootup) {
            mResult = 8;
        }
    }
    if (SaveDataSize == 0) {
        u32 requireHDDSizeKB = getRequireSaveDataHDDSizeKB("SAVEDATA");
        mNeedHddSizeKB = mNeedHddSizeKB + requireHDDSizeKB;
        mState = 0;
        return true;
    } else {
        mState = 0;
        return true;
    }
}

bool sSavedataExt::isHddSpaceCheckBusy() {
    return mState != 0;
}

u32 sSavedataExt::getNeedHddSizeKB() {
    return mNeedHddSizeKB;
}

cStorageData& sSavedataExt::getStorageData() {
    return mStorageData;
}

cStorageDataEdit& sSavedataExt::getStorageDataEdit() {
    return mStorageDataEdit;
}

__attribute__((weak)) bool sSavedataExt::setSaveInfo(SAVEDATA_TYPE Type) {
    DDON_STUB("sSavedataExt::setSaveInfo")
    return {};
}

__attribute__((weak)) void sSavedataExt::copySaveHeader(cStorageDataBase::UserHeader& dstHeader, const cStorageDataBase::UserHeader& srcheader) {
    snprintf(dstHeader.playerName, sizeof(dstHeader.playerName), "%s", srcheader.playerName);
    snprintf(dstHeader.comment, sizeof(dstHeader.comment), "%s", srcheader.comment);
    dstHeader.createTime = srcheader.createTime;
    dstHeader.bodyType = srcheader.bodyType;
}

__attribute__((weak)) sSavedata::RESULT sSavedataExt::saveData(MT_CTSTR DirName, cStorageDataBase* pStorageData, bool isNewData) {
    DDON_STUB("sSavedataExt::saveData")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedataExt::saveDataList(MT_CTSTR DirName, cStorageDataBase* pStorageData) {
    DDON_STUB("sSavedataExt::saveDataList")
    return {};
}

__attribute__((weak)) sSavedata::RESULT sSavedataExt::loadDataList(MT_CTSTR DirName, cStorageDataBase* pStorageData) {
    // Approximate from the ELF
    if (pStorageData != nullptr) {
        if (DirName != nullptr) {
            if (DirName != mSaveDataDirName.ptr()) {
                if (mSaveDataDirName.value != nullptr) {
                    if (sceAtomicAdd32Relaxed(&mSaveDataDirName.value->ref, -1) == 1) {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mSaveDataDirName.value));
                        mSaveDataDirName.value = nullptr;
                        size_t t0 = strlen(DirName);
                        if (static_cast<unsigned int>(t0) != 0) {
                            void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                            mSaveDataDirName.value = static_cast<MtString::STRING*>(t1);
                            mSaveDataDirName.value->ref = 1;
                            mSaveDataDirName.value->length = static_cast<unsigned int>(t0);
                            strcpy(reinterpret_cast<char*>(mSaveDataDirName.value->str), DirName);
                            setSaveDataSearchCond(DirName, 0u, 0u);
                            mUseSearchCond = true;
                            clearData();
                            RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                            if (t2 == 0) {
                                RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                                if (t3 == 0) {
                                    RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                    if (t4 != 0) {
                                        return t4;
                                    } else {
                                        return beginListLoad();
                                    }
                                } else {
                                    return t3;
                                }
                            } else {
                                return t2;
                            }
                        } else {
                            mSaveDataDirName.value = nullptr;
                            setSaveDataSearchCond(DirName, 0u, 0u);
                            mUseSearchCond = true;
                            clearData();
                            RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                            if (t2 == 0) {
                                RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                                if (t3 == 0) {
                                    RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                    if (t4 != 0) {
                                        return t4;
                                    } else {
                                        return beginListLoad();
                                    }
                                } else {
                                    return t3;
                                }
                            } else {
                                return t2;
                            }
                        }
                    } else {
                        mSaveDataDirName.value = nullptr;
                        size_t t0 = strlen(DirName);
                        if (static_cast<unsigned int>(t0) != 0) {
                            void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                            mSaveDataDirName.value = static_cast<MtString::STRING*>(t1);
                            mSaveDataDirName.value->ref = 1;
                            mSaveDataDirName.value->length = static_cast<unsigned int>(t0);
                            strcpy(reinterpret_cast<char*>(mSaveDataDirName.value->str), DirName);
                            setSaveDataSearchCond(DirName, 0u, 0u);
                            mUseSearchCond = true;
                            clearData();
                            RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                            if (t2 == 0) {
                                RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                                if (t3 == 0) {
                                    RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                    if (t4 != 0) {
                                        return t4;
                                    } else {
                                        return beginListLoad();
                                    }
                                } else {
                                    return t3;
                                }
                            } else {
                                return t2;
                            }
                        } else {
                            mSaveDataDirName.value = nullptr;
                            setSaveDataSearchCond(DirName, 0u, 0u);
                            mUseSearchCond = true;
                            clearData();
                            RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                            if (t2 == 0) {
                                RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                                if (t3 == 0) {
                                    RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                    if (t4 != 0) {
                                        return t4;
                                    } else {
                                        return beginListLoad();
                                    }
                                } else {
                                    return t3;
                                }
                            } else {
                                return t2;
                            }
                        }
                    }
                } else {
                    size_t t0 = strlen(DirName);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                        mSaveDataDirName.value = static_cast<MtString::STRING*>(t1);
                        mSaveDataDirName.value->ref = 1;
                        mSaveDataDirName.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mSaveDataDirName.value->str), DirName);
                        setSaveDataSearchCond(DirName, 0u, 0u);
                        mUseSearchCond = true;
                        clearData();
                        RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                        if (t2 == 0) {
                            RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                            if (t3 == 0) {
                                RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                if (t4 != 0) {
                                    return t4;
                                } else {
                                    return beginListLoad();
                                }
                            } else {
                                return t3;
                            }
                        } else {
                            return t2;
                        }
                    } else {
                        mSaveDataDirName.value = nullptr;
                        setSaveDataSearchCond(DirName, 0u, 0u);
                        mUseSearchCond = true;
                        clearData();
                        RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                        if (t2 == 0) {
                            RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                            if (t3 == 0) {
                                RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                                if (t4 != 0) {
                                    return t4;
                                } else {
                                    return beginListLoad();
                                }
                            } else {
                                return t3;
                            }
                        } else {
                            return t2;
                        }
                    }
                }
            } else {
                setSaveDataSearchCond(DirName, 0u, 0u);
                mUseSearchCond = true;
                clearData();
                RESULT t2 = setDataU32(&mLoadVersion, "DATA_VERSION");
                if (t2 == 0) {
                    RESULT t3 = setDataBinary(mpSaveBuff, 10240ul, "DATA_BODY");
                    if (t3 == 0) {
                        RESULT t4 = setDataBinary(mpSaveUserHeaderBuff, 1024ul, "_UserHeader_");
                        if (t4 != 0) {
                            return t4;
                        } else {
                            return beginListLoad();
                        }
                    } else {
                        return t3;
                    }
                } else {
                    return t2;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 9;
    }
}

__attribute__((weak)) void sSavedataExt::setGameTitle() {
    DDON_STUB("sSavedataExt::setGameTitle")
    /* stub */
}

inline sSavedataExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSavedataExt::MyDTI sSavedataExt::DTI("sSavedataExt", &::sSavedata::DTI, 6168ul, 0u, 0u);

__attribute__((weak)) MtObject* sSavedataExt::MyDTI::newInstance() const {
    DDON_STUB("sSavedataExt::MyDTI::newInstance")
    return nullptr;
}

