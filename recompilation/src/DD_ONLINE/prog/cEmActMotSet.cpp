// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActMotSet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cActList.h"
#include "cEnemyAction.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNpc.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rMotionList.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sWorldOffset.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }

inline cEmActMotSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActMotSet::MyDTI cEmActMotSet::DTI("cEmActMotSet", &::cEmActMotPlay::DTI, 112ul, 0u, 0u);

inline cEmActNpcTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNpcTalk::MyDTI cEmActNpcTalk::DTI("cEmActNpcTalk", &::cEmActMotPlay::DTI, 112ul, 0u, 0u);

MtObject* cEmActMotSet::MyDTI::newInstance() const {
    return new (16u) cEmActMotSet;
}

void cEmActMotSet::init() {
    cEmActBase::init();
    
    u32 category = mpParam->getParam0() - 1;
    u32 motionNo = mpParam->getParam1();
    u32 noHokan = mpParam->getUParam2();
    bool random = sNpcManager::getInstance()->isRandomOn(category, motionNo);
    if (!random) {
        mMotIndex = 0;
    } else {
        u32 num = sNpcManager::getInstance()->getMotionListNum(category, motionNo);
        mMotIndex = (num != 0) ? (MtRandom::getInstance().randomU32() % num) : 0;
    }
    
    mMotTimer = -1.0f;
    f32 inter = 0.0f;
    f32 start = 0.0f;
    bool dispItem;
    u32 motion = sNpcManager::getInstance()->getNPCMotion(category, motionNo, mMotIndex, mMotTimer, inter, start, dispItem);
    if (noHokan != 0) {
        inter = 0.0f;
    }
    
    if (random) {
        start = static_cast<f32>(MtRandom::getInstance().randomU32() % mpModel->getMotionList(motion >> 8)->getMotionInfo(motion & 0xff)->frame_num);
        if (mMotTimer > 0.0f) {
            mMotTimer = static_cast<f32>(MtRandom::getInstance().randomU32() % static_cast<u32>(mMotTimer));
        }
    }
    
    u32 attr = 0;
    if (sNpcManager::getInstance()->isTransOff(category, motionNo)) {
        attr = 9;
    }
    
    mpModel->setDDOMotion(motion, true, attr, inter, start, 1.0f);
    
    mInitPos = sWorldOffset::getInstance()->getRealPos(mpModel->getPos());
}

void cEmActMotSet::move() {
    cEmActMotPlay::move();
    bool changeMotion = false;
    if (mMotTimer < 0.0f) {
        changeMotion = mpModel->getMotion(MOT_BASE)->isMotionEnd();
    } else {
        mMotTimer -= sMain::getInstance()->getDeltaTime();
        if (mMotTimer < 0.0f) {
            changeMotion = true;
        }
    }
    if (changeMotion) {
        mMotTimer = -1.0f;
        f32 inter = 0.0f;
        f32 start = 0.0f;
        bool dispItem;
        u32 category = mpParam->getParam0() - 1;
        u32 motionNo = mpParam->getParam1();
        u32 motion = sNpcManager::getInstance()->getNPCMotion(category, motionNo, mMotIndex, mMotTimer, inter, start, dispItem);
        u32 attr = 0;
        if (sNpcManager::getInstance()->isTransOff(category, motionNo)) {
            attr = uModel::Motion::A_NULL_TRANS_OFF | uModel::Motion::A_ADD_TRANS_OFF;
        }
        mpModel->setDDOMotion(motion, true, attr, inter, start, 1.0f);
        MtVector3 setPos(mInitPos.x, mpModel->mPos.y, mInitPos.z);
        if (setPos.y > mInitPos.y) {
            setPos.y = mInitPos.y;
        }
        mpModel->setPos(sWorldOffset::getInstance()->getOffsetPos(setPos));
    }
}

void cEmActMotSet::final() {
    this->cEmActMotPlay::final();
}

MtObject* cEmActNpcTalk::MyDTI::newInstance() const {
    return new (16u) cEmActNpcTalk;
}

void cEmActNpcTalk::init() {
    this->cEmActBase::init();
    this->cAction::mRno0 = 0;
}

void cEmActNpcTalk::move() {
    this->cEmActMotPlay::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            this->cAction::mRno0 = static_cast<unsigned char>(nNpc::actTalkTurnMove(mpModel, mParam));
        } else {
            if (this->cAction::mRno0 == 0) {
                this->cAction::mRno0 = static_cast<unsigned char>(nNpc::actTalkTurnInit(mpModel, mParam));
            }
        }
    } else {
        if (mpModel != nullptr) {
            uControlNpc* t0 = mpModel->getCtrlNpc();
            if (t0 != nullptr) {
                t0->mIsEnableTalkAct = true;
            }
        }
    }
}

void cEmActNpcTalk::final() {
    this->cEmActMotPlay::final();
}

const MtDTI& cEmActMotSet::getDTI() const {
    return cEmActMotSet::DTI;
}

const MtDTI& cEmActNpcTalk::getDTI() const {
    return cEmActNpcTalk::DTI;
}

