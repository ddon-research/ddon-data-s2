// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cDamageMsg.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cHitGeom.h"
#include "cHitInfoAfterLocal.h"
#include "cHitNode.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "sObjCollision.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cDamageMsg::getDTI() const {
    return cDamageMsg::DTI;
}

void* cDamageMsg::operator new(size_t sz, u32 align) {
    return cDamageMsg::getAllocator()->memAlloc(sz, align, cDamageMsg::DTI.getID());
}

void cDamageMsg::operator delete(void* p_addr) {
    cDamageMsg::getAllocator()->memFree(p_addr);
}

void cDamageMsg::makeInfoFromHitNode(const cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        if (pHitInfo->mpAtkModel != nullptr) {
            if (pHitInfo->mpAtkModel->isEnable()) {
                mData.mAttackerUID = pHitInfo->mpAtkModel->mUnitParam;
                if (pHitInfo->mpAtkNode == nullptr) {
                    mData.mAttackParamUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                } else {
                    if (pHitInfo->mpAtkNode->getAttackParam() == nullptr) {
                        mData.mAttackParamUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                    } else {
                        if (pHitInfo->mpAtkNode->getAttackParamRes() == nullptr) {
                            mData.mAttackParamUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                        } else {
                            mData.mAttackParamUID = sObjCollision::getInstance()->makeParamUID(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pHitInfo->mpAtkNode->getAttackParamRes()) + 144), pHitInfo->mpAtkNode->getAttackParam()->mIndex);
                        }
                    }
                }
                if (pHitInfo->mpDfdNode != nullptr) {
                    if (pHitInfo->mpDfdNode->getCollNode() != nullptr) {
                        if (pHitInfo->mpDfdNode->getCollNodeRes() == nullptr) {
                            mData.mDfdNodeUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                        } else {
                            mData.mDfdNodeUID = sObjCollision::getInstance()->makeParamUID(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pHitInfo->mpDfdNode->getCollNodeRes()) + 144), static_cast<u32>(pHitInfo->mpDfdGeom->mpSrcGeom->mIndex | static_cast<int>(static_cast<unsigned int>(pHitInfo->mpDfdNode->getCollNode()->mIndex) * 0x10000)));
                        }
                    } else {
                        mData.mDfdNodeUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                    }
                } else {
                    mData.mDfdNodeUID = sObjCollision::getInstance()->makeParamUID(0u, 0u);
                }
                mData.mDamageDir.x = pHitInfo->mHitNormal.x;
                mData.mDamageDir.y = pHitInfo->mHitNormal.y;
                mData.mDamageDir.z = pHitInfo->mHitNormal.z;
                mData.mDamageDir.pad_ = 0.0f;
                if (pHitInfo->mpAtkNode != nullptr) {
                    if (pHitInfo->mpAtkNode->getCollNode() != nullptr) {
                        mData.mAttackAttr = pHitInfo->mpAtkModel->replaceCollisionAttr(pHitInfo->mpAtkNode->getCollNode()->getAttr(), pHitInfo->mpAtkNode->getCollNode());
                    } else {
                        mData.mAttackAttr = 0;
                    }
                } else {
                    mData.mAttackAttr = 0;
                }
                if (pHitInfo->mpAtkModel->mIsShlBase) {
                    mData.mIsAttackerShl = true;
                    if (static_cast<uShlBase*>(pHitInfo->mpAtkModel)->getOwner() != nullptr) {
                        mData.mShlOwnerID = static_cast<uShlBase*>(pHitInfo->mpAtkModel)->getOwner()->getUnitParam();
                    }
                    mLocalInfo.mpShlAtkPtr = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
                }
                mData.mAtkAdjustUniqueId = pHitInfo->mAtkAdjustUniqueId;
                mLocalInfo.mHitPos.x = pHitInfo->mHitPos.x;
                mLocalInfo.mHitPos.y = pHitInfo->mHitPos.y;
                mLocalInfo.mHitPos.z = pHitInfo->mHitPos.z;
                mLocalInfo.mHitPos.pad_ = 0.0f;
            }
        }
    }
}

inline cDamageMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageMsg::MyDTI cDamageMsg::DTI("cDamageMsg", &::MtObject::DTI, 128ul, 0u, 0u);

MtObject* cDamageMsg::MyDTI::newInstance() const {
    return new (16u) cDamageMsg;
}

