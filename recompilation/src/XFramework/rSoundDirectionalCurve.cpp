// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundDirectionalCurve.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rSoundDirectionalCurveXml::Element::MyDTI::newInstance() const {
    return new (16u) rSoundDirectionalCurveXml::Element;
}

rSoundDirectionalCurveXml::Element::~Element() {
}

void rSoundDirectionalCurveXml::Element::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAngle", &mAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

MtObject* rSoundDirectionalCurveXml::Curve::MyDTI::newInstance() const {
    return new (16) rSoundDirectionalCurveXml::Curve;
}

rSoundDirectionalCurveXml::Curve::~Curve() {
}

void rSoundDirectionalCurveXml::Curve::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZeroRadianValue", &mZeroRadianValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPiRadianValue", &mPiRadianValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElements", static_cast<MtObject*>(&mElements), 0u, 0u);
}

MtObject* rSoundDirectionalCurveXml::MyDTI::newInstance() const {
    return new (16u) rSoundDirectionalCurveXml;
}

void rSoundDirectionalCurveXml::usage() {
}

rSoundDirectionalCurveXml::rSoundDirectionalCurveXml() : mCurrentTarget(0) {
    mAttr = ATTR_SAVEABLE | ATTR_CREATABLE;
    mCurves.setAutoDelete(true);
    for (u32 i = 0; i < PF_MAX_NUM; i++) {
        mCurves.add(new (16) Curve);
    }
}

rSoundDirectionalCurveXml::~rSoundDirectionalCurveXml() {
}

void rSoundDirectionalCurveXml::clear() {
    Curve* pCurve = static_cast<Curve*>(mCurves.mpArray[static_cast<int>(mCurrentTarget)]);
    if (pCurve->mElements.mLength != 0) {
        unsigned int v0_0 = pCurve->mElements.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (pCurve->mElements.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete pCurve->mElements.mpArray[i0_3];
                v1_0 = pCurve->mElements.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (pCurve->mElements.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pCurve->mElements.mpArray));
    }
    pCurve->mElements.mpArray = nullptr;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCurve) + 16) = 0;
}

void rSoundDirectionalCurveXml::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCurves", static_cast<MtObject*>(&mCurves), 0u, 0u);
}

MtUI* rSoundDirectionalCurveXml::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rSoundDirectionalCurveXml::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeXML(in, "SoundDirectionalCurve", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) != nullptr;
}

bool rSoundDirectionalCurveXml::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeXML(out, "SoundDirectionalCurve", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO);
}

const MtDTI& rSoundDirectionalCurveXml::Element::getDTI() const {
    return rSoundDirectionalCurveXml::Element::DTI;
}

const MtDTI& rSoundDirectionalCurveXml::Curve::getDTI() const {
    return rSoundDirectionalCurveXml::Curve::DTI;
}

const MtDTI& rSoundDirectionalCurveXml::getDTI() const {
    return rSoundDirectionalCurveXml::DTI;
}

MT_CTSTR rSoundDirectionalCurveXml::getExt() const {
    return "sdcr.xml";
}

inline rSoundDirectionalCurveXml::Element::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundDirectionalCurveXml::Element::MyDTI rSoundDirectionalCurveXml::Element::DTI("rSoundDirectionalCurveXml::Element", &::MtObject::DTI, 16ul, 0u, 0u);

inline rSoundDirectionalCurveXml::Curve::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundDirectionalCurveXml::Curve::MyDTI rSoundDirectionalCurveXml::Curve::DTI("rSoundDirectionalCurveXml::Curve", &::MtObject::DTI, 56ul, 0u, 0u);

inline rSoundDirectionalCurveXml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundDirectionalCurveXml::MyDTI rSoundDirectionalCurveXml::DTI("rSoundDirectionalCurveXml", &::cResource::DTI, 152ul, 0u, 0u);

inline rSoundDirectionalCurveXml::Curve::Curve() {
    mZeroRadianValue = 0.0f;
    mPiRadianValue = 0.0f;
    mEnable = false;
    mElements.setAutoDelete(true);
}

inline void* rSoundDirectionalCurveXml::Curve::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundDirectionalCurveXml::Curve::DTI)->memAlloc(sz, align, ::rSoundDirectionalCurveXml::Curve::DTI.::MtDTI::getID());
}

template MtTypedArray<rSoundDirectionalCurveXml::Element>::~MtTypedArray();

template MtTypedArray<rSoundDirectionalCurveXml::Curve>::~MtTypedArray();

