// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Orb.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CDataOrbGainStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbGainStatus::MyDTI CDataOrbGainStatus::DTI("CDataOrbGainStatus", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* CDataOrbGainStatus::MyDTI::newInstance() const {
    return new (16u) CDataOrbGainStatus;
}

const MtDTI& CDataOrbGainStatus::getDTI() const {
    return CDataOrbGainStatus::DTI;
}

