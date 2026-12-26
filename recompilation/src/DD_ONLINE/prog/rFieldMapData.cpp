// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rFieldMapData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rFieldMapData::getDTI() const {
    return rFieldMapData::DTI;
}

rFieldMapData::~rFieldMapData() {
    unsigned int i3 = 0;
    if (mArrayDataNum != 0) {
        do {
            mpArrayData[i3].~Data();
            i3 += 1u;
        } while (i3 < mArrayDataNum);
    }
    MtMemoryAllocator::getAllocator(rFieldMapData::DTI)->memFree(static_cast<void*>(mpArrayData));
    mpArrayData = nullptr;
    mArrayDataNum = 0;
}

MT_CTSTR rFieldMapData::getExt() const {
    return "fmd";
}

bool rFieldMapData::load(MtStream& in) {
    MtDataReader r(in, 0x1000u);
    if (r.readU32() != 0x646d66u) {
        return false;
    }
    u32 ver = r.readU32();
    if (ver != DATA_VERSION) {
        return false;
    }
    const u32 nArrayData = r.readU32();
    void* pArrayData = nullptr;
    if (nArrayData != 0) {
        pArrayData = getAllocator()->memAlloc(sizeof(Data) * nArrayData, 16u);
        for (u32 i = 0; i < nArrayData; ++i) {
            Data* pData = new (static_cast<Data*>(pArrayData) + i) Data;
            pData->load(r);
        }
    }
    mpArrayData = static_cast<Data*>(pArrayData);
    mArrayDataNum = nArrayData;
    return true;
}

rFieldMapData::Data* rFieldMapData::getData(u32 index) const {
    if (index < getDataNum()) {
        return &mpArrayData[index];
    } else {
        return nullptr;
    }
}

u32 rFieldMapData::getDataNum() const {
    return mArrayDataNum;
}

void rFieldMapData::setupSpotMsgId() {
    for (u32 i = 0; i < mArrayDataNum; i++) {
        Data* pData = &mpArrayData[i];
        if (pData != nullptr) {
            if (pData->mMessId >= 0) {
                rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSpotName();
                if (r_msg != nullptr) {
                    MtStringEx<64> spot_msg_name;
                    spot_msg_name.format("SPOT_NAME_%d", pData->mMessId);
                    const rGUIMessage::INDEX* const r_msg_index = r_msg->getIndex(spot_msg_name);
                    if (r_msg_index != nullptr) {
                        pData->mSpotMessId = r_msg_index->index;
                    }
                }
            }
        }
    }
}

MtObject* rFieldMapData::MyDTI::newInstance() const {
    return new (16u) rFieldMapData;
}

const MtDTI& rFieldMapData::Data::getDTI() const {
    return rFieldMapData::Data::DTI;
}

void rFieldMapData::Data::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMessId", &mMessId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpotMessId", &mSpotMessId, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPoint", &mPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldPos", &mWorldPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDispWideMap", &mDispWideMap, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
}

bool rFieldMapData::Data::load(MtDataReader& r) {
    mType = r.readU32();
    mMessId = r.readS32();
    mID = r.readU32();
    mStageNo = r.readS32();
    mPoint.x = r.readF32();
    mPoint.y = r.readF32();
    mWorldPos = r.readV3();
    nDDOIO::readData(r, mDispWideMap);
    nDDOIO::readData(r, mQuestId);
    return true;
}

MtObject* rFieldMapData::Data::MyDTI::newInstance() const {
    return new (16u) rFieldMapData::Data;
}

inline rFieldMapData::Data::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldMapData::Data::MyDTI rFieldMapData::Data::DTI("rFieldMapData::Data", &::MtObject::DTI, 80ul, 0u, 0u);

inline rFieldMapData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldMapData::MyDTI rFieldMapData::DTI("rFieldMapData", &::cResource::DTI, 128ul, 0u, 0u);

