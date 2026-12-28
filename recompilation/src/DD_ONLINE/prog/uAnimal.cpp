// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <system_error>
#include <ymath.h>
#include "uAnimal.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "cActList.h"
#include "cAction.h"
#include "cComponentManager.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpMotionSe.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rDDOModelMontageEm.h"
#include "rEffectProvider.h"
#include "../../XFramework/rMaterial.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern cActList Animal__ActList[10];

cActList Animal__ActList[10] = {
    cActList(&uAnimal::ActFootwork::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActFootwork::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActWalk::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActRun::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActTurn::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActCollapse::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActEscape::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActApproach::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActFlap::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&uAnimal::ActSleep::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
};

inline uAnimal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::MyDTI uAnimal::DTI("uAnimal", &::uDDOModel::DTI, 9376ul, 0u, 0u);

inline uAnimal::ActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActBase::MyDTI uAnimal::ActBase::DTI("uAnimal::ActBase", &::cAction::DTI, 48ul, 0u, 0u);

inline uAnimal::ActFootwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActFootwork::MyDTI uAnimal::ActFootwork::DTI("uAnimal::ActFootwork", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

inline uAnimal::ActWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActWalk::MyDTI uAnimal::ActWalk::DTI("uAnimal::ActWalk", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

inline uAnimal::ActRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActRun::MyDTI uAnimal::ActRun::DTI("uAnimal::ActRun", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

inline uAnimal::ActTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActTurn::MyDTI uAnimal::ActTurn::DTI("uAnimal::ActTurn", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

inline uAnimal::ActCollapse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActCollapse::MyDTI uAnimal::ActCollapse::DTI("uAnimal::ActCollapse", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

inline uAnimal::ActEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActEscape::MyDTI uAnimal::ActEscape::DTI("uAnimal::ActEscape", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

inline uAnimal::ActApproach::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActApproach::MyDTI uAnimal::ActApproach::DTI("uAnimal::ActApproach", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

inline uAnimal::ActFlap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActFlap::MyDTI uAnimal::ActFlap::DTI("uAnimal::ActFlap", &::uAnimal::ActBase::DTI, 48ul, 0u, 0u);

inline uAnimal::ActSleep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActSleep::MyDTI uAnimal::ActSleep::DTI("uAnimal::ActSleep", &::uAnimal::ActBase::DTI, 64ul, 0u, 0u);

MtObject* uAnimal::MyDTI::newInstance() const {
    return new (16u) uAnimal;
}

uAnimal::~uAnimal() {
}

void uAnimal::setup() {
    this->uDDOModel::setup();
    mLightGroup = 32;
    mSafePos.x = mPos.x;
    mSafePos.y = mPos.y;
    mSafePos.z = mPos.z;
    mSafePos.pad_ = 0.0f;
    this->uDDOModel::checkAction.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uAnimal::checkAction, "");
    this->uDDOModel::updateMotion.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uAnimal::updateMotion, "");
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    callbackChangeVisibleTrueToFalse();
}

void uAnimal::checkAction() {
    if (mRno0 < 3) {
        return;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (!pPl) {
        return;
    }
    MtVector3 center(2250.0f, 0.0f, 250.0f);
    if (nDDOMath::getLengthXZ(center, pPl->getPos()) > 300.0f) {
        return;
    }
    if (getActMgrPtr()) {
        u32 actNo = getActMgrPtr()->getActionNo();
        if (actNo >= uAnimal::ACT_COLLAPSE && actNo <= uAnimal::ACT_SLEEP) {
            return;
        }
    }
    if (pPl->isNowEmotion() && pPl->getActMgrPtr()->getActionNo() == nHuman::ACT_EMOTION_POINTED) {
        if (pPl->getMotionFrame(MOT_BASE) > 20.0f && pPl->getMotionFrame(MOT_BASE) < 30.0f) {
            MtSphere sphere(getWorldPos(), 100.0f);
            if (sCamera::getInstance()->isDispSphere(sCamera::VIEWPORT_0, sphere)) {
                if (nDDOMath::isFront(pPl->getPos(), getPos(), pPl->getAngle().y, 0.261799425f)) {
                    if (mModelType == 1 || mModelType == 2) {
                        getActMgrPtr()->setAction(uAnimal::ACT_ESCAPE, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
        } else if (pPl->getMotionFrame(MOT_BASE) > 30.0f && pPl->getMotionFrame(MOT_BASE) < 40.0f) {
            MtSphere sphere(getWorldPos(), 100.0f);
            if (sCamera::getInstance()->isDispSphere(sCamera::VIEWPORT_0, sphere)) {
                if (nDDOMath::isFront(pPl->getPos(), getPos(), pPl->getAngle().y, 0.261799425f)) {
                    if (mModelType == 9) {
                        getActMgrPtr()->setAction(uAnimal::ACT_FLAP, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                    } else if (mModelType == 3 || mModelType == 8) {
                        getActMgrPtr()->setAction(uAnimal::ACT_COLLAPSE, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
    } else if (pPl->isNowEmotion() && pPl->getActMgrPtr()->getActionNo() == nHuman::ACT_EMOTION_APPLAUD &&
               pPl->getMotionFrame(MOT_BASE) > 15.0f && pPl->getMotionFrame(MOT_BASE) < 30.0f) {
        getActMgrPtr()->setAction(uAnimal::ACT_APPROACH, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    } else if (pPl->isNowEmotion() && pPl->getActMgrPtr()->getActionNo() == nHuman::ACT_EMOTION_APPEASE) {
        if (pPl->getMotionFrame(MOT_BASE) > 60.0f && pPl->getMotionFrame(MOT_BASE) < 70.0f) {
            MtSphere sphere(getWorldPos(), 100.0f);
            if (sCamera::getInstance()->isDispSphere(sCamera::VIEWPORT_0, sphere)) {
                if (nDDOMath::isFront(pPl->getPos(), getPos(), pPl->getAngle().y, 0.52359885f)) {
                    if (mModelType == 9) {
                        getActMgrPtr()->setAction(uAnimal::ACT_SLEEP, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
}

void uAnimal::updateMotion() {
    moveMotion();
}

void uAnimal::move() {
    switch (mRno0) {
        case 0:
        {
            mArcTicket = sArchiveManager::getInstance()->IssueTicket();
            if (mArcTicket != sArchiveManager::INVALID_TICKET) {
                u32 enum_id = 0;
                for (u32 i = 0; i < 386; i++) {
                    if (nEnemy::emBaseInfoTbl[i].id == mModelTbl[mModelType].em_id) {
                        enum_id = i;
                        break;
                    }
                }
                MT_CHAR arcPath[1024];
                u32 tagId = rArchiveListArray::convTagId(nEnemy::makeAltPath(nEnemy::emBaseInfoTbl[enum_id].id, arcPath));
                sArchiveManager::getInstance()->addTagEx(mArcTicket, arcPath);
                if (mModelType == 9) {
                    sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId("myroom_em015300"));
                }
                sArchiveManager::getInstance()->attestationTicket(mArcTicket);
                mRno0 = 1;
            }
            break;
        }
        case 1:
        {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                mRno0 = 2;
            }
            break;
        }
        case 2:
        {
            if (setResource()) {
                mRno0 = 3;
            }
            break;
        }
        case 3:
        {
            move_main();
            break;
        }
    }
}

__attribute__((weak)) bool uAnimal::setResource() {
    DDON_STUB("uAnimal::setResource")
    return {};
}

void uAnimal::move_main() {
    uDDOModel::move();
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
    sg.p0 = mPos;
    sg.p1 = mPos;
    sg.p0.y += 100.0f;
    sg.p0.y -= 500.0f;
    param.setCollisionTarget(1, 0x20070101u, 1, true);
    if (sCollision::getInstance()->findIntersection(sg, true, &tri, param)) {
        mSafePos = tri.hit_pos;
    } else {
        if (mPos.y - mSafePos.y < -1000.0f) {
            setPos(mSafePos);
        }
    }
}

void uAnimal::updateMatrix() {
    updateLocalMatrix();
    updateWorldMatrix();
}

void uAnimal::kill() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = t0;
    }
    this->uDDOModel::kill();
}

void uAnimal::createComponent() {
    setMaster(true);
    uDDOModel::createComponent();
    cpComponent* pComp;
    pComp = new (16u) cpScrCollision;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16u) cpMotionSe;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::Animal__ActList, nullptr);
        u32 init_act = (MtRandom::instance.randomU32() & 3) + 1;
        u32 actno = init_act;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        mInitFrame = static_cast<f32>(static_cast<s32>(MtRandom::instance.randomU32() % 6 * 10));
    }
}

void uAnimal::setModelType(u32 type) {
    if (type <= 9u) {
        mModelType = type;
    }
}

u32 uAnimal::checkWall(f32 dist) {
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    MtVector3 pos = getWorldPos() + MtVector3(0.0f, 100.0f, 0.0f);
    MtVector3 vec(0.0f, 0.0f, dist);
    vec = vec.transformCoord(getWorldMatrix(-1));
    sg.p0 = sWorldOffset::getInstance()->getOffsetPos(pos);
    sg.p1 = vec;
    param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_OBJ, 1, true);
    return sCollision::getInstance()->findIntersection(sg, false, &tri, param);
}

void uAnimal::updateObjStatus() {
    const uModel::Motion* pMot = &mMotion[0];
    u32 seq = pMot->getSequence(1);
    if (seq & 0x40000000u) {
        mObjStatus |= 1;
    }
    if (seq & 0x20000000u) {
        mObjStatus |= 2;
    }
    const u32 errOst = 3;
    if ((mObjStatus & errOst) == errOst) {
        mObjStatus &= ~u64(2);
    }
    if (mObjStatus == 0) {
        mObjStatus = 1;
    }
}

MtObject* uAnimal::ActBase::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActBase;
}

void uAnimal::ActBase::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
}

void uAnimal::ActBase::updatePtr() {
    if (mpAnimal == nullptr) {
        return;
    }
    if (mpAnimal->isEnable()) {
        return;
    }
    mpAnimal = nullptr;
}

MtObject* uAnimal::ActFootwork::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActFootwork;
}

void uAnimal::ActFootwork::init() {
    uAnimal::ActBase::init();
    
    const u32 mot_tbl[3][2] = {
        { 30, 2 },
        { 60, 1 },
        { 100, 0 },
    };
    
    f32 frame = 0.0f;
    cpActionManager* pact = mpAnimal->getActMgrPtr();
    if (pact != nullptr) {
        if (pact->getActionNoOld() == static_cast<u32>(-1)) {
            frame = mpAnimal->mInitFrame;
        }
    }
    
    s32 rnd = MtRandom::getInstance().randomU32() % 100;
    for (u32 i = 0; i < 3; ++i) {
        if (rnd - static_cast<s32>(mot_tbl[i][0]) <= 0) {
            if (mpAnimal->isExistMotionNo(mot_tbl[i][1])) {
                setMotion(mot_tbl[i][1], true, 0, 15.0f, frame, 1.0f);
            }
        }
    }
    
    mTimer = static_cast<f32>(MtRandom::getInstance().randomU32() % static_cast<u32>(sMain::getInstance()->getFps() * 8.0f)) + sMain::getInstance()->getFps() * 2.0f;
}

void uAnimal::ActFootwork::move() {
    switch (mRno0) {
        case 0:
            if (mpAnimal->getMotionNo(MOT_BASE) != 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    setMotion(0, true, 0, 15.0f, 0.0f, 1.0f);
                    mRno0++;
                }
            } else {
                mRno0++;
            }
        case 1:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (mTimer < 0.0f) {
                randomAction();
            }
            break;
    }
}

MtObject* uAnimal::ActWalk::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActWalk;
}

void uAnimal::ActWalk::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    if (mpAnimal != nullptr) {
        if (mpModel->isExistMotionNo(11u)) {
            mpAnimal->setDDOMotion(MOT_BASE, 11u, true, 0u, 15.0f, 0.0f, 1.0f);
            u32 t0 = MtRandom::instance.nrand();
            mTimer = (sMain::getInstance()->getFps() * 3.0f) + static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
            if (mpModel != nullptr) {
                mOldPos.x = mpModel->mPos.x;
                mOldPos.y = mpModel->mPos.y;
                mOldPos.z = mpModel->mPos.z;
                mOldPos.pad_ = 0.0f;
            }
        } else {
            mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            u32 t0 = MtRandom::instance.nrand();
            mTimer = (sMain::getInstance()->getFps() * 3.0f) + static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
            if (mpModel != nullptr) {
                mOldPos.x = mpModel->mPos.x;
                mOldPos.y = mpModel->mPos.y;
                mOldPos.z = mpModel->mPos.z;
                mOldPos.pad_ = 0.0f;
            }
        }
    } else {
        u32 t0 = MtRandom::instance.nrand();
        mTimer = (sMain::getInstance()->getFps() * 3.0f) + static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
        if (mpModel != nullptr) {
            mOldPos.x = mpModel->mPos.x;
            mOldPos.y = mpModel->mPos.y;
            mOldPos.z = mpModel->mPos.z;
            mOldPos.pad_ = 0.0f;
        }
    }
}

void uAnimal::ActWalk::move() {
    f32 len;
    switch (mRno0) {
        case 0:
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpAnimal != nullptr) {
                    mOldPos = mpAnimal->getPos();
                }
                setMotion(12, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            break;
        case 1:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (mTimer < 0.0f) {
                setMotion(13, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            if (mpAnimal != nullptr) {
                len = mModelTbl[mpAnimal->mModelType].radius + 150.0f;
                if (mpAnimal->checkWall(len) != 0) {
                    setMotion(13, true, 0, 15.0f, 0.0f, 1.0f);
                    mRno0 = 3;
                } else if (nDDOMath::getLengthXZ(mpAnimal->getPos(), mOldPos) < FLT_EPSILON) {
                    mRno3++;
                    if (mRno3 > 30) {
                        setMotion(13, true, 0, 15.0f, 0.0f, 1.0f);
                        mRno0 = 3;
                    }
                }
            }
            break;
        case 2:
            if (isActionMotionEnd(MOT_BASE)) {
                randomAction();
            }
            break;
        case 3:
            if (isActionMotionEnd(MOT_BASE)) {
                setAction(ACT_TURN);
            }
            break;
    }
}

MtObject* uAnimal::ActRun::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActRun;
}

void uAnimal::ActRun::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    u32 t0 = MtRandom::instance.nrand();
    mMotionStart = static_cast<u32>(((t0 & 1u) == 0) ? 42 : 39);
    if (mpAnimal != nullptr) {
        if (mpAnimal->isExistMotionNo(static_cast<u32>(((t0 & 1u) == 0) ? 42 : 39))) {
            mpAnimal->setDDOMotion(MOT_BASE, static_cast<u32>(((t0 & 1u) == 0) ? 42 : 39), true, 0u, 15.0f, 0.0f, 1.0f);
            u32 t1 = MtRandom::instance.nrand();
            mTimer = (sMain::getInstance()->getFps() + sMain::getInstance()->getFps()) + static_cast<float>(t1 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
            if (mpModel != nullptr) {
                mOldPos.x = mpModel->mPos.x;
                mOldPos.y = mpModel->mPos.y;
                mOldPos.z = mpModel->mPos.z;
                mOldPos.pad_ = 0.0f;
            }
        } else {
            mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            u32 t1 = MtRandom::instance.nrand();
            mTimer = (sMain::getInstance()->getFps() + sMain::getInstance()->getFps()) + static_cast<float>(t1 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
            if (mpModel != nullptr) {
                mOldPos.x = mpModel->mPos.x;
                mOldPos.y = mpModel->mPos.y;
                mOldPos.z = mpModel->mPos.z;
                mOldPos.pad_ = 0.0f;
            }
        }
    } else {
        u32 t1 = MtRandom::instance.nrand();
        mTimer = (sMain::getInstance()->getFps() + sMain::getInstance()->getFps()) + static_cast<float>(t1 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->getFps() + sMain::getInstance()->getFps())));
        if (mpModel != nullptr) {
            mOldPos.x = mpModel->mPos.x;
            mOldPos.y = mpModel->mPos.y;
            mOldPos.z = mpModel->mPos.z;
            mOldPos.pad_ = 0.0f;
        }
    }
}

void uAnimal::ActRun::move() {
    f32 len;
    switch (mRno0) {
        case 0:
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpAnimal != nullptr) {
                    mOldPos = mpAnimal->getPos();
                }
                setMotion(mMotionStart + 1, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            break;
        case 1:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (mTimer < 0.0f) {
                setMotion(mMotionStart + 2, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            if (mpAnimal != nullptr) {
                len = mModelTbl[mpAnimal->mModelType].radius + 200.0f;
                if (mpAnimal->checkWall(len) != 0) {
                    setMotion(mMotionStart + 2, true, 0, 15.0f, 0.0f, 1.0f);
                    mRno0 = 3;
                } else if (nDDOMath::getLengthXZ(mpAnimal->getPos(), mOldPos) < FLT_EPSILON) {
                    mRno3++;
                    if (mRno3 > 30) {
                        setMotion(mMotionStart + 2, true, 0, 15.0f, 0.0f, 1.0f);
                        mRno0 = 3;
                    }
                }
            }
            break;
        case 2:
            if (isActionMotionEnd(MOT_BASE)) {
                randomAction();
            }
            break;
        case 3:
            if (isActionMotionEnd(MOT_BASE)) {
                setAction(ACT_TURN);
            }
            break;
    }
}

MtObject* uAnimal::ActTurn::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActTurn;
}

void uAnimal::ActTurn::init() {
    uAnimal::ActBase::init();
    mType = MtRandom::instance.randomU32() % 2;
    if (mType == ACT_TURN_R) {
        setMotion(15, true, 0, 15.0f, 0.0f, 1.0f);
    } else {
        setMotion(16, true, 0, 15.0f, 0.0f, 1.0f);
    }
    if (mpAnimal->mModelType == ANML_TYPE_GRIFFIN) {
        f32 frameMax = mpAnimal->mMotion[0].getFrameMax() * 0.5f;
        if (mType != ACT_TURN_R) {
            mTurnAngleY = 1.5707965f / frameMax;
        } else {
            mTurnAngleY = -1.5707965f / frameMax;
        }
    }
}

void uAnimal::ActTurn::move() {
    if (mpAnimal->mModelType == 9) {
        MtVector3 frame56(mpAnimal->getAngle());
        mpAnimal->setAngle(frame56.y + (mTurnAngleY * sMain::getInstance()->mDeltaTime));
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpAnimal != nullptr) {
                if (mpAnimal->getActMgrPtr() != nullptr) {
                    mpAnimal->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpAnimal != nullptr) {
                if (mpAnimal->getActMgrPtr() != nullptr) {
                    mpAnimal->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            }
        }
    }
}

MtObject* uAnimal::ActCollapse::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActCollapse;
}

void uAnimal::ActCollapse::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    if (mpAnimal != nullptr) {
        if (mpModel->isExistMotionNo(569u)) {
            mpAnimal->setDDOMotion(MOT_BASE, 569u, true, 0u, 15.0f, 0.0f, 1.0f);
        } else {
            mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    mTimer = sMain::getInstance()->getFps() * 3.0f;
}

void uAnimal::ActCollapse::move() {
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
        }
        break;
    case 1:
        mTimer -= sMain::getInstance()->mDeltaTime;
        if (mTimer < 0.0f) {
            setAction(2);
        }
        break;
    default:
        break;
    }
}

MtObject* uAnimal::ActEscape::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActEscape;
}

void uAnimal::ActEscape::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    u32 t0 = MtRandom::instance.nrand();
    mTimer = static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->mFps)));
    mRotSpeed = 0.03490659f;
    if (mpModel == nullptr) {
        return;
    }
    mOldPos.x = mpModel->mPos.x;
    mOldPos.y = mpModel->mPos.y;
    mOldPos.z = mpModel->mPos.z;
    mOldPos.pad_ = 0.0f;
}

void uAnimal::ActEscape::move() {
    switch (mRno0) {
        case 0:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (isActionMotionEnd(MOT_BASE) || mTimer < 0.0f) {
                f32 hokan = 15.0f + 5.0f * MtRandom::getInstance().randomF32();
                f32 spd = 1.0f + 0.2f * fabs(MtRandom::getInstance().randomF32());
                setMotion(39, true, 0, hokan, 0.0f, spd);
                mTimer = MtRandom::getInstance().randomU32() % static_cast<u32>(sMain::getInstance()->getFps() * 5.0f) + sMain::getInstance()->getFps() * 5.0f;
                mRno0++;
            }
            break;
        case 1:
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpAnimal != nullptr) {
                    mOldPos = mpAnimal->getPos();
                }
                setMotion(40, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            break;
        case 2:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (mTimer < 0.0f) {
                setMotion(41, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            if (mpAnimal != nullptr) {
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    f32 ry = nDDOMath::calcXZAngle(pPl->getWorldPos(), mpAnimal->getWorldPos());
                    MtQuaternion quat;
                    MtMatrix mat;
                    mat.setRotateY(ry);
                    quat.setRotationMatrix(mat);
                    if (quat.w < 0.0f) {
                        quat *= -1.0f;
                    }
                    MtQuaternion q = nDDOMath::lerpConstant(mpAnimal->getQuat(), quat, mRotSpeed * sMain::getInstance()->mDeltaTime);
                    mpAnimal->setQuat(q);
                }
                if (nDDOMath::getLengthXZ(mpAnimal->getPos(), mOldPos) < FLT_EPSILON) {
                    mRno3++;
                    if (mRno3 > 30) {
                        setMotion(41, true, 0, 15.0f, 0.0f, 1.0f);
                        mRno0 = 4;
                    }
                }
            }
            break;
        case 3:
            if (isActionMotionEnd(MOT_BASE)) {
                randomAction();
            }
            break;
        case 4:
            if (isActionMotionEnd(MOT_BASE)) {
                setAction(ACT_TURN);
            }
            break;
    }
}

MtObject* uAnimal::ActApproach::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActApproach;
}

void uAnimal::ActApproach::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    u32 t0 = MtRandom::instance.nrand();
    mTimer = static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->mFps)));
    mRotSpeed = 0.026179941f;
}

void uAnimal::ActApproach::move() {
    switch (mRno0) {
        case 0:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (isActionMotionEnd(MOT_BASE) || mTimer < 0.0f) {
                f32 hokan = 15.0f + 5.0f * MtRandom::getInstance().randomF32();
                f32 spd = 1.0f + 0.2f * fabs(MtRandom::getInstance().randomF32());
                setMotion(11, true, 0, hokan, 0.0f, spd);
                mTimer = MtRandom::getInstance().randomU32() % static_cast<u32>(sMain::getInstance()->getFps() * 5.0f) + sMain::getInstance()->getFps() * 5.0f;
                mRno0++;
            }
            break;
        case 1:
            if (isActionMotionEnd(MOT_BASE)) {
                setMotion(12, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            break;
        case 2:
            mTimer -= sMain::getInstance()->mDeltaTime;
            if (mTimer < 0.0f) {
                setMotion(13, true, 0, 15.0f, 0.0f, 1.0f);
                mRno0++;
            }
            if (mpAnimal != nullptr) {
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    f32 ry = nDDOMath::calcXZAngle(mpAnimal->getWorldPos(), pPl->getWorldPos());
                    MtQuaternion quat;
                    MtMatrix mat;
                    mat.setRotateY(ry);
                    quat.setRotationMatrix(mat);
                    if (quat.w < 0.0f) {
                        quat *= -1.0f;
                    }
                    MtQuaternion q = nDDOMath::lerpConstant(mpAnimal->getQuat(), quat, mRotSpeed * sMain::getInstance()->mDeltaTime);
                    mpAnimal->setQuat(q);
                    f32 dist = nDDOMath::getLengthXZ(pPl->getWorldPos(), mpAnimal->getWorldPos());
                    if (dist < 500.0f) {
                        setMotion(13, true, 0, 15.0f, 0.0f, 1.0f);
                        mRno0 = 3;
                    }
                }
            }
            break;
        case 3:
            if (isActionMotionEnd(MOT_BASE)) {
                randomAction();
            }
            break;
        case 4:
            if (isActionMotionEnd(MOT_BASE)) {
                setAction(ACT_TURN);
            }
            break;
    }
}

MtObject* uAnimal::ActFlap::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActFlap;
}

void uAnimal::ActFlap::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    if (mpAnimal == nullptr) {
        return;
    }
    if (mpModel->isExistMotionNo(367u)) {
        mpAnimal->setDDOMotion(MOT_BASE, 367u, true, 0u, 15.0f, 0.0f, 1.0f);
    } else {
        mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void uAnimal::ActFlap::move() {
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            setMotion(368, true, 0, 15.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            setAction(2);
        }
        break;
    default:
        break;
    }
}

MtObject* uAnimal::ActSleep::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActSleep;
}

void uAnimal::ActSleep::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    if (mpAnimal != nullptr) {
        if (mpModel->isExistMotionNo(610u)) {
            mpAnimal->setDDOMotion(MOT_BASE, 610u, true, 0u, 15.0f, 0.0f, 1.0f);
        } else {
            mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    mTimer = sMain::getInstance()->getFps() * 5.0f;
}

void uAnimal::ActSleep::move() {
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpModel != nullptr) {
                rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(sEffectExt::COMMON_EPV_TYPE_00);
                sEffectExt::EfcParam param;
                param.setParent(mpModel, 145);
                param.setScale(3.0f);
                mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 9, param, mpModel);
            }
            setMotion(611u, true, 0u, 15.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        mTimer -= sMain::getInstance()->getDeltaTime();
        if (mTimer < 0.0f) {
            mRno0++;
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpEfcHandle != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, sEffectExt::EFC_END_TYPE_NONE);
                mpEfcHandle = nullptr;
            }
            setMotion(612u, true, 0u, 15.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 3:
        if (isActionMotionEnd(MOT_BASE)) {
            setAction(ACT_WALK);
        }
        break;
    }
}

uAnimal::ActSleep::~ActSleep() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 2u);
    mpEfcHandle = nullptr;
}

const MtDTI& uAnimal::ActBase::getDTI() const {
    return uAnimal::ActBase::DTI;
}

const MtDTI& uAnimal::ActFootwork::getDTI() const {
    return uAnimal::ActFootwork::DTI;
}

const MtDTI& uAnimal::ActWalk::getDTI() const {
    return uAnimal::ActWalk::DTI;
}

const MtDTI& uAnimal::ActRun::getDTI() const {
    return uAnimal::ActRun::DTI;
}

const MtDTI& uAnimal::ActTurn::getDTI() const {
    return uAnimal::ActTurn::DTI;
}

const MtDTI& uAnimal::ActCollapse::getDTI() const {
    return uAnimal::ActCollapse::DTI;
}

const MtDTI& uAnimal::ActEscape::getDTI() const {
    return uAnimal::ActEscape::DTI;
}

const MtDTI& uAnimal::ActApproach::getDTI() const {
    return uAnimal::ActApproach::DTI;
}

const MtDTI& uAnimal::ActFlap::getDTI() const {
    return uAnimal::ActFlap::DTI;
}

const MtDTI& uAnimal::ActSleep::getDTI() const {
    return uAnimal::ActSleep::DTI;
}

const MtDTI& uAnimal::getDTI() const {
    return uAnimal::DTI;
}

void uAnimal::ActBase::randomAction() {
    static const u32 act_tbl[4][2] = {
        {10, 4},
        {25, 2},
        {15, 3},
        {50, 1},
    };
    u32 act_no = 1;
    s32 rnd = MtRandom::getInstance().randomU32() % 100;
    for (u32 i = 0; i < 4; i++) {
        rnd -= act_tbl[i][0];
        if (rnd <= 0) {
            act_no = act_tbl[i][1];
            break;
        }
    }
    setAction(act_no);
}

