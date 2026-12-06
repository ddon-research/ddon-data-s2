// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rRagdoll.h"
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
    DDON_STUB("rRagdoll::~rRagdoll")
    /* stub */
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

__attribute__((weak)) bool rRagdoll::saveCore(MtDataWriter& writer) {
    DDON_STUB("rRagdoll::saveCore")
    return {};
}

__attribute__((weak)) bool rRagdoll::loadCore(MtDataReader& reader) {
    DDON_STUB("rRagdoll::loadCore")
    return {};
}

__attribute__((weak)) void rRagdoll::clear() {
    DDON_STUB("rRagdoll::clear")
    /* stub */
}

inline rRagdoll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRagdoll::MyDTI rRagdoll::DTI("rRagdoll", &::rRigidBody::DTI, 256ul, 0u, 0u);

__attribute__((weak)) MtObject* rRagdoll::MyDTI::newInstance() const {
    DDON_STUB("rRagdoll::MyDTI::newInstance")
    return nullptr;
}

