// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rStageConnect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMarker.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sGame.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rStageConnect::Data::MyDTI::newInstance() const {
    return new (16u) rStageConnect::Data;
}

void rStageConnect::Data::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNo", &mPartsNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMapGroup", &mMapGroup, 0u, 0u);
}

MtObject* rStageConnect::Connect::MyDTI::newInstance() const {
    return new (16u) rStageConnect::Connect;
}

void rStageConnect::Connect::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGoal", &mGoal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndexNum", &mIndexNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex[0], 32u, 6u);
}

MtObject* rStageConnect::MyDTI::newInstance() const {
    return new (16u) rStageConnect;
}

rStageConnect::~rStageConnect() {
    destruct();
}

void rStageConnect::destruct() {
    if (mConnectorNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            mpConnectorArray[i0_3].~Data();
            if ((i0_3 + 1u) < mConnectorNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mConnectionNum != 0) {
        for (unsigned int i2_3 = 0;;) {
            mpConnectionArray[i2_3].~Connect();
            if ((i2_3 + 1u) < mConnectionNum) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    MtMemoryAllocator::getAllocator(rStageConnect::DTI)->memFree(static_cast<void*>(mpConnectorArray));
    mpConnectorArray = nullptr;
    mConnectorNum = 0;
    MtMemoryAllocator::getAllocator(rStageConnect::DTI)->memFree(static_cast<void*>(mpConnectionArray));
    mpConnectionArray = nullptr;
    mConnectionNum = 0;
}

bool rStageConnect::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    if (r.readU32() != 0x636373) {
        return false;
    }
    u32 ver = r.readU32();
    if (ver != 1) {
        return false;
    }
    const u32 nArray = r.readU32();
    void* pArray = MtMemoryAllocator::getAllocator(rStageConnect::DTI)->memAlloc(nArray * sizeof(Data), 16);
    for (u32 i = 0; i < nArray; i++) {
        Data* pData = new (&static_cast<Data*>(pArray)[i]) Data;
        nDDOIO::readData(r, pData->mType);
        MtDataReader& t0 = r;
        pData->mPos = t0.readV3();
        nDDOIO::readData(r, pData->mPartsNo);
        nDDOIO::readData(r, pData->mMapGroup);
    }
    this->mpConnectorArray = static_cast<Data*>(pArray);
    this->mConnectorNum = nArray;
    const u32 nConnect = r.readU32();
    void* pConnect = MtMemoryAllocator::getAllocator(rStageConnect::DTI)->memAlloc(nConnect * sizeof(Connect), 16);
    for (u32 i = 0; i < nConnect; i++) {
        Connect* pData = new (&static_cast<Connect*>(pConnect)[i]) Connect;
        nDDOIO::readData(r, pData->mIndexNum);
        MtDataReader& t1 = r;
        u32 t2 = t1.readU32();
        t1.read(pData->mIndex, t2 * sizeof(s16));
    }
    this->mpConnectionArray = static_cast<Connect*>(pConnect);
    this->mConnectionNum = nConnect;
    return true;
}

u32 rStageConnect::getMarKerPos(MtVector3& currentPos, MtVector3& targetPos, nMarker::cMarkerInfo& outputMarkersInfo) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    const s32 targetPartNo = pCtrl->getPartsIndexNo(targetPos);
    if (targetPartNo < 0) {
        return 0;
    }
    return getMarKerPos(currentPos, static_cast<u32>(targetPartNo), outputMarkersInfo);
}

u32 rStageConnect::getMarKerPosSub(u32 currentPartNo, u32 targetPartNo, nMarker::cMarkerInfo& outputMarkersInfo) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return 0;
    }
    uStagePartsCtrl* pCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
    if (pCtrl == nullptr) {
        return 0;
    }
    u32 parts_max = pCtrl->getPartsNum();
    outputMarkersInfo.setStageNo(sGame::getInstance()->getStageNo());
    u32 num = 0;
    u32 connectionIndex = currentPartNo * parts_max + targetPartNo;
    if (connectionIndex < getConnectionNum()) {
        Connect* connection = getConnection(connectionIndex);
        if (connection != nullptr) {
            for (u32 i = 0; i < connection->mIndexNum && i < 6; i++) {
                s32 connectorIndex = connection->mIndex[i];
                if (connectorIndex >= 0 && connectorIndex < getConnectorNum()) {
                    Data* connector = getConnector(connectorIndex);
                    if (connector != nullptr) {
                        outputMarkersInfo.addPosition(connector->mPos);
                        num++;
                    }
                }
            }
        }
    }
    return num;
}

const MtDTI& rStageConnect::Data::getDTI() const {
    return rStageConnect::Data::DTI;
}

const MtDTI& rStageConnect::Connect::getDTI() const {
    return rStageConnect::Connect::DTI;
}

const MtDTI& rStageConnect::getDTI() const {
    return rStageConnect::DTI;
}

MT_CTSTR rStageConnect::getExt() const {
    return "scc";
}

MT_CTSTR rStageConnect::getName() const {
    return "rStageConnect";
}

rStageConnect::Data* rStageConnect::getConnector(u32 index) {
    return &mpConnectorArray[index];
}

u32 rStageConnect::getConnectorNum() const {
    return mConnectorNum;
}

rStageConnect::Connect* rStageConnect::getConnection(u32 index) {
    return &mpConnectionArray[index];
}

u32 rStageConnect::getConnectionNum() const {
    return mConnectionNum;
}

inline rStageConnect::Data::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageConnect::Data::MyDTI rStageConnect::Data::DTI("rStageConnect::Data", &::MtObject::DTI, 48ul, 0u, 0u);

inline rStageConnect::Connect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageConnect::Connect::MyDTI rStageConnect::Connect::DTI("rStageConnect::Connect", &::MtObject::DTI, 32ul, 0u, 0u);

inline rStageConnect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageConnect::MyDTI rStageConnect::DTI("rStageConnect", &::cResource::DTI, 144ul, 0u, 0u);

