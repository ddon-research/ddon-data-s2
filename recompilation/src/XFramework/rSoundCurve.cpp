// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundCurve.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rSoundCurveXml::Element::MyDTI::newInstance() const {
    return new (16u) rSoundCurveXml::Element;
}

rSoundCurveXml::Element::~Element() {
}

void rSoundCurveXml::Element::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDistance", &mDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

MtObject* rSoundCurveXml::Curve::MyDTI::newInstance() const {
    return new (16u) rSoundCurveXml::Curve;
}

rSoundCurveXml::Curve::~Curve() {
}

void rSoundCurveXml::Curve::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMaxDistance", &mMaxDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElements[0].maxDistValue", &mElements[0].maxDistValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElements[0].zeroDistValue", &mElements[0].zeroDistValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElements[0].points", static_cast<MtObject*>(&mElements[0].points), 0u, 0u);
}

MtObject* rSoundCurveXml::MyDTI::newInstance() const {
    return new (16u) rSoundCurveXml;
}

void rSoundCurveXml::usage() {
}

rSoundCurveXml::~rSoundCurveXml() {
    DDON_STUB("rSoundCurveXml::~rSoundCurveXml")
    /* stub */
}

void rSoundCurveXml::clear() {
    if (mCurve.mElements[0].points.mLength != 0) {
        u32 v0_0 = mCurve.mElements[0].points.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCurve.mElements[0].points.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCurve.mElements[0].points.mpArray[i0_3];
                v1_0 = mCurve.mElements[0].points.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCurve.mElements[0].points.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCurve.mElements[0].points.mpArray));
    }
    mCurve.mElements[0].points.mpArray = nullptr;
    mCurve.mElements[0].points.mBufsiz = 0;
    mCurve.mElements[0].points.mLength = 0;
}

void rSoundCurveXml::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurve", static_cast<MtObject*>(&mCurve), 0u, 0u);
}

MtUI* rSoundCurveXml::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rSoundCurveXml::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeXML(in, "SoundCurve", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) != nullptr;
}

bool rSoundCurveXml::save(MtStream& out) {
    MtSerializer sz(0x10000);
    f32 dist[mMaxElementNum];
    memset(dist, 0, sizeof(dist));
    for (u32 i = 0; i < mCurve.mElements[0].points.length(); i++) {
        Element* pElm = mCurve.mElements[0].points[i];
        dist[i] = pElm->mDistance;
        if (dist[i] > 1.0f) {
            pElm->mDistance = 1.0f;
        }
    }
    bool b = sz.serializeXML(out, "SoundCurve", this, MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO);
    for (u32 i = 0; i < mCurve.mElements[0].points.length(); i++) {
        Element* pElm = mCurve.mElements[0].points[i];
        pElm->mDistance = dist[i];
    }
    return b;
}

const MtDTI& rSoundCurveXml::Element::getDTI() const {
    return rSoundCurveXml::Element::DTI;
}

const MtDTI& rSoundCurveXml::Curve::getDTI() const {
    return rSoundCurveXml::Curve::DTI;
}

const MtDTI& rSoundCurveXml::getDTI() const {
    return rSoundCurveXml::DTI;
}

MT_CTSTR rSoundCurveXml::getExt() const {
    return "scvr.xml";
}

inline rSoundCurveXml::Element::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundCurveXml::Element::MyDTI rSoundCurveXml::Element::DTI("rSoundCurveXml::Element", &::MtObject::DTI, 16ul, 0u, 0u);

inline rSoundCurveXml::Curve::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundCurveXml::Curve::MyDTI rSoundCurveXml::Curve::DTI("rSoundCurveXml::Curve", &::MtObject::DTI, 56ul, 0u, 0u);

inline rSoundCurveXml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundCurveXml::MyDTI rSoundCurveXml::DTI("rSoundCurveXml", &::cResource::DTI, 176ul, 0u, 0u);

inline void* rSoundCurveXml::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rSoundCurveXml::DTI.::MtDTI::getID());
}

inline rSoundCurveXml::rSoundCurveXml() {
    setAttribute(ATTR_CREATABLE | ATTR_SAVEABLE);
    mEnable = false;
}

inline rSoundCurveXml::Curve::Curve() {
    mMaxDistance = 1000.0f;
    for (u32 i = 0; i < 1; i++) {
        mElements[i].zeroDistValue = 0.0f;
        mElements[i].maxDistValue = -96.0f;
        mElements[i].points.setAutoDelete(true);
    }
}

inline void* rSoundCurveXml::Curve::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rSoundCurveXml::Curve::DTI.::MtDTI::getID());
}

template MtTypedArray<rSoundCurveXml::Element>::~MtTypedArray();

