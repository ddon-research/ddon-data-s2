// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGeometry2GroupCollider.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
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

__attribute__((weak)) void uGeometry2GroupCollider::usage() {
}

const MtDTI& uGeometry2GroupCollider::getDTI() const {
    return uGeometry2GroupCollider::DTI;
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

MT_CTSTR uGeometry2GroupCollider::getName() {
    return uGeometry2GroupCollider::DTI.mName;
}

void uGeometry2GroupCollider::setup() {
    this->cUnit::setup();
}

__attribute__((weak)) void uGeometry2GroupCollider::move() {
    DDON_STUB("uGeometry2GroupCollider::move")
    /* stub */
}

__attribute__((weak)) void uGeometry2GroupCollider::sync() {
}

__attribute__((weak)) void uGeometry2GroupCollider::moveAfter() {
}

__attribute__((weak)) void uGeometry2GroupCollider::draw(cDraw* pdraw) {
    DDON_STUB("uGeometry2GroupCollider::draw")
    /* stub */
}

void uGeometry2GroupCollider::registGeometryGroupUnit(uGeometry2Group* pGeometryGroup) {
    // Approximate from the ELF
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

uGeometry2Group* uGeometry2GroupCollider::getRegistGeometryGroupUnit() const {
    return mpGeometryGroupUnit;
}

__attribute__((weak)) void uGeometry2GroupCollider::restoreNodeFromGeometry() {
    // Approximate from the ELF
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

inline uGeometry2GroupCollider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2GroupCollider::MyDTI uGeometry2GroupCollider::DTI("uGeometry2GroupCollider", &::uGeometry2Base::DTI, 336ul, 0u, 0u);

MtObject* uGeometry2GroupCollider::MyDTI::newInstance() const {
    return new (16u) uGeometry2GroupCollider;
}

