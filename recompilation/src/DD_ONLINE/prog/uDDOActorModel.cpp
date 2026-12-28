// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uDDOActorModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpJointEx2.h"
#include "cpResetCtrl.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rDDOModelMontage.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/sResource.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uModelEx.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uDDOActorModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModel::MyDTI uDDOActorModel::DTI("uDDOActorModel", &::uActorModel::DTI, 9696ul, 0u, 0u);

MtObject* uDDOActorModel::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(uDDOActorModel::DTI)->memAlloc(sizeof(uDDOActorModel), 16u, uDDOActorModel::DTI.getID())) uDDOActorModel;
}

uDDOActorModel::uDDOActorModel() {
    mEditEnable = false;
    mMayaScale = true;
    mParentScale = false;
    mpEquipMontage = nullptr;
    mIsInit = false;
    mpDDMrlMgr = nullptr;
    mpResetCtrl = nullptr;
    mpJointEx2 = nullptr;
    mEquipMontageId = -1;
    mEquipColorId = -1;
    createComponent();
    mAnkleAdjust = false;
    mFootAdjust = false;
}

void uDDOActorModel::createComponent() {
    cpJointEx2* t0 = new (16u) cpJointEx2;
    if (t0 != nullptr) {
        t0->setParent(mComponentMgr.getRootComponent());
        t0->setOwner(static_cast<MtObject*>(this));
        cpResetCtrl* t1 = new (16u) cpResetCtrl;
        if (t1 != nullptr) {
            t1->setParent(mComponentMgr.getRootComponent());
            t1->setOwner(static_cast<MtObject*>(this));
            mpResetCtrl = t1;
            cpDDMrlMgr* t2 = new (16u) cpDDMrlMgr;
            if (t2 != nullptr) {
                t2->setParent(mComponentMgr.getRootComponent());
                t2->setOwner(static_cast<MtObject*>(this));
                mpDDMrlMgr = t2;
            }
        } else {
            cpDDMrlMgr* t2 = new (16u) cpDDMrlMgr;
            if (t2 != nullptr) {
                t2->setParent(mComponentMgr.getRootComponent());
                t2->setOwner(static_cast<MtObject*>(this));
                mpDDMrlMgr = t2;
            }
        }
    } else {
        cpResetCtrl* t1 = new (16u) cpResetCtrl;
        if (t1 != nullptr) {
            t1->setParent(mComponentMgr.getRootComponent());
            t1->setOwner(static_cast<MtObject*>(this));
            mpResetCtrl = t1;
            cpDDMrlMgr* t2 = new (16u) cpDDMrlMgr;
            if (t2 != nullptr) {
                t2->setParent(mComponentMgr.getRootComponent());
                t2->setOwner(static_cast<MtObject*>(this));
                mpDDMrlMgr = t2;
            }
        } else {
            cpDDMrlMgr* t2 = new (16u) cpDDMrlMgr;
            if (t2 != nullptr) {
                t2->setParent(mComponentMgr.getRootComponent());
                t2->setOwner(static_cast<MtObject*>(this));
                mpDDMrlMgr = t2;
            }
        }
    }
}

uDDOActorModel::~uDDOActorModel() {
    if (mpEquipMontage == nullptr) {
        return;
    }
    mpEquipMontage->release();
    mpEquipMontage = nullptr;
}

void uDDOActorModel::setup() {
    this->cUnit::setup();
    u32 t0 = getHitLightToModel();
    mMaxLightNum = t0;
    mComponentMgr.setOwner(static_cast<MtObject*>(this));
    mComponentMgr.setup();
    mpJointEx2 = static_cast<cpJointEx2*>(mComponentMgr.find(cpJointEx2::DTI, true));
    if (mpEquipMontage != nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    rDDOModelMontage* pRes = static_cast<rDDOModelMontage*>(sResource::getInstance()->create(rDDOModelMontage::DTI, &mpModel->mPath[0], 128u));
    if (pRes == nullptr) {
        return;
    }
    if (mpEquipMontage != pRes) {
        if (mpEquipMontage != nullptr) {
            mpEquipMontage->release();
            mpEquipMontage = nullptr;
        }
        mpEquipMontage = pRes;
        pRes->addRef();
    }
    pRes->release();
}

void uDDOActorModel::setEquipMontage(rDDOModelMontage* pRes) {
    if (pRes == mpEquipMontage) {
        return;
    }
    if (mpEquipMontage != nullptr) {
        mpEquipMontage->release();
        mpEquipMontage = nullptr;
    }
    mpEquipMontage = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void uDDOActorModel::move() {
    if (!mIsInit && mpModel && isOkMrlCtrl()) {
        mpDDMrlMgr = static_cast<cpDDMrlMgr*>(getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
        mpDDMrlMgr->initDDMaterialCtrl();
        mIsInit = true;
    }
    uDDOModel::enableScale(this, true, true);
    mComponentMgr.move();
    moveMotion();
    mPos += mOffsetPos;
    if (!getParent() && sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        mPos += sWorldOffset::getInstance()->getWorldAbsoluteOffset();
    }
    MtVector3 angle = getAngle();
    setAngle(angle + mOffsetAngle);
    MtVector3 OrgScale = mScale;
    MtVector3 ParentScale = MtVector3::One;
    uModel* pParent = static_cast<uModel*>(getParent());
    if (mParentScale && pParent) {
        s32 ParentNo = getParentNo();
        if (ParentNo != 255) {
            uModel::Joint* pParentJnt = pParent->getJointFromNo(ParentNo);
            if (pParentJnt) {
                u32 flag = getParentFlags();
                flag &= ~PARENT_SCALE;
                setParentFlags(flag);
                ParentScale.x = pParentJnt->mWmat.m[0].length();
                ParentScale.y = pParentJnt->mWmat.m[1].length();
                ParentScale.z = pParentJnt->mWmat.m[2].length();
            }
        }
        mScale.x = OrgScale.x * ParentScale.x;
        mScale.y = OrgScale.y * ParentScale.y;
        mScale.z = OrgScale.z * ParentScale.z;
    }
    updateLocalMatrix();
    updateWorldMatrix();
    if (mParentScale) {
        mScale = OrgScale;
    }
    mPos -= mOffsetPos;
    if (!getParent() && sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        mPos -= sWorldOffset::getInstance()->getWorldAbsoluteOffset();
    }
    setAngle(angle);
}

void uDDOActorModel::sync() {
}

void uDDOActorModel::moveAfter() {
    mComponentMgr.moveAfter();
    this->uBaseModel::moveAfter();
    if (mpJointEx2 != nullptr) {
        mpJointEx2->update();
    }
    if (!mIsInit) {
        return;
    }
    if (mpDDMrlMgr == nullptr) {
        return;
    }
    mpDDMrlMgr->setCommonStateMrlCtrl();
}

void uDDOActorModel::kill() {
    mComponentMgr.kill();
    this->uActorModel::kill();
}

void uDDOActorModel::draw(cDraw* pDraw) {
    this->uModel::draw(pDraw);
}

void uDDOActorModel::createProperty(MtPropertyList& s) {
    this->uActorModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mComponentMgr", static_cast<MtObject*>(&mComponentMgr), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEditEnable", &mEditEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMayaScale", &mMayaScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentScale", &mParentScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResetCtrl", reinterpret_cast<MtObject* *>(&mpResetCtrl), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDDMrlMgr", reinterpret_cast<MtObject* *>(&mpDDMrlMgr), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEquipMontage", "resource", reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::getEquipMontage), reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::setEquipMontage), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mEquipMontageId", reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::getEquipMontageId), reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::setEquipMontageId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mEquipColorId", reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::getEquipColorId), reinterpret_cast<MT_MFUNC>(&::uDDOActorModel::setEquipColorId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01ad44d0 __attribute__((used)) = &uDDOActorModel::getEquipMontage;

static auto ddon_emit_0x01ad44e0 __attribute__((used)) = &uDDOActorModel::getEquipMontageId;

void uDDOActorModel::setEquipMontageId(s32 id) {
    if (mpEquipMontage == nullptr) {
        return;
    }
    if (mEquipMontageId == id) {
        return;
    }
    mEquipMontageId = id;
    if (id > -1) {
        mpEquipMontage->applyParts(static_cast<uModel*>(this), static_cast<u32>(id));
    } else {
        mPartsDisp[14] = 0xFFFFFFFF;
        mPartsDisp[15] = 0xFFFFFFFF;
        mPartsDisp[12] = 0xFFFFFFFF;
        mPartsDisp[13] = 0xFFFFFFFF;
        mPartsDisp[10] = 0xFFFFFFFF;
        mPartsDisp[11] = 0xFFFFFFFF;
        mPartsDisp[8] = 0xFFFFFFFF;
        mPartsDisp[9] = 0xFFFFFFFF;
        mPartsDisp[6] = 0xFFFFFFFF;
        mPartsDisp[7] = 0xFFFFFFFF;
        mPartsDisp[4] = 0xFFFFFFFF;
        mPartsDisp[5] = 0xFFFFFFFF;
        mPartsDisp[2] = 0xFFFFFFFF;
        mPartsDisp[3] = 0xFFFFFFFF;
        mPartsDisp[0] = 0xFFFFFFFF;
        mPartsDisp[1] = 0xFFFFFFFF;
    }
}

static auto ddon_emit_0x01ad44f0 __attribute__((used)) = &uDDOActorModel::getEquipColorId;

void uDDOActorModel::setEquipColorId(s32 id) {
    if (mpEquipMontage == nullptr) {
        return;
    }
    if (mEquipColorId == id) {
        return;
    }
    mEquipColorId = id;
    if (id > -1) {
        mpEquipMontage->applyColor(static_cast<uModel*>(this), static_cast<u32>(id), false);
    }
}

const MtDTI& uDDOActorModel::getDTI() const {
    return uDDOActorModel::DTI;
}

u32 uDDOActorModel::getHitLightToModel() {
    return 4;
}

bool uDDOActorModel::isOkMrlCtrl() {
    return true;
}

bool uDDOActorModel::chkJointForEditDelete(u32 jntNo) {
    return true;
}

