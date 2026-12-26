// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rRagdoll.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "rRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rRagdoll::getDTI() const {
    return rRagdoll::DTI;
}

rRagdoll::~rRagdoll() {
    memset(&mHeader, 0, 48ul);
    if (mBuffer != nullptr) {
        MtMemoryAllocator::getAllocator(rRagdoll::DTI)->memFree(static_cast<void*>(mBuffer));
        mBuffer = nullptr;
    }
    mJoint = nullptr;
    mRigidBody = nullptr;
    this->rRigidBody::clear();
}

MT_CTSTR rRagdoll::getExt() const {
    return "rdd";
}

bool rRagdoll::save(MtStream& output) {
    MtDataWriter writer(output, 4096u, 4096u);
    return saveCore(writer);
}

bool rRagdoll::load(MtStream& input) {
    clear();
    if (input.getLength() != 0) {
        MtDataReader reader(input, 4096u);
        return loadCore(reader);
    } else {
        return false;
    }
}

bool rRagdoll::saveCore(MtDataWriter& writer) {
    HEADER header = mHeader;
    header.SupportPolygon.Vertex = nullptr;
    writer.writeFormat(&header, "dd,{16,8,8}{16,16}dd,dd", 1);
    for (u32 i = 0; i < mHeader.NumRigidBody; i++) {
        writer.writeFormat(&mRigidBody[i], "d{8,8,8,8}dd", 1);
    }
    for (u32 i = 0; i < mHeader.NumJoint; i++) {
        writer.writeFormat(&mJoint[i], "ddd,dddd,d,dddd,ddd,d,ddd,{8,8,8,8}", 1);
    }
    for (u32 i = 0; i < mHeader.NumJoint * mHeader.NumLimitGroup; i++) {
        writer.writeFormat(&mLimit[i], "dddd,ddd,d,ddd,d", 1);
    }
    for (u32 i = 0; i < mHeader.SupportPolygon.NumVertex; i++) {
        writer.writeFormat(&mHeader.SupportPolygon.Vertex[i], "ddd,d", 1);
    }
    return rRigidBody::saveCore(writer);
}

bool rRagdoll::loadCore(MtDataReader& reader) {
    reader.read(&mHeader, sizeof(mHeader));
    if (mHeader.Magic != 0x444452) {
        return false;
    }
    if (mHeader.Version != 0x77cfb314) {
        return false;
    }
    u32 size = sizeof(RIGID_BODY) * mHeader.NumRigidBody + sizeof(JOINT) * mHeader.NumJoint + sizeof(LIMIT) * mHeader.NumLimitGroup * mHeader.NumJoint + sizeof(SUPPORT_POLYGON::VERTEX) * mHeader.SupportPolygon.NumVertex;
    mBuffer = static_cast<BYTE*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(size, 16));
    reader.read(mBuffer, size);
    mRigidBody = reinterpret_cast<RIGID_BODY*>(mBuffer);
    mJoint = reinterpret_cast<JOINT*>(mRigidBody + mHeader.NumRigidBody);
    mLimit = reinterpret_cast<LIMIT*>(mJoint + mHeader.NumJoint);
    mHeader.SupportPolygon.Vertex = reinterpret_cast<SUPPORT_POLYGON::VERTEX*>(mLimit + mHeader.NumJoint * mHeader.NumLimitGroup);
    return rRigidBody::loadCore(reader);
}

void rRagdoll::clear() {
    memset(&mHeader, 0, 48ul);
    if (mBuffer != nullptr) {
        MtMemoryAllocator::getAllocator(rRagdoll::DTI)->memFree(static_cast<void*>(mBuffer));
        mBuffer = nullptr;
    }
    mJoint = nullptr;
    mRigidBody = nullptr;
    this->rRigidBody::clear();
}

inline rRagdoll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRagdoll::MyDTI rRagdoll::DTI("rRagdoll", &::rRigidBody::DTI, 256ul, 0u, 0u);

MtObject* rRagdoll::MyDTI::newInstance() const {
    return new (16u) rRagdoll;
}

inline void* rRagdoll::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rRagdoll::DTI.::MtDTI::getID());
}

inline rRagdoll::rRagdoll() {
    // unproven
    setAttribute(16u);
    mBuffer = nullptr;
    clear();
}

