// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rGraphPatch.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nGraphComponent.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rGraphPatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGraphPatch::MyDTI rGraphPatch::DTI("rGraphPatch", &::cResource::DTI, 144ul, 0u, 0u);

u32 rGraphPatch::GRAPH_PATCH_VERSION = 590888;

MtObject* rGraphPatch::MyDTI::newInstance() const {
    return new (16u) rGraphPatch;
}

rGraphPatch::~rGraphPatch() {
    mComponentList.destroyAll();
}

bool rGraphPatch::create() {
    mComponentList.destroyAll();
    return true;
}

__attribute__((weak)) bool rGraphPatch::load(MtStream& in) {
    DDON_STUB("rGraphPatch::load")
    return {};
}

bool rGraphPatch::save(MtStream& out) {
    u32 comp_size = 0;
    u32 conn_size = 0;
    u32 num_of_comp = mComponentList.getNumOfComponent();
    u32 num_of_conn = mComponentList.count(nGraphComponent::Base::EDGE);
    if (num_of_comp == 0) {
        return false;
    }
    for (nGraphComponent::Base* p_comp = mComponentList.getFirst(); p_comp != nullptr; p_comp = mComponentList.getNext(p_comp)) {
        const MtDTI& dti = p_comp->getDTI();
        comp_size += static_cast<u32>(sizeof(Comp)) + dti.getSize();
    }
    for (nGraphComponent::Base* p_comp = mComponentList.getFirst(nGraphComponent::Base::EDGE); p_comp != nullptr; p_comp = mComponentList.getNext(nGraphComponent::Base::EDGE, p_comp)) {
        conn_size += static_cast<u32>(sizeof(Conn));
    }
    mComponentList.rebuildListID();
    u32 total_size = sizeof(Hdr) + comp_size + conn_size;
    MtDataWriter dw(out, total_size, 0x1000);
    Hdr hdr(0x545047, GRAPH_PATCH_VERSION, num_of_comp, num_of_conn);
    hdr.write(dw);
    for (nGraphComponent::Base* p_comp = mComponentList.getFirst(); p_comp != nullptr; p_comp = mComponentList.getNext(p_comp)) {
        const MtDTI& dti = p_comp->getDTI();
        Comp comp(dti.getID());
        comp.write(dw);
        dw.MtDataWriter::write(p_comp, dti.getSize());
    }
    for (nGraphComponent::Base* p_comp = mComponentList.getFirst(nGraphComponent::Base::EDGE); p_comp != nullptr; p_comp = mComponentList.getNext(nGraphComponent::Base::EDGE, p_comp)) {
        nGraphComponent::Edge* p_edge = static_cast<nGraphComponent::Edge*>(p_comp);
        nGraphComponent::Base* p_base0 = p_edge->getObject0();
        nGraphComponent::Port* p_port0 = p_edge->getPort0();
        nGraphComponent::Base* p_base1 = p_edge->getObject1();
        nGraphComponent::Port* p_port1 = p_edge->getPort1();
        if (p_base0 && p_base1 && p_port0 && p_port1) {
            Conn conn(p_base0->getObjectListID(), p_port0->getID(), p_base1->getObjectListID(), p_port1->getID());
            conn.write(dw);
        } else {
            Conn conn;
            conn.write(dw);
        }
    }
    return true;
}

void rGraphPatch::clear() {
    mComponentList.destroyAll();
}

bool rGraphPatch::convert(MtStream& out) {
    return true;
}

const MtDTI& rGraphPatch::getDTI() const {
    return rGraphPatch::DTI;
}

MT_CTSTR rGraphPatch::getExt() const {
    return "gpt";
}

inline void* rGraphPatch::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rGraphPatch::DTI.::MtDTI::getID());
}

inline rGraphPatch::rGraphPatch() {
    setAttribute(ATTR_NATIVE | ATTR_CREATABLE | ATTR_SAVEABLE);
}

