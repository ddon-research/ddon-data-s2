// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpAISensor.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomSphere.h"
#include "../../MT/MtGeometry3D.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cAIObject.h"
#include "cDDMaterialCtrl.h"
#include "cGeneralPoint.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAISensor.h"
#include "res_ptr.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sEffectExt.h"
#include "sGeneralPoint.h"
#include "sOmManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAISensorNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISensorNode::MyDTI cAISensorNode::DTI("cAISensorNode", &::cAIObject::DTI, 128ul, 0u, 0u);

inline cpAISensor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpAISensor::MyDTI cpAISensor::DTI("cpAISensor", &::cpComponent::DTI, 192ul, 0u, 0u);

MtObject* cAISensorNode::MyDTI::newInstance() const {
    return new (16u) cAISensorNode;
}

__attribute__((weak)) void cAISensorNode::searchSensor(MtTypedArray<uDDOModel>& dst, const cAISensorGetParam& param, cAISensorCheckFuncPtr& func, void* pParam) {
    DDON_STUB("cAISensorNode::searchSensor")
    /* stub */
}

__attribute__((weak)) bool cAISensorNode::searchSensorSubScr(u32 statusFlag, cGeneralPoint& gp, const MtGeomSphere& sphere, f32 efcAngle, bool ignoreTargetScr) {
    DDON_STUB("cAISensorNode::searchSensorSubScr")
    return {};
}

__attribute__((weak)) void cAISensorNode::searchSensor(MtTypedArray<cGeneralPoint>& dst, const cAISensorGetParam& param, cAISensorCheckFuncPtr& func, void* pParam) {
    DDON_STUB("cAISensorNode::searchSensor")
    /* stub */
}

MtObject* cpAISensor::MyDTI::newInstance() const {
    return new (16u) cpAISensor;
}

void* cpAISensor::operator new(size_t sz, u32 align) {
    return cpAISensor::getAllocator()->memAlloc(sz, align, cpAISensor::DTI.getID());
}

cpAISensor::cpAISensor() {
    clear();
    mpNodes.setAutoDelete(true);
}

cpAISensor::~cpAISensor() {
}

void cpAISensor::setSensorRes(rAISensor* pRes) {
    mpSensorRes = pRes;
    mpNodes.erase();
    if (pRes != nullptr) {
        u32 node_num = pRes->getNodeNum();
        for (u32 i = 0; node_num != i; i++) {
            const cAISensorNodeRes * p_node_res = pRes->getNode(i);
            if (p_node_res == nullptr) {
                continue;
            }
            cAISensorNode * p_node = new (16u) cAISensorNode();
            if (p_node != nullptr) {
                p_node->setSensorNode(p_node_res);
                mpNodes.add(p_node);
            }
        }
    }
}

void cpAISensor::move() {
    if (isActive()) {
        u32 node_num = mpNodes.mLength;
        if (node_num != 0) {
            MtObject* * v0_1 = mpNodes.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                if (v0_1[static_cast<int>(i0_2)] != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 16) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 16)) & 254;
                }
                if (node_num != (i0_2 + 1u)) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpAISensor::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpAISensor::searchSensor(MtTypedArray<uDDOModel>& dst, const cAISensorGetParam& param) {
    uCoord* p_owner = static_cast<uCoord*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    u32 node_num = mpNodes.length();
    for (u32 i = 0; i < node_num; i++) {
        cAISensorNode* p_node = mpNodes[i];
        if (p_node == nullptr) {
            continue;
        }
        const cAISensorNodeRes* p_node_res = p_node->getRes();
        if (p_node_res == nullptr) {
            continue;
        }
        if ((p_node_res->mGroupFlag & mEnableGroupFlag) == 0 && p_node_res->mGroupFlag != 0) {
            continue;
        }
        if (!p_node->aiSensorNodeFlag().check(cAISensorNode::FLAG_UPDATED)) {
            p_node->updateNodeMatrix(p_owner);
            p_node->aiSensorNodeFlag().set(cAISensorNode::FLAG_UPDATED);
        }
        p_node->searchSensor(dst, param, mFunc, mpFuncParam);
    }
}

void cpAISensor::searchSensor(MtTypedArray<cGeneralPoint>& dst, const cAISensorGetParam& param) {
    u32 node_num = mpNodes.mLength;
    if (node_num != 0) {
        for (unsigned int i0_8 = 0;;) {
            if (mpNodes.getBuffer()[static_cast<int>(i0_8)] != nullptr) {
                if (static_cast<cAISensorNode*>(mpNodes.getBuffer()[static_cast<int>(i0_8)])->getRes() != nullptr) {
                    if ((static_cast<unsigned long>(static_cast<cAISensorNode*>(mpNodes.getBuffer()[static_cast<int>(i0_8)])->getRes()->mGroupFlag) & static_cast<unsigned long>(mEnableGroupFlag)) == 0) {
                        if (static_cast<cAISensorNode*>(mpNodes.getBuffer()[static_cast<int>(i0_8)])->getRes()->mGroupFlag == 0) {
                            static_cast<cAISensorNode*>(mpNodes.getBuffer()[static_cast<int>(i0_8)])->searchSensor(dst, param, mFunc, mpFuncParam);
                        }
                    } else {
                        static_cast<cAISensorNode*>(mpNodes.getBuffer()[static_cast<int>(i0_8)])->searchSensor(dst, param, mFunc, mpFuncParam);
                    }
                }
            }
            if (node_num != (i0_8 + 1u)) {
                i0_8 += 1u;
            } else {
                break;
            }
        }
    }
}

void cpAISensor::setActiveGroupAll(bool active) {
    if (active) {
        mEnableGroupFlag = 0xFFFFFFFF;
    } else {
        mEnableGroupFlag = 0;
    }
}

void cpAISensor::setActiveGroup(bool active, u32 flag) {
    if (active) {
        mEnableGroupFlag = static_cast<s32>(flag | mEnableGroupFlag);
    } else {
        mEnableGroupFlag = static_cast<s32>(mEnableGroupFlag & (~flag));
    }
}

const MtDTI& cpAISensor::getDTI() const {
    return cpAISensor::DTI;
}

const MtDTI& cAISensorNode::getDTI() const {
    return cAISensorNode::DTI;
}

template MtTypedArray<cAISensorNode>::~MtTypedArray();

