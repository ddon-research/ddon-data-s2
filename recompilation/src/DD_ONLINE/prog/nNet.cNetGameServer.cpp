// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNet.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../generated/shared/Job.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Party.h"
#include "../../generated/shared/nHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CDataClientPartyListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClientPartyListInfo::MyDTI CDataClientPartyListInfo::DTI("CDataClientPartyListInfo", &::CDataPartyListInfo::DTI, 112ul, 0u, 0u);

MtObject* CDataClientPartyListInfo::MyDTI::newInstance() const {
    return new (16u) CDataClientPartyListInfo;
}

const MtDTI& CDataClientPartyListInfo::getDTI() const {
    return CDataClientPartyListInfo::DTI;
}

