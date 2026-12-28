// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nNpc.h"
#include "../../MT/MtMath.h"
#include "cpEquip.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 getBankFromMotionNo(u32 motionNo); }

u32 nNpc::actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param) {
    Param.mTurnTimer = 0.0f;
    Param.mTurnStartTime = 0.0f;
    Param.mIsTurnEnd = false;
    if (!pNpc) { return 2; }
    uPlayer* pTalkUnit = sPlayerManager::getInstance()->getMyPlayer();
    if (!pTalkUnit) { return 2; }
    Param.mBaseRot = pNpc->getAngle().y;
    Param.mTargetRot = nDDOMath::getTargetRadianY(pTalkUnit->getPos(), pNpc->getPos());
    Param.mIsPlayMotEnd = false;
    f32 diff = nDDOMath::getDifference(Param.mBaseRot, Param.mTargetRot);
    f32 base = diff < 0.0f ? -1.0f : 1.0f;
    u32 motOfs;
    f32 turnRangeNo = 1.13446414f;
    f32 turnRange90 = 2.70526052f;
    if (diff * base > turnRangeNo) {
        Param.mTurnSpeed = -base;
        motOfs = diff < 0.0f ? 1 : 0;
        bool isOver90 = diff * base > turnRange90;
        if (isOver90) { motOfs += 2; }
        u32 baseMotNo;
        u32 bankNo;
        uControlNpc* pCtrlNpc = pNpc->getCtrlNpc();
        if (!pCtrlNpc) { return 2; }
        static const tTurnParam turnParamList[13] = {
            {244, 0x800,5.0f,30.0f,8.0f,36.0f,false,true},
            {244, 0x800,5.0f,30.0f,8.0f,36.0f,false,true},
            {248, 0x800,15.0f,40.0f,25.0f,100.0f,false,true},
            {252, 0x800,8.0f,45.0f,8.0f,45.0f,true,true},
            {100, 0x500,8.0f,45.0f,8.0f,45.0f,true,true},
            {8, 0xd00,20.0f,30.0f,25.0f,40.0f,true,false},
            {8, 0xd00,3.0f,52.0f,15.0f,40.0f,true,false},
            {8, 0xd00,3.0f,36.0f,3.0f,46.0f,true,false},
            {182, 0x800,15.0f,39.0f,10.0f,55.0f,true,false},
            {204, 0xa00,5.0f,25.0f,5.0f,40.0f,true,false},
            {4, 0xa00,5.0f,30.0f,5.0f,50.0f,true,false},
            {110, 0x800,15.0f,30.0f,10.0f,45.0f,true,false},
            {164, 0x500,5.0f,30.0f,5.0f,45.0f,true,false}
        };
        if (pCtrlNpc->getDefTurnType() > 12) { return 2; }
        const tTurnParam* pParam = &turnParamList[pCtrlNpc->getDefTurnType()];
        baseMotNo = pParam->mBaseMotNo;
        bankNo = pParam->mBankNo;
        Param.mIsPlayMotEnd = pParam->mIsPlayEnd;
        bool isUseBase = pParam->mIsUseBase;
        if (!isOver90) {
            Param.mTurnStartTime = pParam->mTurnStartTime90;
            if (isUseBase) { Param.mTurnSpeed = (1.57079637f / pParam->mTurnSpeed90) * Param.mTurnSpeed; }
            else { Param.mTurnSpeed = -diff / pParam->mTurnSpeed90; }
        } else {
            Param.mTurnStartTime = pParam->mTurnStartTime180;
            if (isUseBase) { Param.mTurnSpeed = (3.14159274f / pParam->mTurnSpeed180) * Param.mTurnSpeed; }
            else { Param.mTurnSpeed = -diff / pParam->mTurnSpeed180; }
        }
        Param.mStartMotNo = baseMotNo + motOfs;
        pNpc->setDDOMotion(bankNo | Param.mStartMotNo, true, 1, 30.0f, 0.0f, 1.0f);
        return 1;
    }
    if (pNpc->mpEquip) { pNpc->mpEquip->updateWeaponCtrl(); }
    return 2;
}

u32 nNpc::actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param) {
    if (!pNpc) {
        return 2;
    }
    Param.mTurnTimer += sMain::getInstance()->getDeltaTime();
    if (Param.mTurnTimer > Param.mTurnStartTime) {
        f32 setRot = nDDOMath::clampRadian(Param.mBaseRot + (Param.mTurnTimer - Param.mTurnStartTime) * Param.mTurnSpeed);
        f32 diffRot = nDDOMath::getDifference(setRot, Param.mTargetRot);
        f32 speed = Param.mTurnSpeed * sMain::getInstance()->getDeltaTime();
        bool isOver = false;
        if (speed < 0.0f) {
            if (diffRot <= 0.0f) {
                isOver = true;
            }
        } else {
            if (diffRot >= 0.0f) {
                isOver = true;
            }
        }
        if (isOver || Param.mIsTurnEnd) {
            Param.mIsTurnEnd = true;
            if (!Param.mIsPlayMotEnd) {
                return 2;
            }
            setRot = Param.mTargetRot;
            if (pNpc->isMotionEnd(MOT_BASE)) {
                return 2;
            }
        }
        pNpc->setAngle(setRot);
    }
    return 1;
}

u32 nNpc::getBankFromMotionNo(u32 motionNo) {
    return motionNo & 0xFF00u;
}

