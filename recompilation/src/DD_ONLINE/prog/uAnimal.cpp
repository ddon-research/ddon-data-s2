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

const MtDTI& uAnimal::getDTI() const {
    return uAnimal::DTI;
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

void uAnimal::kill() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = t0;
    }
    this->uDDOModel::kill();
}

__attribute__((weak)) void uAnimal::checkAction() {
    DDON_STUB("uAnimal::checkAction")
    /* stub */
}

void uAnimal::updateMotion() {
    moveMotion();
}

void uAnimal::updateMatrix() {
    updateLocalMatrix();
    updateWorldMatrix();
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

__attribute__((weak)) u32 uAnimal::checkWall(f32 dist) {
    DDON_STUB("uAnimal::checkWall")
    return {};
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

inline uAnimal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::MyDTI uAnimal::DTI("uAnimal", &::uDDOModel::DTI, 9376ul, 0u, 0u);

MtObject* uAnimal::MyDTI::newInstance() const {
    return new (16u) uAnimal;
}

const MtDTI& uAnimal::ActBase::getDTI() const {
    return uAnimal::ActBase::DTI;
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

inline uAnimal::ActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActBase::MyDTI uAnimal::ActBase::DTI("uAnimal::ActBase", &::cAction::DTI, 48ul, 0u, 0u);

MtObject* uAnimal::ActBase::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActBase;
}

const MtDTI& uAnimal::ActFootwork::getDTI() const {
    return uAnimal::ActFootwork::DTI;
}

__attribute__((weak)) void uAnimal::ActFootwork::init() {
    DDON_STUB("uAnimal::ActFootwork::init")
    /* stub */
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

inline uAnimal::ActFootwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActFootwork::MyDTI uAnimal::ActFootwork::DTI("uAnimal::ActFootwork", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

MtObject* uAnimal::ActFootwork::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActFootwork;
}

const MtDTI& uAnimal::ActWalk::getDTI() const {
    return uAnimal::ActWalk::DTI;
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

inline uAnimal::ActWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActWalk::MyDTI uAnimal::ActWalk::DTI("uAnimal::ActWalk", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

MtObject* uAnimal::ActWalk::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActWalk;
}

const MtDTI& uAnimal::ActRun::getDTI() const {
    return uAnimal::ActRun::DTI;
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

inline uAnimal::ActRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActRun::MyDTI uAnimal::ActRun::DTI("uAnimal::ActRun", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

MtObject* uAnimal::ActRun::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActRun;
}

const MtDTI& uAnimal::ActTurn::getDTI() const {
    return uAnimal::ActTurn::DTI;
}

void uAnimal::ActTurn::init() {
    // Approximate from the ELF
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    u32 t0 = MtRandom::instance.nrand();
    mType = t0 & 1u;
    if ((t0 & 1u) != 0) {
        if (mpAnimal != nullptr) {
            if (mpAnimal->isExistMotionNo(16u)) {
                mpAnimal->setDDOMotion(MOT_BASE, 16u, true, 0u, 15.0f, 0.0f, 1.0f);
            } else {
                mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
            if (mpAnimal->mModelType == 9) {
                if (mType != 0) {
                    mTurnAngleY = 1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
                } else {
                    mTurnAngleY = -1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
                }
            }
        } else {
            if (mpAnimal->mModelType == 9) {
                mTurnAngleY = 1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
            }
        }
    } else {
        if (mpAnimal != nullptr) {
            if (mpAnimal->isExistMotionNo(15u)) {
                mpAnimal->setDDOMotion(MOT_BASE, 15u, true, 0u, 15.0f, 0.0f, 1.0f);
            } else {
                mpAnimal->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
            if (mpAnimal->mModelType == 9) {
                if (mType != 0) {
                    mTurnAngleY = 1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
                } else {
                    mTurnAngleY = -1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
                }
            }
        } else {
            if (mpAnimal->mModelType == 9) {
                mTurnAngleY = -1.5707965f / (mpAnimal->mMotion[0].getFrameMax() * 0.5f);
            }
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

inline uAnimal::ActTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActTurn::MyDTI uAnimal::ActTurn::DTI("uAnimal::ActTurn", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

MtObject* uAnimal::ActTurn::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActTurn;
}

const MtDTI& uAnimal::ActCollapse::getDTI() const {
    return uAnimal::ActCollapse::DTI;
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

inline uAnimal::ActCollapse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActCollapse::MyDTI uAnimal::ActCollapse::DTI("uAnimal::ActCollapse", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

MtObject* uAnimal::ActCollapse::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActCollapse;
}

const MtDTI& uAnimal::ActEscape::getDTI() const {
    return uAnimal::ActEscape::DTI;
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

inline uAnimal::ActEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActEscape::MyDTI uAnimal::ActEscape::DTI("uAnimal::ActEscape", &::uAnimal::ActBase::DTI, 80ul, 0u, 0u);

MtObject* uAnimal::ActEscape::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActEscape;
}

const MtDTI& uAnimal::ActApproach::getDTI() const {
    return uAnimal::ActApproach::DTI;
}

void uAnimal::ActApproach::init() {
    this->cAction::init();
    mpAnimal = static_cast<uAnimal*>(mpModel);
    u32 t0 = MtRandom::instance.nrand();
    mTimer = static_cast<float>(t0 % static_cast<unsigned int>(static_cast<long>(sMain::getInstance()->mFps)));
    mRotSpeed = 0.026179941f;
}

__attribute__((weak)) void uAnimal::ActApproach::move() {
    DDON_STUB("uAnimal::ActApproach::move")
    /* stub */
}

inline uAnimal::ActApproach::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActApproach::MyDTI uAnimal::ActApproach::DTI("uAnimal::ActApproach", &::uAnimal::ActBase::DTI, 56ul, 0u, 0u);

MtObject* uAnimal::ActApproach::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActApproach;
}

const MtDTI& uAnimal::ActFlap::getDTI() const {
    return uAnimal::ActFlap::DTI;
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

inline uAnimal::ActFlap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActFlap::MyDTI uAnimal::ActFlap::DTI("uAnimal::ActFlap", &::uAnimal::ActBase::DTI, 48ul, 0u, 0u);

MtObject* uAnimal::ActFlap::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActFlap;
}

const MtDTI& uAnimal::ActSleep::getDTI() const {
    return uAnimal::ActSleep::DTI;
}

uAnimal::ActSleep::~ActSleep() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 2u);
    mpEfcHandle = nullptr;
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

__attribute__((weak)) void uAnimal::ActSleep::move() {
    DDON_STUB("uAnimal::ActSleep::move")
    /* stub */
}

inline uAnimal::ActSleep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAnimal::ActSleep::MyDTI uAnimal::ActSleep::DTI("uAnimal::ActSleep", &::uAnimal::ActBase::DTI, 64ul, 0u, 0u);

MtObject* uAnimal::ActSleep::MyDTI::newInstance() const {
    return new (16u) uAnimal::ActSleep;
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

