// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpLockOnTargetManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpLockOn.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIAim.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void GUIAIM_TARGET_MARKER_SAFE_END(u32& targetMarkerId);

const MtDTI& cpLockOnTargetManager::getDTI() const {
    return cpLockOnTargetManager::DTI;
}

void* cpLockOnTargetManager::operator new(size_t sz, u32 align) {
    return cpLockOnTargetManager::getAllocator()->memAlloc(sz, align, cpLockOnTargetManager::DTI.getID());
}

cpLockOnTargetManager::cpLockOnTargetManager() {
    mMaxNum = 0;
    mNextIndex = 0;
    for (u32 i = 0; i < 8; ++i) {
        mTargetMarkerIds.elems[i] = 0xffffffff;
    }
    mTargetMarkerIdNow = 0xffffffff;
    mpLockOnLast = nullptr;
    mTargetMarkerType = nGUIAim::TARGET_MARKER_TYPE_MAGIC;
    mLockOnType = nDDOModel::TYPE_COMMON;
    mprSE = nullptr;
    mSENoLockOn = -1;
    mIsInit = false;
    mIsSameMulti = false;
    mEffectiveDist = 3000.0f;
    mMaterialFlag = 0xffffffff;
    mpModel = nullptr;
}

cpLockOnTargetManager::~cpLockOnTargetManager() {
    if (mprSE == nullptr) {
        return;
    }
    mprSE->release();
    mprSE = nullptr;
}

void cpLockOnTargetManager::init(u32 maxLockOnNum, bool isSameMulti, nGUIAim::TARGET_MARKER_TYPE targetMarkerType, nDDOModel::LOCKON_TARGET_TYPE lockOnTargetType) {
    mMaxNum = maxLockOnNum;
    mNextIndex = 0;
    mTargetMarkerIdNow = 0xFFFFFFFF;
    mTargetMarkerIds.elems[6] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[7] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[4] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[5] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[2] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[3] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[0] = 0xFFFFFFFF;
    mTargetMarkerIds.elems[1] = 0xFFFFFFFF;
    mpLockOnLast = nullptr;
    mTargetMarkerType = targetMarkerType;
    mLockOnType = lockOnTargetType;
    mIsInit = true;
    mIsSameMulti = isSameMulti;
    mEffectiveDist = 3000.0f;
    mMaterialFlag = 0xFFFFFFFF;
}

void cpLockOnTargetManager::setMaxLockOnNum(u32 num) {
    mMaxNum = num;
    if (mPtrs.elems[(mNextIndex <= 7u) ? mNextIndex : 0u].mpPtr == nullptr) {
        return;
    }
    mNextIndex = ((mNextIndex + 1u) < num) ? (mNextIndex + 1u) : 0u;
}

__attribute__((weak)) void cpLockOnTargetManager::add(const cpLockOn::cLockOnTarget* p, bool isEffect) {
    DDON_STUB("cpLockOnTargetManager::add")
    /* stub */
}

__attribute__((weak)) bool cpLockOnTargetManager::insertToEmpty(const cpLockOn::cLockOnTarget* p, bool isEffect, bool isSE) {
    DDON_STUB("cpLockOnTargetManager::insertToEmpty")
    return {};
}

__attribute__((weak)) void cpLockOnTargetManager::erase(const cpLockOn::cLockOnTarget* p) {
    DDON_STUB("cpLockOnTargetManager::erase")
    /* stub */
}

void cpLockOnTargetManager::setup() {
    this->cpComponent::setup();
    uDDOModel* p = static_cast<uDDOModel*>(this->mpOwner);
    this->mpModel = p;
    if (p != nullptr && p->isMyPlayer()) {
        rSoundRequest* pRes = static_cast<rSoundRequest*>(sArchiveManager::mpInstance->createRes("Human", "RES_ID_HM_COM_SRQR", 1u, false));
        if (pRes != nullptr) {
            this->mprSE = pRes;
        }
        this->mSENoLockOn = 201;
    }
}

void cpLockOnTargetManager::move() {
    if (mMaxNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            cGeneralPoint* t0 = mPtrs.elems[(i0_3 <= 7u) ? i0_3 : 0u].mpPtr;
            if (t0 != nullptr) {
                if (!t0->mIsActive) {
                    mPtrs.elems[(i0_3 <= 7u) ? i0_3 : 0u].mpPtr = nullptr;
                    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[(i0_3 <= 7u) ? i0_3 : 0u]);
                    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
                }
                uDDOModel* t1 = mpModel;
                if (((((t0->mPos.x - t1->getWorldPos().x) * (t0->mPos.x - t1->getWorldPos().x)) + ((t0->mPos.y - t1->getWorldPos().y) * (t0->mPos.y - t1->getWorldPos().y))) + ((t0->mPos.z - t1->getWorldPos().z) * (t0->mPos.z - t1->getWorldPos().z))) > (mEffectiveDist * mEffectiveDist)) {
                    mPtrs.elems[(i0_3 <= 7u) ? i0_3 : 0u].mpPtr = nullptr;
                    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[(i0_3 <= 7u) ? i0_3 : 0u]);
                    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
                } else {
                    if (t1->isMaster()) {
                        if (t1->mIsPlayer) {
                            if (mTargetMarkerIds.elems[(i0_3 <= 7u) ? i0_3 : 0u] != 0xFFFFFFFFu) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setAimTargetMarkerPos(mTargetMarkerIds.elems[(i0_3 <= 7u) ? i0_3 : 0u], t0->mPos);
                            }
                            if (mTargetMarkerIdNow != 0xFFFFFFFFu) {
                                if (mpLockOnLast != nullptr) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setAimTargetMarkerPos(mTargetMarkerIdNow, mpLockOnLast->mPos);
                                } else {
                                    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
                                }
                            }
                        }
                    }
                }
            } else {
                GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[(i0_3 <= 7u) ? i0_3 : 0u]);
                GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
            }
            if ((i0_3 + 1u) < mMaxNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cpLockOnTargetManager::updateEfcHandle() {
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[0]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[1]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[2]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[3]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[4]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[5]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[6]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIds.elems[7]);
    static_cast<sGUIExt*>(sGUI::getInstance())->updateAimTargetMarkerId(mTargetMarkerIdNow);
}

void cpLockOnTargetManager::end(u32 index) {
    mPtrs.elems[(index <= 7u) ? index : 0u].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[(index <= 7u) ? index : 0u]);
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
}

void cpLockOnTargetManager::endAll() {
    mPtrs.elems[0].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[0]);
    mPtrs.elems[1].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[1]);
    mPtrs.elems[2].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[2]);
    mPtrs.elems[3].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[3]);
    mPtrs.elems[4].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[4]);
    mPtrs.elems[5].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[5]);
    mPtrs.elems[6].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[6]);
    mPtrs.elems[7].mpPtr = nullptr;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIds.elems[7]);
    mNextIndex = 0;
    GUIAIM_TARGET_MARKER_SAFE_END(mTargetMarkerIdNow);
    mIsInit = false;
}

__attribute__((weak)) u32 cpLockOnTargetManager::getLockNum() const {
    DDON_STUB("cpLockOnTargetManager::getLockNum")
    return {};
}

void cpLockOnTargetManager::setLockOnType(nDDOModel::LOCKON_TARGET_TYPE type) {
    mLockOnType = type;
    if (type != nDDOModel::TYPE_SUPPORT) {
        if (type == nDDOModel::TYPE_ATTACK) {
            mSENoLockOn = 202;
        } else {
            if (type == nDDOModel::TYPE_COMMON) {
                mSENoLockOn = 201;
            }
        }
    } else {
        mSENoLockOn = 203;
    }
}

inline cpLockOnTargetManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLockOnTargetManager::MyDTI cpLockOnTargetManager::DTI("cpLockOnTargetManager", &::cpComponent::DTI, 304ul, 0u, 0u);

MtObject* cpLockOnTargetManager::MyDTI::newInstance() const {
    return new (16u) cpLockOnTargetManager;
}

