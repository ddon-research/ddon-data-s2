// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Enemy.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#include "../../nEnemyID.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataNamedEnemyParamClient::MyDTI::newInstance() const {
    return new (16u) CDataNamedEnemyParamClient;
}

void* CDataNamedEnemyParamClient::operator new(size_t sz, u32 align) {
    return CDataNamedEnemyParamClient::getAllocator()->memAlloc(sz, align, CDataNamedEnemyParamClient::DTI.getID());
}

void CDataNamedEnemyParamClient::operator delete(void* p_addr) {
    CDataNamedEnemyParamClient::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetEnemyData::MyDTI::newInstance() const {
    return new (16u) CDataSetEnemyData;
}

MtObject* CDataInfectionParam::MyDTI::newInstance() const {
    return new (16u) CDataInfectionParam;
}

MtObject* CDataTraningRoomEnemyHeader::MyDTI::newInstance() const {
    return new (16u) CDataTraningRoomEnemyHeader;
}

void* CDataTraningRoomEnemyHeader::operator new(size_t sz, u32 align) {
    return CDataTraningRoomEnemyHeader::getAllocator()->memAlloc(sz, align, CDataTraningRoomEnemyHeader::DTI.getID());
}

void CDataTraningRoomEnemyHeader::operator delete(void* p_addr) {
    CDataTraningRoomEnemyHeader::getAllocator()->memFree(p_addr);
}

MtObject* CDataDebugEnemySetPresetReq::MyDTI::newInstance() const {
    return new (16u) CDataDebugEnemySetPresetReq;
}

const MtDTI& CDataDebugEnemySetPresetReq::getDTI() const {
    return CDataDebugEnemySetPresetReq::DTI;
}

const MtDTI& CDataInfectionParam::getDTI() const {
    return CDataInfectionParam::DTI;
}

const MtDTI& CDataSetEnemyData::getDTI() const {
    return CDataSetEnemyData::DTI;
}

inline CDataNamedEnemyParamClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataNamedEnemyParamClient::MyDTI CDataNamedEnemyParamClient::DTI("CDataNamedEnemyParamClient", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataSetEnemyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetEnemyData::MyDTI CDataSetEnemyData::DTI("CDataSetEnemyData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataInfectionParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataInfectionParam::MyDTI CDataInfectionParam::DTI("CDataInfectionParam", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataTraningRoomEnemyHeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTraningRoomEnemyHeader::MyDTI CDataTraningRoomEnemyHeader::DTI("CDataTraningRoomEnemyHeader", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataDebugEnemySetPresetReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDebugEnemySetPresetReq::MyDTI CDataDebugEnemySetPresetReq::DTI("CDataDebugEnemySetPresetReq", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

