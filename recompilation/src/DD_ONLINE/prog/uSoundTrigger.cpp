// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "uSoundTrigger.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtCollisionDefine.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nSoundZone.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rSoundCurveSet.h"
#include "../../XFramework/rSoundDirectionalSet.h"
#include "../../XFramework/rSoundEQ.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundReverb.h"
#include "rSoundSequenceSe.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rSoundSubMixer.h"
#include "../../XFramework/rZone.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uSoundSequenceSe.h"
#include "uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* nSoundTrigger::cFreeWorkContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundTrigger::cFreeWorkContents::DTI)->memAlloc(sz, align, ::nSoundTrigger::cFreeWorkContents::DTI.getID());
}
inline nSoundTrigger::cFreeWorkContents::cFreeWorkContents() {
    setContentsName("FreeWork");
    for (u32 i = 0; i < 4; i++) {
        mFreeWorkA[i] = 0;
        mFreeWorkB[i] = 0;
    }
}

inline void* nSoundTrigger::cReverbContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundTrigger::cReverbContents::DTI)->memAlloc(sz, align, ::nSoundTrigger::cReverbContents::DTI.getID());
}
inline nSoundTrigger::cReverbContents::cReverbContents() {
    setContentsName("Reverb");
    mReverbIdA = 0;
    mReverbIdB = 0;
    mEffectNoA = 0;
    mEffectNoB = 0;
    mFadeTimeA = 0;
    mFadeTimeB = 0;
    mpReverbA = nullptr;
    mpReverbB = nullptr;
}

inline void* nSoundTrigger::cStreamContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundTrigger::cStreamContents::DTI)->memAlloc(sz, align, ::nSoundTrigger::cStreamContents::DTI.getID());
}
inline nSoundTrigger::cStreamContents::cStreamContents() {
    setContentsName("Stream");
    mStreamRequestNoA = 0;
    mStreamRequestNoB = 0;
    mpStreamRequestB = nullptr;
    mpStreamRequestA = nullptr;
}

inline void* nSoundTrigger::cSeContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundTrigger::cSeContents::DTI)->memAlloc(sz, align, ::nSoundTrigger::cSeContents::DTI.getID());
}
inline nSoundTrigger::cSeContents::cSeContents() {
    setContentsName("Se");
    mRequestNoA = 0;
    mRequestNoB = 0;
    mpRequestB = nullptr;
    mpRequestA = nullptr;
}

inline void* nSoundTrigger::cBaseContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nSoundTrigger::cBaseContents::DTI)->memAlloc(sz, align, ::nSoundTrigger::cBaseContents::DTI.getID());
}
inline nSoundTrigger::cBaseContents::cBaseContents() {
    setContentsName("Base");
    mFlgUse = true;
    setAttribute(0x4000u, true);
    mOption = 0;
}

MtObject* nSoundTrigger::cCategory::MyDTI::newInstance() const {
    return nullptr;
}

nSoundTrigger::cCategory::cCategory() {
    setCategoryName("SoundTrigger");
    setExtendObjectDTI(::cSoundTriggerLayoutInfo::DTI);
    setBroadPhaseSearchMode(2u);
    setAttribute(0x10000u, true);
}

nSoundTrigger::cCategory::~cCategory() {
}

MtUI* nSoundTrigger::cCategory::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nSoundTrigger::cCategory::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
}

MtObject* nSoundTrigger::cBaseContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundTrigger::cBaseContents;
}

nSoundTrigger::cBaseContents::~cBaseContents() {
}

void nSoundTrigger::cBaseContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Option", &mOption, 0u, 0u);
}

MtUI* nSoundTrigger::cBaseContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cSeContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundTrigger::cSeContents;
}

nSoundTrigger::cSeContents::~cSeContents() {
    if (mpRequestA != nullptr) {
        mpRequestA->release();
        mpRequestA = nullptr;
    }
    if (mpRequestB == nullptr) {
        return;
    }
    mpRequestB->release();
    mpRequestB = nullptr;
}

void nSoundTrigger::cSeContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequest:A", "resource", static_cast<void*>(&mpRequestA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequestNo:A", &mRequestNoA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓Se AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cSeContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑Se BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cSeContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequest:B", "resource", static_cast<void*>(&mpRequestB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SeRequestNo:B", &mRequestNoB, 0u, 0u);
}

void nSoundTrigger::cSeContents::copyAToB() {
    mRequestNoB = mRequestNoA;
    rSoundRequest* t0 = mpRequestA;
    if (t0 == mpRequestB) {
        return;
    }
    if (mpRequestB != nullptr) {
        mpRequestB->release();
        mpRequestB = nullptr;
    }
    mpRequestB = t0;
    if (mpRequestB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cSeContents::copyBToA() {
    mRequestNoA = mRequestNoB;
    rSoundRequest* t0 = mpRequestB;
    if (mpRequestA == t0) {
        return;
    }
    if (mpRequestA != nullptr) {
        mpRequestA->release();
        mpRequestA = nullptr;
    }
    mpRequestA = t0;
    if (mpRequestA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cSeContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cStreamContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundTrigger::cStreamContents;
}

nSoundTrigger::cStreamContents::~cStreamContents() {
    if (mpStreamRequestA != nullptr) {
        mpStreamRequestA->release();
        mpStreamRequestA = nullptr;
    }
    if (mpStreamRequestB == nullptr) {
        return;
    }
    mpStreamRequestB->release();
    mpStreamRequestB = nullptr;
}

void nSoundTrigger::cStreamContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequest:A", "resource", static_cast<void*>(&mpStreamRequestA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequestNo:A", &mStreamRequestNoA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓Stream AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cStreamContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑Stream BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cStreamContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequest:B", "resource", static_cast<void*>(&mpStreamRequestB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "StreamRequestNo:B", &mStreamRequestNoB, 0u, 0u);
}

void nSoundTrigger::cStreamContents::copyAToB() {
    mStreamRequestNoB = mStreamRequestNoA;
    rSoundStreamRequest* t0 = mpStreamRequestA;
    if (t0 == mpStreamRequestB) {
        return;
    }
    if (mpStreamRequestB != nullptr) {
        mpStreamRequestB->release();
        mpStreamRequestB = nullptr;
    }
    mpStreamRequestB = t0;
    if (mpStreamRequestB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cStreamContents::copyBToA() {
    mStreamRequestNoA = mStreamRequestNoB;
    rSoundStreamRequest* t0 = mpStreamRequestB;
    if (mpStreamRequestA == t0) {
        return;
    }
    if (mpStreamRequestA != nullptr) {
        mpStreamRequestA->release();
        mpStreamRequestA = nullptr;
    }
    mpStreamRequestA = t0;
    if (mpStreamRequestA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cStreamContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cPlaySeqSeContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cPlaySeqSeContents;
}

nSoundTrigger::cPlaySeqSeContents::~cPlaySeqSeContents() {
    if (mpSequenceSeA != nullptr) {
        mpSequenceSeA->release();
        mpSequenceSeA = nullptr;
    }
    if (mpSequenceSeB == nullptr) {
        return;
    }
    mpSequenceSeB->release();
    mpSequenceSeB = nullptr;
}

void nSoundTrigger::cPlaySeqSeContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "SequenceSe:A", "resource", static_cast<void*>(&mpSequenceSeA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓SequenceSe AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cPlaySeqSeContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑SequenceSe BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cPlaySeqSeContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SequenceSe:B", "resource", static_cast<void*>(&mpSequenceSeB), 0u, 0u);
}

void nSoundTrigger::cPlaySeqSeContents::copyAToB() {
    rSoundSequenceSe* t0 = mpSequenceSeA;
    if (t0 == mpSequenceSeB) {
        return;
    }
    if (mpSequenceSeB != nullptr) {
        mpSequenceSeB->release();
        mpSequenceSeB = nullptr;
    }
    mpSequenceSeB = t0;
    if (mpSequenceSeB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cPlaySeqSeContents::copyBToA() {
    rSoundSequenceSe* t0 = mpSequenceSeB;
    if (mpSequenceSeA == t0) {
        return;
    }
    if (mpSequenceSeA != nullptr) {
        mpSequenceSeA->release();
        mpSequenceSeA = nullptr;
    }
    mpSequenceSeA = t0;
    if (mpSequenceSeA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cPlaySeqSeContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cStopSeqSeContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cStopSeqSeContents;
}

nSoundTrigger::cStopSeqSeContents::~cStopSeqSeContents() {
}

void nSoundTrigger::cStopSeqSeContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "StopGroupID:A", &mStopGroupId[0][0], 32u, 4u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓StopGroupID AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cStopSeqSeContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑StopGroupID BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cStopSeqSeContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "StopGroupID:B", &mStopGroupId[1][0], 32u, 4u);
}

void nSoundTrigger::cStopSeqSeContents::copyAToB() {
    mStopGroupId[1][0] = mStopGroupId[0][0];
    mStopGroupId[1][1] = mStopGroupId[0][1];
    mStopGroupId[1][2] = mStopGroupId[0][2];
    mStopGroupId[1][3] = mStopGroupId[0][3];
}

void nSoundTrigger::cStopSeqSeContents::copyBToA() {
    mStopGroupId[0][0] = mStopGroupId[1][0];
    mStopGroupId[0][1] = mStopGroupId[1][1];
    mStopGroupId[0][2] = mStopGroupId[1][2];
    mStopGroupId[0][3] = mStopGroupId[1][3];
}

MtUI* nSoundTrigger::cStopSeqSeContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cReverbContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundTrigger::cReverbContents;
}

nSoundTrigger::cReverbContents::~cReverbContents() {
    if (mpReverbA != nullptr) {
        mpReverbA->release();
        mpReverbA = nullptr;
    }
    if (mpReverbB == nullptr) {
        return;
    }
    mpReverbB->release();
    mpReverbB = nullptr;
}

void nSoundTrigger::cReverbContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Reverb:A", "resource", static_cast<void*>(&mpReverbA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ReverbID:A", &mReverbIdA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "EffectNo:A", &mEffectNoA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FadeTime:A", &mFadeTimeA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓Reverb AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cReverbContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑Reverb BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cReverbContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Reverb:B", "resource", static_cast<void*>(&mpReverbB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ReverbID:B", &mReverbIdB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "EffectNo:B", &mEffectNoB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FadeTime:B", &mFadeTimeB, 0u, 0u);
}

void nSoundTrigger::cReverbContents::copyAToB() {
    mReverbIdB = mReverbIdA;
    mEffectNoB = mEffectNoA;
    mFadeTimeB = mFadeTimeA;
    rSoundReverb* t0 = mpReverbA;
    if (t0 == mpReverbB) {
        return;
    }
    if (mpReverbB != nullptr) {
        mpReverbB->release();
        mpReverbB = nullptr;
    }
    mpReverbB = t0;
    if (mpReverbB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cReverbContents::copyBToA() {
    mReverbIdA = mReverbIdB;
    mEffectNoA = mEffectNoB;
    mFadeTimeA = mFadeTimeB;
    rSoundReverb* t0 = mpReverbB;
    if (mpReverbA == t0) {
        return;
    }
    if (mpReverbA != nullptr) {
        mpReverbA->release();
        mpReverbA = nullptr;
    }
    mpReverbA = t0;
    if (mpReverbA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cReverbContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cEQContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cEQContents;
}

nSoundTrigger::cEQContents::~cEQContents() {
    if (mpEQA != nullptr) {
        mpEQA->release();
        mpEQA = nullptr;
    }
    if (mpEQB == nullptr) {
        return;
    }
    mpEQB->release();
    mpEQB = nullptr;
}

void nSoundTrigger::cEQContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "EQ:A", "resource", static_cast<void*>(&mpEQA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "EQID:A", &mEQIdA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FadeTime:A", &mFadeTimeA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓EQ AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cEQContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑EQ BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cEQContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "EQ:B", "resource", static_cast<void*>(&mpEQB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "EQID:B", &mEQIdB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FadeTime:B", &mFadeTimeB, 0u, 0u);
}

void nSoundTrigger::cEQContents::copyAToB() {
    mEQIdB = mEQIdA;
    mFadeTimeB = mFadeTimeA;
    rSoundEQ* t0 = mpEQA;
    if (t0 == mpEQB) {
        return;
    }
    if (mpEQB != nullptr) {
        mpEQB->release();
        mpEQB = nullptr;
    }
    mpEQB = t0;
    if (mpEQB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cEQContents::copyBToA() {
    mEQIdA = mEQIdB;
    mFadeTimeA = mFadeTimeB;
    rSoundEQ* t0 = mpEQB;
    if (mpEQA == t0) {
        return;
    }
    if (mpEQA != nullptr) {
        mpEQA->release();
        mpEQA = nullptr;
    }
    mpEQA = t0;
    if (mpEQA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cEQContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cCurveSetContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cCurveSetContents;
}

nSoundTrigger::cCurveSetContents::~cCurveSetContents() {
    if (mpCurveSetA != nullptr) {
        mpCurveSetA->release();
        mpCurveSetA = nullptr;
    }
    if (mpCurveSetB == nullptr) {
        return;
    }
    mpCurveSetB->release();
    mpCurveSetB = nullptr;
}

void nSoundTrigger::cCurveSetContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "CurveSet:A", "resource", static_cast<void*>(&mpCurveSetA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓CurveSet AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cCurveSetContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑CurveSet BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cCurveSetContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "CurveSet:B", "resource", static_cast<void*>(&mpCurveSetB), 0u, 0u);
}

void nSoundTrigger::cCurveSetContents::copyAToB() {
    rSoundCurveSet* t0 = mpCurveSetA;
    if (t0 == mpCurveSetB) {
        return;
    }
    if (mpCurveSetB != nullptr) {
        mpCurveSetB->release();
        mpCurveSetB = nullptr;
    }
    mpCurveSetB = t0;
    if (mpCurveSetB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cCurveSetContents::copyBToA() {
    rSoundCurveSet* t0 = mpCurveSetB;
    if (mpCurveSetA == t0) {
        return;
    }
    if (mpCurveSetA != nullptr) {
        mpCurveSetA->release();
        mpCurveSetA = nullptr;
    }
    mpCurveSetA = t0;
    if (mpCurveSetA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cCurveSetContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cDirectionalSetContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cDirectionalSetContents;
}

nSoundTrigger::cDirectionalSetContents::~cDirectionalSetContents() {
    if (mpDirectionalSetA != nullptr) {
        mpDirectionalSetA->release();
        mpDirectionalSetA = nullptr;
    }
    if (mpDirectionalSetB == nullptr) {
        return;
    }
    mpDirectionalSetB->release();
    mpDirectionalSetB = nullptr;
}

void nSoundTrigger::cDirectionalSetContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "DirectionalSet:A", "resource", static_cast<void*>(&mpDirectionalSetA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓DirectionalSet AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cDirectionalSetContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑DirectionalSet BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cDirectionalSetContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "DirectionalSet:B", "resource", static_cast<void*>(&mpDirectionalSetB), 0u, 0u);
}

void nSoundTrigger::cDirectionalSetContents::copyAToB() {
    rSoundDirectionalSet* t0 = mpDirectionalSetA;
    if (t0 == mpDirectionalSetB) {
        return;
    }
    if (mpDirectionalSetB != nullptr) {
        mpDirectionalSetB->release();
        mpDirectionalSetB = nullptr;
    }
    mpDirectionalSetB = t0;
    if (mpDirectionalSetB == nullptr) {
        return;
    }
    t0->addRef();
}

void nSoundTrigger::cDirectionalSetContents::copyBToA() {
    rSoundDirectionalSet* t0 = mpDirectionalSetB;
    if (mpDirectionalSetA == t0) {
        return;
    }
    if (mpDirectionalSetA != nullptr) {
        mpDirectionalSetA->release();
        mpDirectionalSetA = nullptr;
    }
    mpDirectionalSetA = t0;
    if (mpDirectionalSetA == nullptr) {
        return;
    }
    t0->addRef();
}

MtUI* nSoundTrigger::cDirectionalSetContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cSubMixerContents::MyDTI::newInstance() const {
    return new (16u) nSoundTrigger::cSubMixerContents;
}

nSoundTrigger::cSubMixerContents::~cSubMixerContents() {
    if (mpSubMixerA != nullptr) {
        mpSubMixerA->release();
        mpSubMixerA = nullptr;
    }
    if (mpSubMixerB == nullptr) {
        return;
    }
    mpSubMixerB->release();
    mpSubMixerB = nullptr;
}

void nSoundTrigger::cSubMixerContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "SubMixer:A", "resource", static_cast<void*>(&mpSubMixerA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SubMixerID:A", &mSubMixerIdA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↓SubMixer AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cSubMixerContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "↑SubMixer BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cSubMixerContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SubMixer:B", "resource", static_cast<void*>(&mpSubMixerB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SubMixerID:B", &mSubMixerIdB, 0u, 0u);
}

void nSoundTrigger::cSubMixerContents::copyAToB() {
    mSubMixerIdB = mSubMixerIdA;
    mpSubMixerB = mpSubMixerA;
}

void nSoundTrigger::cSubMixerContents::copyBToA() {
    mSubMixerIdA = mSubMixerIdB;
    mpSubMixerA = mpSubMixerB;
}

MtUI* nSoundTrigger::cSubMixerContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nSoundTrigger::cFreeWorkContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundTrigger::cFreeWorkContents;
}

nSoundTrigger::cFreeWorkContents::~cFreeWorkContents() {
}

void nSoundTrigger::cFreeWorkContents::createProperty(MtPropertyList& s) {
    this->::cZoneContents::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkA0", &mFreeWorkA[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkA1", &mFreeWorkA[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkA2", &mFreeWorkA[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkA3", &mFreeWorkA[3], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork ↓AtoB↓", static_cast<MT_MFUNC>(&::nSoundTrigger::cFreeWorkContents::copyAToB), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWork ↑BtoA↑", static_cast<MT_MFUNC>(&::nSoundTrigger::cFreeWorkContents::copyBToA), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkB0", &mFreeWorkB[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkB1", &mFreeWorkB[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkB2", &mFreeWorkB[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "FreeWorkB3", &mFreeWorkB[3], 0u, 0u);
}

void nSoundTrigger::cFreeWorkContents::copyAToB() {
    mFreeWorkB[0] = mFreeWorkA[0];
    mFreeWorkB[1] = mFreeWorkA[1];
    mFreeWorkB[2] = mFreeWorkA[2];
    mFreeWorkB[3] = mFreeWorkA[3];
}

void nSoundTrigger::cFreeWorkContents::copyBToA() {
    mFreeWorkA[0] = mFreeWorkB[0];
    mFreeWorkA[1] = mFreeWorkB[1];
    mFreeWorkA[2] = mFreeWorkB[2];
    mFreeWorkA[3] = mFreeWorkB[3];
}

MtUI* nSoundTrigger::cFreeWorkContents::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* uSoundTrigger::cTriggerGroupManager::MyDTI::newInstance() const {
    return new (16u) uSoundTrigger::cTriggerGroupManager;
}

uSoundTrigger::cTriggerGroupManager::~cTriggerGroupManager() {
}

void uSoundTrigger::cTriggerGroupManager::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::cGroupManager::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHitCount", &mHitCount, 1u, 0u);
}

MtUI* uSoundTrigger::cTriggerGroupManager::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::cGroupManager::createUI(prop);
}

MtObject* uSoundTrigger::MyDTI::newInstance() const {
    return new (16u) uSoundTrigger;
}

void* uSoundTrigger::operator new(size_t sz, u32 align) {
    return uSoundTrigger::getAllocator()->memAlloc(sz, align, uSoundTrigger::DTI.getID());
}

uSoundTrigger::uSoundTrigger() {
    mbCalledBaseBGM = false;
    mbCalledCycleBGM = false;
    mOldListenerPos = mZoneListener.myPos();
}

uSoundTrigger::~uSoundTrigger() {
    if (mbCalledBaseBGM) {
        sSoundManager::getInstance()->setBase(false);
    }
    if (mbCalledCycleBGM) {
        sSoundManager::getInstance()->setCycleZone(false);
    }
    cSoundZoneListener* pListener = getZoneListener();
    sZone::getInstance()->removeListener(pListener);
}

void uSoundTrigger::createProperty(MtPropertyList& s) {
    this->uSoundZoneBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneListener", static_cast<MtObject*>(&mZoneListener), 0u, 0u);
}

MtUI* uSoundTrigger::createUI(MtProperty& prop) {
    return this->uSoundZoneBase::createUI(prop);
}

void uSoundTrigger::setup() {
    this->uSoundZoneBase::setup();
    initPanel();
}

void uSoundTrigger::initPanel() {
    cZoneLayout* pZone = getZoneLayout();
    if (pZone != nullptr) {
        const u32 layoutNum = pZone->getLayoutElementNum();
        if (layoutNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                nZone::cLayoutElement* t0 = pZone->getLayoutElement(i0_3);
                if (t0 != nullptr) {
                    nZone::ShapeInfoBase* t2 = t0->mpShapeInfo;
                    if (t2 != nullptr) {
                        if (t2->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
                            MtObject* t3 = t0->getExtendObj();
                            if (t3 != nullptr) {
                                static_cast<cSoundTriggerLayoutInfo*>(t3)->calcPanelNormal(static_cast<nZone::ShapeInfoPanel*>(t2));
                                static_cast<cSoundTriggerLayoutInfo*>(t3)->checkSetPanelType(t0);
                            }
                        }
                    }
                }
                if (layoutNum != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void uSoundTrigger::move() {
    setZoneListener();
    if (mpParentModel) {
        mFollowMatrix = mpParentModel->getWorldMatrix(mParentJntNo);
    }
    updateZoneHit();
    followMatrix();
    updatePanel();
    sZone::getInstance()->moveListener(&mZoneListener);
    checkHitPanel();
    triggerMainInOut();
    triggerMainThrough();
    mOldListenerPos = mZoneListener.myPos();
    mFollowMatrixOld = mFollowMatrix;
}

void uSoundTrigger::checkHitPanel() {
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    const MtMatrix& invMatrix = mZoneListener.getZoneLayoutWorldInverseMatrix();
    const bool isRotate = mZoneListener.isRotateZoneLayout();
    const MtVector3& offset = mZoneListener.getZoneLayoutWorldOffset();
    const MtLineSegment ls(isRotate ? MtVector3(mOldListenerPos.transform(invMatrix)) : mOldListenerPos - offset,
                           isRotate ? MtVector3(mZoneListener.myPos().transform(invMatrix)) : mZoneListener.myPos() - offset);
    if (ls.isDegeneracy(1.1920929e-07f)) {
        return;
    }
    const u32 layoutNum = pZone->getLayoutElementNum();
    for (u32 i = 0; i < layoutNum; i++) {
        nZone::cLayoutElement* pLayout = pZone->getLayoutElement(i);
        if (pLayout == nullptr) {
            continue;
        }
        const nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
        if (pShape == nullptr) {
            continue;
        }
        if (pShape->getShapeType() != nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
            continue;
        }
        if (!pLayout->isEnable()) {
            continue;
        }
        cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(pLayout->getExtendObj());
        if (pLayoutInfo == nullptr) {
            continue;
        }
        pLayoutInfo->checkPanelVsLine(*static_cast<const nZone::ShapeInfoPanel*>(pShape), ls);
    }
}

void uSoundTrigger::triggerMainInOut() {
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    for (u32 i = 0; i < GroupManagerNum; i++) {
        cTriggerGroupManager* pManager = static_cast<cTriggerGroupManager*>(getGroupManager(i));
        if (pManager == nullptr) {
            continue;
        }
        if (!pManager->isEnable()) {
            continue;
        }
        const u32 GroupLayoutNum = pManager->getGroupLayoutIndexNum();
        if (pManager->isNoGroupLayoutManager()) {
            for (u32 k = 0; k < GroupLayoutNum; k++) {
                const u32 NowLayoutIndex = pManager->getGroupLayoutIndex(k);
                nZone::cLayoutElement* pLayout = pZone->getLayoutElement(NowLayoutIndex);
                if (pLayout == nullptr) {
                    continue;
                }
                nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
                if (pShape != nullptr && pShape->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
                    continue;
                }
                if (!pLayout->isEnable()) {
                    continue;
                }
                cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(pLayout->getExtendObj());
                if (pLayoutInfo == nullptr) {
                    continue;
                }
                if (pLayoutInfo->isInToOutZoneHit()) {
                    successOut(*pLayout);
                    nSoundTrigger::cBaseContents* pBaseContents = static_cast<nSoundTrigger::cBaseContents*>(nSoundZone::getContentsFromLayout(pLayout, 0));
                    if (pBaseContents != nullptr && (pBaseContents->getOption() & 1)) {
                        pLayout->setEnable(false);
                    }
                }
                if (pLayoutInfo->isOutToInZoneHit()) {
                    successIn(*pLayout);
                }
            }
        } else {
            nZone::cLayoutElement* pLayoutIn = nullptr;
            nZone::cLayoutElement* pLayoutOut = nullptr;
            s32 nowHitCount = 0;
            s32 oldHitCount = pManager->mHitCount;
            for (u32 k = 0; k < GroupLayoutNum; k++) {
                const u32 NowLayoutIndex = pManager->getGroupLayoutIndex(k);
                nZone::cLayoutElement* pLayout = pZone->getLayoutElement(NowLayoutIndex);
                if (pLayout == nullptr) {
                    continue;
                }
                cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(pLayout->getExtendObj());
                if (pLayoutInfo == nullptr) {
                    continue;
                }
                if (!pLayout->isEnable()) {
                    continue;
                }
                nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
                if (pShape != nullptr && pShape->getShapeType() == nZone::ShapeInfoBase::SHAPE_TYPE_PANEL) {
                    continue;
                }
                if (pLayoutInfo->isInToOutZoneHit()) {
                    pManager->mHitCount--;
                    pLayoutOut = pLayout;
                }
                if (pLayoutInfo->isInZoneHit()) {
                    nowHitCount++;
                    pLayoutIn = pLayout;
                    if (pLayoutInfo->isOutToInZoneHit()) {
                        pManager->mHitCount++;
                    }
                }
            }
            if (nowHitCount <= 0 && oldHitCount != 0) {
                if (pLayoutOut != nullptr) {
                    successOut(*pLayoutOut);
                }
                pManager->mHitCount = 0;
                if (pLayoutOut != nullptr) {
                    nSoundTrigger::cBaseContents* pBaseContents = static_cast<nSoundTrigger::cBaseContents*>(nSoundZone::getContentsFromLayout(pLayoutOut, 0));
                    if (pBaseContents != nullptr && (pBaseContents->getOption() & 1)) {
                        setEnableGroup(false, pManager);
                    }
                }
            }
            if (pLayoutIn != nullptr && nowHitCount > 0 && oldHitCount == 0) {
                successIn(*pLayoutIn);
            }
        }
    }
}

void uSoundTrigger::triggerMainThrough() {
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    
    for (u32 i = 0; i < GroupManagerNum; ++i) {
        cTriggerGroupManager* pManager = static_cast<cTriggerGroupManager*>(getGroupManager(i));
        if (pManager == nullptr) {
            continue;
        }
        if (!pManager->isEnable()) {
            continue;
        }
    
        nZone::cLayoutElement* pLayoutThrough = nullptr;
        const u32 GroupLayoutNum = pManager->getGroupLayoutIndexNum();
        for (u32 k = 0; k < GroupLayoutNum; ++k) {
            const u32 NowLayoutIndex = pManager->getGroupLayoutIndex(k);
            nZone::cLayoutElement* pLayout = pZone->getLayoutElement(NowLayoutIndex);
            if (pLayout == nullptr) {
                continue;
            }
    
            if (!pLayout->isEnable()) {
                continue;
            }
    
            cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(pLayout->getExtendObj());
            if (pLayoutInfo == nullptr) {
                continue;
            }
    
            if (pLayoutInfo->checkZoneHit(cSoundLayoutInfo::ZONE_HIT_THROUGH_A) ||
                pLayoutInfo->checkZoneHit(cSoundLayoutInfo::ZONE_HIT_THROUGH_B)) {
                pLayoutThrough = pLayout;
                break;
            }
        }
    
        if (pLayoutThrough == nullptr) {
            continue;
        }
    
        cSoundTriggerLayoutInfo* pLayoutInfoThrough = static_cast<cSoundTriggerLayoutInfo*>(pLayoutThrough->getExtendObj());
        if (pLayoutInfoThrough->checkZoneHit(cSoundLayoutInfo::ZONE_HIT_THROUGH_A)) {
            successIn(*pLayoutThrough);
        } else {
            successOut(*pLayoutThrough);
        }
    
        nSoundTrigger::cBaseContents* pBaseContents = static_cast<nSoundTrigger::cBaseContents*>(nSoundZone::getContentsFromLayout(pLayoutThrough, 0));
        if (pBaseContents != nullptr && (pBaseContents->getOption() & 1)) {
            if (pManager->isNoGroupLayoutManager()) {
                pLayoutThrough->setEnable(false);
            } else {
                setEnableGroup(false, pManager);
            }
        }
    }
}

void uSoundTrigger::sync() {
    this->uSoundZoneBase::sync();
    cZoneLayout* pZone = getZoneLayout();
    if (pZone != nullptr) {
        u32 v0_11 = pZone->getLayoutElementNum();
        if (v0_11 != 0) {
            for (unsigned int i0_3 = 0;;) {
                cSoundLayoutInfo* t0 = nSoundZone::getLayoutInfoFromZoneLayout(pZone, i0_3);
                if (t0 != nullptr) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 24)) != 0) {
                        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 24)) + 16)) & 7u) - 1u) > 1u) {
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 24) = 0;
                        }
                    }
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 32)) != 0) {
                        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 32)) + 16)) & 7u) - 1u) > 1u) {
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 32) = 0;
                        }
                    }
                }
                if (v0_11 != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void uSoundTrigger::setupFromResource(rZone* pRes) {
    this->uSoundZoneBase::setupFromResource(pRes);
}

void uSoundTrigger::setupFromResource(rZone* pRes, const MtVector3& pos) {
    this->uSoundZoneBase::setupFromResource(pRes, pos);
}

void uSoundTrigger::successOut(nZone::cLayoutElement& ListenerOutLayout) {
    cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(ListenerOutLayout.getExtendObj());
    if (!pLayoutInfo) {
        return;
    }
    s32 free0 = 0;
    s32 free1 = 0;
    s32 free2 = 0;
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(10);
        nSoundTrigger::cFreeWorkContents* pContents = static_cast<nSoundTrigger::cFreeWorkContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents) {
            free0 = pContents->getFreeWorkB(0);
            free2 = pContents->getFreeWorkB(2);
            if (free0 == 4) {
                mbCalledCycleBGM = false;
                sSoundManager::getInstance()->setCycleZone(false);
            }
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(1);
        nSoundTrigger::cSeContents* pContents = static_cast<nSoundTrigger::cSeContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getRequestResourceB()) {
            requestSe(pContents->getRequestResourceB(), pContents->getRequestNoB());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(2);
        nSoundTrigger::cStreamContents* pContents = static_cast<nSoundTrigger::cStreamContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getStreamRequestResourceB()) {
            requestStream(pContents->getStreamRequestResourceB(), pContents->getStreamRequestNoB(), free0, free1, free2);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(3);
        nSoundTrigger::cPlaySeqSeContents* pContents = static_cast<nSoundTrigger::cPlaySeqSeContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getSequenceSeResourceB()) {
            playSequenceSe(pLayoutInfo, pContents->getSequenceSeResourceB(), cSoundTriggerLayoutInfo::SEQSE_OUT);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(4);
        nSoundTrigger::cStopSeqSeContents* pContents = static_cast<nSoundTrigger::cStopSeqSeContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents) {
            stopSequenceSeFlow(*pContents, nSoundTrigger::ARRAY_OUT);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(7);
        nSoundTrigger::cReverbContents* pContents = static_cast<nSoundTrigger::cReverbContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getRevervbResourceB()) {
            setReverb(pContents->getRevervbResourceB(), pContents->getReverbIdB(), pContents->getEffectNoB(), pContents->getFadeTimeB());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(8);
        nSoundTrigger::cEQContents* pContents = static_cast<nSoundTrigger::cEQContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getEQResourceB()) {
            setEQ(pContents->getEQResourceB(), pContents->getEQIdB(), pContents->getFadeTimeB());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(5);
        nSoundTrigger::cCurveSetContents* pContents = static_cast<nSoundTrigger::cCurveSetContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getCurveSetResourceB()) {
            setSoundCurveSet(pContents->getCurveSetResourceB());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(6);
        nSoundTrigger::cDirectionalSetContents* pContents = static_cast<nSoundTrigger::cDirectionalSetContents*>(ListenerOutLayout.getContents(contentsIndex));
        if (pContents && pContents->getDirectionalSetResourceB()) {
            setDirectionalSet(pContents->getDirectionalSetResourceB());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(9);
        nSoundTrigger::cSubMixerContents* pContents = static_cast<nSoundTrigger::cSubMixerContents*>(ListenerOutLayout.getContents(contentsIndex));
    }
}

void uSoundTrigger::successIn(nZone::cLayoutElement& ListenerInLayout) {
    cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(ListenerInLayout.getExtendObj());
    if (!pLayoutInfo) {
        return;
    }
    s32 free0 = 0;
    s32 free1 = 1;
    s32 free2 = 0;
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(10);
        nSoundTrigger::cFreeWorkContents* pContents = static_cast<nSoundTrigger::cFreeWorkContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents) {
            free0 = pContents->getFreeWorkA(0);
            free1 = pContents->getFreeWorkA(1);
            free2 = pContents->getFreeWorkA(2);
            if (free0 == 4) {
                mbCalledCycleBGM = true;
                sSoundManager::getInstance()->setCycleZone(true);
            }
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(1);
        nSoundTrigger::cSeContents* pContents = static_cast<nSoundTrigger::cSeContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getRequestResourceA()) {
            requestSe(pContents->getRequestResourceA(), pContents->getRequestNoA());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(2);
        nSoundTrigger::cStreamContents* pContents = static_cast<nSoundTrigger::cStreamContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getStreamRequestResourceA()) {
            requestStream(pContents->getStreamRequestResourceA(), pContents->getStreamRequestNoA(), free0, free1, free2);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(3);
        nSoundTrigger::cPlaySeqSeContents* pContents = static_cast<nSoundTrigger::cPlaySeqSeContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getSequenceSeResourceA()) {
            playSequenceSe(pLayoutInfo, pContents->getSequenceSeResourceA(), cSoundTriggerLayoutInfo::SEQSE_IN);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(4);
        nSoundTrigger::cStopSeqSeContents* pContents = static_cast<nSoundTrigger::cStopSeqSeContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents) {
            stopSequenceSeFlow(*pContents, nSoundTrigger::ARRAY_IN);
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(7);
        nSoundTrigger::cReverbContents* pContents = static_cast<nSoundTrigger::cReverbContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getRevervbResourceA()) {
            setReverb(pContents->getRevervbResourceA(), pContents->getReverbIdA(), pContents->getEffectNoA(), pContents->getFadeTimeA());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(8);
        nSoundTrigger::cEQContents* pContents = static_cast<nSoundTrigger::cEQContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getEQResourceA()) {
            setEQ(pContents->getEQResourceA(), pContents->getEQIdA(), pContents->getFadeTimeA());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(5);
        nSoundTrigger::cCurveSetContents* pContents = static_cast<nSoundTrigger::cCurveSetContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getCurveSetResourceA()) {
            setSoundCurveSet(pContents->getCurveSetResourceA());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(6);
        nSoundTrigger::cDirectionalSetContents* pContents = static_cast<nSoundTrigger::cDirectionalSetContents*>(ListenerInLayout.getContents(contentsIndex));
        if (pContents && pContents->getDirectionalSetResourceA()) {
            setDirectionalSet(pContents->getDirectionalSetResourceA());
        }
    }
    {
        const u32 contentsIndex = pLayoutInfo->getContentsIndex(9);
        nSoundTrigger::cSubMixerContents* pContents = static_cast<nSoundTrigger::cSubMixerContents*>(ListenerInLayout.getContents(contentsIndex));
    }
}

void uSoundTrigger::clearZoneHit() {
    this->uSoundZoneBase::clearZoneHit();
    cZoneLayout* t0 = getZoneLayout();
    if (t0 != nullptr) {
        const u32 GroupManagerNum = t0->getGroupManagerNum();
        if (GroupManagerNum != 0) {
            if (getZoneLayout() != nullptr) {
                for (unsigned int i0_3 = 0;;) {
                    cZoneLayout* t1 = getZoneLayout();
                    if (t1 != nullptr) {
                        cZoneLayout::cInGameGroupManager* t2 = t1->getGroupManagerFromIndex(static_cast<s32>(i0_3));
                        if (t2 != nullptr) {
                            if (t2->isEnable()) {
                                cTriggerGroupManager* pManager = static_cast<cTriggerGroupManager*>(t2);
                                pManager->mHitCount = 0;
                            }
                        }
                    }
                    if (GroupManagerNum != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uSoundTrigger::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, s32 free0, s32 free1, s32 free2) {
    if (free0 == 4) {
        if (free2 == 0) {
            mbCalledCycleBGM = true;
            sSoundManager::getInstance()->setCycleZone(true);
        } else {
            mbCalledCycleBGM = false;
            sSoundManager::getInstance()->setCycleZone(false);
        }
    } else if (free0 == 3) {
        if (free2 == 0) {
            mbCalledBaseBGM = true;
            sSoundManager::getInstance()->startBaseReq(pRequest, reqNo, static_cast<u32>(reinterpret_cast<uintptr>(this)));
        } else {
            mbCalledBaseBGM = false;
            sSoundManager::getInstance()->endBaseReq(pRequest, reqNo, static_cast<u32>(reinterpret_cast<uintptr>(this)));
        }
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, reinterpret_cast<uintptr>(this), nullptr, nullptr);
    }
}

void uSoundTrigger::stopSequenceSeFlow(nSoundTrigger::cStopSeqSeContents& contents, nSoundTrigger::ARRAY_TYPE ArrayType) {
    const u32 GroupManagerNum = getGroupManagerNum();
    if (GroupManagerNum == 0) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    bool isAllStop = false;
    const u32 arrayNum = nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_NUM;
    for (u32 i = 0; i < arrayNum; i++) {
        if (contents.getStopGroupId(ArrayType, i) == nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_ID_ALL) {
            isAllStop = true;
        }
    }
    if (isAllStop) {
        const u32 layoutNum = pZone->getLayoutElementNum();
        for (u32 i = 0; i < layoutNum; i++) {
            cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(nSoundZone::getLayoutInfoFromZoneLayout(pZone, i));
            stopSequenceSe(pLayoutInfo);
        }
    } else {
        for (u32 i = 0; i < arrayNum; i++) {
            const s16 stopGroupId = contents.getStopGroupId(ArrayType, i);
            if (stopGroupId == nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_ID_NONE) {
                continue;
            }
            uSoundZoneBase::cGroupManager* pManager = getGroupManagerFromGroupId(stopGroupId);
            if (pManager == nullptr) {
                continue;
            }
            const u32 GroupLayoutNum = pManager->getGroupLayoutIndexNum();
            for (u32 k = 0; k < GroupLayoutNum; k++) {
                const u32 NowLayoutIndex = pManager->getGroupLayoutIndex(k);
                cSoundTriggerLayoutInfo* pLayoutInfo = static_cast<cSoundTriggerLayoutInfo*>(nSoundZone::getLayoutInfoFromZoneLayout(pZone, NowLayoutIndex));
                stopSequenceSe(pLayoutInfo);
            }
        }
    }
}

void cSoundTriggerLayoutInfo::checkPanelVsLine(const nZone::ShapeInfoPanel& panel, const MtLineSegment& line) {
    MtTriangle triangle[2];
    const MtVector3 direction = line.getDir();
    f32 inn;
    if ((mPanelType & nSoundTrigger::PANEL_TYPE_A) != 0) {
        inn = direction.innerProduct(mPanelNormal[0]);
        if (inn > 0.0f) {
            triangle[0] = panel.getTriangle(0u);
            if (MtCollision::intersect(line, triangle[0])) {
                onZoneHit(ZONE_HIT_THROUGH_A);
                return;
            }
        }
        inn = direction.innerProduct(mPanelNormal[1]);
        if (inn > 0.0f) {
            triangle[1] = panel.getTriangle(1u);
            if (MtCollision::intersect(line, triangle[1])) {
                onZoneHit(ZONE_HIT_THROUGH_A);
                return;
            }
        }
    }
    if ((mPanelType & nSoundTrigger::PANEL_TYPE_B) != 0) {
        inn = direction.innerProduct(mPanelNormal[0]);
        if (inn < -0.0f) {
            triangle[0] = panel.getTriangle(0u);
            if (MtCollision::intersect(line, triangle[0])) {
                onZoneHit(ZONE_HIT_THROUGH_B);
                return;
            }
        }
        inn = direction.innerProduct(mPanelNormal[1]);
        if (inn < -0.0f) {
            triangle[1] = panel.getTriangle(1u);
            if (MtCollision::intersect(line, triangle[1])) {
                onZoneHit(ZONE_HIT_THROUGH_B);
            }
        }
    }
}

void cSoundTriggerLayoutInfo::calcPanelNormal(nZone::ShapeInfoPanel* pShape) {
    if (pShape == nullptr) {
        for (u32 i = 0; i < 2; i++) {
            mPanelNormal[i] = MtVector3::Zero;
        }
        return;
    }
    nZone::ShapeInfoPanel* pPanel = pShape;
    MtVector3 vertex[4];
    for (u32 i = 0; i < 4; i++) {
        vertex[i] = pPanel->getVertex(i);
    }
    mPanelNormal[0] = nSoundZone::calcNormal(vertex[3], vertex[0], vertex[1]);
    mPanelNormal[1] = nSoundZone::calcNormal(vertex[2], vertex[3], vertex[1]);
}

void cSoundTriggerLayoutInfo::checkSetPanelType(nZone::cLayoutElement* pLayout) {
    if (pLayout == nullptr) {
        return;
    }
    cSoundLayoutInfo* pLayoutInfo = static_cast<cSoundLayoutInfo*>(pLayout->getExtendObj());
    if (pLayoutInfo == nullptr) {
        return;
    }
    nSoundTrigger::cSeContents* pSeContents = static_cast<nSoundTrigger::cSeContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(1u)));
    nSoundTrigger::cStreamContents* pStreamContents = static_cast<nSoundTrigger::cStreamContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(2u)));
    nSoundTrigger::cPlaySeqSeContents* pPlaySeqSeContents = static_cast<nSoundTrigger::cPlaySeqSeContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(3u)));
    nSoundTrigger::cStopSeqSeContents* pStopSeqSeContents = static_cast<nSoundTrigger::cStopSeqSeContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(4u)));
    nSoundTrigger::cReverbContents* pReverbContents = static_cast<nSoundTrigger::cReverbContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(7u)));
    nSoundTrigger::cEQContents* pEQContents = static_cast<nSoundTrigger::cEQContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(8u)));
    nSoundTrigger::cCurveSetContents* pCurveSetContents = static_cast<nSoundTrigger::cCurveSetContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(5u)));
    nSoundTrigger::cDirectionalSetContents* pDirectionalSetContents = static_cast<nSoundTrigger::cDirectionalSetContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(6u)));
    nSoundTrigger::cSubMixerContents* pSubMixerContents = static_cast<nSoundTrigger::cSubMixerContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(9u)));
    nSoundTrigger::cFreeWorkContents* pFreeWorkContents = static_cast<nSoundTrigger::cFreeWorkContents*>(pLayout->getContents(pLayoutInfo->getContentsIndex(10u)));
    
    u32 panelType = nSoundTrigger::PANEL_TYPE_NONE;
    
    if (pSeContents != nullptr) {
        if (pSeContents->mpRequestA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pSeContents->mpRequestB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pStreamContents != nullptr) {
        if (pStreamContents->mpStreamRequestA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pStreamContents->mpStreamRequestB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pPlaySeqSeContents != nullptr) {
        if (pPlaySeqSeContents->mpSequenceSeA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pPlaySeqSeContents->mpSequenceSeB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pStopSeqSeContents != nullptr) {
        for (u32 i = 0; i < nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_NUM; i++) {
            if (pStopSeqSeContents->getStopGroupId(nSoundTrigger::ARRAY_IN, i) >= 0 ||
                pStopSeqSeContents->getStopGroupId(nSoundTrigger::ARRAY_IN, i) == nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_ID_ALL) {
                panelType |= nSoundTrigger::PANEL_TYPE_A;
                break;
            }
        }
        for (u32 i = 0; i < nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_NUM; i++) {
            if (pStopSeqSeContents->getStopGroupId(nSoundTrigger::ARRAY_OUT, i) >= 0 ||
                pStopSeqSeContents->getStopGroupId(nSoundTrigger::ARRAY_OUT, i) == nSoundTrigger::cStopSeqSeContents::STOP_SEQUENCESE_ID_ALL) {
                panelType |= nSoundTrigger::PANEL_TYPE_B;
                break;
            }
        }
    }
    if (pReverbContents != nullptr) {
        if (pReverbContents->mpReverbA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pReverbContents->mpReverbB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pEQContents != nullptr) {
        if (pEQContents->mpEQA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pEQContents->mpEQB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pCurveSetContents != nullptr) {
        if (pCurveSetContents->mpCurveSetA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pCurveSetContents->mpCurveSetB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pDirectionalSetContents != nullptr) {
        if (pDirectionalSetContents->mpDirectionalSetA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pDirectionalSetContents->mpDirectionalSetB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pSubMixerContents != nullptr) {
        if (pSubMixerContents->mpSubMixerA != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_A;
        }
        if (pSubMixerContents->mpSubMixerB != nullptr) {
            panelType |= nSoundTrigger::PANEL_TYPE_B;
        }
    }
    if (pFreeWorkContents != nullptr) {
        for (u32 i = 0; i < nSoundTrigger::cFreeWorkContents::FREE_WORK_NUM; i++) {
            if (pFreeWorkContents->mFreeWorkA[i] != nSoundTrigger::cFreeWorkContents::FREE_WORK_NONE) {
                panelType |= nSoundTrigger::PANEL_TYPE_A;
                break;
            }
        }
        for (u32 i = 0; i < nSoundTrigger::cFreeWorkContents::FREE_WORK_NUM; i++) {
            if (pFreeWorkContents->mFreeWorkB[i] != nSoundTrigger::cFreeWorkContents::FREE_WORK_NONE) {
                panelType |= nSoundTrigger::PANEL_TYPE_B;
                break;
            }
        }
    }
    
    mPanelType = panelType;
}

MtObject* cSoundTriggerLayoutInfo::MyDTI::newInstance() const {
    return new (16u) cSoundTriggerLayoutInfo;
}

cSoundTriggerLayoutInfo::~cSoundTriggerLayoutInfo() {
    if (mpUSequenceSe[0] != nullptr) {
        mpUSequenceSe[0]->kill();
        mpUSequenceSe[0] = nullptr;
    }
    if (mpUSequenceSe[1] == nullptr) {
        return;
    }
    mpUSequenceSe[1]->kill();
    mpUSequenceSe[1] = nullptr;
}

MtUI* cSoundTriggerLayoutInfo::createUI(MtProperty& prop) {
    return this->cSoundLayoutInfo::createUI(prop);
}

void cSoundTriggerLayoutInfo::createProperty(MtPropertyList& s) {
    this->cSoundLayoutInfo::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpUSequenceSe", reinterpret_cast<MtObject* *>(&mpUSequenceSe[0]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPanelNormal", &mPanelNormal[0], 35u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "mPanelType", &mPanelType, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mContentsIndex", &mContentsIndex[0], 33u, 11u);
}

void cSoundTriggerLayoutInfo::setContentsIndex(nZone::cLayoutElement* pLayout) {
    if (pLayout == nullptr) {
        return;
    }
    mContentsIndex[0] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cBaseContents::DTI, 0u));
    mContentsIndex[1] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cSeContents::DTI, 0u));
    mContentsIndex[2] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cStreamContents::DTI, 0u));
    mContentsIndex[3] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cPlaySeqSeContents::DTI, 0u));
    mContentsIndex[4] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cStopSeqSeContents::DTI, 0u));
    mContentsIndex[5] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cCurveSetContents::DTI, 0u));
    mContentsIndex[6] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cDirectionalSetContents::DTI, 0u));
    mContentsIndex[7] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cReverbContents::DTI, 0u));
    mContentsIndex[8] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cEQContents::DTI, 0u));
    mContentsIndex[9] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cSubMixerContents::DTI, 0u));
    mContentsIndex[10] = static_cast<int>(pLayout->getContentsIndex(nSoundTrigger::cFreeWorkContents::DTI, 0u));
}

s32 cSoundTriggerLayoutInfo::getContentsIndex(u32 index) {
    if (index <= 10u) {
        return mContentsIndex[index];
    } else {
        return -1;
    }
}

MtObject* cSoundTriggerListener::MyDTI::newInstance() const {
    return new (16u) cSoundTriggerListener;
}

cSoundTriggerListener::~cSoundTriggerListener() {
}

void cSoundTriggerListener::notified(const nZone::cLayoutElement& e) {
    MtObject* v0_3 = e.getExtendObj();
    if (v0_3 != nullptr) {
        const MtDTI& t0 = e.mpShapeInfo->getDTI();
        MT_CTSTR v0_1 = nZone::ShapeInfoGlobal::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (!static_cast<sSoundExt*>(sSound::getInstance())->mIsGlobalTriggerZoneOut) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16)) | 1;
                }
                return;
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3) + 16)) | 1;
        static_cast<sSoundExt*>(sSound::getInstance())->mIsOtherTriggerZoneIn = true;
    }
}

const MtDTI& nSoundTrigger::cCategory::getDTI() const {
    return nSoundTrigger::cCategory::DTI;
}

const MtDTI& nSoundTrigger::cBaseContents::getDTI() const {
    return nSoundTrigger::cBaseContents::DTI;
}

const MtDTI& nSoundTrigger::cSeContents::getDTI() const {
    return nSoundTrigger::cSeContents::DTI;
}

const MtDTI& nSoundTrigger::cStreamContents::getDTI() const {
    return nSoundTrigger::cStreamContents::DTI;
}

const MtDTI& nSoundTrigger::cPlaySeqSeContents::getDTI() const {
    return nSoundTrigger::cPlaySeqSeContents::DTI;
}

const MtDTI& nSoundTrigger::cStopSeqSeContents::getDTI() const {
    return nSoundTrigger::cStopSeqSeContents::DTI;
}

const MtDTI& nSoundTrigger::cReverbContents::getDTI() const {
    return nSoundTrigger::cReverbContents::DTI;
}

const MtDTI& nSoundTrigger::cEQContents::getDTI() const {
    return nSoundTrigger::cEQContents::DTI;
}

const MtDTI& nSoundTrigger::cCurveSetContents::getDTI() const {
    return nSoundTrigger::cCurveSetContents::DTI;
}

const MtDTI& nSoundTrigger::cDirectionalSetContents::getDTI() const {
    return nSoundTrigger::cDirectionalSetContents::DTI;
}

const MtDTI& nSoundTrigger::cSubMixerContents::getDTI() const {
    return nSoundTrigger::cSubMixerContents::DTI;
}

const MtDTI& nSoundTrigger::cFreeWorkContents::getDTI() const {
    return nSoundTrigger::cFreeWorkContents::DTI;
}

const MtDTI& uSoundTrigger::cTriggerGroupManager::getDTI() const {
    return uSoundTrigger::cTriggerGroupManager::DTI;
}

const MtDTI& cSoundTriggerListener::getDTI() const {
    return cSoundTriggerListener::DTI;
}

const MtDTI& uSoundTrigger::getDTI() const {
    return uSoundTrigger::DTI;
}

const MtDTI* uSoundTrigger::getGroupManagerDTI() const {
    return &uSoundTrigger::cTriggerGroupManager::DTI;
}

cSoundZoneListener* uSoundTrigger::getZoneListener() {
    return &mZoneListener;
}

MtVector3 uSoundTrigger::getZoneListenerPos() {
    return (&mZoneListener)->myPos();
}

void uSoundTrigger::setZoneListenerPos(const MtVector3& NewListenerPos) {
    (&mZoneListener)->setMyPos(NewListenerPos);
}

const MtDTI& cSoundTriggerLayoutInfo::getDTI() const {
    return cSoundTriggerLayoutInfo::DTI;
}

inline nSoundTrigger::cCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cCategory::MyDTI nSoundTrigger::cCategory::DTI("nSoundTrigger::cCategory", &::nSoundZoneBase::cSoundZoneContents::DTI, 32ul, 0u, 1u);

inline nSoundTrigger::cBaseContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cBaseContents::MyDTI nSoundTrigger::cBaseContents::DTI("nSoundTrigger::cBaseContents", &::nSoundTrigger::cCategory::DTI, 32ul, 0u, 0u);

inline nSoundTrigger::cSeContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cSeContents::MyDTI nSoundTrigger::cSeContents::DTI("nSoundTrigger::cSeContents", &::nSoundTrigger::cCategory::DTI, 56ul, 0u, 0u);

inline nSoundTrigger::cStreamContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cStreamContents::MyDTI nSoundTrigger::cStreamContents::DTI("nSoundTrigger::cStreamContents", &::nSoundTrigger::cCategory::DTI, 56ul, 0u, 0u);

inline nSoundTrigger::cPlaySeqSeContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cPlaySeqSeContents::MyDTI nSoundTrigger::cPlaySeqSeContents::DTI("nSoundTrigger::cPlaySeqSeContents", &::nSoundTrigger::cCategory::DTI, 48ul, 0u, 0u);

inline nSoundTrigger::cStopSeqSeContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cStopSeqSeContents::MyDTI nSoundTrigger::cStopSeqSeContents::DTI("nSoundTrigger::cStopSeqSeContents", &::nSoundTrigger::cCategory::DTI, 48ul, 0u, 0u);

inline nSoundTrigger::cReverbContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cReverbContents::MyDTI nSoundTrigger::cReverbContents::DTI("nSoundTrigger::cReverbContents", &::nSoundTrigger::cCategory::DTI, 72ul, 0u, 0u);

inline nSoundTrigger::cEQContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cEQContents::MyDTI nSoundTrigger::cEQContents::DTI("nSoundTrigger::cEQContents", &::nSoundTrigger::cCategory::DTI, 64ul, 0u, 0u);

inline nSoundTrigger::cCurveSetContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cCurveSetContents::MyDTI nSoundTrigger::cCurveSetContents::DTI("nSoundTrigger::cCurveSetContents", &::nSoundTrigger::cCategory::DTI, 48ul, 0u, 0u);

inline nSoundTrigger::cDirectionalSetContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cDirectionalSetContents::MyDTI nSoundTrigger::cDirectionalSetContents::DTI("nSoundTrigger::cDirectionalSetContents", &::nSoundTrigger::cCategory::DTI, 48ul, 0u, 0u);

inline nSoundTrigger::cSubMixerContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cSubMixerContents::MyDTI nSoundTrigger::cSubMixerContents::DTI("nSoundTrigger::cSubMixerContents", &::nSoundTrigger::cCategory::DTI, 48ul, 0u, 0u);

inline nSoundTrigger::cFreeWorkContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundTrigger::cFreeWorkContents::MyDTI nSoundTrigger::cFreeWorkContents::DTI("nSoundTrigger::cFreeWorkContents", &::nSoundTrigger::cCategory::DTI, 64ul, 0u, 0u);

inline uSoundTrigger::cTriggerGroupManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundTrigger::cTriggerGroupManager::MyDTI uSoundTrigger::cTriggerGroupManager::DTI("uSoundTrigger::cTriggerGroupManager", &::uSoundZoneBase::cGroupManager::DTI, 64ul, 0u, 0u);

inline uSoundTrigger::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundTrigger::MyDTI uSoundTrigger::DTI("uSoundTrigger", &::uSoundZoneBase::DTI, 352ul, 0u, 0u);

inline cSoundTriggerLayoutInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundTriggerLayoutInfo::MyDTI cSoundTriggerLayoutInfo::DTI("cSoundTriggerLayoutInfo", &::cSoundLayoutInfo::DTI, 128ul, 0u, 0u);

inline cSoundTriggerListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundTriggerListener::MyDTI cSoundTriggerListener::DTI("cSoundTriggerListener", &::cSoundZoneListener::DTI, 64ul, 0u, 0u);

