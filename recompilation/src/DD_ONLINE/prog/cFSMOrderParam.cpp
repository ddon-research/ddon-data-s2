// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cFSMOrderParam.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cAIUserProcess.h"
#include "cFSMRelate.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sScenario.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cFSMOrderParam::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParam;
}

MtObject* cFSMOrderParamFlagCommon::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamFlagCommon;
}

void cFSMOrderParamFlagCommon::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
}

MtUI* cFSMOrderParamFlagCommon::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamFlagQuest::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamFlagQuest;
}

void cFSMOrderParamFlagQuest::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestNo", &mQuestNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
}

MtObject* cFSMOrderParamJumpArea::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamJumpArea;
}

void cFSMOrderParamJumpArea::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJumpStageNo", &mJumpStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJumpStagePosNo", &mJumpStagePosNo, 0u, 0u);
}

MtObject* cFSMOrderParamJumpPos::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cFSMOrderParamJumpPos::DTI)->memAlloc(sizeof(cFSMOrderParamJumpPos), 16u, cFSMOrderParamJumpPos::DTI.getID())) cFSMOrderParamJumpPos;
}

cFSMOrderParamJumpPos::~cFSMOrderParamJumpPos() {
}

void cFSMOrderParamJumpPos::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJumpType", &mJumpType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJumpStagePosNo", &mJumpStagePosNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeOutTime", &mFadeOutTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeInTime", &mFadeInTime, 0u, 0u);
}

MtUI* cFSMOrderParamJumpPos::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamBGMCommon::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamBGMCommon;
}

void cFSMOrderParamBGMCommon::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRequestNo", &mRequestNo, 0u, 0u);
}

MtObject* cFSMOrderParamCamera::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCamera;
}

void cFSMOrderParamCamera::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Camera:ActType", &mActType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Camera:CamRes", &mCamRes, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamId", &mCamId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamId", &mCamId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CameraEnemy:ActType", &mActType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCantActPl", &mCantActPl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamId", &mCamId, 0u, 0u);
}

MtUI* cFSMOrderParamCamera::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetLayout::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetLayout;
}

void cFSMOrderParamSetLayout::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mActType", &mActType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
}

MtUI* cFSMOrderParamSetLayout::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamCallEvent::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCallEvent;
}

MtObject* cFSMOrderParamCallEvent::cNpcId::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCallEvent::cNpcId;
}

cFSMOrderParamCallEvent::~cFSMOrderParamCallEvent() {
    if (mNpcArray.mLength != 0) {
        u32 v0_0 = mNpcArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNpcArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNpcArray.mpArray[i0_3];
                v1_0 = mNpcArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNpcArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNpcArray.mpArray));
    }
    mNpcArray.mpArray = nullptr;
    mNpcArray.mBufsiz = 0;
    mNpcArray.mLength = 0;
}

void cFSMOrderParamCallEvent::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEventNo", &mEventNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNpcArray", static_cast<MtObject*>(&mNpcArray), 0u, 0u);
}

MtUI* cFSMOrderParamCallEvent::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

void cFSMOrderParamCallEvent::copy(cAICopiableParameter* pParam) {
    cFSMOrderParamCallEvent* pSrc = static_cast<cFSMOrderParamCallEvent*>(pParam);
    mStageNo = pSrc->mStageNo;
    mEventNo = pSrc->mEventNo;
    mNpcArray.deleteAll(true);
    mNpcArray.clear(true);
    for (u32 i = 0; i < pSrc->mNpcArray.length(); i++) {
        cNpcId* pNpcId = new (16) cNpcId;
        if (pSrc->mNpcArray[i] != nullptr) {
            pNpcId->mNpcId = pSrc->mNpcArray[i]->mNpcId;
        }
        mNpcArray.add(pNpcId);
    }
}

MtObject* cFSMOrderParamAreaHit::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamAreaHit;
}

cScenario* cFSMOrderParamAreaHit::getScenario() const {
    SCE_AH_LIST* pList = sScenario::getInstance()->getAreaHitList(static_cast<SCENARIO_TASK_ENUM>(mTaskType));
    if (pList != nullptr) {
        return pList->getScenario(mSceNo);
    } else {
        return nullptr;
    }
}

cFSMOrderParamAreaHit::~cFSMOrderParamAreaHit() {
}

void cFSMOrderParamAreaHit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAct", &mAct, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTaskType", &mTaskType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSceNo", &mSceNo, 0u, 0u);
}

MtUI* cFSMOrderParamAreaHit::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamQuestInfo::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamQuestInfo;
}

cFSMOrderParamQuestInfo::~cFSMOrderParamQuestInfo() {
}

void cFSMOrderParamQuestInfo::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestType", &mQuestType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
}

MtUI* cFSMOrderParamQuestInfo::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamIsMyQuestFlag::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamIsMyQuestFlag;
}

cFSMOrderParamIsMyQuestFlag::~cFSMOrderParamIsMyQuestFlag() {
}

void cFSMOrderParamIsMyQuestFlag::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mArrayIdx", &mArrayIdx, 0u, 0u);
}

MtUI* cFSMOrderParamIsMyQuestFlag::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamCallAnnounce::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCallAnnounce;
}

cFSMOrderParamCallAnnounce::~cFSMOrderParamCallAnnounce() {
}

void cFSMOrderParamCallAnnounce::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMsgNo", &mMsgNo, 0u, 0u);
}

MtUI* cFSMOrderParamCallAnnounce::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamStartQuake::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamStartQuake;
}

cFSMOrderParamStartQuake::~cFSMOrderParamStartQuake() {
}

void cFSMOrderParamStartQuake::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTargetType", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetGroup", &mTargetGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetId", &mTargetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadTime", &mHeadTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMainTime", &mMainTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailTime", &mTailTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMagnitude", &mMagnitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRadius", &mRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamping", &mDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPeriod", &mPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll", &mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBalance", &mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAsync", &mIsAsync, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamera1QuakeTime", &mCamera1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTarget1QuakeTime", &mTarget1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll1QuakeTime", &mRoll1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRandDrop", &mRandDrop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadCurve", &mHeadCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailCurve", &mTailCurve, 0u, 0u);
}

MtUI* cFSMOrderParamStartQuake::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamStopQuake::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamStopQuake;
}

cFSMOrderParamStopQuake::~cFSMOrderParamStopQuake() {
}

void cFSMOrderParamStopQuake::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsForceStop", &mIsForceStop, 0u, 0u);
}

MtObject* cFSMOrderParamCheckLayout::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCheckLayout;
}

cFSMOrderParamCheckLayout::~cFSMOrderParamCheckLayout() {
}

void cFSMOrderParamCheckLayout::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mActType", &mActType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLotNo", &mLotNo, 0u, 0u);
}

MtUI* cFSMOrderParamCheckLayout::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetEnemy::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetEnemy;
}

MtObject* cFSMOrderParamSetEnemy::cSetEmInfo::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cFSMOrderParamSetEnemy::cSetEmInfo::DTI)->memAlloc(sizeof(cFSMOrderParamSetEnemy::cSetEmInfo), 16u, cFSMOrderParamSetEnemy::cSetEmInfo::DTI.getID())) cFSMOrderParamSetEnemy::cSetEmInfo;
}

u32 cFSMOrderParamSetEnemy::cSetEmInfo::getEnemyId() const {
    u32 enumEnemyId = nEnemy::findEnemyEnumID(mEnemyId);
    if (enumEnemyId == 0xFFFFFFFFu) {
        return mEnemyId;
    } else {
        return enumEnemyId;
    }
}

const MtVector3 cFSMOrderParamSetEnemy::cSetEmInfo::getPos() const {
    return mMat.m[3];
}

const MtVector3 cFSMOrderParamSetEnemy::cSetEmInfo::getAngleZXY() const {
    return mMat.eulerAngleZXY();
}

void cFSMOrderParamSetEnemy::cSetEmInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyId", &mEnemyId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
    mFsmPath.cFSMRelate::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mErosionLv", &mErosionLv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupId", &mGroupId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetId", &mSetId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "Pos", reinterpret_cast<MT_MFUNC>(&::cFSMOrderParamSetEnemy::cSetEmInfo::getPos), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "Angle", reinterpret_cast<MT_MFUNC>(&::cFSMOrderParamSetEnemy::cSetEmInfo::getAngleZXY), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* cFSMOrderParamSetEnemy::cSetEmInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

cFSMOrderParamSetEnemy::~cFSMOrderParamSetEnemy() {
    if (mSetEnemyInfo.mLength != 0) {
        u32 v0_0 = mSetEnemyInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSetEnemyInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSetEnemyInfo.mpArray[i0_3];
                v1_0 = mSetEnemyInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetEnemyInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetEnemyInfo.mpArray));
    }
    mSetEnemyInfo.mpArray = nullptr;
    mSetEnemyInfo.mBufsiz = 0;
    mSetEnemyInfo.mLength = 0;
}

void cFSMOrderParamSetEnemy::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mSetEnemyInfo", static_cast<MtObject*>(&mSetEnemyInfo), 0u, 0u);
}

MtUI* cFSMOrderParamSetEnemy::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

void cFSMOrderParamSetEnemy::copy(cAICopiableParameter* pParam) {
    cFSMOrderParamSetEnemy* pSrc = static_cast<cFSMOrderParamSetEnemy*>(pParam->cast(cFSMOrderParamSetEnemy::DTI));
    mSetEnemyInfo.deleteAll(true);
    for (u32 i = 0; i < pSrc->mSetEnemyInfo.length(); i++) {
        cSetEmInfo* pSetEmInfo = new (16u) cSetEmInfo(0, 0, 0);
        if (pSrc->mSetEnemyInfo[i] != nullptr) {
            pSetEmInfo->mEnemyId = pSrc->mSetEnemyInfo[i]->mEnemyId;
            pSetEmInfo->mMat = pSrc->mSetEnemyInfo[i]->mMat;
            pSetEmInfo->mFsmPath = pSrc->mSetEnemyInfo[i]->mFsmPath;
            pSetEmInfo->mGroupId = pSrc->mSetEnemyInfo[i]->mGroupId;
            pSetEmInfo->mSetId = pSrc->mSetEnemyInfo[i]->mSetId;
            pSetEmInfo->mErosionLv = pSrc->mSetEnemyInfo[i]->mErosionLv;
        }
        mSetEnemyInfo.add(pSetEmInfo);
    }
    mGroupId = pSrc->mGroupId;
    mLayoutId = pSrc->mLayoutId;
}

MtObject* cFSMOrderParamSetDispUnit::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetDispUnit;
}

void* cFSMOrderParamSetDispUnit::operator new(size_t sz, u32 align) {
    return cFSMOrderParamSetDispUnit::getAllocator()->memAlloc(sz, align, cFSMOrderParamSetDispUnit::DTI.getID());
}

cFSMOrderParamSetDispUnit::cFSMOrderParamSetDispUnit() {
    mAct = 1;
    mIsStopMove = false;
    mSetId = 0;
    mQstId = 0;
    mTarget = 0;
    mGroupNo = 0;
}

cFSMOrderParamSetDispUnit::~cFSMOrderParamSetDispUnit() {
}

void cFSMOrderParamSetDispUnit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAct", &mAct, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTarget", &mTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupNo", &mGroupNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetId", &mSetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQstId", &mQstId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsStopMove", &mIsStopMove, 0u, 0u);
}

MtUI* cFSMOrderParamSetDispUnit::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamBGMRequest::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamBGMRequest;
}

void cFSMOrderParamBGMRequest::setRequestEditType(u32 editType) {
    mBgmRequestEditType = editType;
    if (editType == 31) {
        mBgmRequestType = 6;
    } else {
        if (editType > 2u) {
            mBgmRequestType = 2;
        } else {
            mBgmRequestNo = 0;
        }
        switch (editType) {
            case 0:
            {
                mBgmRequestType = 0;
                break;
            }
            case 1:
            {
                mBgmRequestType = 1;
                break;
            }
            case 2:
            {
                mBgmRequestType = 3;
                break;
            }
            case 3:
            {
                mBgmRequestNo = 20;
                break;
            }
            case 4:
            {
                mBgmRequestNo = 25;
                break;
            }
            case 5:
            {
                mBgmRequestNo = 30;
                break;
            }
            case 6:
            {
                mBgmRequestNo = 35;
                break;
            }
            case 7:
            {
                mBgmRequestNo = 40;
                break;
            }
            case 8:
            {
                mBgmRequestNo = 45;
                break;
            }
            case 9:
            {
                mBgmRequestNo = 50;
                break;
            }
            case 10:
            {
                mBgmRequestNo = 55;
                break;
            }
            case 11:
            {
                mBgmRequestNo = 60;
                break;
            }
            case 12:
            {
                mBgmRequestNo = 65;
                break;
            }
            case 13:
            {
                mBgmRequestNo = 66;
                break;
            }
            case 14:
            {
                mBgmRequestNo = 67;
                break;
            }
            case 15:
            {
                mBgmRequestNo = 68;
                break;
            }
            case 16:
            {
                mBgmRequestNo = 70;
                break;
            }
            case 17:
            {
                mBgmRequestNo = 71;
                break;
            }
            case 18:
            {
                mBgmRequestNo = 72;
                break;
            }
            case 19:
            {
                mBgmRequestNo = 73;
                break;
            }
            case 20:
            {
                mBgmRequestNo = 75;
                break;
            }
            case 21:
            {
                mBgmRequestNo = 31;
                break;
            }
            case 22:
            {
                mBgmRequestNo = 56;
                break;
            }
            case 23:
            {
                break;
            }
            case 24:
            {
                mBgmRequestNo = 80;
                break;
            }
            case 25:
            {
                mBgmRequestNo = 85;
                break;
            }
            case 26:
            {
                mBgmRequestType = 4;
                break;
            }
            case 27:
            {
                mBgmRequestType = 5;
                break;
            }
            case 28:
            {
                mBgmRequestNo = 81;
                break;
            }
            case 29:
            {
                mBgmRequestNo = 76;
                break;
            }
            case 30:
            {
                mBgmRequestNo = 82;
                break;
            }
            case 32:
            {
                mBgmRequestType = 7;
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

cFSMOrderParamBGMRequest::~cFSMOrderParamBGMRequest() {
}

void cFSMOrderParamBGMRequest::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "BgmRequestEditType", reinterpret_cast<MT_MFUNC>(&::cFSMOrderParamBGMRequest::getRequestEditType), reinterpret_cast<MT_MFUNC>(&::cFSMOrderParamBGMRequest::setRequestEditType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBgmRequestType", &mBgmRequestType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBgmRequestNo", &mBgmRequestNo, 0u, 0u);
}

static auto ddon_emit_0x01988c20 __attribute__((used)) = &cFSMOrderParamBGMRequest::getRequestEditType;

MtUI* cFSMOrderParamBGMRequest::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamBGMStop::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamBGMStop;
}

MtObject* cFSMOrderParamChangeBattleThink::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamChangeBattleThink;
}

void cFSMOrderParamChangeBattleThink::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBattleThink", &mBattleThink, 0u, 0u);
}

MtUI* cFSMOrderParamChangeBattleThink::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetEffect::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cFSMOrderParamSetEffect::DTI)->memAlloc(sizeof(cFSMOrderParamSetEffect), 16u, cFSMOrderParamSetEffect::DTI.getID())) cFSMOrderParamSetEffect;
}

void cFSMOrderParamSetEffect::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEfcId", &mEfcId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTarget", &mTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHaveItem", &mHaveItem, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAct", &mAct, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOmId", &mOmId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElement", &mElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAng", &mAng, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
}

MtUI* cFSMOrderParamSetEffect::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetFade::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetFade;
}

void cFSMOrderParamSetFade::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFadeType", &mFadeType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeTime", &mFadeTime, 0u, 0u);
}

MtUI* cFSMOrderParamSetFade::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetLocationName::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetLocationName;
}

void cFSMOrderParamSetLocationName::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
}

MtObject* cFSMOrderParamSetOpenDoor::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetOpenDoor;
}

void cFSMOrderParamSetOpenDoor::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mGroupNo", &mGroupNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetNo", &mSetNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsQuestSet", &mIsQuestSet, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
}

MtUI* cFSMOrderParamSetOpenDoor::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetCallSe::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cFSMOrderParamSetCallSe::DTI)->memAlloc(sizeof(cFSMOrderParamSetCallSe), 16u, cFSMOrderParamSetCallSe::DTI.getID())) cFSMOrderParamSetCallSe;
}

void cFSMOrderParamSetCallSe::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mSeId", &mSeId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTarget", &mTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayFrame", &mDelayFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
}

MtUI* cFSMOrderParamSetCallSe::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMOrderParamSetVib::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamSetVib;
}

void cFSMOrderParamSetVib::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mVib", &mVib, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNum", &mNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaitSec", &mWaitSec, 0u, 0u);
}

MtObject* cFSMOrderParamCtrlSubSdl::MyDTI::newInstance() const {
    return new (16u) cFSMOrderParamCtrlSubSdl;
}

void cFSMOrderParamCtrlSubSdl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCtrl", &mCtrl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSdlNo", &mSdlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLoop", &mIsLoop, 0u, 0u);
}

MtUI* cFSMOrderParamCtrlSubSdl::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

const MtDTI& cFSMOrderParamFlagCommon::getDTI() const {
    return cFSMOrderParamFlagCommon::DTI;
}

const MtDTI& cFSMOrderParamFlagQuest::getDTI() const {
    return cFSMOrderParamFlagQuest::DTI;
}

const MtDTI& cFSMOrderParamJumpArea::getDTI() const {
    return cFSMOrderParamJumpArea::DTI;
}

const MtDTI& cFSMOrderParamJumpPos::getDTI() const {
    return cFSMOrderParamJumpPos::DTI;
}

const MtDTI& cFSMOrderParamBGMCommon::getDTI() const {
    return cFSMOrderParamBGMCommon::DTI;
}

const MtDTI& cFSMOrderParamCamera::getDTI() const {
    return cFSMOrderParamCamera::DTI;
}

const MtDTI& cFSMOrderParamSetLayout::getDTI() const {
    return cFSMOrderParamSetLayout::DTI;
}

const MtDTI& cFSMOrderParamCallEvent::getDTI() const {
    return cFSMOrderParamCallEvent::DTI;
}

const MtDTI& cFSMOrderParamAreaHit::getDTI() const {
    return cFSMOrderParamAreaHit::DTI;
}

const MtDTI& cFSMOrderParamQuestInfo::getDTI() const {
    return cFSMOrderParamQuestInfo::DTI;
}

const MtDTI& cFSMOrderParamIsMyQuestFlag::getDTI() const {
    return cFSMOrderParamIsMyQuestFlag::DTI;
}

const MtDTI& cFSMOrderParamCallAnnounce::getDTI() const {
    return cFSMOrderParamCallAnnounce::DTI;
}

const MtDTI& cFSMOrderParamStartQuake::getDTI() const {
    return cFSMOrderParamStartQuake::DTI;
}

const MtDTI& cFSMOrderParamStopQuake::getDTI() const {
    return cFSMOrderParamStopQuake::DTI;
}

const MtDTI& cFSMOrderParamCheckLayout::getDTI() const {
    return cFSMOrderParamCheckLayout::DTI;
}

const MtDTI& cFSMOrderParamSetEnemy::cSetEmInfo::getDTI() const {
    return cFSMOrderParamSetEnemy::cSetEmInfo::DTI;
}

const MtDTI& cFSMOrderParamSetEnemy::getDTI() const {
    return cFSMOrderParamSetEnemy::DTI;
}

const MtDTI& cFSMOrderParamSetDispUnit::getDTI() const {
    return cFSMOrderParamSetDispUnit::DTI;
}

const MtDTI& cFSMOrderParamBGMRequest::getDTI() const {
    return cFSMOrderParamBGMRequest::DTI;
}

const MtDTI& cFSMOrderParamChangeBattleThink::getDTI() const {
    return cFSMOrderParamChangeBattleThink::DTI;
}

const MtDTI& cFSMOrderParamSetEffect::getDTI() const {
    return cFSMOrderParamSetEffect::DTI;
}

const MtDTI& cFSMOrderParamSetFade::getDTI() const {
    return cFSMOrderParamSetFade::DTI;
}

const MtDTI& cFSMOrderParamSetLocationName::getDTI() const {
    return cFSMOrderParamSetLocationName::DTI;
}

const MtDTI& cFSMOrderParamSetOpenDoor::getDTI() const {
    return cFSMOrderParamSetOpenDoor::DTI;
}

const MtDTI& cFSMOrderParamSetCallSe::getDTI() const {
    return cFSMOrderParamSetCallSe::DTI;
}

const MtDTI& cFSMOrderParamSetVib::getDTI() const {
    return cFSMOrderParamSetVib::DTI;
}

const MtDTI& cFSMOrderParamCtrlSubSdl::getDTI() const {
    return cFSMOrderParamCtrlSubSdl::DTI;
}

const MtDTI& cFSMOrderParamBGMStop::getDTI() const {
    return cFSMOrderParamBGMStop::DTI;
}

MtUI* cFSMOrderParamCallEvent::cNpcId::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cFSMOrderParamCallEvent::cNpcId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNpcId", &mNpcId, 0u, 0u);
}

const MtDTI& cFSMOrderParamCallEvent::cNpcId::getDTI() const {
    return cFSMOrderParamCallEvent::cNpcId::DTI;
}

void cFSMOrderParamCallEvent::cNpcId::copy(cFSMOrderParamCallEvent::cNpcId* pSrc) {
    mNpcId = pSrc->mNpcId;
}

const MtDTI& cFSMOrderParam::getDTI() const {
    return cFSMOrderParam::DTI;
}

inline cFSMOrderParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParam::MyDTI cFSMOrderParam::DTI("cFSMOrderParam", &::cAICopiableParameter::DTI, 8ul, 0u, 0u);

inline cFSMOrderParamFlagCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamFlagCommon::MyDTI cFSMOrderParamFlagCommon::DTI("cFSMOrderParamFlagCommon", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamFlagQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamFlagQuest::MyDTI cFSMOrderParamFlagQuest::DTI("cFSMOrderParamFlagQuest", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamJumpArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamJumpArea::MyDTI cFSMOrderParamJumpArea::DTI("cFSMOrderParamJumpArea", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamJumpPos::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamJumpPos::MyDTI cFSMOrderParamJumpPos::DTI("cFSMOrderParamJumpPos", &::cFSMOrderParam::DTI, 48ul, 0u, 0u);

inline cFSMOrderParamBGMCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamBGMCommon::MyDTI cFSMOrderParamBGMCommon::DTI("cFSMOrderParamBGMCommon", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCamera::MyDTI cFSMOrderParamCamera::DTI("cFSMOrderParamCamera", &::cFSMOrderParam::DTI, 32ul, 0u, 0u);

inline cFSMOrderParamSetLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetLayout::MyDTI cFSMOrderParamSetLayout::DTI("cFSMOrderParamSetLayout", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamCallEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCallEvent::MyDTI cFSMOrderParamCallEvent::DTI("cFSMOrderParamCallEvent", &::cFSMOrderParam::DTI, 48ul, 0u, 0u);

inline cFSMOrderParamCallEvent::cNpcId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCallEvent::cNpcId::MyDTI cFSMOrderParamCallEvent::cNpcId::DTI("cFSMOrderParamCallEvent::cNpcId", &::MtObject::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamAreaHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamAreaHit::MyDTI cFSMOrderParamAreaHit::DTI("cFSMOrderParamAreaHit", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamQuestInfo::MyDTI cFSMOrderParamQuestInfo::DTI("cFSMOrderParamQuestInfo", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamIsMyQuestFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamIsMyQuestFlag::MyDTI cFSMOrderParamIsMyQuestFlag::DTI("cFSMOrderParamIsMyQuestFlag", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamCallAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCallAnnounce::MyDTI cFSMOrderParamCallAnnounce::DTI("cFSMOrderParamCallAnnounce", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamStartQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamStartQuake::MyDTI cFSMOrderParamStartQuake::DTI("cFSMOrderParamStartQuake", &::cFSMOrderParam::DTI, 128ul, 0u, 0u);

inline cFSMOrderParamStopQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamStopQuake::MyDTI cFSMOrderParamStopQuake::DTI("cFSMOrderParamStopQuake", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamCheckLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCheckLayout::MyDTI cFSMOrderParamCheckLayout::DTI("cFSMOrderParamCheckLayout", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamSetEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetEnemy::MyDTI cFSMOrderParamSetEnemy::DTI("cFSMOrderParamSetEnemy", &::cFSMOrderParam::DTI, 48ul, 0u, 0u);

inline cFSMOrderParamSetEnemy::cSetEmInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetEnemy::cSetEmInfo::MyDTI cFSMOrderParamSetEnemy::cSetEmInfo::DTI("cFSMOrderParamSetEnemy::cSetEmInfo", &::MtObject::DTI, 128ul, 0u, 0u);

inline cFSMOrderParamSetDispUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetDispUnit::MyDTI cFSMOrderParamSetDispUnit::DTI("cFSMOrderParamSetDispUnit", &::cFSMOrderParam::DTI, 32ul, 0u, 0u);

inline cFSMOrderParamBGMRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamBGMRequest::MyDTI cFSMOrderParamBGMRequest::DTI("cFSMOrderParamBGMRequest", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamBGMStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamBGMStop::MyDTI cFSMOrderParamBGMStop::DTI("cFSMOrderParamBGMStop", &::cFSMOrderParam::DTI, 8ul, 0u, 0u);

inline cFSMOrderParamChangeBattleThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamChangeBattleThink::MyDTI cFSMOrderParamChangeBattleThink::DTI("cFSMOrderParamChangeBattleThink", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamSetEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetEffect::MyDTI cFSMOrderParamSetEffect::DTI("cFSMOrderParamSetEffect", &::cFSMOrderParam::DTI, 96ul, 0u, 0u);

inline cFSMOrderParamSetFade::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetFade::MyDTI cFSMOrderParamSetFade::DTI("cFSMOrderParamSetFade", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamSetLocationName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetLocationName::MyDTI cFSMOrderParamSetLocationName::DTI("cFSMOrderParamSetLocationName", &::cFSMOrderParam::DTI, 16ul, 0u, 0u);

inline cFSMOrderParamSetOpenDoor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetOpenDoor::MyDTI cFSMOrderParamSetOpenDoor::DTI("cFSMOrderParamSetOpenDoor", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamSetCallSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetCallSe::MyDTI cFSMOrderParamSetCallSe::DTI("cFSMOrderParamSetCallSe", &::cFSMOrderParam::DTI, 48ul, 0u, 0u);

inline cFSMOrderParamSetVib::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamSetVib::MyDTI cFSMOrderParamSetVib::DTI("cFSMOrderParamSetVib", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

inline cFSMOrderParamCtrlSubSdl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrderParamCtrlSubSdl::MyDTI cFSMOrderParamCtrlSubSdl::DTI("cFSMOrderParamCtrlSubSdl", &::cFSMOrderParam::DTI, 24ul, 0u, 0u);

template MtTypedArray<cFSMOrderParamCallEvent::cNpcId>::~MtTypedArray();

template MtTypedArray<cFSMOrderParamSetEnemy::cSetEmInfo>::~MtTypedArray();

