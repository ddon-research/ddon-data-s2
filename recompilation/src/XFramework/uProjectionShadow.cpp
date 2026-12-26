// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uProjectionShadow.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "uLight.h"
#include "uProjectionTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uProjectionShadow::usage() {
}

const MtDTI& uProjectionShadow::getDTI() const {
    return uProjectionShadow::DTI;
}

uProjectionShadow::~uProjectionShadow() {
    if (mpBSMax[0] != nullptr) {
        mpBSMax[0]->release();
        mpBSMax[0] = nullptr;
    }
    if (mpBSMax[1] != nullptr) {
        mpBSMax[1]->release();
        mpBSMax[1] = nullptr;
    }
    if (mpBSMax[2] != nullptr) {
        mpBSMax[2]->release();
        mpBSMax[2] = nullptr;
    }
    if (mpBSMax[3] == nullptr) {
        return;
    }
    mpBSMax[3]->release();
    mpBSMax[3] = nullptr;
}

MtUI* uProjectionShadow::createUI(MtProperty& prop) {
    return this->uProjectionTexture::createUI(prop);
}

void uProjectionShadow::createProperty(MtPropertyList& s) {
    this->uProjectionTexture::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowGroup", &mShadowGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChannel", &mChannel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntensity", &mIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLight", reinterpret_cast<MtObject* *>(&mpLight), 2u, 0u);
}

void uProjectionShadow::move() {
    this->uProjectionTexture::move();
    if (mpLight != nullptr) {
        if ((mpLight->mBeFlag - 1u) <= 1u) {
            const MtDTI& t0 = mpLight->getDTI();
            MT_CTSTR v0_1 = uInfiniteLight::DTI.mName;
            const MtDTI* v0_0 = &t0;
            const MtDTI* v1_0;
            MT_CTSTR v1_1;
            for (;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        const MtDTI& t1 = mpLight->getDTI();
                        v1_1 = uSpotLight::DTI.mName;
                        v1_0 = &t1;
                        break;
                    }
                } else {
                    uInfiniteLight* pl = static_cast<uInfiniteLight*>(mpLight);
                    MtVector3 frame56;
                    frame56.x = -pl->mDir.x;
                    frame56.y = -pl->mDir.y;
                    frame56.z = -pl->mDir.z;
                    frame56.pad_ = 0.0f;
                    setCameraDir(frame56);
                    setProjectionMode(0u);
                    return;
                }
            }
            for (;;) {
                if (v1_1 == v1_0->mName) {
                    uLight* t2 = mpLight;
                    uSpotLight* pl = static_cast<uSpotLight*>(t2);
                    setCameraPos(pl->mWPos);
                    setCameraDir(pl->mWDir);
                    setFar(pl->mEnd);
                    setFov(pl->mCone);
                    setAspectRatio(1.0f);
                    setProjectionMode(1u);
                    return;
                } else {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        } else {
            mpLight = nullptr;
        }
    }
}

__attribute__((weak)) void uProjectionShadow::setDrawPass(cDraw* pdraw) {
    DDON_STUB("uProjectionShadow::setDrawPass")
    /* stub */
}

void uProjectionShadow::setBlendState(cDraw* pdraw) {
    // Approximate from the ELF
    if (mpBSMax[mShadowGroup] == pdraw->mContext.dstate.pbstate) {
        if (MtColor::White.rgba != pdraw->mContext.dstate.blendfactor.rgba) {
            pdraw->mContext.dstate.pbstate = mpBSMax[mShadowGroup];
            pdraw->mContext.dstate.blendfactor.rgba = MtColor::White.rgba;
            pdraw->mContext.dstate.modified = 1;
        }
    } else {
        pdraw->mContext.dstate.pbstate = mpBSMax[mShadowGroup];
        pdraw->mContext.dstate.blendfactor.rgba = MtColor::White.rgba;
        pdraw->mContext.dstate.modified = 1;
    }
}

void uProjectionShadow::setProjectionColorSelector(cDraw* pdraw) {
    switch (mChannel) {
        case 0:
        {
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38048)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840))) {
                if ((pdraw->mES & 128u) != 0) {
                    u32 t0 = pdraw->mStateCuePt;
                    pdraw->mStateCue[t0].index = 2377;
                    pdraw->mStateCue[t0].layout = 0;
                    unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840);
                    pdraw->mStateCue[t0].state = pdraw->mContext.states[2377];
                    pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38048);
                    pdraw->mContext.states[2377].crc = 0x67D1D94A;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                } else {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38048);
                    pdraw->mContext.states[2377].crc = 0x67D1D94A;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                }
            }
            break;
        }
        case 1:
        {
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38064)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840))) {
                if ((pdraw->mES & 128u) != 0) {
                    u32 t2 = pdraw->mStateCuePt;
                    pdraw->mStateCue[t2].index = 2377;
                    pdraw->mStateCue[t2].layout = 0;
                    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840);
                    pdraw->mStateCue[t2].state = pdraw->mContext.states[2377];
                    pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38064);
                    pdraw->mContext.states[2377].crc = 0xB99F694B;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                } else {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38064);
                    pdraw->mContext.states[2377].crc = 0xB99F694B;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                }
            }
            break;
        }
        case 2:
        {
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38080)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840))) {
                if ((pdraw->mES & 128u) != 0) {
                    u32 t4 = pdraw->mStateCuePt;
                    pdraw->mStateCue[t4].index = 2377;
                    pdraw->mStateCue[t4].layout = 0;
                    unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840);
                    pdraw->mStateCue[t4].state = pdraw->mContext.states[2377];
                    pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38080);
                    pdraw->mContext.states[2377].crc = 0x16D7994C;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                } else {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38080);
                    pdraw->mContext.states[2377].crc = 0x16D7994C;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                }
            }
            break;
        }
        case 3:
        {
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38096)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840))) {
                if ((pdraw->mES & 128u) != 0) {
                    u32 t6 = pdraw->mStateCuePt;
                    pdraw->mStateCue[t6].index = 2377;
                    pdraw->mStateCue[t6].layout = 0;
                    unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840);
                    pdraw->mStateCue[t6].state = pdraw->mContext.states[2377];
                    pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38096);
                    pdraw->mContext.states[2377].crc = 0x83CC394D;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                } else {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38096);
                    pdraw->mContext.states[2377].crc = 0x83CC394D;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

inline uProjectionShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uProjectionShadow::MyDTI uProjectionShadow::DTI("uProjectionShadow", &::cUnit::DTI, 272ul, 0u, 0u);

MtObject* uProjectionShadow::MyDTI::newInstance() const {
    return new (16u) uProjectionShadow;
}

