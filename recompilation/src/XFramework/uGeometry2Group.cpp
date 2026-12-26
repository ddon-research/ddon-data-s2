// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include "uGeometry2Group.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDtiSelecter.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "rGeometry2.h"
#include "rGeometry2Group.h"
#include "sMain.h"
#include "uGeometry2.h"
#include "uGeometry2Base.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uGeometry2Group::usage() {
}

const MtDTI& uGeometry2Group::getDTI() const {
    return uGeometry2Group::DTI;
}

void* uGeometry2Group::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uGeometry2Group::DTI)->memAlloc(sz, align, uGeometry2Group::DTI.mID);
}

uGeometry2Group::uGeometry2Group() {
    mpRGeometryGroup = nullptr;
    mGeometryGroupArray.setAutoDelete(true);
    mGeometryGroupArray.setAutoCreate(&uGeometry2::DTI, true);
    mpDelayJobHandle = nullptr;
    mFlgMultiThread = true;
    mMultiThreadGroupNumMin = MULTI_THREAD_GROUP_NUM_MIN;
    mGeometryDTI.setSelectDti(&uGeometry2::DTI);
}

uGeometry2Group::~uGeometry2Group() {
    if (mpRGeometryGroup != nullptr) {
        mpRGeometryGroup->release();
        mpRGeometryGroup = nullptr;
    }
    if (mGeometryGroupArray.mLength != 0) {
        u32 v0_0 = mGeometryGroupArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGeometryGroupArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGeometryGroupArray.mpArray[i0_3];
                v1_0 = mGeometryGroupArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGeometryGroupArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGeometryGroupArray.mpArray));
    }
    mGeometryGroupArray.mpArray = nullptr;
    mGeometryGroupArray.mBufsiz = 0;
    mGeometryGroupArray.mLength = 0;
    JOBHANDLE* t0 = mpDelayJobHandle;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uGeometry2Group::DTI)->memFree(static_cast<void*>(t0));
        mpDelayJobHandle = nullptr;
    }
}

void uGeometry2Group::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "OwnerInfo", static_cast<MtObject*>(&mOwnerSystem), 6u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Resource", "resource", reinterpret_cast<MT_MFUNC>(&::uGeometry2Group::getResourceForUI), reinterpret_cast<MT_MFUNC>(&::uGeometry2Group::setResourceForUI), 2u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "描画ON", static_cast<MT_MFUNC>(&::uGeometry2Group::setGeometryGroupDispAllON), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "描画OFF", static_cast<MT_MFUNC>(&::uGeometry2Group::setGeometryGroupDispAllOFF), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "リロード", static_cast<MT_MFUNC>(&::uGeometry2Group::restoreGeometryFromResource), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "マルチスレッドON/OFF", &mFlgMultiThread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "最小グループ数", &mMultiThreadGroupNumMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "GeometryGroup", static_cast<MtObject*>(&mGeometryGroupArray), 6u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGeometryGroupArray", static_cast<MtObject*>(&mGeometryGroupArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerSystem", static_cast<MtObject*>(&mOwnerSystem), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Resource", "resource", reinterpret_cast<MT_MFUNC>(&::uGeometry2Group::getResourceForUI), reinterpret_cast<MT_MFUNC>(&::uGeometry2Group::setResourceForUI), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MT_CTSTR uGeometry2Group::getName() {
    return uGeometry2Group::DTI.mName;
}

void uGeometry2Group::setup() {
    this->cUnit::setup();
}

void uGeometry2Group::move() {
    if (!mOwnerSystem.isEnableOwner()) {
        kill();
        return;
    }
    u32 i;
    const u32 GroupNum = mGeometryGroupArray.length();
    if (mFlgMultiThread && GroupNum > mMultiThreadGroupNumMin) {
        for (i = 0; i < GroupNum; i++) {
            mpDelayJobHandle[i] = sMain::getInstance()->addDelayJob(this, static_cast<MT_MFUNC32>(&uGeometry2Group::updateGeometry), i);
        }
        for (i = 0; i < GroupNum; i++) {
            sMain::getInstance()->blockJob(mpDelayJobHandle[i]);
        }
    } else {
        for (i = 0; i < GroupNum; i++) {
            updateGeometry(i);
        }
    }
}

void uGeometry2Group::sync() {
    const u32 GroupNum = mGeometryGroupArray.length();
    for (u32 i = 0; i < GroupNum; i++) {
        if (i < mGeometryGroupArray.length()) {
            uGeometry2* pNowGeometry = static_cast<uGeometry2*>(mGeometryGroupArray[i]);
            if (pNowGeometry) {
                pNowGeometry->sync();
            }
        }
    }
}

void uGeometry2Group::moveAfter() {
    const u32 GroupNum = getGeometryGroupNum();
    for (u32 i = 0; i < GroupNum; i++) {
        uGeometry2* pNowGeometry = getGeometryGroup(i);
        if (pNowGeometry != nullptr) {
            pNowGeometry->moveAfter();
        }
    }
}

void uGeometry2Group::draw(cDraw* pdraw) {
    const u32 GroupNum = getGeometryGroupNum();
    for (u32 i = 0; i < GroupNum; i++) {
        uGeometry2* pNowGeometry = getGeometryGroup(i);
        if (pNowGeometry != nullptr) {
            pNowGeometry->draw(pdraw);
        }
    }
}

void uGeometry2Group::registOwner(uModel* pOwner) {
    // Approximate from the ELF
    mOwnerSystem.registOwner(static_cast<MtObject*>(pOwner));
    if (mGeometryGroupArray.mLength != 0) {
        u32 v0_0 = mGeometryGroupArray.mLength;
        u32 i = 0;
        for (u32 v0_10 = mGeometryGroupArray.mLength - 1u;;) {
            if (i < v0_0) {
                if (mGeometryGroupArray.mpArray[i] != nullptr) {
                    static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[i])->registOwner(pOwner);
                }
            }
            if (i == v0_10) {
                break;
            } else {
                v0_0 = mGeometryGroupArray.mLength;
                i = i + 1u;
            }
        }
    }
}

bool uGeometry2Group::loadResource(rGeometry2Group* pRGeometryGroup) {
    if (mpRGeometryGroup != nullptr) {
        mpRGeometryGroup->release();
        mpRGeometryGroup = nullptr;
    }
    mpRGeometryGroup = pRGeometryGroup;
    evLoadResource();
    if (mpRGeometryGroup != nullptr) {
        JOBHANDLE* t0 = mpDelayJobHandle;
        if (t0 != nullptr) {
            MtMemoryAllocator::getAllocator(uGeometry2Group::DTI)->memFree(static_cast<void*>(t0));
            mpDelayJobHandle = nullptr;
        }
        u32 t1 = mGeometryGroupArray.mLength;
        mpDelayJobHandle = static_cast<JOBHANDLE*>(MtMemoryAllocator::getAllocator(uGeometry2Group::DTI)->memAlloc(static_cast<size_t>(t1) * 8, 16u));
        mpRGeometryGroup->addRef();
    } else {
        if (mGeometryGroupArray.mLength != 0) {
            u32 v0_0 = mGeometryGroupArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mGeometryGroupArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mGeometryGroupArray.mpArray[i0_3];
                    v1_0 = mGeometryGroupArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mGeometryGroupArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGeometryGroupArray.mpArray));
        }
        mGeometryGroupArray.mpArray = nullptr;
        mGeometryGroupArray.mBufsiz = 0;
        mGeometryGroupArray.mLength = 0;
    }
    return true;
}

void uGeometry2Group::restoreGeometryFromResource() {
    if (mpRGeometryGroup != nullptr) {
        u32 i;
        const u32 GroupNum = getGeometryGroupNum();
        const u32 RGroupNum = mpRGeometryGroup->getGeometryResourceNum();
        if (RGroupNum == 0) {
            mGeometryGroupArray.resize(0);
            return;
        }
        if (RGroupNum != GroupNum) {
            mGeometryGroupArray.resize(RGroupNum);
            if (RGroupNum > GroupNum) {
                const u32 LoopNum = RGroupNum - GroupNum;
                for (i = 0; i < LoopNum; i++) {
                    uGeometry2* pNowGeometry = getGeometryGroup(GroupNum + i);
                    if (pNowGeometry != nullptr) {
                        pNowGeometry->setParentGeometryGroup(this);
                        pNowGeometry->registOwner(getRegistOwner());
                    }
                }
            }
        }
        for (i = 0; i < RGroupNum; i++) {
            uGeometry2* pNowGeometry = getGeometryGroup(i);
            rGeometry2* pRNowGeometry = mpRGeometryGroup->getGeometryResource(i);
            if (pNowGeometry != nullptr && pRNowGeometry != nullptr) {
                pNowGeometry->loadResource(pRNowGeometry);
            }
        }
    }
}

uGeometry2* uGeometry2Group::getGeometryGroup(u32 GroupIndex) {
    if (GroupIndex < mGeometryGroupArray.mLength) {
        return static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[GroupIndex]);
    } else {
        return nullptr;
    }
}

u32 uGeometry2Group::getGeometryGroupNum() const {
    return mGeometryGroupArray.mLength;
}

void uGeometry2Group::setGeometryGroupDispAllON() {
    // Approximate from the ELF
    if (mGeometryGroupArray.mLength != 0) {
        u32 v0_0 = mGeometryGroupArray.mLength;
        unsigned int i0_3 = 0;
        for (u32 v0_8 = mGeometryGroupArray.mLength - 1u;;) {
            if (i0_3 < v0_0) {
                if (mGeometryGroupArray.mpArray[i0_3] != nullptr) {
                    static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[i0_3])->setGeometryDraw(true);
                }
            }
            if (i0_3 == v0_8) {
                break;
            } else {
                v0_0 = mGeometryGroupArray.mLength;
                i0_3 = i0_3 + 1u;
            }
        }
    }
}

void uGeometry2Group::setGeometryGroupDispAllOFF() {
    // Approximate from the ELF
    if (mGeometryGroupArray.mLength != 0) {
        u32 v0_0 = mGeometryGroupArray.mLength;
        unsigned int i0_3 = 0;
        for (u32 v0_8 = mGeometryGroupArray.mLength - 1u;;) {
            if (i0_3 < v0_0) {
                if (mGeometryGroupArray.mpArray[i0_3] != nullptr) {
                    static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[i0_3])->setGeometryDraw(false);
                }
            }
            if (i0_3 == v0_8) {
                break;
            } else {
                v0_0 = mGeometryGroupArray.mLength;
                i0_3 = i0_3 + 1u;
            }
        }
    }
}

void uGeometry2Group::evLoadResource() {
    restoreGeometryFromResource();
}

void uGeometry2Group::updateGeometry(u32 GeometryIndex) {
    if (GeometryIndex < mGeometryGroupArray.mLength) {
        uGeometry2* pNowGeometry = static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[GeometryIndex]);
        if (pNowGeometry != nullptr) {
            pNowGeometry->move();
        }
    }
}

void uGeometry2Group::setResourceForUI(cResource* pRGeometryGroup) {
    loadResource(static_cast<rGeometry2Group*>(pRGeometryGroup));
}

cResource* uGeometry2Group::getResourceForUI() {
    return mpRGeometryGroup;
}

inline uGeometry2Group::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2Group::MyDTI uGeometry2Group::DTI("uGeometry2Group", &::uGeometry2Base::DTI, 192ul, 0u, 0u);

MtObject* uGeometry2Group::MyDTI::newInstance() const {
    return new (16u) uGeometry2Group;
}

inline uModel* uGeometry2Group::getRegistOwner() const {
    return static_cast<uModel*>(mOwnerSystem.getRegistOwner());
}

