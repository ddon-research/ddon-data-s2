// Reconstructed from the game's DWARF debug information.
#include <new>
#include "RaidBoss.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CDataRaidBossRegionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossRegionInfo::MyDTI CDataRaidBossRegionInfo::DTI("CDataRaidBossRegionInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataRaidBossUnitInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossUnitInfo::MyDTI CDataRaidBossUnitInfo::DTI("CDataRaidBossUnitInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataRaidBossUploadInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossUploadInfo::MyDTI CDataRaidBossUploadInfo::DTI("CDataRaidBossUploadInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* CDataRaidBossRegionInfo::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossRegionInfo;
}

void* CDataRaidBossRegionInfo::operator new(size_t sz, u32 align) {
    return CDataRaidBossRegionInfo::getAllocator()->memAlloc(sz, align, CDataRaidBossRegionInfo::DTI.getID());
}

void CDataRaidBossRegionInfo::operator delete(void* p_addr) {
    CDataRaidBossRegionInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataRaidBossUnitInfo::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossUnitInfo;
}

void CDataRaidBossUnitInfo::operator delete(void* p_addr) {
    CDataRaidBossUnitInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataRaidBossUploadInfo::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossUploadInfo;
}

void CDataRaidBossUploadInfo::operator delete(void* p_addr) {
    CDataRaidBossUploadInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataRaidBossUnitInfo::getDTI() const {
    return CDataRaidBossUnitInfo::DTI;
}

const MtDTI& CDataRaidBossUploadInfo::getDTI() const {
    return CDataRaidBossUploadInfo::DTI;
}

const MtDTI& CDataRaidBossRegionInfo::getDTI() const {
    return CDataRaidBossRegionInfo::DTI;
}

