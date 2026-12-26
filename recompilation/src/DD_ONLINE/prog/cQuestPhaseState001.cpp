// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cQuestPhaseState001.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cQuestPhaseState.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestPhaseState001::getDTI() const {
    return cQuestPhaseState001::DTI;
}

u32 cQuestPhaseState001::getType() const {
    return 1;
}

void cQuestPhaseState001::setWarpPlayerStageNoStartPos(u32 stageNo, u32 startPosNo) {
    mDivideStageNo = stageNo;
    mDivideStartPosNo = startPosNo;
}

void cQuestPhaseState001::getWarpPlayerStageNoStartPos(u32& stageNo, u32& startPos) const {
    stageNo = mDivideStageNo;
    startPos = mDivideStartPosNo;
}

void cQuestPhaseState001::setWarpPlayerId(u32 id) {
    mPlayerId = id;
}

u32 cQuestPhaseState001::getWarpPlayerId() const {
    return mPlayerId;
}

void cQuestPhaseState001::resetWarpPlayerId() {
    mPlayerId = 0;
}

void cQuestPhaseState001::setAddEnemyGcd() {
    if (mEnemyParamGcd <= 2u) {
        mEnemyParamGcd = mEnemyParamGcd + 1u;
    }
}

void cQuestPhaseState001::resetAddEnemyGcd() {
    mEnemyParamGcd = 0;
}

void cQuestPhaseState001::setReturnPlayerId(u32 plId1, u32 plId2, u32 plId3) {
    mReturnPlayerId[0] = plId1;
    mReturnPlayerId[1] = plId2;
    mReturnPlayerId[2] = plId3;
    if (((plId1 | plId2) | plId3) == 0) {
        return;
    }
    mIsReturnPlayer = true;
    mIsDispAnnounce = true;
}

void cQuestPhaseState001::returnPlayer(u32 characterId) {
    unsigned int v0_0;
    if (mReturnPlayerId[0] != characterId) {
        v0_0 = mReturnPlayerId[0];
    } else {
        mReturnPlayerId[0] = 0;
        mIsDispAnnounce = false;
        v0_0 = 0;
    }
    unsigned int v1_1;
    if (mReturnPlayerId[1] != characterId) {
        v1_1 = mReturnPlayerId[1];
    } else {
        mReturnPlayerId[1] = 0;
        mIsDispAnnounce = false;
        v1_1 = 0;
    }
    unsigned int v2_2;
    if (mReturnPlayerId[2] != characterId) {
        v2_2 = mReturnPlayerId[2];
    } else {
        mReturnPlayerId[2] = 0;
        mIsDispAnnounce = false;
        v2_2 = 0;
    }
    if (((v0_0 | v1_1) | v2_2) == 0) {
        mReturnPlayerId[0] = 0;
        mReturnPlayerId[1] = 0;
        mReturnPlayerId[2] = 0;
        mIsReturnPlayer = false;
        mIsDispAnnounce = false;
    }
}

void cQuestPhaseState001::resetReturnPlayerId() {
    mReturnPlayerId[0] = 0;
    mReturnPlayerId[1] = 0;
    mReturnPlayerId[2] = 0;
    mIsReturnPlayer = false;
    mIsDispAnnounce = false;
}

bool cQuestPhaseState001::isReturnPlayer(u32 characterId) const {
    for (u32 i = 0; i < 3; i++) {
        if (mReturnPlayerId[i] == characterId) {
            return true;
        }
    }
    return false;
}

void cQuestPhaseState001::setDivideSetup(bool isSetup) {
    mIsDivideSetup = isSetup;
}

bool cQuestPhaseState001::isDivideSetup() const {
    return mIsDivideSetup;
}

void cQuestPhaseState001::setWarpPlayer(bool isWarp) {
    mIsWarpPlayer = isWarp;
}

bool cQuestPhaseState001::isWarpPlayer() const {
    return mIsWarpPlayer;
}

void cQuestPhaseState001::setDivideSuccess(bool isSuccess) {
    mIsDivideSuccess = isSuccess;
    mHasRequestedWarpPlayer = false;
}

bool cQuestPhaseState001::isDivideSuccess() const {
    return mIsDivideSuccess;
}

bool cQuestPhaseState001::isDivideProcess() const {
    if (!mIsDivideSetup) {
        return mIsWarpPlayer;
    } else {
        return true;
    }
}

bool cQuestPhaseState001::isReturnPlayer() const {
    return mIsReturnPlayer;
}

bool cQuestPhaseState001::isDispAnnounce() const {
    return mIsDispAnnounce;
}

bool cQuestPhaseState001::isExistDividePlayer() const {
    return mExistDividePlayer;
}

void cQuestPhaseState001::setExistDividePlayer(bool isExist) {
    mExistDividePlayer = isExist;
}

bool cQuestPhaseState001::hasRequestedWarpPlayer() {
    return mHasRequestedWarpPlayer;
}

void cQuestPhaseState001::requestWarpPlayer() {
    mHasRequestedWarpPlayer = true;
}

void cQuestPhaseState001::createProperty(MtPropertyList& s) {
    this->cQuestPhaseState::createProperty(s);
}

inline cQuestPhaseState001::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPhaseState001::MyDTI cQuestPhaseState001::DTI("cQuestPhaseState001", &::cQuestPhaseState::DTI, 48ul, 0u, 0u);

MtObject* cQuestPhaseState001::MyDTI::newInstance() const {
    return new (16u) cQuestPhaseState001;
}

