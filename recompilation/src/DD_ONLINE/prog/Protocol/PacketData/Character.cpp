// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Character.h"
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Common.h"
#include "Community.h"
#include "GP.h"
#include "Item.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataEmotionData::MyDTI::newInstance() const {
    return new (16u) CDataEmotionData;
}

MtObject* CDataUnlockEmotion::MyDTI::newInstance() const {
    return new (16u) CDataUnlockEmotion;
}

void* CDataUnlockEmotion::operator new(size_t sz, u32 align) {
    return CDataUnlockEmotion::getAllocator()->memAlloc(sz, align, CDataUnlockEmotion::DTI.getID());
}

void CDataUnlockEmotion::operator delete(void* p_addr) {
    CDataUnlockEmotion::getAllocator()->memFree(p_addr);
}

MtObject* CDataMatchingProfile::MyDTI::newInstance() const {
    return new (16u) CDataMatchingProfile;
}

void CDataMatchingProfile::operator delete(void* p_addr) {
    CDataMatchingProfile::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterSearchParam::MyDTI::newInstance() const {
    return new (16u) CDataCharacterSearchParam;
}

void CDataCharacterSearchParam::operator delete(void* p_addr) {
    CDataCharacterSearchParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataWalletPoint::MyDTI::newInstance() const {
    return new (16u) CDataWalletPoint;
}

void* CDataWalletPoint::operator new(size_t sz, u32 align) {
    return CDataWalletPoint::getAllocator()->memAlloc(sz, align, CDataWalletPoint::DTI.getID());
}

void CDataWalletPoint::operator delete(void* p_addr) {
    CDataWalletPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataUpdateWalletPoint::MyDTI::newInstance() const {
    return new (16u) CDataUpdateWalletPoint;
}

void* CDataUpdateWalletPoint::operator new(size_t sz, u32 align) {
    return CDataUpdateWalletPoint::getAllocator()->memAlloc(sz, align, CDataUpdateWalletPoint::DTI.getID());
}

void CDataUpdateWalletPoint::operator delete(void* p_addr) {
    CDataUpdateWalletPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataWallet::MyDTI::newInstance() const {
    return new (16u) CDataWallet;
}

void CDataWallet::operator delete(void* p_addr) {
    CDataWallet::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterReleaseElement::MyDTI::newInstance() const {
    return new (16u) CDataCharacterReleaseElement;
}

void* CDataCharacterReleaseElement::operator new(size_t sz, u32 align) {
    return CDataCharacterReleaseElement::getAllocator()->memAlloc(sz, align, CDataCharacterReleaseElement::DTI.getID());
}

void CDataCharacterReleaseElement::operator delete(void* p_addr) {
    CDataCharacterReleaseElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterMessage::MyDTI::newInstance() const {
    return new (16u) CDataCharacterMessage;
}

void* CDataCharacterMessage::operator new(size_t sz, u32 align) {
    return CDataCharacterMessage::getAllocator()->memAlloc(sz, align, CDataCharacterMessage::DTI.getID());
}

void CDataCharacterMessage::operator delete(void* p_addr) {
    CDataCharacterMessage::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterMsgSet::MyDTI::newInstance() const {
    return new (16u) CDataCharacterMsgSet;
}

void* CDataCharacterMsgSet::operator new(size_t sz, u32 align) {
    return CDataCharacterMsgSet::getAllocator()->memAlloc(sz, align, CDataCharacterMsgSet::DTI.getID());
}

void CDataCharacterMsgSet::operator delete(void* p_addr) {
    CDataCharacterMsgSet::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterListInfo::MyDTI::newInstance() const {
    return new (16u) CDataCharacterListInfo;
}

void* CDataCharacterListInfo::operator new(size_t sz, u32 align) {
    return CDataCharacterListInfo::getAllocator()->memAlloc(sz, align, CDataCharacterListInfo::DTI.getID());
}

void CDataCharacterListInfo::operator delete(void* p_addr) {
    CDataCharacterListInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataHistoryElement::MyDTI::newInstance() const {
    return new (16u) CDataHistoryElement;
}

void* CDataHistoryElement::operator new(size_t sz, u32 align) {
    return CDataHistoryElement::getAllocator()->memAlloc(sz, align, CDataHistoryElement::DTI.getID());
}

void CDataHistoryElement::operator delete(void* p_addr) {
    CDataHistoryElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataMasterInfo::MyDTI::newInstance() const {
    return new (16u) CDataMasterInfo;
}

void* CDataMasterInfo::operator new(size_t sz, u32 align) {
    return CDataMasterInfo::getAllocator()->memAlloc(sz, align, CDataMasterInfo::DTI.getID());
}

void CDataMasterInfo::operator delete(void* p_addr) {
    CDataMasterInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataItemStorageIndicateNum::MyDTI::newInstance() const {
    return new (16u) CDataItemStorageIndicateNum;
}

void* CDataItemStorageIndicateNum::operator new(size_t sz, u32 align) {
    return CDataItemStorageIndicateNum::getAllocator()->memAlloc(sz, align, CDataItemStorageIndicateNum::DTI.getID());
}

MtObject* CDataCharacterEquipPresetData::MyDTI::newInstance() const {
    return new (16u) CDataCharacterEquipPresetData;
}

MtObject* CDataShortCut::MyDTI::newInstance() const {
    return new (16u) CDataShortCut;
}

void* CDataShortCut::operator new(size_t sz, u32 align) {
    return CDataShortCut::getAllocator()->memAlloc(sz, align, CDataShortCut::DTI.getID());
}

void CDataShortCut::operator delete(void* p_addr) {
    CDataShortCut::getAllocator()->memFree(p_addr);
}

MtObject* CDataCommunicationShortCut::MyDTI::newInstance() const {
    return new (16u) CDataCommunicationShortCut;
}

void* CDataCommunicationShortCut::operator new(size_t sz, u32 align) {
    return CDataCommunicationShortCut::getAllocator()->memAlloc(sz, align, CDataCommunicationShortCut::DTI.getID());
}

void CDataCommunicationShortCut::operator delete(void* p_addr) {
    CDataCommunicationShortCut::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterMsgLink::MyDTI::newInstance() const {
    return new (16u) CDataCharacterMsgLink;
}

MtObject* CDataCharacterLevelParam::MyDTI::newInstance() const {
    return new (16u) CDataCharacterLevelParam;
}

void CDataCharacterLevelParam::operator delete(void* p_addr) {
    CDataCharacterLevelParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataEditParts::MyDTI::newInstance() const {
    return new (16u) CDataEditParts;
}

void* CDataEditParts::operator new(size_t sz, u32 align) {
    return CDataEditParts::getAllocator()->memAlloc(sz, align, CDataEditParts::DTI.getID());
}

void CDataEditParts::operator delete(void* p_addr) {
    CDataEditParts::getAllocator()->memFree(p_addr);
}

MtObject* CDataMyRoomOption::MyDTI::newInstance() const {
    return new (16u) CDataMyRoomOption;
}

void CDataMyRoomOption::operator delete(void* p_addr) {
    CDataMyRoomOption::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataMyRoomOption::getDTI() const {
    return CDataMyRoomOption::DTI;
}

const MtDTI& CDataWallet::getDTI() const {
    return CDataWallet::DTI;
}

const MtDTI& CDataMatchingProfile::getDTI() const {
    return CDataMatchingProfile::DTI;
}

const MtDTI& CDataEditParts::getDTI() const {
    return CDataEditParts::DTI;
}

const MtDTI& CDataCharacterLevelParam::getDTI() const {
    return CDataCharacterLevelParam::DTI;
}

const MtDTI& CDataCharacterMsgLink::getDTI() const {
    return CDataCharacterMsgLink::DTI;
}

const MtDTI& CDataCommunicationShortCut::getDTI() const {
    return CDataCommunicationShortCut::DTI;
}

const MtDTI& CDataShortCut::getDTI() const {
    return CDataShortCut::DTI;
}

const MtDTI& CDataCharacterEquipPresetData::getDTI() const {
    return CDataCharacterEquipPresetData::DTI;
}

const MtDTI& CDataItemStorageIndicateNum::getDTI() const {
    return CDataItemStorageIndicateNum::DTI;
}

const MtDTI& CDataMasterInfo::getDTI() const {
    return CDataMasterInfo::DTI;
}

const MtDTI& CDataHistoryElement::getDTI() const {
    return CDataHistoryElement::DTI;
}

const MtDTI& CDataCharacterListInfo::getDTI() const {
    return CDataCharacterListInfo::DTI;
}

const MtDTI& CDataCharacterMsgSet::getDTI() const {
    return CDataCharacterMsgSet::DTI;
}

const MtDTI& CDataCharacterMessage::getDTI() const {
    return CDataCharacterMessage::DTI;
}

const MtDTI& CDataCharacterReleaseElement::getDTI() const {
    return CDataCharacterReleaseElement::DTI;
}

const MtDTI& CDataUpdateWalletPoint::getDTI() const {
    return CDataUpdateWalletPoint::DTI;
}

const MtDTI& CDataWalletPoint::getDTI() const {
    return CDataWalletPoint::DTI;
}

const MtDTI& CDataCharacterSearchParam::getDTI() const {
    return CDataCharacterSearchParam::DTI;
}

const MtDTI& CDataUnlockEmotion::getDTI() const {
    return CDataUnlockEmotion::DTI;
}

const MtDTI& CDataEmotionData::getDTI() const {
    return CDataEmotionData::DTI;
}

inline CDataEmotionData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEmotionData::MyDTI CDataEmotionData::DTI("CDataEmotionData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataUnlockEmotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUnlockEmotion::MyDTI CDataUnlockEmotion::DTI("CDataUnlockEmotion", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataMatchingProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMatchingProfile::MyDTI CDataMatchingProfile::DTI("CDataMatchingProfile", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataCharacterSearchParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterSearchParam::MyDTI CDataCharacterSearchParam::DTI("CDataCharacterSearchParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataWalletPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWalletPoint::MyDTI CDataWalletPoint::DTI("CDataWalletPoint", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataUpdateWalletPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUpdateWalletPoint::MyDTI CDataUpdateWalletPoint::DTI("CDataUpdateWalletPoint", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataWallet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWallet::MyDTI CDataWallet::DTI("CDataWallet", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataCharacterReleaseElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterReleaseElement::MyDTI CDataCharacterReleaseElement::DTI("CDataCharacterReleaseElement", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCharacterMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterMessage::MyDTI CDataCharacterMessage::DTI("CDataCharacterMessage", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataCharacterMsgSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterMsgSet::MyDTI CDataCharacterMsgSet::DTI("CDataCharacterMsgSet", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataCharacterListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterListInfo::MyDTI CDataCharacterListInfo::DTI("CDataCharacterListInfo", &::CPacketDataBase::DTI, 400ul, 0u, 0u);

inline CDataHistoryElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataHistoryElement::MyDTI CDataHistoryElement::DTI("CDataHistoryElement", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataMasterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMasterInfo::MyDTI CDataMasterInfo::DTI("CDataMasterInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataItemStorageIndicateNum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemStorageIndicateNum::MyDTI CDataItemStorageIndicateNum::DTI("CDataItemStorageIndicateNum", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCharacterEquipPresetData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterEquipPresetData::MyDTI CDataCharacterEquipPresetData::DTI("CDataCharacterEquipPresetData", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataShortCut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataShortCut::MyDTI CDataShortCut::DTI("CDataShortCut", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataCommunicationShortCut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommunicationShortCut::MyDTI CDataCommunicationShortCut::DTI("CDataCommunicationShortCut", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCharacterMsgLink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterMsgLink::MyDTI CDataCharacterMsgLink::DTI("CDataCharacterMsgLink", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCharacterLevelParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterLevelParam::MyDTI CDataCharacterLevelParam::DTI("CDataCharacterLevelParam", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataEditParts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEditParts::MyDTI CDataEditParts::DTI("CDataEditParts", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataMyRoomOption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMyRoomOption::MyDTI CDataMyRoomOption::DTI("CDataMyRoomOption", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

