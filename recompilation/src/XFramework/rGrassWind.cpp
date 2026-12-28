// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rGrassWind.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cResource.h"
#include "cUnit.h"
#include "uGrassWind.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rGrassWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrassWind::MyDTI rGrassWind::DTI("rGrassWind", &::cResource::DTI, 160ul, 0u, 0u);

inline rGrassWind::cParamSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrassWind::cParamSet::MyDTI rGrassWind::cParamSet::DTI("rGrassWind::cParamSet", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* rGrassWind::MyDTI::newInstance() const {
    void* t0 = MtMemoryAllocator::getAllocator(rGrassWind::DTI)->memAlloc(sizeof(rGrassWind), 16u, rGrassWind::DTI.getID());
    return new (t0) rGrassWind;
}

MtObject* rGrassWind::cParamSet::MyDTI::newInstance() const {
    return new (16u) cParamSet(nullptr);
}

rGrassWind::~rGrassWind() {
    for (u32 t1 = 0u; t1 < mParamSetArray.length(); t1++) {
        MtObject* t0 = mParamSetArray.getBuffer()[t1];
        if (t0 != nullptr) {
            delete t0;
        }
    }
    mParamSetArray.clear(true);
}

void rGrassWind::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxFrame", &mMaxFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDTI", &mDTI, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLoop", &mLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAutoDeath", &mAutoDeath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParamSetArray", static_cast<MtObject*>(&mParamSetArray), 0u, 0u);
}

MtUI* rGrassWind::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rGrassWind::load(MtStream& in) {
    HEADER head;
    head.magic = HEADER_MAGIC;
    head.version = DATA_VERSION;
    in.read(&head, sizeof(HEADER));
    if (head.magic != HEADER_MAGIC || head.version != DATA_VERSION) {
        return false;
    }
    in.read(&mDTI, sizeof(u32));
    in.read(&mMaxFrame, sizeof(u32));
    in.read(&mPriority, sizeof(u32));
    in.read(&mLoop, sizeof(bool));
    in.read(&mAutoDeath, sizeof(bool));
    u32 length = 0;
    in.read(&length, sizeof(u32));
    for (u32 i = 0; i < length; i++) {
        cParamSet* p_params = new (16u) cParamSet(nullptr);
        p_params->load(in);
        mParamSetArray.add(p_params);
    }
    return true;
}

bool rGrassWind::save(MtStream& out) {
    HEADER head;
    head.magic = HEADER_MAGIC;
    head.version = DATA_VERSION;
    head.dummy = 0;
    out.write(&head, sizeof(HEADER));
    out.write(&mDTI, sizeof(u32));
    out.write(&mMaxFrame, sizeof(u32));
    out.write(&mPriority, sizeof(u32));
    out.write(&mLoop, sizeof(bool));
    out.write(&mAutoDeath, sizeof(bool));
    u32 length = 0;
    for (u32 i = 0; i < mParamSetArray.length(); i++) {
        cParamSet* p_params = static_cast<cParamSet*>(mParamSetArray.getBuffer()[i]);
        length += p_params->isEnable();
    }
    out.write(&length, sizeof(u32));
    for (u32 i = 0; i < mParamSetArray.length(); i++) {
        cParamSet* p_params = static_cast<cParamSet*>(mParamSetArray.getBuffer()[i]);
        if (p_params->isEnable()) {
            p_params->save(out);
        }
    }
    return true;
}

rGrassWind::cParamSet::~cParamSet() {
    if (mpParams == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rGrassWind::cParamSet::DTI)->memFree(static_cast<void*>(mpParams));
    mpParams = nullptr;
}

void rGrassWind::cParamSet::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParamNum", &mParamNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMax", &mMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMin", &mMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "reinterpret_cast<u32*>(mpParams)", &mpParams->mKey, 32u, mParamNum);
}

MtUI* rGrassWind::cParamSet::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool rGrassWind::cParamSet::save(MtStream& out) {
    u32 name_length = static_cast<u32>(strlen(mName.ptr()));
    out.write(&name_length, sizeof(u32));
    out.write(mName.ptr(), name_length + 1);
    out.write(&mMax, sizeof(f32));
    out.write(&mMin, sizeof(f32));
    out.write(&mParamNum, sizeof(u32));
    if (mParamNum != 0) {
        out.write(mpParams, static_cast<u32>(sizeof(cParams)) * mParamNum);
    }
    return true;
}

bool rGrassWind::cParamSet::load(MtStream& in) {
    MT_CHAR tmp[256];
    u32 length;
    in.read(&length, sizeof(u32));
    in.read(tmp, length + 1);
    mName = MtString(tmp);
    in.read(&mMax, sizeof(f32));
    in.read(&mMin, sizeof(f32));
    in.read(&mParamNum, sizeof(u32));
    mpParams = static_cast<cParams*>(MtMemoryAllocator::getAllocator(cParamSet::DTI)->memAlloc(sizeof(cParams) * mParamNum, 16u));
    if (mParamNum != 0) {
        in.read(mpParams, static_cast<u32>(sizeof(cParams)) * mParamNum);
    }
    return true;
}

f32 rGrassWind::cParamSet::getValue(f32 frame) {
    u32 param_no = seekFrame(0, static_cast<u32>(frame));
    return getValue(param_no, frame);
}

rGrassWind::cParamSetSync::cParamSetSync() {
    mpResource = nullptr;
    mpUnit = nullptr;
    mCurrentFrame = 0.0f;
}

rGrassWind::cParamSetSync::~cParamSetSync() {
}

void rGrassWind::cParamSetSync::play(f32 dt) {
    if (mpResource == nullptr || mpUnit == nullptr) {
        return;
    }
    if (mpResource->getMaxFrame() > mCurrentFrame) {
        mCurrentFrame += dt;
    }
    for (u32 i = 0; i < mPropNum; i++) {
        cParamSet* p_params = mProps[i].mpParams;
        f32 param = p_params->getValue(mCurrentFrame) * (p_params->getMax() - p_params->getMin()) + p_params->getMin();
        mProps[i].mProp.setF32(param);
    }
    if (mpResource->getMaxFrame() <= mCurrentFrame) {
        if (mpResource->getAutoDeath()) {
            mpUnit->kill();
        }
        if (mpResource->getLoop()) {
            mCurrentFrame = 0.0f;
        }
    }
}

void rGrassWind::cParamSetSync::synchronization(cUnit* p_unit, rGrassWind* p_resource) {
    if (p_unit != nullptr && p_resource != nullptr) {
        mPropNum = 0;
        MtArray* p_array = p_resource->getArray();
        bool mask[128];
        memset(mask, 0, sizeof(mask));
        MtPropertyList s;
        p_unit->createProperty(s);
        for (MtPropertyList::Iterator it = s.begin(); it; ++it) {
            MtProperty* p_prop = it;
            if (p_prop->getType() == MtProperty::TYPE_CLASS) {
                MtObject* pClass = p_prop->getClass();
                if (pClass != nullptr) {
                    pClass->createProperty(s);
                }
            }
        }
        for (MtPropertyList::Iterator it = s.begin(); it; ++it) {
            MtProperty* p_prop = it;
            if (p_prop->getType() == MtProperty::TYPE_F32 && (p_prop->getAttr() & (MtProperty::ATTR_READONLY | MtProperty::ATTR_EVENT)) == 0) {
                for (u32 i = 0; i < p_array->length(); i++) {
                    rGrassWind::cParamSet* p_params = static_cast<rGrassWind::cParamSet*>(p_array->at(i));
                    if (!mask[i] && strcmp(p_params->getName(), p_prop->getName()) == 0) {
                        mask[i] = true;
                        mProps[mPropNum].mProp = *p_prop;
                        mProps[mPropNum].mpParams = p_params;
                        mPropNum++;
                    }
                }
            }
        }
        mpResource = p_resource;
        mpUnit = p_unit;
    }
}

const MtDTI& rGrassWind::getDTI() const {
    return rGrassWind::DTI;
}

MT_CTSTR rGrassWind::getExt() const {
    return "grw";
}

const MtDTI& rGrassWind::cParamSet::getDTI() const {
    return rGrassWind::cParamSet::DTI;
}

bool rGrassWind::cParamSet::isEnable() const {
    return true;
}

inline rGrassWind::rGrassWind() {
    setAttribute(18u);
    mPriority = 127u;
    mMaxFrame = 100u;
    mDTI = uGrassWindDirection::DTI.getID();
    mLoop = false;
    mAutoDeath = false;
}

inline f32 rGrassWind::cParamSet::getValue(u32 param_no, f32 frame) {
    // unproven
    if (mParamNum == 0) {
        return 0.0f;
    }
    if (param_no >= mParamNum) {
        return mpParams[mParamNum - 1].getValue();
    }
    cParams* p_param = &mpParams[param_no];
    if (p_param[0].getFrameNo() > static_cast<u32>(frame)) {
        return p_param[0].getValue();
    }
    if (param_no + 1 >= mParamNum) {
        return 0.0f;
    }
    f32 rate = (frame - p_param[0].getFrameNo()) / (p_param[1].getFrameNo() - p_param[0].getFrameNo());
    return p_param[0].getValue() + rate * (p_param[1].getValue() - p_param[0].getValue());
}

inline u32 rGrassWind::cParamSet::seekFrame(u32 begin_param_no, u32 frame_no) {
    for (u32 i = begin_param_no; i < mParamNum; i++) {
        if (mpParams[i].getFrameNo() > frame_no) {
            return i == 0 ? 0 : i - 1;
        }
    }
    return 0x7fff;
}

