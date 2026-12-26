// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uConstraint.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "rConstraint.h"
#include "sMain.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uConstraint::getDTI() const {
    return uConstraint::DTI;
}

void uConstraint::initMember() {
    mpParentJnt = nullptr;
    mpNextCns = nullptr;
    mpPrevCns = nullptr;
    mEnable = true;
    mBlendWeight = 1.0f;
    mBlendSpeed = 0.02f;
    mBlend = 1.0f;
    mID = 0;
    mIgnoreRate = false;
    mPri = 1000;
    mpModel = nullptr;
    mConstraint.mpParent = this;
    mOrder = -1;
}

MtUI* uConstraint::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uConstraint::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Pri", reinterpret_cast<MT_MFUNC>(&::uConstraint::getPri), reinterpret_cast<MT_MFUNC>(&::uConstraint::setPri), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPrevCns", reinterpret_cast<MtObject* *>(&mpPrevCns), 19u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNextCns", reinterpret_cast<MtObject* *>(&mpNextCns), 19u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParentJnt", reinterpret_cast<MtObject* *>(&mpParentJnt), 19u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "update", static_cast<MT_MFUNC>(&::uConstraint::update), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "remove", static_cast<MT_MFUNC>(&::uConstraint::remove), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlend", &mBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendSpeed", &mBlendSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendWeight", &mBlendWeight, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpModel", reinterpret_cast<MT_MFUNC>(&::uConstraint::getModel), reinterpret_cast<MT_MFUNC>(&::uConstraint::setModelUpdate), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void uConstraint::setConstraintEnable(bool flg) {
    mEnable = flg;
}

u32 uConstraint::getDependentJointNum() {
    return 0;
}

uModel::Joint* uConstraint::getDependentJoint(u32 idx) {
    return nullptr;
}

__attribute__((weak)) MtMatrix uConstraint::getBaseWorldMatrix(uModel* pModel, u32 jnt_no) {
    DDON_STUB("uConstraint::getBaseWorldMatrix")
    __builtin_unreachable();
}

bool uConstraint::setConstraint(uModel::Joint* pJnt) {
    removeConstraint();
    if (pJnt == nullptr) {
        return false;
    }
    uModel::Constraint* pCns = pJnt->getConstraint();
    if (pCns != nullptr && pCns->isKindOf(cConstraint::DTI)) {
        cConstraint* pcCns = static_cast<cConstraint*>(pCns);
        uConstraint* puCns = pcCns->mpParent;
        u32 Order = 0;
        puCns->mOrder = Order++;
        while (puCns->mpNextCns != nullptr) {
            puCns = puCns->mpNextCns;
            puCns->mOrder = Order++;
            if (puCns == this) {
                return false;
            }
        }
        puCns->mpNextCns = this;
        mpPrevCns = puCns;
        mOrder = Order;
        mpParentJnt = pJnt;
        setPri(mPri);
    } else {
        pJnt->setConstraint(&mConstraint);
        mpParentJnt = pJnt;
        mOrder = 0;
    }
    return true;
}

bool uConstraint::setConstraint(uModel* pModel, s32 JntNo) {
    if (mpParentJnt != nullptr) {
        if (mpPrevCns != nullptr) {
            mpPrevCns->mpNextCns = nullptr;
            if (mpNextCns != nullptr) {
                mpPrevCns->mpNextCns = mpNextCns;
                mpNextCns->mpPrevCns = mpPrevCns;
            }
        } else {
            if (mpNextCns != nullptr) {
                mpNextCns->mpPrevCns = nullptr;
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(&mpNextCns->mConstraint));
            } else {
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(nullptr));
            }
        }
        mpParentJnt = nullptr;
        mpNextCns = nullptr;
        mpPrevCns = nullptr;
        mOrder = -1;
    }
    if (pModel != nullptr) {
        if (static_cast<unsigned int>(JntNo) <= 255) {
            if (pModel->mJointTable[static_cast<unsigned char>(JntNo)] < pModel->mJointNum) {
                if ((&pModel->mJoint[pModel->mJointTable[static_cast<unsigned char>(JntNo)]]) != nullptr) {
                    setConstraint(&pModel->mJoint[pModel->mJointTable[static_cast<unsigned char>(JntNo)]]);
                    return true;
                }
            }
        }
    }
    return false;
}

bool uConstraint::removeConstraint() {
    if (mpParentJnt != nullptr) {
        if (mpPrevCns != nullptr) {
            mpPrevCns->mpNextCns = nullptr;
            if (mpNextCns != nullptr) {
                mpPrevCns->mpNextCns = mpNextCns;
                mpNextCns->mpPrevCns = mpPrevCns;
            }
        } else {
            if (mpNextCns != nullptr) {
                mpNextCns->mpPrevCns = nullptr;
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(&mpNextCns->mConstraint));
            } else {
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(nullptr));
            }
        }
        mpParentJnt = nullptr;
        mpNextCns = nullptr;
        mpPrevCns = nullptr;
        mOrder = -1;
        return true;
    } else {
        return false;
    }
}

bool uConstraint::removeConstraint(uModel* pModel, s32 JntNo) {
    if (mpParentJnt != nullptr) {
        if (mpPrevCns != nullptr) {
            mpPrevCns->mpNextCns = nullptr;
            if (mpNextCns != nullptr) {
                mpPrevCns->mpNextCns = mpNextCns;
                mpNextCns->mpPrevCns = mpPrevCns;
            }
        } else {
            if (mpNextCns != nullptr) {
                mpNextCns->mpPrevCns = nullptr;
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(&mpNextCns->mConstraint));
            } else {
                mpParentJnt->setConstraint(static_cast<uModel::Constraint*>(nullptr));
            }
        }
        mpParentJnt = nullptr;
        mpNextCns = nullptr;
        mpPrevCns = nullptr;
        mOrder = -1;
        return true;
    } else {
        return false;
    }
}

void uConstraint::sortByPri() {
    const s32 ListMax = 32;
    uConstraint* pCns;
    uConstraint* pTmp;
    uConstraint* CnsList[ListMax];
    s32 Num = 1;
    s32 i = 0;
    s32 j;
    uModel::Joint* pParentJnt = mpParentJnt;
    if (pParentJnt == nullptr) {
        return;
    }
    pCns = this;
    while (pCns->mpPrevCns != nullptr) {
        pCns = pCns->mpPrevCns;
    }
    CnsList[0] = pCns;
    while ((pCns = pCns->mpNextCns) != nullptr) {
        CnsList[Num] = pCns;
        if (++Num >= ListMax) {
            break;
        }
    }
    if (Num < 2) {
        return;
    }
    for (i = 0; i < Num; i++) {
        pCns = CnsList[i];
        pCns->mpNextCns = nullptr;
        pCns->mpPrevCns = nullptr;
        pCns->mOrder = -1;
    }
    for (i = 0; i < Num - 1; i++) {
        for (j = i + 1; j < Num; j++) {
            if (CnsList[i]->mPri > CnsList[j]->mPri) {
                pTmp = CnsList[i];
                CnsList[i] = CnsList[j];
                CnsList[j] = pTmp;
            }
        }
    }
    CnsList[0]->mpNextCns = CnsList[1];
    for (i = 0; i < Num; i++) {
        if (i > 0) {
            CnsList[i]->mpPrevCns = CnsList[i - 1];
        }
        if (!(i > Num - 2)) {
            CnsList[i]->mpNextCns = CnsList[i + 1];
        }
        CnsList[i]->mOrder = i;
    }
    pParentJnt->setConstraint(&CnsList[0]->mConstraint);
}

void uConstraint::setPri(u32 Pri) {
    mPri = Pri;
    sortByPri();
}

static auto ddon_emit_0x01b68d90 __attribute__((used)) = &uConstraint::getPri;

bool uConstraint::checkJointNo(uModel* pModel, s32 JntNo) {
    if (static_cast<unsigned int>(JntNo) > 255) {
        return false;
    } else {
        if (pModel != nullptr) {
            return pModel->mJointTable[static_cast<unsigned char>(JntNo)] < pModel->mJointNum;
        } else {
            return true;
        }
    }
}

void uConstraint::setup() {
    mDrawMode = 1;
}

void uConstraint::move() {
    if (mpModel != nullptr && !mpModel->isEnable()) {
        remove();
        mpModel = nullptr;
    }
    if (mIgnoreRate) {
        mBlendWeight = mBlend;
    } else {
        f32 Rate;
        if (mpModel != nullptr) {
            Rate = mpModel->getDeltaTime();
        } else {
            Rate = sMain::getInstance()->getDeltaTime();
        }
        if (mBlendWeight < mBlend) {
            mBlendWeight += mBlendSpeed * Rate;
            if (mBlendWeight >= mBlend) {
                mBlendWeight = mBlend;
            }
        } else if (mBlendWeight > mBlend) {
            mBlendWeight -= mBlendSpeed * Rate;
            if (mBlendWeight <= mBlend) {
                mBlendWeight = mBlend;
            }
        }
    }
}

void uConstraint::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
        remove();
    }
}

void uConstraint::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rConstraint::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                mPri = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pRes) + 116);
                mID = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pRes) + 112);
                return;
            }
        }
    }
}

uModel* uConstraint::getModel() {
    return mpModel;
}

void uConstraint::setModel(uModel* pModel) {
    if (mpModel != nullptr) {
        remove();
    }
    mpModel = pModel;
}

void uConstraint::setModelUpdate(uModel* pModel) {
    setModel(pModel);
    update();
}

void uConstraint::setRotateVectorXY(MtMatrix& mtx, const MtVector3& DirX, const MtVector3& UpY, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Tz = DirX.outerProduct(UpY);
    if (Tz.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Tz = Tz.normalize();
    Tx = DirX.normalize();
    Ty = Tz.outerProduct(Tx);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVectorXZ(MtMatrix& mtx, const MtVector3& DirX, const MtVector3& UpZ, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Ty = UpZ.outerProduct(DirX);
    if (Ty.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Ty = Ty.normalize();
    Tx = DirX.normalize();
    Tz = Tx.outerProduct(Ty);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVectorYX(MtMatrix& mtx, const MtVector3& DirY, const MtVector3& UpX, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Tz = UpX.outerProduct(DirY);
    if (Tz.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Tz.setLength(1.0f);
    Ty = DirY;
    Ty.setLength(1.0f);
    Tx = Ty.outerProduct(Tz);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVectorYZ(MtMatrix& mtx, const MtVector3& DirY, const MtVector3& UpZ, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Tx = DirY.outerProduct(UpZ);
    if (Tx.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Tx.setLength(1.0f);
    Ty = DirY;
    Ty.setLength(1.0f);
    Tz = Tx.outerProduct(Ty);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVectorZX(MtMatrix& mtx, const MtVector3& DirZ, const MtVector3& UpX, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Ty = DirZ.outerProduct(UpX);
    if (Ty.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Ty = Ty.normalize();
    Tz = DirZ.normalize();
    Tx = Ty.outerProduct(Tz);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVectorZY(MtMatrix& mtx, const MtVector3& DirZ, const MtVector3& UpY, const MtVector4& Pos) {
    MtVector3 Tx;
    MtVector3 Ty;
    MtVector3 Tz;
    Tx = UpY.outerProduct(DirZ);
    if (Tx.lengthSq() < 1.1920929e-07f) {
        mtx.m[3] = Pos;
        return;
    }
    Tx.setLength(1.0f);
    Tz = DirZ;
    Tz.setLength(1.0f);
    Ty = Tz.outerProduct(Tx);
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = Pos;
}

void uConstraint::setRotateVector(MtMatrix& mtx, const u32 dir, const u32 up, const MtVector3& dirVec, const MtVector3& upVec, const MtVector4& Pos) {
    const bool nd = (dir & ADIR_NEGATIVE) != 0;
    const bool nu = (up & ADIR_NEGATIVE) != 0;
    typedef void (*SetRotVecFunc)(MtMatrix&, const MtVector3&, const MtVector3&, const MtVector4&);
    static const SetRotVecFunc setRotVecFunc[9] = {
        nullptr,           setRotateVectorXY, setRotateVectorXZ,
        setRotateVectorYX, nullptr,           setRotateVectorYZ,
        setRotateVectorZX, setRotateVectorZY, nullptr,
    };
    const u32 idx = ((up & ADIR_AXIS_MASK) - 1) + ((dir & ADIR_AXIS_MASK) - 1) * 3;
    if (idx < 9 && setRotVecFunc[idx] != nullptr) {
        setRotVecFunc[idx](mtx, nd ? -dirVec : dirVec, nu ? -upVec : upVec, Pos);
    }
}

MtObject* uConstraint::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uConstraint::cConstraint::getDTI() const {
    return uConstraint::cConstraint::DTI;
}

void uConstraint::cConstraint::adjust(uModel::Joint* pjnt, uModel* pmod) {
    for (uConstraint* v0_3 = mpParent;;) {
        if (v0_3 == nullptr) {
            break;
        } else {
            v0_3->adjust(pjnt, pmod);
            v0_3 = v0_3->mpNextCns;
        }
    }
}

void uConstraint::cConstraint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 2u, 0u);
}

u32 uConstraint::cConstraint::getDependentJointNum() {
    if (mpParent != nullptr) {
        return mpParent->getDependentJointNum();
    } else {
        return 0;
    }
}

uModel::Joint* uConstraint::cConstraint::getDependentJoint(u32 idx) {
    if (mpParent != nullptr) {
        return mpParent->getDependentJoint(idx);
    } else {
        return nullptr;
    }
}

uConstraint* uConstraint::cConstraint::getUConstraint() {
    return mpParent;
}

uModel::Constraint* uConstraint::cConstraint::getNextConstraint() {
    if (mpParent != nullptr) {
        return (mpParent->mpNextCns == nullptr) ? static_cast<uConstraint::cConstraint*>(nullptr) : (&mpParent->mpNextCns->mConstraint);
    } else {
        return nullptr;
    }
}

uModel::Constraint* uConstraint::cConstraint::getPrevConstraint() {
    if (mpParent != nullptr) {
        return (mpParent->mpPrevCns == nullptr) ? static_cast<uConstraint::cConstraint*>(nullptr) : (&mpParent->mpPrevCns->mConstraint);
    } else {
        return nullptr;
    }
}

MtObject* uConstraint::cConstraint::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cConstraint::DTI)->memAlloc(sizeof(cConstraint), 16u, cConstraint::DTI.getID())) cConstraint;
}

inline uConstraint::cConstraint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uConstraint::cConstraint::MyDTI uConstraint::cConstraint::DTI("uConstraint::cConstraint", &::uModel::Constraint::DTI, 16ul, 0u, 0u);

inline uConstraint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uConstraint::MyDTI uConstraint::DTI("uConstraint", &::cUnit::DTI, 152ul, 0u, 1u);

