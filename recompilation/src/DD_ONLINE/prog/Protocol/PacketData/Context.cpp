// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Context.h"
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Common.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "Pawn.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataVector3::MyDTI::newInstance() const {
    return new (16u) CDataVector3;
}

void CDataVector3::operator delete(void* p_addr) {
    CDataVector3::getAllocator()->memFree(p_addr);
}

MtObject* CDataNetPos::MyDTI::newInstance() const {
    return new (16u) CDataNetPos;
}

void CDataNetPos::operator delete(void* p_addr) {
    CDataNetPos::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextCrestData::MyDTI::newInstance() const {
    return new (16u) CDataContextCrestData;
}

void* CDataContextCrestData::operator new(size_t sz, u32 align) {
    return CDataContextCrestData::getAllocator()->memAlloc(sz, align, CDataContextCrestData::DTI.getID());
}

void CDataContextCrestData::operator delete(void* p_addr) {
    CDataContextCrestData::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextEquipData::MyDTI::newInstance() const {
    return new (16u) CDataContextEquipData;
}

void* CDataContextEquipData::operator new(size_t sz, u32 align) {
    return CDataContextEquipData::getAllocator()->memAlloc(sz, align, CDataContextEquipData::DTI.getID());
}

void CDataContextEquipData::operator delete(void* p_addr) {
    CDataContextEquipData::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextEquipJobItemData::MyDTI::newInstance() const {
    return new (16u) CDataContextEquipJobItemData;
}

void* CDataContextEquipJobItemData::operator new(size_t sz, u32 align) {
    return CDataContextEquipJobItemData::getAllocator()->memAlloc(sz, align, CDataContextEquipJobItemData::DTI.getID());
}

void CDataContextEquipJobItemData::operator delete(void* p_addr) {
    CDataContextEquipJobItemData::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextJobData::MyDTI::newInstance() const {
    return new (16u) CDataContextJobData;
}

void* CDataContextJobData::operator new(size_t sz, u32 align) {
    return CDataContextJobData::getAllocator()->memAlloc(sz, align, CDataContextJobData::DTI.getID());
}

void CDataContextJobData::operator delete(void* p_addr) {
    CDataContextJobData::getAllocator()->memFree(p_addr);
}

MtObject* CDataOcdActive::MyDTI::newInstance() const {
    return new (16u) CDataOcdActive;
}

void* CDataOcdActive::operator new(size_t sz, u32 align) {
    return CDataOcdActive::getAllocator()->memAlloc(sz, align, CDataOcdActive::DTI.getID());
}

void CDataOcdActive::operator delete(void* p_addr) {
    CDataOcdActive::getAllocator()->memFree(p_addr);
}

MtObject* CDataOcdImmuneLv::MyDTI::newInstance() const {
    return new (16u) CDataOcdImmuneLv;
}

void* CDataOcdImmuneLv::operator new(size_t sz, u32 align) {
    return CDataOcdImmuneLv::getAllocator()->memAlloc(sz, align, CDataOcdImmuneLv::DTI.getID());
}

void CDataOcdImmuneLv::operator delete(void* p_addr) {
    CDataOcdImmuneLv::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextBase::MyDTI::newInstance() const {
    return new (16u) CDataContextBase;
}

void CDataContextBase::operator delete(void* p_addr) {
    CDataContextBase::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextPlayerInfo::MyDTI::newInstance() const {
    return new (16u) CDataContextPlayerInfo;
}

void CDataContextPlayerInfo::operator delete(void* p_addr) {
    CDataContextPlayerInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextResist::MyDTI::newInstance() const {
    return new (16u) CDataContextResist;
}

void CDataContextResist::operator delete(void* p_addr) {
    CDataContextResist::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextPawnInfo::MyDTI::newInstance() const {
    return new (16u) CDataContextPawnInfo;
}

void CDataContextPawnInfo::operator delete(void* p_addr) {
    CDataContextPawnInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataLobbyContextPlayer::MyDTI::newInstance() const {
    return new (16u) CDataLobbyContextPlayer;
}

void CDataLobbyContextPlayer::operator delete(void* p_addr) {
    CDataLobbyContextPlayer::getAllocator()->memFree(p_addr);
}

MtObject* CDataPartyContextPlayer::MyDTI::newInstance() const {
    return new (16u) CDataPartyContextPlayer;
}

void CDataPartyContextPlayer::operator delete(void* p_addr) {
    CDataPartyContextPlayer::getAllocator()->memFree(p_addr);
}

MtObject* CDataAllContextPlayer::MyDTI::newInstance() const {
    return new (16u) CDataAllContextPlayer;
}

void CDataAllContextPlayer::operator delete(void* p_addr) {
    CDataAllContextPlayer::getAllocator()->memFree(p_addr);
}

MtObject* CDataPartyContextPawn::MyDTI::newInstance() const {
    return new (16u) CDataPartyContextPawn;
}

void CDataPartyContextPawn::operator delete(void* p_addr) {
    CDataPartyContextPawn::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextSetBase::MyDTI::newInstance() const {
    return new (16u) CDataContextSetBase;
}

void CDataContextSetBase::operator delete(void* p_addr) {
    CDataContextSetBase::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextSetAdditional::MyDTI::newInstance() const {
    return new (16u) CDataContextSetAdditional;
}

void CDataContextSetAdditional::operator delete(void* p_addr) {
    CDataContextSetAdditional::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextSetInfo::MyDTI::newInstance() const {
    return new (16u) CDataContextSetInfo;
}

void CDataContextSetInfo::operator delete(void* p_addr) {
    CDataContextSetInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataContextSetInfo::getDTI() const {
    return CDataContextSetInfo::DTI;
}

const MtDTI& CDataContextSetAdditional::getDTI() const {
    return CDataContextSetAdditional::DTI;
}

const MtDTI& CDataPartyContextPawn::getDTI() const {
    return CDataPartyContextPawn::DTI;
}

const MtDTI& CDataContextBase::getDTI() const {
    return CDataContextBase::DTI;
}

const MtDTI& CDataContextPlayerInfo::getDTI() const {
    return CDataContextPlayerInfo::DTI;
}

const MtDTI& CDataContextPawnInfo::getDTI() const {
    return CDataContextPawnInfo::DTI;
}

const MtDTI& CDataAllContextPlayer::getDTI() const {
    return CDataAllContextPlayer::DTI;
}

const MtDTI& CDataPartyContextPlayer::getDTI() const {
    return CDataPartyContextPlayer::DTI;
}

const MtDTI& CDataLobbyContextPlayer::getDTI() const {
    return CDataLobbyContextPlayer::DTI;
}

const MtDTI& CDataContextSetBase::getDTI() const {
    return CDataContextSetBase::DTI;
}

CDataPartyContextPawn::CDataPartyContextPawn() {
}

CDataAllContextPlayer::CDataAllContextPlayer() {
}

CDataPartyContextPlayer::CDataPartyContextPlayer() {
}

const MtDTI& CDataContextResist::getDTI() const {
    return CDataContextResist::DTI;
}

const MtDTI& CDataOcdImmuneLv::getDTI() const {
    return CDataOcdImmuneLv::DTI;
}

const MtDTI& CDataOcdActive::getDTI() const {
    return CDataOcdActive::DTI;
}

const MtDTI& CDataContextJobData::getDTI() const {
    return CDataContextJobData::DTI;
}

const MtDTI& CDataContextEquipJobItemData::getDTI() const {
    return CDataContextEquipJobItemData::DTI;
}

const MtDTI& CDataContextEquipData::getDTI() const {
    return CDataContextEquipData::DTI;
}

const MtDTI& CDataContextCrestData::getDTI() const {
    return CDataContextCrestData::DTI;
}

const MtDTI& CDataNetPos::getDTI() const {
    return CDataNetPos::DTI;
}

const MtDTI& CDataVector3::getDTI() const {
    return CDataVector3::DTI;
}

inline CDataVector3::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataVector3::MyDTI CDataVector3::DTI("CDataVector3", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataNetPos::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataNetPos::MyDTI CDataNetPos::DTI("CDataNetPos", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataContextCrestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextCrestData::MyDTI CDataContextCrestData::DTI("CDataContextCrestData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContextEquipData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextEquipData::MyDTI CDataContextEquipData::DTI("CDataContextEquipData", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataContextEquipJobItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextEquipJobItemData::MyDTI CDataContextEquipJobItemData::DTI("CDataContextEquipJobItemData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContextJobData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextJobData::MyDTI CDataContextJobData::DTI("CDataContextJobData", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataOcdActive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOcdActive::MyDTI CDataOcdActive::DTI("CDataOcdActive", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataOcdImmuneLv::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOcdImmuneLv::MyDTI CDataOcdImmuneLv::DTI("CDataOcdImmuneLv", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContextBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextBase::MyDTI CDataContextBase::DTI("CDataContextBase", &::CPacketDataBase::DTI, 296ul, 0u, 0u);

inline CDataContextPlayerInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextPlayerInfo::MyDTI CDataContextPlayerInfo::DTI("CDataContextPlayerInfo", &::CPacketDataBase::DTI, 360ul, 0u, 0u);

inline CDataContextResist::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextResist::MyDTI CDataContextResist::DTI("CDataContextResist", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataContextPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextPawnInfo::MyDTI CDataContextPawnInfo::DTI("CDataContextPawnInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataLobbyContextPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLobbyContextPlayer::MyDTI CDataLobbyContextPlayer::DTI("CDataLobbyContextPlayer", &::CPacketDataBase::DTI, 800ul, 0u, 0u);

inline CDataPartyContextPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyContextPlayer::MyDTI CDataPartyContextPlayer::DTI("CDataPartyContextPlayer", &::CPacketDataBase::DTI, 840ul, 0u, 0u);

inline CDataAllContextPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAllContextPlayer::MyDTI CDataAllContextPlayer::DTI("CDataAllContextPlayer", &::CPacketDataBase::DTI, 840ul, 0u, 0u);

inline CDataPartyContextPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyContextPawn::MyDTI CDataPartyContextPawn::DTI("CDataPartyContextPawn", &::CPacketDataBase::DTI, 880ul, 0u, 0u);

inline CDataContextSetBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextSetBase::MyDTI CDataContextSetBase::DTI("CDataContextSetBase", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataContextSetAdditional::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextSetAdditional::MyDTI CDataContextSetAdditional::DTI("CDataContextSetAdditional", &::CPacketDataBase::DTI, 752ul, 0u, 0u);

inline CDataContextSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextSetInfo::MyDTI CDataContextSetInfo::DTI("CDataContextSetInfo", &::CPacketDataBase::DTI, 792ul, 0u, 0u);

