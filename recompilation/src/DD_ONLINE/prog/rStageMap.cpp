// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rStageMap.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cStageMap>::deleteData();
#endif

MtObject* cStageMap::MyDTI::newInstance() const {
    return new (16u) cStageMap;
}

cStageMap::~cStageMap() {
    if (mParamList.mLength != 0) {
        u32 v0_0 = mParamList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mParamList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mParamList.mpArray[i0_3];
                v1_0 = mParamList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mParamList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mParamList.mpArray));
    }
    mParamList.mpArray = nullptr;
    mParamList.mBufsiz = 0;
    mParamList.mLength = 0;
}

void cStageMap::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNum", &mPartsNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetY", &mOffsetY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageFlag", &mStageFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParamList", static_cast<MtObject*>(&mParamList), 0u, 0u);
}

MtObject* rStageMap::MyDTI::newInstance() const {
    return new (16u) rStageMap;
}

bool rStageMap::loadData(MtDataReader& in, cStageMap* pData) {
    if (pData == nullptr) {
        return false;
    }
    nDDOIO::readData(in, pData->mStageNo);
    nDDOIO::readData(in, pData->mPartsNum);
    nDDOIO::readData(in, pData->mOffsetY);
    nDDOIO::readData(in, pData->mStageFlag);
    const u32 nArray = in.readU32();
    for (u32 i = 0; i < nArray; i++) {
        cStageMap::cParam* p = new (16u) cStageMap::cParam;
        if (p != nullptr) {
            p->load(in);
            pData->addParam(p);
        }
    }
    return true;
}

bool cStageMap::cParam::load(MtDataReader& r) {
    nDDOIO::readData(r, mAreaNo);
    nDDOIO::readData(r, mSize);
    nDDOIO::readData(r, mModelName);
    nDDOIO::readData(r, mConnectPos);
    return true;
}

bool rStageMap::isField(u32 stageNo) {
    u32 t0 = getDataNum();
    unsigned int i3 = 0;
    if (t0 != 0) {
        do {
            cStageMap* data = getData(i3);
            if (data != nullptr) {
                if (data->mStageNo == stageNo) {
                    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(data) + 16)) & 2) >> 1);
                }
            }
            i3 += 1u;
        } while (i3 < t0);
    }
    return false;
}

bool rStageMap::isPartsStage(u32 stageNo) {
    u32 t0 = getDataNum();
    unsigned int i3 = 0;
    if (t0 != 0) {
        do {
            cStageMap* data = getData(i3);
            if (data != nullptr) {
                if (data->mStageNo == stageNo) {
                    return (data->mStageFlag & 12u) != 0;
                }
            }
            i3 += 1u;
        } while (i3 < t0);
    }
    return false;
}

u32 rStageMap::getPartsNum(u32 stageNo) {
    u32 v0_9 = getDataNum();
    u16 v3_0;
    if (v0_9 == 0) {
        v3_0 = 0;
    } else {
        for (unsigned int i0_2 = 0;;) {
            cStageMap* t0 = getData(i0_2);
            if (t0 != nullptr) {
                if (t0->mStageNo == stageNo) {
                    v3_0 = t0->mPartsNum;
                    return static_cast<u32>(v3_0);
                }
            }
            if ((i0_2 + 1u) < v0_9) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
        v3_0 = 0;
    }
    return static_cast<u32>(v3_0);
}

f32 rStageMap::getPartsSizeZLength(u32 stageNo, u32 uIdx) {
    cStageMap* data = searchStageMap(stageNo);
    if (data == nullptr) {
        return 0.0f;
    }
    if (uIdx < data->mParamList.length()) {
        cStageMap::cParam* param = data->getParam(uIdx);
        if (param != nullptr) {
            return param->mSize;
        }
    }
    return 0.0f;
}

f32 rStageMap::getPartsOffsetY(u32 stageNo, u32 uIdx) {
    u32 v0_10 = getDataNum();
    f32 b3_11;
    if (v0_10 == 0) {
        b3_11 = 0.0f;
    } else {
        for (unsigned int i0_3 = 0;;) {
            cStageMap* t0 = getData(i0_3);
            if (t0 != nullptr) {
                if (t0->mStageNo == stageNo) {
                    if (uIdx >= t0->mParamList.mLength) {
                        b3_11 = 0.0f;
                    } else {
                        b3_11 = t0->mOffsetY * static_cast<float>(uIdx);
                    }
                    return b3_11;
                }
            }
            if ((i0_3 + 1u) < v0_10) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        b3_11 = 0.0f;
    }
    return b3_11;
}

MT_CTSTR rStageMap::getPartsFileName(u32 stageNo, u32 uIdx) {
    cStageMap* data = searchStageMap(stageNo);
    if (data != nullptr) {
        if (uIdx < data->getParamNum()) {
            cStageMap::cParam* param = data->getParam(uIdx);
            if (param != nullptr) {
                return param->mModelName;
            }
        }
    }
    return nullptr;
}

MtVector3 rStageMap::getPartsConnectPos(u32 stageNo, u32 uIdx) {
    cStageMap* data = searchStageMap(stageNo);
    if (data != nullptr) {
        if (uIdx < data->getParamNum()) {
            cStageMap::cParam* param = data->getParam(uIdx);
            if (param != nullptr) {
                return param->mConnectPos;
            }
        }
    }
    return MtVector3::Zero;
}

MtObject* cStageMap::cParam::MyDTI::newInstance() const {
    return new (16u) cStageMap::cParam;
}

void cStageMap::cParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAreaNo", &mAreaNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSize", &mSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mModelName", &mModelName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConnectPos", &mConnectPos, 0u, 0u);
}

const MtDTI& cStageMap::cParam::getDTI() const {
    return cStageMap::cParam::DTI;
}

const MtDTI& cStageMap::getDTI() const {
    return cStageMap::DTI;
}

const MtDTI& rStageMap::getDTI() const {
    return rStageMap::DTI;
}

MT_CTSTR rStageMap::getExt() const {
    return "smp";
}

u32 rStageMap::getDataVersion() const {
    return 1;
}

inline cStageMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStageMap::MyDTI cStageMap::DTI("cStageMap", &::MtObject::DTI, 56ul, 0u, 0u);

inline rStageMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rStageMap::MyDTI rStageMap::DTI("rStageMap", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cStageMap::cParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStageMap::cParam::MyDTI cStageMap::cParam::DTI("cStageMap::cParam", &::MtObject::DTI, 48ul, 0u, 0u);

template MtTypedArray<cStageMap::cParam>::~MtTypedArray();

template cStageMap* rTbl2<cStageMap>::getData(unsigned int);

template bool rTbl2<cStageMap>::load(MtStream&);

template bool rTbl2<cStageMap>::loadCore(MtDataReader&);

template const cStageMap* rTbl2<cStageMap>::getData(unsigned int) const;

template unsigned int rTbl2<cStageMap>::getDataNum() const;

template rTbl2<cStageMap>::~rTbl2();

template void rTbl2<cStageMap>::deleteData();

