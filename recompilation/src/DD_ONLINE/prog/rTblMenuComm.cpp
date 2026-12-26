// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rTblMenuComm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rTblMenuComm::getDTI() const {
    return rTblMenuComm::DTI;
}

rTblMenuComm::~rTblMenuComm() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
}

MT_CTSTR rTblMenuComm::getExt() const {
    return "tmc";
}

MT_CTSTR rTblMenuComm::getName() const {
    return "rTblMenuComm";
}

void rTblMenuComm::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mResourceType", &mResourceType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&mArray), 0u, 0u);
}

bool rTblMenuComm::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(3), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

bool rTblMenuComm::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(3), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rTblMenuComm::DTI));
}

void rTblMenuComm::clear() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
}

u32 rTblMenuComm::getMsgId(u32 uCtgrIdx, u32 uIdx, bool bUseId2) {
    if (uCtgrIdx < mArray.mLength) {
        if (uIdx < static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mLength) {
            if (bUseId2 && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mpArray[static_cast<int>(uIdx)]) + 12)) != 0xFFFFFFFFu)) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mpArray[static_cast<int>(uIdx)]) + 12);
            }
            return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mpArray[static_cast<int>(uIdx)]) + 8);
        }
    }
    return 0xFFFFFFFF;
}

u32 rTblMenuComm::getVoiceId(u32 uCtgrIdx, u32 uIdx) {
    if (uCtgrIdx < mArray.mLength) {
        if (uIdx < static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mLength) {
            return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mpArray[static_cast<int>(uIdx)]) + 16);
        }
    }
    return 0xFFFFFFFF;
}

u32 rTblMenuComm::searchVoiceIdFromMsgId(u32 uMsgId) {
    if (uMsgId != 0xffffffff) {
        for (u32 i = 0; i < mArray.length(); i++) {
            cDataList* pDataList = mArray[i];
            for (u32 j = 0; j < pDataList->mList.length(); j++) {
                cData* pData = pDataList->mList[j];
                if (pData->mId == uMsgId || pData->mId2 == uMsgId) {
                    return pData->mVoiceId;
                }
            }
        }
    }
    return 0xffffffff;
}

u32 rTblMenuComm::searchCtgrIdxFromVoiceId(u32 uVoiceId) {
    if (uVoiceId == 0xffffffff) {
        return 0xffffffff;
    }
    for (u32 i = 0; i < mArray.length(); i++) {
        for (u32 j = 0; j < mArray[i]->mList.length(); j++) {
            if (mArray[i]->mList[j]->mVoiceId == uVoiceId) {
                return i;
            }
        }
    }
    return 0xffffffff;
}

u32 rTblMenuComm::searchMsgIdxFromVoiceId(u32 uVoiceId) {
    if (uVoiceId == 0xffffffff) {
        return 0xffffffff;
    }
    for (u32 i = 0; i < mArray.length(); i++) {
        for (u32 j = 0; j < mArray[i]->mList.length(); j++) {
            if (mArray[i]->mList[j]->mVoiceId == uVoiceId) {
                return j;
            }
        }
    }
    return 0xffffffff;
}

u32 rTblMenuComm::searchMsgIdFromVoiceId(u32 uVoiceId, bool bId2) {
    if (uVoiceId == 0xffffffff) {
        return 0xffffffff;
    }
    for (u32 i = 0; i < mArray.length(); i++) {
        for (u32 j = 0; j < mArray[i]->mList.length(); j++) {
            if (mArray[i]->mList[j]->mVoiceId == uVoiceId) {
                return !bId2 ? mArray[i]->mList[j]->mId : mArray[i]->mList[j]->mId2;
            }
        }
    }
    return 0xffffffff;
}

u32 rTblMenuComm::getCtgrNum() {
    return mArray.mLength;
}

u32 rTblMenuComm::getMsgNum(u32 uCtgrIdx) {
    if (uCtgrIdx < mArray.mLength) {
        return static_cast<cDataList*>(mArray.getBuffer()[static_cast<int>(uCtgrIdx)])->mList.mLength;
    } else {
        return 0;
    }
}

MtObject* rTblMenuComm::MyDTI::newInstance() const {
    return new (16u) rTblMenuComm;
}

const MtDTI& rTblMenuComm::cDataList::getDTI() const {
    return rTblMenuComm::cDataList::DTI;
}

rTblMenuComm::cDataList::~cDataList() {
    if (mList.mLength != 0) {
        u32 v0_0 = mList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mList.mpArray[i0_3];
                v1_0 = mList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
    }
    mList.mpArray = nullptr;
    mList.mBufsiz = 0;
    mList.mLength = 0;
}

void rTblMenuComm::cDataList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCtgrId", &mCtgrId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mList", static_cast<MtObject*>(&mList), 0u, 0u);
}

bool rTblMenuComm::cDataList::load(MtDataReader& r) {
    return true;
}

bool rTblMenuComm::cDataList::save(MtDataWriter& w) {
    return true;
}

MtObject* rTblMenuComm::cDataList::MyDTI::newInstance() const {
    return new (16u) rTblMenuComm::cDataList;
}

const MtDTI& rTblMenuComm::cData::getDTI() const {
    return rTblMenuComm::cData::DTI;
}

rTblMenuComm::cData::~cData() {
}

void rTblMenuComm::cData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId2", &mId2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVoiceId", &mVoiceId, 0u, 0u);
}

bool rTblMenuComm::cData::load(MtDataReader& r) {
    return true;
}

bool rTblMenuComm::cData::save(MtDataWriter& w) {
    return true;
}

void rTblMenuComm::cData::copy(rTblMenuComm::cData* pSrc, bool isXml) {
    if (pSrc == nullptr) {
        return;
    }
    mId = pSrc->mId;
    mId2 = pSrc->mId2;
    mVoiceId = pSrc->mVoiceId;
}

MtObject* rTblMenuComm::cData::MyDTI::newInstance() const {
    return new (16u) rTblMenuComm::cData;
}

inline rTblMenuComm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTblMenuComm::MyDTI rTblMenuComm::DTI("rTblMenuComm", &::cResource::DTI, 152ul, 0u, 0u);

inline rTblMenuComm::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTblMenuComm::cData::MyDTI rTblMenuComm::cData::DTI("rTblMenuComm::cData", &::MtObject::DTI, 24ul, 0u, 0u);

inline rTblMenuComm::cDataList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTblMenuComm::cDataList::MyDTI rTblMenuComm::cDataList::DTI("rTblMenuComm::cDataList", &::MtObject::DTI, 48ul, 0u, 0u);

template MtTypedArray<rTblMenuComm::cData>::~MtTypedArray();

template MtTypedArray<rTblMenuComm::cDataList>::~MtTypedArray();

