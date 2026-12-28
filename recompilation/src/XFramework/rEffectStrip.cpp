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

inline rEffectStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEffectStrip::MyDTI rEffectStrip::DTI("rEffectStrip", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rEffectStrip::MyDTI::newInstance() const {
    return new (16u) rEffectStrip;
}

void rEffectStrip::usage() {
}

rEffectStrip::~rEffectStrip() {
    if (mpParamBuff == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rEffectStrip::DTI)->memFree(static_cast<void*>(mpParamBuff));
    mpParamBuff = nullptr;
}

bool rEffectStrip::load(MtStream& in) {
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

bool rEffectStrip::calcVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    bool calcFlag = false;
    rEffectStrip::VERTEX_PARAM* pVertexParam = reinterpret_cast<rEffectStrip::VERTEX_PARAM*>(reinterpret_cast<rEffectStrip::PARTS_PARAM*>(mpParamBuff + reinterpret_cast<u32*>(mpParamBuff)[PartsNo]) + 1) + VertexNo;
    if (pModelUnit != nullptr) {
        if (mJointNum != 0 && mJointNum <= pModelUnit->getJointNum()) {
            rModel* pModel = pModelUnit->getModel();
        rEffectStrip* t0;
        MtMatrix wmat = t0->calcBlendVertexWorldMatrix(pModelUnit, pModel->getJointInverseMatrix(), pModel->getJointTable(), pVertexParam, Scale);
            MtVector3 quantPosOffset = pModel->getQuantPosOffset();
            f32 quantPosInvScale = 1.0f / pModel->getQuantPosScale();
            MtVector3 ofs = (MtVector3(pVertexParam->Pos) - quantPosOffset) * quantPosInvScale;
            *pPos = ofs.transform(wmat);
            *pNorm = MtVector3(pVertexParam->Norm).transformNormal(wmat).normalize();
        } else {
            const MtMatrix* pWmat;
            u32 jointIndex = pModelUnit->getJointIndexFromNo(static_cast<u8>(ModelJointNo));
            if (jointIndex != 0xff) {
                pWmat = &pModelUnit->mJoint[jointIndex].mWmat;
            } else {
                pWmat = &pModelUnit->getWorldMatrix(-1);
            }
            *pPos = (MtVector3(pVertexParam->Pos) * Scale + Ofs).transform(*pWmat);
            *pNorm = MtVector3(pVertexParam->Norm).transformNormal(*pWmat).normalize();
        }
        calcFlag = true;
    } else {
        *pPos = MtVector3(pVertexParam->Pos) * Scale + Ofs;
        *pNorm = MtVector3(pVertexParam->Norm);
    }
    return calcFlag;
}

__attribute__((weak)) MtMatrix rEffectStrip::calcBlendVertexWorldMatrix(uModel* pModelUnit, const MtMatrix* pImat, const u8* pJointIndexTbl, rEffectStrip::VERTEX_PARAM* pVertexParam, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcBlendVertexWorldMatrix")
    __builtin_unreachable();
}

bool rEffectStrip::calcVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    bool calcFlag = false;
    VERTEX_PARAM* pVertexParam = reinterpret_cast<VERTEX_PARAM*>(reinterpret_cast<PARTS_PARAM*>(mpParamBuff + reinterpret_cast<u32*>(mpParamBuff)[PartsNo]) + 1) + VertexNo;
    if (pModelUnit != nullptr) {
        if (mJointNum != 0 && mJointNum <= pModelUnit->getJointNum()) {
            rModel* pModel = pModelUnit->getModel();
            rEffectStrip* strip;
            MtMatrix wmat = strip->calcBlendVertexWorldMatrix(pModelUnit, pModel->getJointInverseMatrix(), pModel->getJointTable(), pVertexParam, Scale);
            MtVector3 quantPosOffset = pModel->getQuantPosOffset();
            f32 quantPosInvScale = 1.0f / pModel->getQuantPosScale();
            MtVector3 ofs = (MtVector3(pVertexParam->Pos) - quantPosOffset) * quantPosInvScale;
            *pPos = ofs.transform(wmat);
        } else {
            const MtMatrix* pWmat;
            u32 jointIndex = pModelUnit->getJointIndexFromNo(static_cast<u8>(ModelJointNo));
            if (jointIndex != 0xff) {
                pWmat = &pModelUnit->mJoint[jointIndex].mWmat;
            } else {
                pWmat = &pModelUnit->getWorldMatrix(-1);
            }
            *pPos = (MtVector3(pVertexParam->Pos) * Scale).transform(*pWmat);
        }
        calcFlag = true;
    } else {
        *pPos = MtVector3(pVertexParam->Pos) * Scale;
    }
    return calcFlag;
}

bool rEffectStrip::calcPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    MtVector3 pos[2];
    MtVector3 norm[2];
    u32 vertexNo[2];
    vertexNo[0] = VertexNo0;
    vertexNo[1] = VertexNo1;
    bool calcFlag = calcVertices(PartsNo, pos, norm, vertexNo, 2, Ofs, pModelUnit, ModelJointNo, Scale);
    *pPos = pos[0] + (pos[1] - pos[0]) * Rate;
    norm[0] = norm[0] + (norm[1] - norm[0]) * Rate;
    *pNorm = norm[0].normalize();
    return calcFlag;
}

bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, MtVector3* NormArray, u32* VertexNoArray, u32 ArrayNum, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    bool calcFlag = false;
    rEffectStrip::PARTS_PARAM* pPartsParam = reinterpret_cast<rEffectStrip::PARTS_PARAM*>(mpParamBuff + reinterpret_cast<u32*>(mpParamBuff)[PartsNo]);
    rEffectStrip::VERTEX_PARAM* pVertexParamTop = reinterpret_cast<rEffectStrip::VERTEX_PARAM*>(pPartsParam + 1);
    rEffectStrip::VERTEX_PARAM* pVertexParam;
    MtVector3 ofs = Ofs;
    MtVector3 scale = Scale;
    u32 ctr = 0;
    if (pModelUnit != nullptr) {
        u32 modelJointNum = pModelUnit->getJointNum();
        if (mJointNum != 0 && mJointNum <= modelJointNum) {
            rModel* pModel = pModelUnit->getModel();
            const MtMatrix* pImat = pModel->getJointInverseMatrix();
            const u8* pJointIndexTbl = pModel->getJointTable();
            MtVector3 quantPosOffset = pModel->getQuantPosOffset();
            f32 quantPosInvScale = 1.0f / pModel->getQuantPosScale();
            MtMatrix wmat;
            for (; ctr < ArrayNum; ctr++) {
                pVertexParam = pVertexParamTop + VertexNoArray[ctr];
            rEffectStrip* t0;
            wmat = t0->calcBlendVertexWorldMatrix(pModelUnit, pImat, pJointIndexTbl, pVertexParam, scale);
                ofs = (MtVector3(pVertexParam->Pos) - quantPosOffset) * quantPosInvScale;
                PosArray[ctr] = MtVector3(ofs.transform(wmat));
                NormArray[ctr] = MtVector3(pVertexParam->Norm).transformNormal(wmat).normalize();
            }
        } else {
            const MtMatrix* pWmat;
            u32 jointIndex = pModelUnit->getJointIndexFromNo(static_cast<u8>(ModelJointNo));
            if (jointIndex != 0xff) {
                pWmat = &pModelUnit->mJoint[jointIndex].mWmat;
            } else {
                pWmat = &pModelUnit->getWorldMatrix(-1);
            }
            for (; ctr < ArrayNum; ctr++) {
                pVertexParam = pVertexParamTop + VertexNoArray[ctr];
                PosArray[ctr] = (ofs + MtVector3(pVertexParam->Pos) * scale).transform(*pWmat);
                NormArray[ctr] = MtVector3(pVertexParam->Norm).transformNormal(*pWmat).normalize();
            }
        }
        calcFlag = true;
    } else {
        for (; ctr < ArrayNum; ctr++) {
            pVertexParam = pVertexParamTop + VertexNoArray[ctr];
            PosArray[ctr] = ofs + MtVector3(pVertexParam->Pos) * scale;
            NormArray[ctr] = MtVector3(pVertexParam->Norm);
        }
    }
    return calcFlag;
}

bool rEffectStrip::calcPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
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

bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, u32* VertexNoArray, u32 ArrayNum, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    bool calcFlag = false;
    PARTS_PARAM* pPartsParam = reinterpret_cast<PARTS_PARAM*>(mpParamBuff + reinterpret_cast<u32*>(mpParamBuff)[PartsNo]);
    VERTEX_PARAM* pVertexParamTop = reinterpret_cast<VERTEX_PARAM*>(pPartsParam + 1);
    VERTEX_PARAM* pVertexParam;
    MtVector3 scale = Scale;
    u32 ctr = 0;
    if (pModelUnit != nullptr) {
        u32 modelJointNum = pModelUnit->getJointNum();
        if (mJointNum - 1u < modelJointNum) {
            rModel* pModel = pModelUnit->getModel();
            const MtMatrix* pImat = pModel->getJointInverseMatrix();
            const u8* pJointIndexTbl = pModel->getJointTable();
            MtVector3 quantPosOffset = pModel->getQuantPosOffset();
            f32 quantPosInvScale = 1.0f / pModel->getQuantPosScale();
            for (; ctr < ArrayNum; ctr++) {
                pVertexParam = &pVertexParamTop[VertexNoArray[ctr]];
                rEffectStrip* t0;
                MtMatrix wmat = t0->calcBlendVertexWorldMatrix(pModelUnit, pImat, pJointIndexTbl, pVertexParam, scale);
                MtVector3 ofs = (MtVector3(pVertexParam->Pos) - quantPosOffset) * quantPosInvScale;
                PosArray[ctr] = ofs.transform(wmat);
            }
        } else {
            const MtMatrix* pWmat;
            u32 jointIndex = pModelUnit->getJointIndexFromNo(static_cast<u8>(ModelJointNo));
            if (jointIndex != 255) {
                pWmat = &pModelUnit->getJointFromIndex(jointIndex)->getWorldMat();
            } else {
                pWmat = &pModelUnit->getWorldMatrix(-1);
            }
            for (; ctr < ArrayNum; ctr++) {
                pVertexParam = &pVertexParamTop[VertexNoArray[ctr]];
                PosArray[ctr] = (MtVector3(pVertexParam->Pos) * scale).transform(*pWmat);
            }
        }
        calcFlag = true;
    } else {
        for (; ctr < ArrayNum; ctr++) {
            pVertexParam = &pVertexParamTop[VertexNoArray[ctr]];
            PosArray[ctr] = MtVector3(pVertexParam->Pos) * scale;
        }
    }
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

bool rEffectStrip::calcPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    MtVector3 pos[4];
    MtVector3 norm[4];
    u32 vertexNo[4];
    vertexNo[0] = VertexNo0;
    vertexNo[1] = VertexNo1;
    vertexNo[2] = VertexNo2;
    vertexNo[3] = VertexNo3;
    bool calcFlag = calcVertices(PartsNo, pos, norm, vertexNo, 4, Ofs, pModelUnit, ModelJointNo, Scale);
    f32 rate = Node * (1.0f / 3.0f) + Rate * (1.0f / 3.0f);
    MtSpline spline;
    spline.setVector3(pos);
    *pPos = spline.calcVector3(rate);
    spline.setVector3(norm);
    norm[0] = spline.calcVector3(rate);
    *pNorm = norm[0].normalize();
    return calcFlag;
}

bool rEffectStrip::calcPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    MtVector3 pos[4];
    u32 vertexNo[4];
    vertexNo[0] = VertexNo0;
    vertexNo[1] = VertexNo1;
    vertexNo[2] = VertexNo2;
    vertexNo[3] = VertexNo3;
    bool calcFlag = calcVertices(PartsNo, pos, vertexNo, 4, pModelUnit, ModelJointNo, Scale);
    MtSpline spline(pos);
    *pPos = spline.calcVector3(Node * (1.0f / 3.0f) + Rate * (1.0f / 3.0f));
    return calcFlag;
}

bool rEffectStrip::calcModelVertex(u32 PartsNo, u32 IndexNo, f32 Rate0, f32 Rate1, f32 Rate2, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Ofs, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    INDEX_PARAM* pIndexParam = getIndexParamTop(PartsNo) + IndexNo;
    MtVector3 pos[3];
    MtVector3 norm[3];
    u32 vertexNo[3];
    vertexNo[0] = pIndexParam->VertexNo0;
    vertexNo[1] = pIndexParam->VertexNo1;
    vertexNo[2] = pIndexParam->VertexNo2;
    bool calcFlag = calcVertices(PartsNo, pos, norm, vertexNo, 3, Ofs, pModelUnit, ModelJointNo, Scale);
    *pPos = pos[0] * Rate0 + pos[1] * Rate1 + pos[2] * Rate2;
    norm[0] = norm[0] * Rate0 + norm[1] * Rate1 + norm[2] * Rate2;
    *pNorm = norm[0].normalize();
    return calcFlag;
}

__attribute__((weak)) bool rEffectStrip::calcVertices(u32 PartsNo, MtVector3* PosArray, uModel* pModelUnit, u32 ModelJointNo, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::calcVertices")
    return {};
}

void rEffectStrip::getVertex(u32 PartsNo, u32 VertexNo, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    const PARTS_PARAM* t0 = reinterpret_cast<const PARTS_PARAM*>(mpParamBuff + reinterpret_cast<const u32*>(mpParamBuff)[PartsNo]);
    const VERTEX_PARAM* pVertexParam = reinterpret_cast<const VERTEX_PARAM*>(t0 + 1) + VertexNo;
    *pPos = MtVector3(pVertexParam->Pos.x * Scale.x, pVertexParam->Pos.y * Scale.y, pVertexParam->Pos.z * Scale.z);
    *pNorm = MtVector3(pVertexParam->Norm.x, pVertexParam->Norm.y, pVertexParam->Norm.z);
}

void rEffectStrip::getPathLinearVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    MtVector3 pos[2];
    MtVector3 norm[2];
    u32 vertexNo[2];
    vertexNo[0] = VertexNo0;
    vertexNo[1] = VertexNo1;
    getVertices(PartsNo, pos, norm, vertexNo, 2, Scale);
    *pPos = pos[0] + (pos[1] - pos[0]) * Rate;
    norm[0] = norm[0] + (norm[1] - norm[0]) * Rate;
    *pNorm = norm[0].normalize();
}

__attribute__((weak)) void rEffectStrip::getPathHermiteVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    DDON_STUB("rEffectStrip::getPathHermiteVertex")
    /* stub */
}

void rEffectStrip::getPathSplineVertex(u32 PartsNo, u32 VertexNo0, u32 VertexNo1, u32 VertexNo2, u32 VertexNo3, u32 Node, f32 Rate, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    MtVector3 pos[4];
    MtVector3 norm[4];
    u32 vertexNo[4];
    vertexNo[0] = VertexNo0;
    vertexNo[1] = VertexNo1;
    vertexNo[2] = VertexNo2;
    vertexNo[3] = VertexNo3;
    getVertices(PartsNo, pos, norm, vertexNo, 4, Scale);
    f32 rate = Node * (1.0f / 3.0f) + Rate * (1.0f / 3.0f);
    MtSpline spline;
    spline.setVector3(pos);
    *pPos = spline.calcVector3(rate);
    spline.setVector3(norm);
    norm[0] = spline.calcVector3(rate);
    *pNorm = norm[0].normalize();
}

void rEffectStrip::getModelVertex(u32 PartsNo, u32 IndexNo, f32 Rate0, f32 Rate1, f32 Rate2, MtVector3* pPos, MtVector3* pNorm, const MtVector3& Scale) {
    INDEX_PARAM* pIndexParam = getIndexParamTop(PartsNo) + IndexNo;
    MtVector3 pos[3];
    MtVector3 norm[3];
    u32 vertexNo[3];
    vertexNo[0] = pIndexParam->VertexNo0;
    vertexNo[1] = pIndexParam->VertexNo1;
    vertexNo[2] = pIndexParam->VertexNo2;
    getVertices(PartsNo, pos, norm, vertexNo, 3, Scale);
    *pPos = pos[0] * Rate0 + pos[1] * Rate1 + pos[2] * Rate2;
    norm[0] = norm[0] * Rate0 + norm[1] * Rate1 + norm[2] * Rate2;
    *pNorm = norm[0].normalize();
}

const MtDTI& rEffectStrip::getDTI() const {
    return rEffectStrip::DTI;
}

MT_CTSTR rEffectStrip::getExt() const {
    return "efs";
}

inline void rEffectStrip::getVertices(u32 PartsNo, MtVector3* PosArray, MtVector3* NormArray, u32* VertexNoArray, u32 ArrayNum, const MtVector3& Scale) {
    PARTS_PARAM* pPartsParam = getPartsParam(PartsNo);
    VERTEX_PARAM* pVertexParamTop = getVertexParamTop(pPartsParam);
    VERTEX_PARAM* pVertexParam;
    MtVector3 scale = Scale;
    for (u32 ctr = 0; ctr < ArrayNum; ctr++) {
        pVertexParam = pVertexParamTop + VertexNoArray[ctr];
        PosArray[ctr] = MtVector3(pVertexParam->Pos) * scale;
        NormArray[ctr] = MtVector3(pVertexParam->Norm);
    }
}

