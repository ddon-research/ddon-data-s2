// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rISC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rISC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rISC::MyDTI rISC::DTI("rISC", &::cResource::DTI, 336ul, 0u, 0u);

MtObject* rISC::MyDTI::newInstance() const {
    return new (16u) rISC;
}

void rISC::usage() {
}

rISC::~rISC() {
}

bool rISC::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    s32 magic = r.MtDataReader::readS32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 4412233) {
        if (version == 1) {
            r.MtDataReader::read(static_cast<void*>(&mClusterDisp[0]), 64u);
            mIscID = r.MtDataReader::readU32();
            mJoint = r.MtDataReader::readU32();
            u32 enableBack = r.MtDataReader::readU32();
            mEnableBack = enableBack != 0;
            r.MtDataReader::read(static_cast<void*>(&mCam), 80u);
            r.MtDataReader::read(static_cast<void*>(&mJointInvMat), 64u);
            return true;
        }
    }
    return false;
}

bool rISC::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    w.MtDataWriter::writeS32(4412233);
    w.MtDataWriter::writeU32(1u);
    w.MtDataWriter::write(static_cast<const void*>(&mClusterDisp[0]), 64u);
    w.MtDataWriter::writeU32(mIscID);
    w.MtDataWriter::writeU32(mJoint);
    w.MtDataWriter::writeU32(mEnableBack);
    w.MtDataWriter::write(static_cast<const void*>(&mCam), 80u);
    w.MtDataWriter::write(static_cast<const void*>(&mJointInvMat), 64u);
    return true;
}

const MtDTI& rISC::getDTI() const {
    return rISC::DTI;
}

MT_CTSTR rISC::getExt() const {
    return "isc";
}

inline void rISC::init() {
    // unproven
    mIscID = 0;
    mJoint = 0;
    mEnableBack = false;
    mCam = MtOBB(MtVector3(100.0f, 100.0f, 100.0f), MtMatrix::Identity);
    mJointInvMat = MtMatrix::Identity;
    for (u32 i = 0; i < 16; i++) {
        mClusterDisp[i] = 0xffffffff;
    }
}

inline void* rISC::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rISC::DTI.::MtDTI::getID());
}

inline rISC::rISC() {
    setAttribute(ATTR_NATIVE);
    init();
}

