// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <string.h>
#include "uGeometry2GroupCollider.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "nCollision.h"
#include "sCollision.h"
#include "uGeometry2Base.h"
#include "uGeometry2Collider.h"
#include "uGeometry2Group.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGeometry2GroupCollider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2GroupCollider::MyDTI uGeometry2GroupCollider::DTI("uGeometry2GroupCollider", &::uGeometry2Base::DTI, 336ul, 0u, 0u);

MtObject* uGeometry2GroupCollider::MyDTI::newInstance() const {
    return new (16u) uGeometry2GroupCollider;
}

void uGeometry2GroupCollider::usage() {
}

uGeometry2GroupCollider::uGeometry2GroupCollider() {
    mpGeometryGroupUnit = nullptr;
    mpCallbackMove = nullptr;
    mpCallbackSetup = nullptr;
    mNodeArray.setAutoDelete(true);
    mNodeArray.setAutoCreate(&uGeometry2Collider::DTI, true);
    mFlgRegistCollider = true;
    mPushContactResult.initialize(MtVector3::Zero, MtVector3::Zero, 0.0f, FLT_MAX, false);
    mPushContactResultBefore.initialize(MtVector3::Zero, MtVector3::Zero, 0.0f, FLT_MAX, false);
    mPushContactResultBeforeSaveFrmNum = 0;
    mPushPercent = 1.0f;
}

uGeometry2GroupCollider::~uGeometry2GroupCollider() {
}

void uGeometry2GroupCollider::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerSystem", static_cast<MtObject*>(&mOwnerSystem), 4u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpGeometryGroupUnit", reinterpret_cast<MT_MFUNC>(&::uGeometry2GroupCollider::getRegistGeometryGroupUnit), reinterpret_cast<MT_MFUNC>(&::uGeometry2GroupCollider::registGeometryGroupUnit), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFlgRegistCollider", &mFlgRegistCollider, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNodeArray", static_cast<MtObject*>(&mNodeArray), 2u, 0u);
}

uGeometry2Group* uGeometry2GroupCollider::getRegistGeometryGroupUnit() const {
    return mpGeometryGroupUnit;
}

void uGeometry2GroupCollider::registGeometryGroupUnit(uGeometry2Group* pGeometryGroup) {
    if (pGeometryGroup != mpGeometryGroupUnit) {
        mpGeometryGroupUnit = pGeometryGroup;
        restoreNodeFromGeometry();
        MtObject* v0_11 = mOwnerSystem.getRegistOwner();
        u32 v0_10 = mNodeArray.mLength;
        if (v0_10 != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (mNodeArray.mpArray[i0_3] != nullptr) {
                    static_cast<uGeometry2Collider*>(mNodeArray.mpArray[i0_3])->registOwner(static_cast<uModel*>(v0_11));
                }
                if (v0_10 != (i0_3 + 1u)) {
                    i0_3 = i0_3 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

MT_CTSTR uGeometry2GroupCollider::getName() {
    return uGeometry2GroupCollider::DTI.mName;
}

void uGeometry2GroupCollider::setup() {
    this->cUnit::setup();
}

void uGeometry2GroupCollider::move() {
    if (!mOwnerSystem.isEnableOwner()) {
        mOwnerSystem.unregistOwner();
        kill();
        return;
    } else {
        if (mpGeometryGroupUnit != nullptr) {
            if (mFlgRegistCollider) {
                u32 v0_10 = mpGeometryGroupUnit->getGeometryGroupNum();
                if (v0_10 != 0) {
                    for (u32 i = 0;;) {
                        uGeometry2Collider* pNowCollierNode = static_cast<uGeometry2Collider*>(mNodeArray.mpArray[i]);
                        pNowCollierNode->move();
                        if (v0_10 != (i + 1u)) {
                            i = i + 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (mPushContactResultBeforeSaveFrmNum != 0) {
                    mPushContactResultBeforeSaveFrmNum = mPushContactResultBeforeSaveFrmNum - 1u;
                } else {
                    mPushContactResultBefore.pos.x = MtVector3::Zero.x;
                    mPushContactResultBefore.pos.y = MtVector3::Zero.y;
                    mPushContactResultBefore.pos.z = MtVector3::Zero.z;
                    mPushContactResultBefore.pos.pad_ = 0.0f;
                    mPushContactResultBefore.normal.x = MtVector3::Zero.x;
                    mPushContactResultBefore.normal.y = MtVector3::Zero.y;
                    mPushContactResultBefore.normal.z = MtVector3::Zero.z;
                    mPushContactResultBefore.normal.pad_ = 0.0f;
                    mPushContactResultBefore.distance = 0.0f;
                    mPushContactResultBefore.toi = 3.4028235e38f;
                    mPushContactResultBefore.bFind = false;
                    mPushPercent = 1.0f;
                    mPushVector.x = MtVector3::Zero.x;
                    mPushVector.y = MtVector3::Zero.y;
                    mPushVector.z = MtVector3::Zero.z;
                    mPushVector.pad_ = 0.0f;
                    mPushContactResultBeforeSaveFrmNum = 1;
                }
            }
        }
    }
}

void uGeometry2GroupCollider::sync() {
}

void uGeometry2GroupCollider::moveAfter() {
}

void uGeometry2GroupCollider::draw(cDraw* pdraw) {
    u32 v0_10 = mpGeometryGroupUnit->getGeometryGroupNum();
    if (v0_10 != 0) {
        for (u32 i = 0;;) {
            uGeometry2Collider* pNowCollierNode = static_cast<uGeometry2Collider*>(mNodeArray.mpArray[i]);
            pNowCollierNode->draw(pdraw);
            if (v0_10 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void uGeometry2GroupCollider::restoreNodeFromGeometry() {
    if (mpGeometryGroupUnit != nullptr) {
        u32 t0 = mpGeometryGroupUnit->getGeometryGroupNum();
        if (mNodeArray.mLength != t0) {
            mNodeArray.resize(t0);
        }
        if (t0 != 0) {
            for (u32 i = 0;;) {
                uGeometry2* t1 = mpGeometryGroupUnit->getGeometryGroup(i);
                if (t1 != nullptr) {
                    if (mNodeArray.mpArray[i] != nullptr) {
                        static_cast<uGeometry2Collider*>(mNodeArray.mpArray[i])->registAttachGeometry(t1);
                    }
                }
                if (t0 != (i + 1u)) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mNodeArray.mAutoDelete) {
            u32 v6_0;
            if (mNodeArray.mLength != 0) {
                u32 v3_0 = mNodeArray.mLength;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mNodeArray.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mNodeArray.mpArray[i3_3];
                        v4_0 = mNodeArray.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
                v6_0 = v4_0;
            } else {
                v6_0 = 0;
            }
            memset(static_cast<void*>(mNodeArray.mpArray), 0, static_cast<size_t>(v6_0) * 8);
        }
        mNodeArray.mLength = 0;
    }
}

const MtDTI& uGeometry2GroupCollider::getDTI() const {
    return uGeometry2GroupCollider::DTI;
}

