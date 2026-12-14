// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uScheduler.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cResource.h"
#include "cUnit.h"
#include "rScheduler.h"
#include "sMain.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void uScheduler::usage() {
}

const MtDTI& uScheduler::getDTI() const {
    return uScheduler::DTI;
}

void* uScheduler::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uScheduler::DTI)->memAlloc(sz, align, uScheduler::DTI.mID);
}

uScheduler::uScheduler() {
    mpScheduler = nullptr;
    mPause = true;
    mLoop = true;
    mFrame = 0.0f;
    mSpeed = 1.0f;
    mPrevFrame = -1.0f;
    mTrackNum = 0;
    mFloorFrame = false;
    mUnitTrackNum = 0;
    mpUnitTrack = nullptr;
    mTrackWork = nullptr;
    mMarkerAdjust = true;
    mAutoDelete = true;
    mPauseToFullStop = false;
    mPauseToFullStopMoved = false;
}

uScheduler::~uScheduler() {
    deleteTrackWork(false);
    if (mpScheduler == nullptr) {
        return;
    }
    mpScheduler->release();
    mpScheduler = nullptr;
}

__attribute__((weak)) void uScheduler::move() {
    DDON_STUB("uScheduler::move")
    /* stub */
}

void uScheduler::kill() {
    // Approximate from the ELF
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    if (((t0 >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = (t0 & 0xFFFFFFF8u) | 3u;
        if (((((t0 & 0xFFFFFFF8u) | 3u) >> 8) & 32u) == 0) {
            deleteTrackWork(false);
        }
    } else {
        deleteTrackWork(false);
    }
}

void uScheduler::setData(rScheduler* pr) {
    if (pr != mpScheduler) {
        if (mpScheduler != nullptr) {
            mpScheduler->release();
            mpScheduler = nullptr;
        }
        mpScheduler = pr;
        if (pr != nullptr) {
            pr->addRef();
        }
    }
    mFrame = 0.0f;
    mPrevFrame = -1.0f;
    mapping();
}

static auto ddon_emit_0x01b63ba0 __attribute__((used)) = &uScheduler::getData;

void uScheduler::setPause(bool pause) {
    if (mPause == pause) {
        return;
    }
    mPause = pause;
    mPrevFrame = mFrame + -1.0f;
}

MtUI* uScheduler::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uScheduler::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpScheduler", "resource", reinterpret_cast<MT_MFUNC>(&::uScheduler::getData), reinterpret_cast<MT_MFUNC>(&::uScheduler::setData), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Frame", reinterpret_cast<MT_MFUNC>(&::uScheduler::getFrame), reinterpret_cast<MT_MFUNC>(&::uScheduler::setFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "FrameF", reinterpret_cast<MT_MFUNC>(&::uScheduler::getFrameF), reinterpret_cast<MT_MFUNC>(&::uScheduler::setFrameF), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPause", &mPause, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLoop", &mLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFloorFrame", &mFloorFrame, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "isPauseToFullStop", reinterpret_cast<MT_MFUNC>(&::uScheduler::isPauseToFullStop), reinterpret_cast<MT_MFUNC>(&::uScheduler::setPauseToFullStop), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "isPauseToFullStopMoved", reinterpret_cast<MT_MFUNC>(&::uScheduler::isPauseToFullStopMoved), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMarkerNo", reinterpret_cast<MT_MFUNC>(&::uScheduler::getMarker), reinterpret_cast<MT_MFUNC>(&::uScheduler::setMarker), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mMarkerFrame", reinterpret_cast<MT_MFUNC>(&::uScheduler::getMarkerFrame), reinterpret_cast<MT_MFUNC>(&::uScheduler::setMarkerFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMarkerAdjust", &mMarkerAdjust, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpUnitList", reinterpret_cast<MT_MFUNC>(&::uScheduler::getUnit), reinterpret_cast<MT_MFUNC>(&::uScheduler::setUnit), 177u, reinterpret_cast<MT_MFUNC>(&::uScheduler::getUnitNum), reinterpret_cast<MT_MFUNC>(&::uScheduler::setUnitNum));
}

static auto ddon_emit_0x01b63bc0 __attribute__((used)) = &uScheduler::setFrame;

static auto ddon_emit_0x01b63bb0 __attribute__((used)) = &uScheduler::getFrame;

static auto ddon_emit_0x01b63be0 __attribute__((used)) = &uScheduler::getFrameF;

static auto ddon_emit_0x01b63bf0 __attribute__((used)) = &uScheduler::setFrameF;

__attribute__((weak)) f32 uScheduler::getMarkerFrame() const {
    DDON_STUB("uScheduler::getMarkerFrame")
    return {};
}

__attribute__((weak)) void uScheduler::setMarkerFrame(f32 frame) {
    DDON_STUB("uScheduler::setMarkerFrame")
    /* stub */
}

u32 uScheduler::getMarker() const {
    // Approximate from the ELF
    rScheduler* t0 = mpScheduler;
    unsigned int v2_3;
    if (t0 == nullptr) {
        v2_3 = 0;
    } else {
        rScheduler::TRACK* ptrack = t0->getBaseTrack();
        if (ptrack == nullptr) {
            v2_3 = 0;
        } else {
            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(ptrack) + 0)) >> 16) == 0) {
                v2_3 = 0xFFFFFFFF;
            } else {
                rScheduler::KEY* p0_0 = ptrack->key_frame;
                unsigned int v0_1 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(ptrack) + 0)) >> 16;
                unsigned int i0_2 = 0;
                for (long v0_4 = static_cast<long>(mFrame);;) {
                    if (static_cast<unsigned int>(v0_4) < p0_0->frame) {
                        return (i0_2 == 0) ? i0_2 : (i0_2 - 1u);
                    } else {
                        if ((i0_2 + 1u) < v0_1) {
                            p0_0 += 1;
                            i0_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                v2_3 = v0_1 - 1u;
            }
        }
    }
    return v2_3;
}

__attribute__((weak)) void uScheduler::setMarker(u32 marker) {
    DDON_STUB("uScheduler::setMarker")
    /* stub */
}

__attribute__((weak)) void uScheduler::mapping() {
    DDON_STUB("uScheduler::mapping")
    /* stub */
}

u32 uScheduler::getFrameMax() const {
    if (mpScheduler != nullptr) {
        return mpScheduler->getFrameMax();
    } else {
        return 0;
    }
}

s32 uScheduler::getUnitIndex(const MtDTI& dti, MT_CTSTR track_name) const {
    // Approximate from the ELF
    u32 v0_9 = mUnitTrackNum;
    unsigned int v4_0;
    if (v0_9 == 0) {
        v4_0 = 0xFFFFFFFF;
    } else {
        TRACK_WORK* * v0_8 = mpUnitTrack;
        MT_CTSTR v0_10 = dti.mName;
        unsigned int i0_3 = 0;
        const MtDTI* v1_1;
        for (;;) {
            rScheduler::TRACK* ptrack = v0_8[i0_3]->ptrack;
            v1_1 = ptrack->pdti;
            for (;;) {
                if (v1_1 == nullptr) {
                    break;
                } else {
                    if (v0_10 == v1_1->mName) {
                        if (strcmp(ptrack->prop_name, track_name) != 0) {
                            break;
                        } else {
                            v4_0 = i0_3;
                            return static_cast<s32>(v4_0);
                        }
                    } else {
                        v1_1 = v1_1->mpParent;
                    }
                }
            }
            if ((i0_3 + 1u) < v0_9) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v4_0 = 0xFFFFFFFF;
    }
    return static_cast<s32>(v4_0);
}

cUnit* uScheduler::getUnit(u32 index) const {
    if (index < mUnitTrackNum) {
        return static_cast<cUnit*>(mpUnitTrack[index]->pobj);
    } else {
        return nullptr;
    }
}

void uScheduler::setUnit(cUnit* punit, u32 index) {
    if (index < mUnitTrackNum) {
        mpUnitTrack[index]->pobj = static_cast<MtObject*>(punit);
    }
}

u32 uScheduler::getUnitNum() const {
    return mUnitTrackNum;
}

__attribute__((weak)) void uScheduler::updateTrack(bool apply) {
    DDON_STUB("uScheduler::updateTrack")
    /* stub */
}

static auto ddon_emit_0x01b63b80 __attribute__((used)) = &uScheduler::isPauseToFullStop;

void uScheduler::setPauseToFullStop(bool v) {
    if (mPauseToFullStop == v) {
        return;
    }
    mPauseToFullStop = v;
    mPauseToFullStopMoved = false;
}

static auto ddon_emit_0x01b63b90 __attribute__((used)) = &uScheduler::isPauseToFullStopMoved;

__attribute__((weak)) void uScheduler::applyTrack(uScheduler::TRACK_WORK* pwk, u32 iframe, f32 frame, f32 prev_frame) {
    DDON_STUB("uScheduler::applyTrack")
    /* stub */
}

__attribute__((weak)) void uScheduler::setUnitNum(u32) {
}

__attribute__((weak)) void uScheduler::deleteTrackWork(bool force) {
    DDON_STUB("uScheduler::deleteTrackWork")
    /* stub */
}

inline uScheduler::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScheduler::MyDTI uScheduler::DTI("uScheduler", &::cUnit::DTI, 128ul, 0u, 0u);

MtObject* uScheduler::MyDTI::newInstance() const {
    return new (16u) uScheduler;
}

