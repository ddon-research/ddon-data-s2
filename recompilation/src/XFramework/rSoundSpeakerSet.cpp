// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "rSoundSpeakerSet.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundDirectionalCurve.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rSoundSpeakerSetXml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSpeakerSetXml::MyDTI rSoundSpeakerSetXml::DTI("rSoundSpeakerSetXml", &::cResource::DTI, 368ul, 0u, 0u);

MtObject* rSoundSpeakerSetXml::MyDTI::newInstance() const {
    return new (16u) rSoundSpeakerSetXml;
}

rSoundSpeakerSetXml::~rSoundSpeakerSetXml() {
    if (mpDirectionalCurve[0] != nullptr) {
        mpDirectionalCurve[0]->cResource::release();
        mpDirectionalCurve[0] = nullptr;
    }
    if (mpDirectionalCurve[1] != nullptr) {
        mpDirectionalCurve[1]->cResource::release();
        mpDirectionalCurve[1] = nullptr;
    }
    if (mpDirectionalCurve[2] != nullptr) {
        mpDirectionalCurve[2]->cResource::release();
        mpDirectionalCurve[2] = nullptr;
    }
    if (mpDirectionalCurve[3] != nullptr) {
        mpDirectionalCurve[3]->cResource::release();
        mpDirectionalCurve[3] = nullptr;
    }
    if (mpDirectionalCurve[4] != nullptr) {
        mpDirectionalCurve[4]->cResource::release();
        mpDirectionalCurve[4] = nullptr;
    }
    if (mpDirectionalCurve[5] == nullptr) {
        return;
    }
    mpDirectionalCurve[5]->cResource::release();
    mpDirectionalCurve[5] = nullptr;
}

MtUI* rSoundSpeakerSetXml::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rSoundSpeakerSetXml::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCoordinate", &mCoordinate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeakerSetting", &mSpeakerSetting, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeakerPosition", &mSpeakerPosition[0], 32u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeakerOrientation", &mSpeakerOrientation[0], 32u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDirectionalCurve", "resource", static_cast<void*>(&mpDirectionalCurve[0]), 32u, 6u);
}

bool rSoundSpeakerSetXml::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeXML(in, "SoundSpeakrerSet", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) != nullptr;
}

bool rSoundSpeakerSetXml::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeXML(out, "SoundSpeakerSet", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO);
}

MtVector4 rSoundSpeakerSetXml::getPositionAndIntensity(void* pSpeakerSet, u32 spk_num, const MtMatrix& lmtx, const MtMatrix& smtx, const MtVector3& listenerPos) {
    SpeakerSet* pspk_set = static_cast<SpeakerSet*>(pSpeakerSet);
    if (pspk_set == nullptr) {
        return MtVector4::Identity;
    }
    if (spk_num >= pspk_set->mSpeakerNum) {
        return MtVector4::Identity;
    }
    
    MtVector3 pos = MtVector3::Zero;
    f32 it = 1.0f;
    Speaker& spk = pspk_set->mpSpeaker[spk_num];
    if (spk.mpDirectionalCurve != nullptr) {
        MtMatrix mat;
        MtMatrix rot_mat;
        switch (pspk_set->mCoordinate) {
        case C_LISTENER:
            pos = spk.mPosition;
            rot_mat.setRotateY(spk.mOrientation.y);
            break;
        case C_WORLD:
            pos = MtVector3(spk.mPosition).transform(lmtx);
            rot_mat.setRotateXYZ(spk.mOrientation);
            rot_mat = rot_mat * lmtx;
            break;
        case C_LOCAL:
            mat = smtx * lmtx;
            pos = MtVector3(spk.mPosition).transform(mat);
            rot_mat.setRotateXYZ(spk.mOrientation);
            rot_mat = rot_mat * mat;
            break;
        case C_FIXED_ORIENTATION: {
            MtVector4 offsetPos(smtx.m[3].x - listenerPos.x, smtx.m[3].y - listenerPos.y, smtx.m[3].z - listenerPos.z, 0.0f);
            f32 angle = atan2f(-offsetPos.x, -offsetPos.z);
            mat = smtx * lmtx;
            mat.setRotateY(angle);
            pos = MtVector4(spk.mPosition, 1.0f).transform(mat);
            pos += MtVector3(offsetPos);
            rot_mat.setRotateXYZ(spk.mOrientation);
            rot_mat = rot_mat * mat;
            break;
        }
        }
    
        if (pos.lengthSq() < 1.1920929e-07f) {
            it = 1.0f;
        } else {
            MtVector3 dir = pos.normalize();
            MtVector3 ldir = MtVector3::AxisZ.transformNormal(rot_mat);
            f32 cos_theta = dir.innerProduct(-ldir);
            it = getDirectionalIntensity(spk.mpDirectionalCurve, cos_theta);
        }
    }
    
    switch (pspk_set->mCoordinate) {
    case C_LISTENER:
        pos = MtVector3(-spk.mPosition.x, spk.mPosition.y, -spk.mPosition.z);
        break;
    case C_FIXED_ORIENTATION: {
        MtMatrix mat;
        MtVector4 offsetPos(smtx.m[3].x - listenerPos.x, smtx.m[3].y - listenerPos.y, smtx.m[3].z - listenerPos.z, 0.0f);
        f32 angle = atan2f(offsetPos.x, offsetPos.z);
        mat = smtx * lmtx;
        mat.setRotateY(angle);
        pos = MtVector3(spk.mPosition).transform(mat);
        pos += MtVector3(offsetPos);
        break;
    }
    case C_WORLD:
        pos = spk.mPosition;
        break;
    case C_LOCAL:
        pos = MtVector3(spk.mPosition).transform(smtx);
        break;
    }
    
    return MtVector4(pos, it);
}

f32 rSoundSpeakerSetXml::getDirectionalIntensity(rSoundSpeakerSetXml::DirectionalCurve* pCurve, f32 cos_theta) {
    if (cos_theta >= 1.0f) {
        return pCurve->mZeroRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mZeroRadianValue / 20.0f);
    }
    if (cos_theta <= -1.0f) {
        return pCurve->mPiRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mPiRadianValue / 20.0f);
    }
    DirectionalCurveElement* pElem = pCurve->mpElement;
    u32 num = pCurve->mElementNum;
    f32 as = acosf(cos_theta) / 3.14159265f;
    if (as <= 0.0f) {
        return pCurve->mZeroRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mZeroRadianValue / 20.0f);
    }
    if (as >= 1.0f) {
        return pCurve->mPiRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mPiRadianValue / 20.0f);
    }
    f32 a0 = 0.0f;
    f32 a1 = 1.0f;
    f32 v0 = pCurve->mZeroRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mZeroRadianValue / 20.0f);
    f32 v1 = pCurve->mPiRadianValue <= -96.0f ? 0.0f : powf(10.0f, pCurve->mPiRadianValue / 20.0f);
    for (u32 i = 0; i < num; i++) {
            f32 a = pElem->mAngle;
    f32 v = pElem->mValue <= -96.0f ? 0.0f : powf(10.0f, pElem->mValue / 20.0f);
    pElem++;
        if (a > as) {
            a1 = a;
            v1 = v;
            break;
        }
        a0 = a;
        v0 = v;
    }
    f32 t = (as - a0) / (a1 - a0);
    return v0 + t * (v1 - v0);
}

const MtDTI& rSoundSpeakerSetXml::getDTI() const {
    return rSoundSpeakerSetXml::DTI;
}

MT_CTSTR rSoundSpeakerSetXml::getExt() const {
    return "sssr.xml";
}

inline void* rSoundSpeakerSetXml::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundSpeakerSetXml::DTI)->memAlloc(sz, align, ::rSoundSpeakerSetXml::DTI.getID());
}

inline rSoundSpeakerSetXml::rSoundSpeakerSetXml() {
    mAttr = ATTR_SAVEABLE | ATTR_CREATABLE;
    mCoordinate = C_LISTENER;
    mSpeakerSetting = SP_NONE;
    for (u32 i = 0; i < mMaxSpeakerNum; i++) {
        mSpeakerPosition[i] = MtVector3::Zero;
        mSpeakerOrientation[i] = MtVector3::Zero;
        mpDirectionalCurve[i] = nullptr;
    }
}

