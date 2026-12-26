// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uScrollCollisionGeometryModel.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "nCollisionScrGeometry.h"
#include "rCollision.h"
#include "rGeometry2.h"
#include "sUnit.h"
#include "uGeometry2.h"
#include "uModel.h"
#include "uScrollCollision.h"
#include "uScrollCollisionGeometry.h"
#include "uScrollCollisionGeometryGroupModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uScrollCollisionGeometryModel::usage() {
}

const MtDTI& uScrollCollisionGeometryModel::getDTI() const {
    return uScrollCollisionGeometryModel::DTI;
}

uScrollCollisionGeometryModel::~uScrollCollisionGeometryModel() {
    if (mpScrGeometryUnit_Outside != nullptr) {
        mpScrGeometryUnit_Outside->unregistOwner();
        mpScrGeometryUnit_Outside = nullptr;
    }
    if (mFlgGroupMode) {
        return;
    }
    if (mpRGeometry != nullptr) {
        mpRGeometry->release();
        mpRGeometry = nullptr;
    }
    if (mpGeometryUnit_Inside == nullptr) {
        return;
    }
    delete mpGeometryUnit_Inside;
    mpGeometryUnit_Inside = nullptr;
}

void uScrollCollisionGeometryModel::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "アクティブ", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::isActiveScrGeometryUnit), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::setActiveScrGeometryUnit), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "描画", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::isDrawScrGeometryUnit), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::setDrawScrGeometryUnit), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "グループモード", &mFlgGroupMode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "親ユニット", reinterpret_cast<MtObject* *>(&mpParentGeometryGroup), 17u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "オーナー登録", &mFlgOwnerRegist, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ジオメトリリソース(.geo2)", "resource", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::getRegistResource), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::registResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "オーナーモデル(uModel)", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::getOwner), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::registOwner), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ジオメトリユニット", reinterpret_cast<MtObject* *>(&mpGeometryUnit_Inside), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "基本SCRユニット", reinterpret_cast<MtObject* *>(&mpScrGeometryUnit_Outside), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "形状数", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::getScrGeometryNum), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryModel::setDummyU32), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MT_CTSTR uScrollCollisionGeometryModel::getName() {
    return getDTI().mName;
}

void uScrollCollisionGeometryModel::setup() {
    this->cUnit::setup();
}

void uScrollCollisionGeometryModel::move() {
    // Approximate from the ELF
    if (mpGeometryUnit_Inside != nullptr) {
        mpGeometryUnit_Inside->move();
        if (mpOwnerModel != nullptr) {
            if (!(!mFlgGroupMode && ((mpOwnerModel->mBeFlag & 7u) == 3))) {
                if ((mpOwnerModel->mBeFlag & 7u) == 4) {
                    kill();
                    return;
                } else {
                    bool t0 = mpGeometryUnit_Inside->isGeometryActive();
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScrGeometryUnit_Outside) + 16) = !t0 ? ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScrGeometryUnit_Outside) + 16)) & 0xFFFFFBFFu) : ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScrGeometryUnit_Outside) + 16)) | 1024u);
                    if (t0) {
                        const u32 GeometryNum = mpGeometryUnit_Inside->getGeometryNum();
                        if (GeometryNum != 0) {
                            for (unsigned int i0_3 = 0;;) {
                                MtGeomConvex* t1 = mpGeometryUnit_Inside->getAttachGeometry(i0_3);
                                mpScrGeometryUnit_Outside->getGeometryInfo(i0_3).copyGeomConvex(*t1);
                                if (GeometryNum != (i0_3 + 1u)) {
                                    i0_3 += 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                kill();
                return;
            }
        } else {
            if (!mFlgGroupMode) {
                if (mFlgOwnerRegist) {
                    kill();
                    return;
                }
            }
        }
    }
}

void uScrollCollisionGeometryModel::sync() {
    if (mpGeometryUnit_Inside == nullptr) {
        return;
    }
    mpGeometryUnit_Inside->sync();
}

void uScrollCollisionGeometryModel::moveAfter() {
}

bool uScrollCollisionGeometryModel::registResource(rGeometry2* pRGeometry2) {
    if (!mFlgGroupMode) {
        if (mpRGeometry != nullptr) {
            mpRGeometry->release();
            mpRGeometry = nullptr;
        }
    } else {
        mpRGeometry = nullptr;
    }
    mpRGeometry = pRGeometry2;
    if (pRGeometry2 != nullptr) {
        pRGeometry2->addRef();
    }
    registMemberToUnit();
    return true;
}

rGeometry2* uScrollCollisionGeometryModel::getRegistResource() {
    return mpRGeometry;
}

void uScrollCollisionGeometryModel::registOwner(uModel* pOwner) {
    if (pOwner == nullptr) {
        return;
    }
    const s32 NewOwnerMoveLine = pOwner->getMoveLine();
    const s32 MyMoveLine = getMoveLine();
    if (sUnit::getInstance()->getMoveLineOrder(MyMoveLine) > sUnit::getInstance()->getMoveLineOrder(NewOwnerMoveLine)) {
        mFlgOwnerRegist = true;
        mpOwnerModel = pOwner;
        registMemberToUnit();
    }
}

uModel* uScrollCollisionGeometryModel::getOwner() {
    return mpOwnerModel;
}

bool uScrollCollisionGeometryModel::isActiveScrGeometryUnit() const {
    if (mpGeometryUnit_Inside != nullptr) {
        return mpGeometryUnit_Inside->isGeometryActive();
    } else {
        return false;
    }
}

void uScrollCollisionGeometryModel::setActiveScrGeometryUnit(bool FlgSetActive) {
    if (mpGeometryUnit_Inside == nullptr) {
        return;
    }
    mpGeometryUnit_Inside->setGeometryActive(FlgSetActive);
}

bool uScrollCollisionGeometryModel::isDrawScrGeometryUnit() const {
    if (mpScrGeometryUnit_Outside == nullptr) {
        return false;
    }
    return mpScrGeometryUnit_Outside->isDraw();
}

void uScrollCollisionGeometryModel::setDrawScrGeometryUnit(bool FlgSetDraw) {
    if (mpScrGeometryUnit_Outside == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScrGeometryUnit_Outside) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScrGeometryUnit_Outside) + 16) = !FlgSetDraw ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u);
    if ((t0 & 18439u) != 18434) {
        return;
    }
    if (((!FlgSetDraw ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u)) & 18439u) == 18434) {
        return;
    }
    mpScrGeometryUnit_Outside->callbackChangeVisibleTrueToFalse();
}

u32 uScrollCollisionGeometryModel::getScrGeometryNum() const {
    if (mpScrGeometryUnit_Outside != nullptr) {
        return mpScrGeometryUnit_Outside->getGeometryInfoNum();
    } else {
        return 0;
    }
}

void uScrollCollisionGeometryModel::registMemberToUnit() {
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (!mFlgGroupMode) {
        if (mpRGeometry == nullptr) {
            if (mpGeometryUnit_Inside != nullptr) {
                delete mpGeometryUnit_Inside;
                mpGeometryUnit_Inside = nullptr;
            }
            return;
        }
        if (mpGeometryUnit_Inside == nullptr) {
            mpGeometryUnit_Inside = new (16u) uGeometry2();
            if (mpGeometryUnit_Inside == nullptr) {
                return;
            }
        }
        mpGeometryUnit_Inside->registOwner(mpOwnerModel);
        mpGeometryUnit_Inside->loadResource(mpRGeometry);
    }
    if (mpScrGeometryUnit_Outside == nullptr) {
        mpScrGeometryUnit_Outside = new (16u) uScrollCollisionGeometry();
        if (mpScrGeometryUnit_Outside == nullptr) {
            if (mpGeometryUnit_Inside != nullptr) {
                delete mpGeometryUnit_Inside;
                mpGeometryUnit_Inside = nullptr;
            }
            return;
        }
        if (mFlgGroupMode) {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(mpParentGeometryGroup->getMoveLine())), mpScrGeometryUnit_Outside, static_cast<u64>(0));
        } else {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpScrGeometryUnit_Outside, static_cast<u64>(0));
        }
        mpScrGeometryUnit_Outside->registOwner(this);
    }
    MtObject* pAddonObjectGroup = mpGeometryUnit_Inside->getAddonObject();
    if (pAddonObjectGroup != nullptr && pAddonObjectGroup->getDTI().getID() == nCollision::cScrGeometryGroupParam::DTI.getID()) {
        nCollision::cScrGeometryGroupParam* pAddonParamGroup = static_cast<nCollision::cScrGeometryGroupParam*>(pAddonObjectGroup);
        const nCollision::cScrCommonFilter& ScrDefaultFilter = pAddonParamGroup->getScrCommonFilter();
        setScrFilter(ScrDefaultFilter);
    }
    const u32 GeometryNum = mpGeometryUnit_Inside->getGeometryNum();
    mpScrGeometryUnit_Outside->setGeometryInfoNum(GeometryNum);
    for (u32 i = 0; i < GeometryNum; i++) {
        MtObject* pNowGeometryAddonObject = mpGeometryUnit_Inside->getGeometryAddonObject(i);
        if (pNowGeometryAddonObject != nullptr && pNowGeometryAddonObject->getDTI().getID() == nCollision::cScrGeometryParam::DTI.getID()) {
            nCollision::cScrGeometryParam* pAddonParamGeometry = static_cast<nCollision::cScrGeometryParam*>(pNowGeometryAddonObject);
            const rCollision::MaterialInfo& NowScrMaterial = pAddonParamGeometry->getScrMaterial();
            uScrollCollisionGeometry::cGeometryInfo& NowScrGeometry = mpScrGeometryUnit_Outside->getGeometryInfo(i);
            NowScrGeometry.setGeomConvexMaterial(NowScrMaterial);
        }
    }
    mpScrGeometryUnit_Outside->setEnableStopSetControl(false);
    mpScrGeometryUnit_Outside->setScrMoveMatrix(MtMatrix::Identity, false);
}

void uScrollCollisionGeometryModel::setDummyU32(u32) {
}

void uScrollCollisionGeometryModel::setGroupGeometry(uModel* pOwnerModel, uScrollCollisionGeometryGroupModel* pParentUnit, uGeometry2* pGroupGeometry) {
    mFlgGroupMode = true;
    mpParentGeometryGroup = pParentUnit;
    mpGeometryUnit_Inside = pGroupGeometry;
    registOwner(pOwnerModel);
}

inline uScrollCollisionGeometryModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionGeometryModel::MyDTI uScrollCollisionGeometryModel::DTI("uScrollCollisionGeometryModel", &::uScrollCollision::DTI, 136ul, 0u, 0u);

MtObject* uScrollCollisionGeometryModel::MyDTI::newInstance() const {
    return new (16u) uScrollCollisionGeometryModel;
}

inline void uScrollCollisionGeometryModel::setScrFilter(const nCollision::cScrCommonFilter& ScrFilter) {
    if (mpScrGeometryUnit_Outside != nullptr) {
        mpScrGeometryUnit_Outside->setScrFilter(ScrFilter);
    }
}

