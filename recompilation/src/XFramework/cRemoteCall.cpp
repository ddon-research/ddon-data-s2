// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cRemoteCall.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "nNetworkCoder.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cRemoteCall::getDTI() const {
    return cRemoteCall::DTI;
}

cRemoteCall::cRemoteCall() {
    mAttribute = 0;
}

void cRemoteCall::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAttribute", &mAttribute, 1u, 0u);
}

MtUI* cRemoteCall::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cRemoteCall::serialize(MtStream& queue) {
    MtSerializer sr(65536);
    sr.serializeBinary(queue, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(nullptr));
}

void cRemoteCall::deserialize(MtStream& queue) {
    MtSerializer sr(65536);
    sr.deserializeBinary(queue, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE);
}

void cRemoteCall::writeOut(MtStream& out, cRemoteCall& call) {
    {
            nNetwork::Coder cod(out);
            cod.writeU32(call.getDTI().getID());
        }
        if (call.getAttribute() & ATTR_USE_SEREALIZER) {
            MtSerializer sr(0x10000);
            sr.serializeBinary(out, 0, &call, MtSerializer::MODE_STATE, nullptr);
        } else if (call.getAttribute() & ATTR_USE_DEADCOPY) {
            deadcopy(out, call);
        } else {
            call.serialize(out);
        }
}

cRemoteCall* cRemoteCall::newInstance(MtStream& in) {
    u32 dti;
    {
        nNetwork::Decoder dec(in);
        dti = dec.readU32();
    }
    const MtDTI* pdti = MtDTI::from(dti);
    if (pdti == nullptr) {
        return nullptr;
    }
    cRemoteCall* pRpc = static_cast<cRemoteCall*>(pdti->newInstance());
    if (pRpc == nullptr) {
        return nullptr;
    }
    if (pRpc->getAttribute() & ATTR_USE_SEREALIZER) {
        MtSerializer sr(0x10000);
        sr.deserializeBinary(in, 0, pRpc, MtSerializer::MODE_STATE);
    } else if (pRpc->getAttribute() & ATTR_USE_DEADCOPY) {
        deadcopy(*pRpc, in);
    } else {
        pRpc->deserialize(in);
    }
    return pRpc;
}

inline cRemoteCall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRemoteCall::MyDTI cRemoteCall::DTI("cRemoteCall", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cRemoteCall::MyDTI::newInstance() const {
    return new (16u) cRemoteCall;
}

inline void cRemoteCall::deadcopy(MtStream& dst, cRemoteCall& src) {
    u8 buffer[1024];
    u32 size = src.getDTI().getSize();
    memcpy(buffer, &src, size);
    MtObject* pInit = src.getDTI().newInstance();
    for (u32 i = 0; i < size; i++) {
        buffer[i] ^= reinterpret_cast<const u8*>(pInit)[i];
    }
    delete pInit;
    dst.write(buffer, size);
}

inline void cRemoteCall::deadcopy(cRemoteCall& dst, MtStream& src) {
    u8 buffer[1024];
    u32 size = dst.getDTI().getSize();
    src.read(buffer, size);
    for (u32 i = 0; i < size; i++) {
        reinterpret_cast<u8*>(&dst)[i] ^= buffer[i];
    }
}

