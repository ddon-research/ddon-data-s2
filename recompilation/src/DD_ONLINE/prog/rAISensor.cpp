// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAISensor.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAISensorNodeRes::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISensorNodeRes::MyDTI cAISensorNodeRes::DTI("cAISensorNodeRes", &::cAIResource::DTI, 80ul, 0u, 0u);

inline rAISensor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAISensor::MyDTI rAISensor::DTI("rAISensor", &::cResource::DTI, 152ul, 0u, 0u);

MtObject* cAISensorNodeRes::MyDTI::newInstance() const {
    return new (16u) cAISensorNodeRes;
}

MtObject* rAISensor::MyDTI::newInstance() const {
    return new (16u) rAISensor;
}

rAISensor::~rAISensor() {
}

u32 rAISensor::getNodeNum() const {
    return mNodes.mLength;
}

const cAISensorNodeRes* rAISensor::getNode(u32 idx) const {
    if (idx < mNodes.mLength) {
        return static_cast<const cAISensorNodeRes*>(mNodes.mpArray[idx]);
    } else {
        return nullptr;
    }
}

bool rAISensor::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    mMagic = (&r)->readU32();
    mVersion = (&r)->readU32();
    if (mMagic == 0x32524E53) {
        if (mVersion == 1) {
            nDDOIO::readMtArray(r, mNodes);
            return true;
        }
    }
    return false;
}

void rAISensor::calcMatrix(MtMatrix* pDst, MtObject* pOwner, const cAISensorNodeRes* pNode) {
    if (pNode == nullptr || pDst == nullptr) {
        return;
    }
    
    s32 jnt_no = pNode->mJntNo;
    if (jnt_no == cAISensorNodeRes::JNT_NO_WORD || pOwner == nullptr) {
        *pDst = MtMatrix::Identity;
    } else {
        if (jnt_no == cAISensorNodeRes::JNT_NO_NONE) {
            uCoord* p_coord = static_cast<uCoord*>(pOwner);
            *pDst = p_coord->mWmat;
        } else {
            uModel* p_model = static_cast<uModel*>(pOwner);
            uModel::Joint* p_jnt = p_model->getJointFromNo(jnt_no);
            if (p_jnt != nullptr) {
                *pDst = p_jnt->mWmat;
            } else {
                *pDst = p_model->mWmat;
            }
        }
        MtVector4 vec = pDst->m[0];
        if (vec.lengthSq() > 1.1920929e-07f) {
            pDst->m[0] = vec.normalizeFast();
        } else {
            pDst->m[0] = MtVector4::AxisX;
        }
        vec = pDst->m[1];
        if (vec.lengthSq() > 1.1920929e-07f) {
            pDst->m[1] = vec.normalizeFast();
        } else {
            pDst->m[1] = MtVector4::AxisY;
        }
        vec = pDst->m[2];
        if (vec.lengthSq() > 1.1920929e-07f) {
            pDst->m[2] = vec.normalizeFast();
        } else {
            pDst->m[2] = MtVector4::AxisZ;
        }
    }
    
    if (pNode->mStatusFlag & 0x8) {
        MtVector3 dir(pDst->m[2]);
        dir.y = 0.0f;
        if (!(dir.lengthSq() > 1.1920929e-07f)) {
            dir = MtVector3::AxisZ;
        }
        MtVector3 pos(pDst->m[3]);
        nDDOMath::calcRotateVectorZYPos(*pDst, dir, MtVector3::AxisY, pos);
    }
    
    MtMatrix mat;
    nDDOMath::calcRotateVectorZYPos(mat, pNode->mDir, MtVector3::AxisY, MtVector3(pNode->mSphere.pos));
    *pDst = mat * (*pDst);
}

const MtDTI& rAISensor::getDTI() const {
    return rAISensor::DTI;
}

MT_CTSTR rAISensor::getExt() const {
    return "sn2";
}

const MtDTI& cAISensorNodeRes::getDTI() const {
    return cAISensorNodeRes::DTI;
}

template MtTypedArray<cAISensorNodeRes>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<cAISensorNodeRes>&);

