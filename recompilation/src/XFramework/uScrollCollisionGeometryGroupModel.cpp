// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uScrollCollisionGeometryGroupModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "rGeometry2Group.h"
#include "sUnit.h"
#include "uGeometry2Group.h"
#include "uModel.h"
#include "uScrollCollision.h"
#include "uScrollCollisionGeometryModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uScrollCollisionGeometryGroupModel::usage() {
}

const MtDTI& uScrollCollisionGeometryGroupModel::getDTI() const {
    return uScrollCollisionGeometryGroupModel::DTI;
}

uScrollCollisionGeometryGroupModel::~uScrollCollisionGeometryGroupModel() {
    if (mpRGeometryGroup != nullptr) {
        mpRGeometryGroup->release();
        mpRGeometryGroup = nullptr;
    }
    if (mpGeometryGroupUnit_Inside != nullptr) {
        delete mpGeometryGroupUnit_Inside;
        mpGeometryGroupUnit_Inside = nullptr;
    }
    if (mGeometryUnitArray.mAutoDelete) {
        u32 v3_0;
        if (mGeometryUnitArray.mLength != 0) {
            u32 v0_0 = mGeometryUnitArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mGeometryUnitArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mGeometryUnitArray.mpArray[i0_3];
                    v1_0 = mGeometryUnitArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mGeometryUnitArray.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mGeometryUnitArray.mLength = 0;
}

void uScrollCollisionGeometryGroupModel::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "オーナー登録", &mFlgOwnerRegist, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ジオメトリグループリソース(.geo2g)", "resource", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryGroupModel::getRegistResource), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryGroupModel::registResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "オーナーモデル(uModel)", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryGroupModel::getOwner), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometryGroupModel::registOwner), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ジオメトリグループユニット", reinterpret_cast<MtObject* *>(&mpGeometryGroupUnit_Inside), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ジオメトリユニットリスト", static_cast<MtObject*>(&mGeometryUnitArray), 1u, 0u);
}

MT_CTSTR uScrollCollisionGeometryGroupModel::getName() {
    return getDTI().mName;
}

void uScrollCollisionGeometryGroupModel::setup() {
    this->cUnit::setup();
}

void uScrollCollisionGeometryGroupModel::move() {
    if (mpOwnerModel != nullptr) {
        if ((mpOwnerModel->mBeFlag - 3u) <= 1u) {
            kill();
            return;
        } else {
            if (mpGeometryGroupUnit_Inside != nullptr) {
                if (mpGeometryGroupUnit_Inside->getGeometryGroupNum() != 0) {
                    mpGeometryGroupUnit_Inside->move();
                    u32 v0_10 = mGeometryUnitArray.mLength;
                    if (v0_10 != 0) {
                        for (u32 i = 0;;) {
                            uScrollCollisionGeometryModel* pNowScrGeometry = static_cast<uScrollCollisionGeometryModel*>(mGeometryUnitArray.mpArray[i]);
                            pNowScrGeometry->move();
                            if (v0_10 != (i + 1u)) {
                                i = i + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mFlgOwnerRegist) {
            kill();
            return;
        }
    }
}

void uScrollCollisionGeometryGroupModel::sync() {
    if (mpGeometryGroupUnit_Inside != nullptr) {
        if (mpGeometryGroupUnit_Inside->getGeometryGroupNum() != 0) {
            mpGeometryGroupUnit_Inside->sync();
            u32 v0_10 = mGeometryUnitArray.mLength;
            if (v0_10 != 0) {
                for (u32 i = 0;;) {
                    uScrollCollisionGeometryModel* pNowScrGeometry = static_cast<uScrollCollisionGeometryModel*>(mGeometryUnitArray.mpArray[i]);
                    pNowScrGeometry->sync();
                    if (v0_10 != (i + 1u)) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uScrollCollisionGeometryGroupModel::moveAfter() {
    if (mpGeometryGroupUnit_Inside != nullptr) {
        if (mpGeometryGroupUnit_Inside->getGeometryGroupNum() != 0) {
            mpGeometryGroupUnit_Inside->moveAfter();
            u32 v0_10 = mGeometryUnitArray.mLength;
            if (v0_10 != 0) {
                for (u32 i = 0;;) {
                    uScrollCollisionGeometryModel* pNowScrGeometry = static_cast<uScrollCollisionGeometryModel*>(mGeometryUnitArray.mpArray[i]);
                    pNowScrGeometry->moveAfter();
                    if (v0_10 != (i + 1u)) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

bool uScrollCollisionGeometryGroupModel::registResource(rGeometry2Group* pRGeometry2) {
    if (mpRGeometryGroup != nullptr) {
        mpRGeometryGroup->release();
        mpRGeometryGroup = nullptr;
    }
    mpRGeometryGroup = pRGeometry2;
    if (pRGeometry2 != nullptr) {
        pRGeometry2->addRef();
    }
    registMemberToUnit();
    return true;
}

rGeometry2Group* uScrollCollisionGeometryGroupModel::getRegistResource() {
    return mpRGeometryGroup;
}

void uScrollCollisionGeometryGroupModel::registOwner(uModel* pOwner) {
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

uModel* uScrollCollisionGeometryGroupModel::getOwner() {
    return mpOwnerModel;
}

void uScrollCollisionGeometryGroupModel::registMemberToUnit() {
    // Approximate from the ELF
    u32 i;
    u32 t1;
    if (mpRGeometryGroup != nullptr) {
        if (mpGeometryGroupUnit_Inside == nullptr) {
            uGeometry2Group* t0 = new (16u) uGeometry2Group;
            if ((mpGeometryGroupUnit_Inside = t0) != nullptr) {
                if (mpOwnerModel != nullptr) {
                    t0->registOwner(mpOwnerModel);
                    mpGeometryGroupUnit_Inside->loadResource(mpRGeometryGroup);
                    t1 = mpRGeometryGroup->getGeometryResourceNum();
                    mGeometryUnitArray.resize(t1);
                    if (t1 != 0) {
                        i = 0;
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            if (mpOwnerModel != nullptr) {
                mpGeometryGroupUnit_Inside->registOwner(mpOwnerModel);
                mpGeometryGroupUnit_Inside->loadResource(mpRGeometryGroup);
                t1 = mpRGeometryGroup->getGeometryResourceNum();
                mGeometryUnitArray.resize(t1);
                if (t1 != 0) {
                    i = 0;
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    } else {
        if (mpGeometryGroupUnit_Inside != nullptr) {
            delete mpGeometryGroupUnit_Inside;
            mpGeometryGroupUnit_Inside = nullptr;
        }
        if (mGeometryUnitArray.mLength != 0) {
            u32 v2_0 = mGeometryUnitArray.mLength;
            unsigned int i2_3 = 0;
            u32 v3_0;
            for (;;) {
                if (mGeometryUnitArray.mpArray[i2_3] == nullptr) {
                    v3_0 = v2_0;
                } else {
                    delete mGeometryUnitArray.mpArray[i2_3];
                    v3_0 = mGeometryUnitArray.mLength;
                }
                if ((i2_3 + 1u) < v3_0) {
                    v2_0 = v3_0;
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mGeometryUnitArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGeometryUnitArray.mpArray));
        }
        mGeometryUnitArray.mpArray = nullptr;
        mGeometryUnitArray.mBufsiz = 0;
        mGeometryUnitArray.mLength = 0;
        return;
    }
    for (;;) {
        MtObject* t2 = mGeometryUnitArray.mpArray[i];
        uGeometry2* t3 = mpGeometryGroupUnit_Inside->getGeometryGroup(i);
        static_cast<uScrollCollisionGeometryModel*>(t2)->setGroupGeometry(mpOwnerModel, this, t3);
        if (t1 != (i + 1u)) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

inline uScrollCollisionGeometryGroupModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionGeometryGroupModel::MyDTI uScrollCollisionGeometryGroupModel::DTI("uScrollCollisionGeometryGroupModel", &::uScrollCollision::DTI, 160ul, 0u, 0u);

MtObject* uScrollCollisionGeometryGroupModel::MyDTI::newInstance() const {
    return new (16u) uScrollCollisionGeometryGroupModel;
}

inline void* uScrollCollisionGeometryGroupModel::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline uScrollCollisionGeometryGroupModel::uScrollCollisionGeometryGroupModel() {
    this->::cUnit::mDrawMode = 1;
    mpGeometryGroupUnit_Inside = nullptr;
    mpRGeometryGroup = nullptr;
    mGeometryUnitArray.setAutoCreate(&uScrollCollisionGeometryModel::DTI, true);
    mGeometryUnitArray.setAutoDelete(true);
    mFlgOwnerRegist = false;
    mpOwnerModel = nullptr;
}

