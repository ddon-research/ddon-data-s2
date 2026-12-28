// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlBakuensen.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlKeepOwnerLog.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamBakuensen::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamBakuensen::DTI)->memFree(p_addr);
}

inline void cShlParamBakuensenSpark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamBakuensenSpark::DTI)->memFree(p_addr);
}

MtObject* cShlBakuensenLogNode::MyDTI::newInstance() const {
    return new (16u) cShlBakuensenLogNode;
}

cShlBakuensenLogNode::~cShlBakuensenLogNode() {
}

void cShlBakuensenLogNode::keepLog() {
    this->cShlLogNode::keepLog();
    adjustGround();
}

void cShlBakuensenLogNode::adjustGround() {
    sCollision::TriangleInfo tri;
    sCollision::Param param(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
    param.setCollisionTarget(1, 0x3FFFFFFF, 1, true);
    MtLineSegment sg;
    sg.p0 = mPos + MtVector3(0.0f, 100.0f, 0.0f);
    sg.p1 = mPos + MtVector3(0.0f, -1000.0f, 0.0f);
    u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if (hit & 1) {
        mPos = tri.hit_pos;
    }
}

MtObject* uShlBakuensen::MyDTI::newInstance() const {
    return new (16u) uShlBakuensen;
}

uShlBakuensen::~uShlBakuensen() {
    if (mpFireUnitDummy == nullptr) {
        return;
    }
    sUnit::getInstance()->remove(static_cast<cUnit*>(mpFireUnitDummy));
    if (mpFireUnitDummy == nullptr) {
        return;
    }
    delete mpFireUnitDummy;
    mpFireUnitDummy = nullptr;
}

void uShlBakuensen::setup() {
    this->uShlKeepOwnerLog::setup();
}

void uShlBakuensen::createProperty(MtPropertyList& s) {
    this->uShlKeepOwnerLog::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mReverseSpeed", &mReverseSpeed, 0u, 0u);
}

void uShlBakuensen::kill() {
    this->uShlKeepOwnerLog::kill();
    if (mpBakuenEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpBakuenEfcHandle, 1u);
    mpBakuenEfcHandle = nullptr;
}

void uShlBakuensen::updatePtr() {
    this->uShlKeepOwnerLog::updatePtr();
    if (mpFireUnitDummy == nullptr) {
        return;
    }
    if (mpFireUnitDummy->isEnable()) {
        return;
    }
    mpFireUnitDummy = nullptr;
}

void uShlBakuensen::updateEfcHandle() {
    this->uShlKeepOwnerLog::updateEfcHandle();
    if (mpBakuenEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpBakuenEfcHandle)) {
        return;
    }
    mpBakuenEfcHandle->mpOwner = nullptr;
    mpBakuenEfcHandle = nullptr;
}

void uShlBakuensen::draw(cDraw* pDraw) {
    this->uShlKeepOwnerLog::draw(pDraw);
}

void uShlBakuensen::initSub() {
    this->uShlKeepOwnerLog::initSub();
    mBakuenPhase = nShlBakuensen::MODE_BAKUEN_TRACE;
    mLimitTimer = static_cast<const cShlParamBakuensen*>(mpShlParam2)->mLimitTime;
}

void uShlBakuensen::updateSub() {
    if (mpOwner == nullptr) {
        return;
    }
    this->uShlKeepOwnerLog::updateSub();
    switch (static_cast<unsigned int>(mBakuenPhase - 1)) {
        case 0:
        {
            traceWait();
            break;
        }
        case 1:
        {
            if (setupReverse()) {
                mBakuenPhase = nShlBakuensen::MODE_BAKUEN_REVERSE;
                updateReverse();
            }
            break;
        }
        case 2:
        {
            updateReverse();
            break;
        }
        case 3:
        {
            mShotWaitTimer = mShotWaitTimer - mDeltaTime;
            if (0.0f > mShotWaitTimer) {
                mBakuenPhase = nShlBakuensen::MODE_BAKUEN_SHOT;
            }
            break;
        }
        case 4:
        {
            shotBakuensen();
            break;
        }
        case 5:
        {
            requestKill();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uShlBakuensen::traceWait() {
    if (mpFireUnitDummy != nullptr) {
        mpFireUnitDummy->mPos.x = mpOwner->mPos.x;
        mpFireUnitDummy->mPos.y = mpOwner->mPos.y;
        mpFireUnitDummy->mPos.z = mpOwner->mPos.z;
        mpFireUnitDummy->mPos.pad_ = 0.0f;
    }
    if (__builtin_sqrtf((((mPos.x - mpOwner->mPos.x) * (mPos.x - mpOwner->mPos.x)) + ((mPos.y - mpOwner->mPos.y) * (mPos.y - mpOwner->mPos.y))) + ((mPos.z - mpOwner->mPos.z) * (mPos.z - mpOwner->mPos.z))) > static_cast<const cShlParamBakuensen*>(mpShlParam2)->mLimitDistance) {
        if (mpOwner != nullptr) {
            if (mpOwner->isMaster()) {
                mLogPhase = nShlKeepLog::MODE_STOP;
                mpOwner->mShlDeleteBit = mpOwner->mShlDeleteBit | 0x40000000u;
                mBakuenPhase = nShlBakuensen::MODE_BAKUEN_END;
            }
        }
    }
    mLimitTimer = mLimitTimer - mDeltaTime;
    if (0.0f > mLimitTimer) {
        if (mpOwner != nullptr) {
            if (mpOwner->isMaster()) {
                mLogPhase = nShlKeepLog::MODE_STOP;
                mpOwner->mShlDeleteBit = mpOwner->mShlDeleteBit | 0x40000000u;
                mBakuenPhase = nShlBakuensen::MODE_BAKUEN_END;
            }
        }
    }
}

bool uShlBakuensen::setupReverse() {
    mReverseSpeed = getShlParam()->mReverseSpeed;
    if (mpOwner == nullptr) {
        return false;
    }
    if (mpOwner->mpEffectProvider == nullptr) {
        if (mpOwner != nullptr && mpOwner->isMaster()) {
            mLogPhase = nShlKeepLog::MODE_STOP;
            mpOwner->addShlDeleteBit(0x40000000u);
            mBakuenPhase = nShlBakuensen::MODE_BAKUEN_END;
        }
        return false;
    }
    
    alignas(cpShlShotCtrl::cShlShotReqInfo) unsigned char t1[sizeof(cpShlShotCtrl::cShlShotReqInfo)];
    // workaround
    cpShlShotCtrl::cShlShotReqInfo& info = *new (t1) cpShlShotCtrl::cShlShotReqInfo;
    info.mPos = mpOwner->mPos;
    info.mShotGroup = 1;
    info.mShotIndex = 12;
    mpFireUnitDummy = static_cast<uBakuenseSpark*>(getShlShotCtrlPtr()->requestShotShell(info, true));
    if (mpFireUnitDummy == nullptr) {
        if (mpOwner != nullptr && mpOwner->isMaster()) {
            mLogPhase = nShlKeepLog::MODE_STOP;
            mpOwner->addShlDeleteBit(0x40000000u);
            mBakuenPhase = nShlBakuensen::MODE_BAKUEN_END;
        }
        return false;
    }
    
    uHuman* pHuman = static_cast<uHuman*>(mpOwner);
    const cpEffectProvider::EPV_TYPE epvType = static_cast<cpEffectProvider::EPV_TYPE>(pHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(8)));
    rEffectProvider* pEPV = pHuman->mpEffectProvider->getResource(epvType);
    sEffectExt::EfcParam param;
    mpFireUnitDummy->setPos(mpOwner->mPos);
    pHuman->getWorldMatrix(-1);
    param.setParent(mpFireUnitDummy, -1);
    mpFireUnitDummy->updateLocalMatrix();
    mpFireUnitDummy->updateWorldMatrix();
    mpBakuenEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEPV, 0, 1, param, mpFireUnitDummy);
    rSoundRequest* pRes = pHuman->getCstmMotionSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(8));
    if (pRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 101u, mpOwner, mpFireUnitDummy, -1);
    }
    return true;
}

void uShlBakuensen::updateReverse() {
    const cShlLogNode* pLastNode = findLastNode();
    if (pLastNode == nullptr) {
        requestShotBakuen();
        return;
    }
    MtVector3 firePos(mpFireUnitDummy->mPos);
    MtVector3 goalPos(pLastNode->getPos());
    const MtVector3 newFirePos = nDDOMath::lerpConstant(firePos, goalPos, mReverseSpeed * mpFireUnitDummy->mDeltaTime);
    mpFireUnitDummy->setPos(newFirePos);
    f32 length = (goalPos - newFirePos).length();
    if (length < 0.0f) {
        MtVector3 dir = goalPos - newFirePos;
        mpFireUnitDummy->setFinalDir(dir, -1.0f);
    }
    if (length < mGoalRange) {
        eraseLastNode();
    }
}

void uShlBakuensen::shotBakuensen() {
    bool isBuildUp = false;
    if (mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        nHuman::HM_SKILL_LV skillLv = pHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_08);
        if (skillLv >= nHuman::HM_SKILL_LV_06) {
            isBuildUp = true;
        }
    }
    
    if (isMaster()) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mPos = mPos;
        info.mShotGroup = 1;
        if (isBuildUp) {
            info.mShotIndex = 2;
        } else {
            info.mShotIndex = 1;
        }
        info.setShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
        mpOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
    }
    
    mBakuenPhase = nShlBakuensen::MODE_BAKUEN_END;
}

void uShlBakuensen::requestIgnite() {
    mLogPhase = nShlKeepLog::MODE_STOP;
    mBakuenPhase = nShlBakuensen::MODE_BAKUEN_SET_UP_REVERSE;
}

MtObject* cShlParamBakuensen::MyDTI::newInstance() const {
    return new (16u) cShlParamBakuensen;
}

void cShlParamBakuensen::createProperty(MtPropertyList& s) {
    this->cShlParamKeepLog::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitDistance", &mLimitDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitTime", &mLimitTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReverseSpeed", &mReverseSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShotWaitTime", &mShotWaitTime, 0u, 0u);
}

MtObject* uBakuenseSpark::MyDTI::newInstance() const {
    return new (16u) uBakuenseSpark;
}

uBakuenseSpark::~uBakuenseSpark() {
}

void uBakuenseSpark::setup() {
    this->uShlBase::setup();
}

void uBakuenseSpark::update() {
    this->uShlBase::update();
    mRequestSetCollision = false;
}

void uBakuenseSpark::after() {
    this->uShlBase::after();
}

void uBakuenseSpark::updateMatrix() {
    updateLocalMatrix();
    updateWorldMatrix();
}

void uBakuenseSpark::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isEnable()) {
        return;
    }
    mpOwner = nullptr;
}

void uBakuenseSpark::createComponent() {
    this->uShlBase::createComponent();
    cpRotateCtrl* t0 = new (16u) cpRotateCtrl;
    if (t0 == nullptr) {
        return;
    }
    t0->setParent(mComponentMgr.getRootComponent());
    t0->setOwner(static_cast<MtObject*>(this));
}

MtObject* cShlParamBakuensenSpark::MyDTI::newInstance() const {
    return new (16u) cShlParamBakuensenSpark;
}

const MtDTI& cShlParamBakuensen::getDTI() const {
    return cShlParamBakuensen::DTI;
}

MtDTI& cShlParamBakuensen::getShlDTI() const {
    return uShlBakuensen::DTI;
}

void cShlParamBakuensen::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamBakuensen* pParam = static_cast<const cShlParamBakuensen*>(pParamBase);
    mLogOptionFlag = pParam->mLogOptionFlag;
    mLogNodeNumMax = pParam->mLogNodeNumMax;
    mExecuteAttrFlag = pParam->mExecuteAttrFlag;
    mExeLogTime = pParam->mExeLogTime;
    mExeLogDistance = pParam->mExeLogDistance;
    mWaitAttrFlag = pParam->mWaitAttrFlag;
    mWaitObjStatus = pParam->mWaitObjStatus;
    mLimitDistance = pParam->mLimitDistance;
    mLimitTime = pParam->mLimitTime;
    mReverseSpeed = pParam->mReverseSpeed;
    mShotWaitTime = pParam->mShotWaitTime;
}

const MtDTI& cShlBakuensenLogNode::getDTI() const {
    return cShlBakuensenLogNode::DTI;
}

const MtDTI& uShlBakuensen::getDTI() const {
    return uShlBakuensen::DTI;
}

const MtDTI* uShlBakuensen::getLogNodeDTI() {
    return &cShlBakuensenLogNode::DTI;
}

const MtDTI& uBakuenseSpark::getDTI() const {
    return uBakuenseSpark::DTI;
}

const MtDTI& cShlParamBakuensenSpark::getDTI() const {
    return cShlParamBakuensenSpark::DTI;
}

MtDTI& cShlParamBakuensenSpark::getShlDTI() const {
    return uBakuenseSpark::DTI;
}

inline cShlBakuensenLogNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlBakuensenLogNode::MyDTI cShlBakuensenLogNode::DTI("cShlBakuensenLogNode", &::cShlLogNode::DTI, 64ul, 0u, 0u);

inline uShlBakuensen::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlBakuensen::MyDTI uShlBakuensen::DTI("uShlBakuensen", &::uShlKeepOwnerLog::DTI, 11040ul, 0u, 0u);

inline cShlParamBakuensen::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamBakuensen::MyDTI cShlParamBakuensen::DTI("cShlParamBakuensen", &::cShlParamKeepLog::DTI, 400ul, 0u, 0u);

inline uBakuenseSpark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBakuenseSpark::MyDTI uBakuenseSpark::DTI("uBakuenseSpark", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamBakuensenSpark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamBakuensenSpark::MyDTI cShlParamBakuensenSpark::DTI("cShlParamBakuensenSpark", &::cShlParamBase::DTI, 352ul, 0u, 0u);

