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

void uScheduler::usage() {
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

void uScheduler::move() {
    if (mpScheduler == nullptr) {
        return;
    }
    if (mPause && mPauseToFullStop && mPauseToFullStopMoved && mPrevFrame == mFrame) {
        return;
    }
    mFloorFrame = mpScheduler->isFloorFrame();
    if (mPrevFrame != mFrame) {
        updateTrack(true);
        mPrevFrame = mFrame;
    } else {
        updateTrack(false);
    }
    if (!mPause) {
        mFrame += mSpeed * mDeltaTime;
    }
    if (mSpeed < 0.0f && mFrame < 0.0f) {
        if (mLoop) {
            mFrame = static_cast<f32>(getFrameMax());
        } else {
            mFrame = 0.0f;
        }
    } else if (mFrame >= static_cast<f32>(getFrameMax())) {
        if (mLoop) {
            mFrame = 0.0f;
            mPrevFrame = -1.0f;
        } else {
            mFrame = static_cast<f32>(getFrameMax());
        }
    }
    if (mPause && mPauseToFullStop) {
        mPauseToFullStopMoved = true;
    }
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

f32 uScheduler::getMarkerFrame() const {
    if (mpScheduler == nullptr) {
        return 0.0f;
    }
    rScheduler::TRACK* ptrack = mpScheduler->getBaseTrack();
    if (ptrack == nullptr) {
        return mFrame;
    }
    u32 marker = getMarker();
    return mFrame - static_cast<f32>(ptrack->key_frame[marker].frame);
}

void uScheduler::setMarkerFrame(f32 frame) {
    if (mpScheduler == nullptr) {
        return;
    }
    rScheduler::TRACK* ptrack = mpScheduler->getBaseTrack();
    if (ptrack == nullptr) {
        return;
    }
    u32 marker = getMarker();
    f32 f = static_cast<f32>(ptrack->key_frame[marker].frame);
    f32 e = static_cast<f32>(marker + 1 >= ptrack->key_num ? mpScheduler->getFrameMax() : ptrack->key_frame[marker + 1].frame) - 1.0f;
    mFrame = f + frame;
    if (mFrame > e) {
        mFrame = e;
    }
    if (mFrame < f) {
        mFrame = f;
    }
}

u32 uScheduler::getMarker() const {
    if (mpScheduler == nullptr) {
        return 0;
    }
    rScheduler::TRACK* ptrack = mpScheduler->getBaseTrack();
    if (ptrack == nullptr) {
        return 0;
    }
    u32 frame = getFrame();
    for (u32 i = 0; i < ptrack->key_num; i++) {
        if (ptrack->key_frame[i].frame > frame) {
            return i == 0 ? 0 : i - 1;
        }
    }
    return ptrack->key_num - 1;
}

void uScheduler::setMarker(u32 marker) {
    if (mpScheduler == nullptr) {
        return;
    }
    rScheduler::TRACK* ptrack = mpScheduler->getBaseTrack();
    if (ptrack == nullptr) {
        return;
    }
    mFrame = static_cast<float>(ptrack->key_frame[(marker < ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(ptrack) + 0)) >> 16)) ? marker : (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(ptrack) + 0)) >> 16) - 1u)].frame);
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

void uScheduler::setUnitNum(u32) {
}

void uScheduler::deleteTrackWork(bool force) {
    if (mTrackWork != nullptr) {
        if (mAutoDelete || force) {
            for (u32 i = 0; i < mTrackNum; i++) {
                TRACK_WORK* pwk = &mTrackWork[i];
                if (pwk->ptrack != nullptr && pwk->type == rScheduler::TRACK::TYPE_UNIT) {
                    if (pwk->pobj != nullptr) {
                        static_cast<cUnit*>(pwk->pobj)->kill();
                    }
                }
            }
        }
        memFree(mTrackWork);
        mTrackWork = nullptr;
        mTrackNum = 0;
    }
    if (mpUnitTrack != nullptr) {
        memFree(mpUnitTrack);
        mpUnitTrack = nullptr;
    }
    mUnitTrackNum = 0;
}

inline uScheduler::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScheduler::MyDTI uScheduler::DTI("uScheduler", &::cUnit::DTI, 128ul, 0u, 0u);

MtObject* uScheduler::MyDTI::newInstance() const {
    return new (16u) uScheduler;
}

const MtDTI& uSchedulerEdit::getDTI() const {
    return uSchedulerEdit::DTI;
}

inline uSchedulerEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSchedulerEdit::MyDTI uSchedulerEdit::DTI("uSchedulerEdit", &::uScheduler::DTI, 128ul, 0u, 2u);

__attribute__((weak)) MtObject* uSchedulerEdit::MyDTI::newInstance() const {
    DDON_STUB("uSchedulerEdit::MyDTI::newInstance")
    return nullptr;
}

