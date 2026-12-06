// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rEffectStrip.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSpline.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "rModel.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void rEffectStrip::usage() {
}

const MtDTI& rEffectStrip::getDTI() const {
    return rEffectStrip::DTI;
}

MT_CTSTR rEffectStrip::getExt() const {
    return "efs";
}

bool rEffectStrip::load(MtStream& in) {
    // Approximate from the ELF
    u32 fileSize = in.getLength();
    if (fileSize != 0) {
        u8* pTempBuff = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(fileSize, 16u));
        if (pTempBuff != nullptr) {
            u32 readSize = in.read(static_cast<void*>(pTempBuff), fileSize);
            if (fileSize == readSize) {
                if (reinterpret_cast<EFS_HEADER*>(pTempBuff)->Magic == 0x534645) {
                    if (reinterpret_cast<EFS_HEADER*>(pTempBuff)->Version == 0x20080912) {
                        u32 t0 = reinterpret_cast<EFS_HEADER*>(pTempBuff)->ParamBuffSize;
                        if (t0 != 0) {
                            if (mpParamBuff != nullptr) {
                                MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memFree(static_cast<void*>(mpParamBuff));
                                mpParamBuff = nullptr;
                                mParamBuffSize = 0;
                                void* t1 = MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memAlloc(t0, 16u);
                                if ((mpParamBuff = static_cast<u8*>(t1)) != nullptr) {
                                    memset(t1, 0, t0);
                                    mParamBuffSize = t0;
                                    mPartsNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->PartsNum;
                                    mJointNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->JointNum;
                                    mTotalVertexNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalVertexNum;
                                    mTotalIndexNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalIndexNum;
                                    memcpy(static_cast<void*>(mpParamBuff), static_cast<const void*>(&pTempBuff[32]), t0);
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return true;
                                } else {
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return false;
                                }
                            } else {
                                mParamBuffSize = 0;
                                void* t1 = MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memAlloc(t0, 16u);
                                if ((mpParamBuff = static_cast<u8*>(t1)) != nullptr) {
                                    memset(t1, 0, t0);
                                    mParamBuffSize = t0;
                                    mPartsNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->PartsNum;
                                    mJointNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->JointNum;
                                    mTotalVertexNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalVertexNum;
                                    mTotalIndexNum = reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalIndexNum;
                                    memcpy(static_cast<void*>(mpParamBuff), static_cast<const void*>(&pTempBuff[32]), t0);
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return true;
                                } else {
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return false;
                                }
                            }
                        } else {
                            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                            return false;
                        }
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool rEffectStrip::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    if (mpParamBuff != nullptr) {
        u32 t0 = mParamBuffSize;
        u8* pTempBuff = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(t0 + 32u, 16u));
        if (pTempBuff != nullptr) {
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->Magic = 0x534645;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->Version = 0x20080912;
            u32 t1 = mParamBuffSize;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->ParamBuffSize = t1;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->EfsHeader320c = 0;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->PartsNum = mPartsNum;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->JointNum = mJointNum;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalVertexNum = mTotalVertexNum;
            reinterpret_cast<EFS_HEADER*>(pTempBuff)->TotalIndexNum = mTotalIndexNum;
            memcpy(static_cast<void*>(&pTempBuff[32]), static_cast<const void*>(mpParamBuff), t1);
            u32 writeSize = out.write(static_cast<const void*>(pTempBuff), t0 + 32u);
            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
            return writeSize == (t0 + 32u);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void rEffectStrip::clear() {
    if (mpParamBuff != nullptr) {
        MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memFree(static_cast<void*>(mpParamBuff));
        mpParamBuff = nullptr;
    }
    mTotalIndexNum = 0;
    mJointNum = 0;
    mTotalVertexNum = 0;
    mParamBuffSize = 0;
    mPartsNum = 0;
    mpParamBuff = nullptr;
    mAttr = 22;
}

void rEffectStrip::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mParamBuffSize", &mParamBuffSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNum", &mPartsNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNum", &mJointNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTotalVertexNum", &mTotalVertexNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTotalIndexNum", &mTotalIndexNum, 3u, 0u);
}

MtUI* rEffectStrip::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

__attribute__((weak)) bool rEffectStrip::calcVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcPathLinearVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    MtVector3 pos[2];
    u32 vertexNo[2] = {VertexNo0, VertexNo1};
    bool calcFlag = calcVertices(PartsNo, pos, vertexNo, 2, pModelUnit, ModelJointNo, Scale);
    
    f32 t1 = pos[1].x - pos[0].x;
    f32 t2 = pos[1].y - pos[0].y;
    f32 t3 = pos[1].z - pos[0].z;
    t1 *= Rate;
    t2 *= Rate;
    t3 *= Rate;
    
    *pPos = MtVector3(pos[0].x + t1, pos[0].y + t2, pos[0].z + t3);
    return calcFlag;
}

__attribute__((weak)) bool rEffectStrip::calcPathHermiteVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcPathHermiteVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcPathHermiteVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, f32 Rate, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcPathHermiteVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcPathSplineVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcPathSplineVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcModelVertex(u32 PartsNo, u32 IndexNo, f32 Rate0, f32 Rate1, f32 Rate2, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcModelVertex")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertices")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, MtVector3* NormArray, u32* VertexNoArray, u32 ArrayNum, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertices")
    return {};
}

__attribute__((weak)) bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, u32* VertexNoArray, u32 ArrayNum, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertices")
    return {};
}

__attribute__((weak)) void rEffectStrip::getVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getVertex")
    /* stub */
}

__attribute__((weak)) void rEffectStrip::getPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getPathLinearVertex")
    /* stub */
}

__attribute__((weak)) void rEffectStrip::getPathHermiteVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getPathHermiteVertex")
    /* stub */
}

__attribute__((weak)) void rEffectStrip::getPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getPathSplineVertex")
    /* stub */
}

__attribute__((weak)) void rEffectStrip::getModelVertex(u32 PartsNo, u32 IndexNo, f32 Rate0, f32 Rate1, f32 Rate2, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getModelVertex")
    /* stub */
}

rEffectStrip::~rEffectStrip() {
    if (mpParamBuff == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memFree(static_cast<void*>(mpParamBuff));
    mpParamBuff = nullptr;
}

__attribute__((weak)) MtMatrix rEffectStrip::calcBlendVertexWorldMatrix(uModel* pModelUnit, const MtMatrix* pImat, const u8* pJointIndexTbl, rEffectStrip::VERTEX_PARAM* pVertexParam, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcBlendVertexWorldMatrix")
    __builtin_unreachable();
}

inline rEffectStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEffectStrip::MyDTI rEffectStrip::DTI("rEffectStrip", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rEffectStrip::MyDTI::newInstance() const {
    return new (16u) rEffectStrip;
}

