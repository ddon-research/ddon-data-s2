// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsLookAtEyeball.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "rConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rCnsLookAtEyeball::getDTI() const {
    return rCnsLookAtEyeball::DTI;
}

rCnsLookAtEyeball::~rCnsLookAtEyeball() {
}

MT_CTSTR rCnsLookAtEyeball::getExt() const {
    return "eye";
}

void rCnsLookAtEyeball::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJointNo", &mTargetJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mREyeJointNo", &mREyeJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLEyeJointNo", &mLEyeJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotLimitInside", &mRotLimitInside, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotLimitOutside", &mRotLimitOutside, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotLimitUp", &mRotLimitUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotLimitDown", &mRotLimitDown, 0u, 0u);
}

bool rCnsLookAtEyeball::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x455945) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mTargetPos), 12u);
            r.MtDataReader::read(static_cast<void*>(&mTargetJointNo), 4u);
            r.MtDataReader::read(static_cast<void*>(&mREyeJointNo), 4u);
            r.MtDataReader::read(static_cast<void*>(&mLEyeJointNo), 4u);
            r.MtDataReader::read(static_cast<void*>(&mRotLimitInside), 4u);
            r.MtDataReader::read(static_cast<void*>(&mRotLimitOutside), 4u);
            r.MtDataReader::read(static_cast<void*>(&mRotLimitUp), 4u);
            r.MtDataReader::read(static_cast<void*>(&mRotLimitDown), 4u);
            return true;
        }
    }
    return false;
}

bool rCnsLookAtEyeball::save(MtStream& out) {
    return false;
}

void rCnsLookAtEyeball::clear() {
    mTargetPos.x = 0.0f;
    mTargetPos.y = 0.0f;
    mTargetPos.z = 0.0f;
    mTargetJointNo = 255;
    mREyeJointNo = 255;
    mLEyeJointNo = 255;
    mRotLimitInside = 180.0f;
    mRotLimitOutside = 180.0f;
    mRotLimitUp = 180.0f;
    mRotLimitDown = 180.0f;
}

inline rCnsLookAtEyeball::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsLookAtEyeball::MyDTI rCnsLookAtEyeball::DTI("rCnsLookAtEyeball", &::rConstraint::DTI, 160ul, 0u, 0u);

MtObject* rCnsLookAtEyeball::MyDTI::newInstance() const {
    return new (16u) rCnsLookAtEyeball;
}

