// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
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

const MtDTI& CDataDebugEnemySetPresetReq::getDTI() const {
    return CDataDebugEnemySetPresetReq::DTI;
}

inline CDataDebugEnemySetPresetReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDebugEnemySetPresetReq::MyDTI CDataDebugEnemySetPresetReq::DTI("CDataDebugEnemySetPresetReq", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* CDataDebugEnemySetPresetReq::MyDTI::newInstance() const {
    return new (16u) CDataDebugEnemySetPresetReq;
}

const MtDTI& CDataNamedEnemyParamClient::getDTI() const {
    return CDataNamedEnemyParamClient::DTI;
}

void* CDataNamedEnemyParamClient::operator new(size_t sz, u32 align) {
    return CDataNamedEnemyParamClient::getAllocator()->memAlloc(sz, align, CDataNamedEnemyParamClient::DTI.getID());
}

__attribute__((weak)) void CDataNamedEnemyParamClient::operator delete(void* p_addr) {
    CDataNamedEnemyParamClient::getAllocator()->memFree(p_addr);
}

inline CDataNamedEnemyParamClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataNamedEnemyParamClient::MyDTI CDataNamedEnemyParamClient::DTI("CDataNamedEnemyParamClient", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* CDataNamedEnemyParamClient::MyDTI::newInstance() const {
    return new (16u) CDataNamedEnemyParamClient;
}

const MtDTI& CDataTraningRoomEnemyHeader::getDTI() const {
    return CDataTraningRoomEnemyHeader::DTI;
}

void* CDataTraningRoomEnemyHeader::operator new(size_t sz, u32 align) {
    return CDataTraningRoomEnemyHeader::getAllocator()->memAlloc(sz, align, CDataTraningRoomEnemyHeader::DTI.getID());
}

__attribute__((weak)) void CDataTraningRoomEnemyHeader::operator delete(void* p_addr) {
    CDataTraningRoomEnemyHeader::getAllocator()->memFree(p_addr);
}

inline CDataTraningRoomEnemyHeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTraningRoomEnemyHeader::MyDTI CDataTraningRoomEnemyHeader::DTI("CDataTraningRoomEnemyHeader", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* CDataTraningRoomEnemyHeader::MyDTI::newInstance() const {
    return new (16u) CDataTraningRoomEnemyHeader;
}

nEnemy::ENEMY_ID nEnemy::findEnemyEnumID(u32 id) {
    // Approximate from the ELF
    u32 i = 0;
    const nEnemy::EM_BASIC_INFO* p2 = nEnemy::emBaseInfoTbl;
    do {
        if (p2->id == id) {
            return static_cast<nEnemy::ENEMY_ID>(i);
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 385u);
    return nEnemy::EM_INVALID_ID;
}

__attribute__((weak)) bool nEnemy::isEnemyGroup(nEnemy::ENEMY_GROUP grp, nEnemy::ENEMY_ID enemyID) {
    DDON_STUB("nEnemy::isEnemyGroup")
    return {};
}

MT_CTSTR nEnemy::makeAltPath(u32 enemyId, MT_CHAR* path) {
    sprintf(path, "EM%06X", enemyId);
    return path;
}

