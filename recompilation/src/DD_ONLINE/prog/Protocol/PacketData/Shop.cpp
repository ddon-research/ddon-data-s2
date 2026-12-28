// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Shop.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataGoodsParam::MyDTI::newInstance() const {
    return new (16u) CDataGoodsParam;
}

void* CDataGoodsParam::operator new(size_t sz, u32 align) {
    return CDataGoodsParam::getAllocator()->memAlloc(sz, align, CDataGoodsParam::DTI.getID());
}

void CDataGoodsParam::operator delete(void* p_addr) {
    CDataGoodsParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataShopParam::MyDTI::newInstance() const {
    return new (16u) CDataShopParam;
}

MtObject* CDataInnParam::MyDTI::newInstance() const {
    return new (16u) CDataInnParam;
}

MtObject* CDataJobValueShopItemMaster::MyDTI::newInstance() const {
    return new (16u) CDataJobValueShopItemMaster;
}

const MtDTI& CDataJobValueShopItemMaster::getDTI() const {
    return CDataJobValueShopItemMaster::DTI;
}

const MtDTI& CDataInnParam::getDTI() const {
    return CDataInnParam::DTI;
}

const MtDTI& CDataShopParam::getDTI() const {
    return CDataShopParam::DTI;
}

const MtDTI& CDataGoodsParam::getDTI() const {
    return CDataGoodsParam::DTI;
}

inline CDataGoodsParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGoodsParam::MyDTI CDataGoodsParam::DTI("CDataGoodsParam", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataShopParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataShopParam::MyDTI CDataShopParam::DTI("CDataShopParam", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataInnParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataInnParam::MyDTI CDataInnParam::DTI("CDataInnParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataJobValueShopItemMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobValueShopItemMaster::MyDTI CDataJobValueShopItemMaster::DTI("CDataJobValueShopItemMaster", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

