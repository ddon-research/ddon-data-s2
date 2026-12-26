// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpSoftBody.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "../../XFramework/rSoundPhysicsSoftBody.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sUnit.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpSoftBody::getDTI() const {
    return cpSoftBody::DTI;
}

void* cpSoftBody::operator new(size_t sz, u32 align) {
    return cpSoftBody::getAllocator()->memAlloc(sz, align, cpSoftBody::DTI.getID());
}

cpSoftBody::cpSoftBody() {
    mCollisionGroup = 0;
    mprSoundPhysicsSoftBody = nullptr;
    mprDeformWeightMap = nullptr;
    mpOwnerDDOModel = nullptr;
    mpOwnerModel = nullptr;
    mpSimSoftBody = nullptr;
    mMaxIterate = 3;
    mColliderType = 4;
    mNCGlobalWeight = 0.0f;
    mWorldCoeffTrans = 1.0f;
    mWorldCoeffRot = 1.0f;
    mBaseJointNo = -1;
    mIsUpdateFrame = true;
    mIsScrCollision = false;
    mIsResetRestart = true;
    mIsApproxScrCollision = false;
    mIsGrassWind = false;
    mIsNCollision = false;
    mIsObjCollision = false;
    mIsISCollision = false;
    mIsSimCulling = true;
    mIsUse8Weight = false;
    mIsActive = false;
    mIsCreateSoftBodyResource = false;
    mIsCreateCollisionResource = false;
    mIsStop = false;
    mIsStopOld = false;
    mIsCollisionActive = false;
    mIsCollisionDisp = false;
    mIsResetRestartSave = true;
    mIsFirstUpdate = false;
    mIsSameFrameFirstUpdateLimit = false;
}

cpSoftBody::~cpSoftBody() {
    if (mpSimSoftBody != nullptr) {
        mpSimSoftBody->kill();
        mpSimSoftBody = nullptr;
    }
    if (mprSoundPhysicsSoftBody != nullptr) {
        mprSoundPhysicsSoftBody->release();
        mprSoundPhysicsSoftBody = nullptr;
    }
    if (mprDeformWeightMap == nullptr) {
        return;
    }
    mprDeformWeightMap->release();
    mprDeformWeightMap = nullptr;
}

void cpSoftBody::move() {
    if (!mActive) {
        return;
    }
    update();
}

void cpSoftBody::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpOwnerModel != nullptr) {
        if (!mpOwnerModel->isEnable()) {
            mpOwnerModel = nullptr;
        }
    }
    if (mpOwnerDDOModel == nullptr) {
        return;
    }
    if (mpOwnerDDOModel->isEnable()) {
        return;
    }
    mpOwnerDDOModel = nullptr;
}

void cpSoftBody::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsActive", &mIsActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsStop", &mIsStop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsCollisionActive", &mIsCollisionActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCollisionGroup", &mCollisionGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUpdateFrame", &mIsUpdateFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxIterate", &mMaxIterate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsGrassWind", &mIsGrassWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderType", &mColliderType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsScrCollision", &mIsScrCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsObjCollision", &mIsObjCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsResetRestart", &mIsResetRestart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNCollision", &mIsNCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNCGlobalWeight", &mNCGlobalWeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsISCollision", &mIsISCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsApproxScrCollision", &mIsApproxScrCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSimCulling", &mIsSimCulling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUse8Weight", &mIsUse8Weight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpSimSoftBody", reinterpret_cast<MT_MFUNC>(&::cpSoftBody::getSimSoftBody), reinterpret_cast<MT_MFUNC>(&::cpSoftBody::setSimSoftBody), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mWorldCoeffTrans", &mWorldCoeffTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldCoeffRot", &mWorldCoeffRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseJointNo", &mBaseJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprDeformWeightMap", "resource", reinterpret_cast<MT_MFUNC>(&::cpSoftBody::getSoftBodyResource), reinterpret_cast<MT_MFUNC>(&::cpSoftBody::setSoftBodyResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Release", static_cast<MT_MFUNC>(&::cpSoftBody::release), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Reset Simulation", static_cast<MT_MFUNC32>(&::cpSoftBody::restartSimulation), 0u, 10u);
}

__attribute__((weak)) void cpSoftBody::update() {
    DDON_STUB("cpSoftBody::update")
    /* stub */
}

void cpSoftBody::release() {
    if (mpSimSoftBody != nullptr) {
        mpSimSoftBody->kill();
        mpSimSoftBody = nullptr;
    }
    if (mprSoundPhysicsSoftBody != nullptr) {
        mprSoundPhysicsSoftBody->release();
        mprSoundPhysicsSoftBody = nullptr;
    }
    if (mprDeformWeightMap == nullptr) {
        return;
    }
    mprDeformWeightMap->release();
    mprDeformWeightMap = nullptr;
}

bool cpSoftBody::setSoftBody(uModel* pOwner, rDeformWeightMap* pDWM, u32 Mode) {
    if (pOwner == nullptr || pDWM == nullptr) {
        return false;
    }
    if (mpSimSoftBody != nullptr) {
        mpSimSoftBody->kill();
        mpSimSoftBody = nullptr;
    }
    if (mprDeformWeightMap != nullptr) {
        mprDeformWeightMap->release();
        mprDeformWeightMap = nullptr;
    }
    mprDeformWeightMap = pDWM;
    mpOwnerModel = pOwner;
    mpOwnerDDOModel = static_cast<uDDOModel*>(pOwner->cast(uDDOModel::DTI));
    rDeformWeightMap* t0 = mprDeformWeightMap;
    if (t0 != nullptr) {
        mNCGlobalWeight = t0->mNCGlobalWeight;
        mIsGrassWind = t0->mGrassWind;
        mMaxIterate = t0->mMaxIterate;
        mIsScrCollision = t0->mScrCollision;
        mIsNCollision = t0->mNCollision;
        mIsObjCollision = t0->mColliderCollision;
        mWorldCoeffTrans = t0->mWorldCoeffTrans;
        mWorldCoeffRot = t0->mWorldCoeffRot;
        mBaseJointNo = t0->mBaseJointNo;
        mIsSimCulling = t0->mSimCulling;
        t0->addRef();
    }
    uDDOModel* pObj = static_cast<uDDOModel*>(pOwner->cast(uDDOModel::DTI));
    return mprDeformWeightMap != nullptr;
}

bool cpSoftBody::isSoftBodyDraw() {
    // Approximate from the ELF
    if (mprDeformWeightMap != nullptr) {
        if (mpSimSoftBody != nullptr) {
            if (mIsActive) {
                if (mpOwner != nullptr) {
                    if (!mpOwner->isKindOf(uHuman::DTI)) {
                        if (mpOwner != nullptr) {
                            if (!mpOwner->isKindOf(uDDOActorModelPl::DTI)) {
                                return true;
                            } else {
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 11032)) != 0) {
                                    return sBakingJointOrder::getInstance()->isBaked(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 11032)) + 17596));
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            return true;
                        }
                    } else {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 11032)) != 0) {
                            return sBakingJointOrder::getInstance()->isBaked(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 11032)) + 17596));
                        } else {
                            return false;
                        }
                    }
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void cpSoftBody::draw(cDraw* pDraw) {
    if (mpSimSoftBody == nullptr) {
        return;
    }
    if (((mpOwnerModel->mBeFlag & 7u) == 2) && ((mpOwnerModel->mUnitAttr & 1u) == 1)) {
        if (!mIsStop) {
            if (sUnit::getInstance()->isGroupMove(static_cast<const cUnit*>(mpOwnerModel))) {
                mpSimSoftBody->startSimulation(10u);
            } else {
                mpSimSoftBody->mResetRestart = false;
                mpSimSoftBody->stopSimulation();
            }
        } else {
            mpSimSoftBody->mResetRestart = false;
            mpSimSoftBody->stopSimulation();
        }
    } else {
        mpSimSoftBody->mResetRestart = false;
        mpSimSoftBody->stopSimulation();
    }
    mpSimSoftBody->callDraw(pDraw);
}

rDeformWeightMap* cpSoftBody::getSoftBodyResource() {
    return mprDeformWeightMap;
}

void cpSoftBody::setSimSoftBody(uSimSoftBody* pUnit) {
    if (pUnit != nullptr) {
        if (mpSimSoftBody == nullptr) {
            if (pUnit != mpSimSoftBody) {
                mpSimSoftBody = pUnit;
                pUnit->setTargetUnit(mpOwnerModel);
                pUnit->enableColliderCollision();
                pUnit->mColliderType = 4;
                if (mprDeformWeightMap != nullptr) {
                    mpSimSoftBody->setDeformWeightMap(mprDeformWeightMap);
                }
            }
        }
    }
}

void cpSoftBody::setSoftBodyResource(rDeformWeightMap* pRes) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (pRes == mprDeformWeightMap) {
        return;
    }
    if (mprDeformWeightMap != nullptr) {
        mprDeformWeightMap->release();
        mprDeformWeightMap = nullptr;
    }
    mprDeformWeightMap = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpSoftBody::setActive(bool isFlag) {
    mIsActive = isFlag;
}

void cpSoftBody::setOwner(MtObject* pOwner) {
    // Approximate from the ELF
    mpOwner = pOwner;
    const MtDTI& t0 = pOwner->getDTI();
    MT_CTSTR v0_1 = uModel::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        } else {
            mpOwnerModel = static_cast<uModel*>(pOwner);
            break;
        }
    }
    const MtDTI& t1 = pOwner->getDTI();
    MT_CTSTR v2_1 = uDDOModel::DTI.mName;
    const MtDTI* v2_0 = &t1;
    const MtDTI* v4_0;
    MT_CTSTR v4_1;
    for (;;) {
        if (v2_1 != v2_0->mName) {
            if (v2_0->mpParent != nullptr) {
                v2_0 = v2_0->mpParent;
            } else {
                return;
            }
        } else {
            const MtDTI& t2 = pOwner->getDTI();
            v4_1 = uDDOModel::DTI.mName;
            if (v4_1 == t2.mName) {
                mpOwnerDDOModel = static_cast<uDDOModel*>(pOwner);
                return;
            } else {
                v4_0 = &t2;
                break;
            }
        }
    }
    for (;;) {
        if (v4_0->mpParent == nullptr) {
            mpOwnerDDOModel = nullptr;
            return;
        } else {
            if (v4_1 != v4_0->mpParent->mName) {
                v4_0 = v4_0->mpParent;
            } else {
                break;
            }
        }
    }
    mpOwnerDDOModel = static_cast<uDDOModel*>(pOwner);
}

static auto ddon_emit_0x01a5fad0 __attribute__((used)) = &cpSoftBody::getSimSoftBody;

void cpSoftBody::restartSimulation(u32 LoopNum) {
    if (mpSimSoftBody == nullptr) {
        return;
    }
    mpSimSoftBody->restartSimulation(LoopNum);
}

inline cpSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpSoftBody::MyDTI cpSoftBody::DTI("cpSoftBody", &::cpComponent::DTI, 168ul, 0u, 0u);

MtObject* cpSoftBody::MyDTI::newInstance() const {
    return new (16u) cpSoftBody;
}

