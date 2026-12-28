// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uOmSwingModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSwing.h"
#include "../../XFramework/cUnit.h"
#include "cpEffectProvider.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "rOmParam.h"
#include "../../XFramework/rSwingModel.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sOmManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uSwingModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uOmSwingModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmSwingModel::MyDTI uOmSwingModel::DTI("uOmSwingModel", &::uSwingModel::DTI, 4832ul, 0u, 0u);

void uOmSwingModel::draw(cDraw* pdraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uSwingModel::draw(pdraw);
}

MtObject* uOmSwingModel::MyDTI::newInstance() const {
    return new (16u) uOmSwingModel;
}

void* uOmSwingModel::operator new(size_t sz, u32 align) {
    return uOmSwingModel::getAllocator()->memAlloc(sz, align, uOmSwingModel::DTI.getID());
}

void uOmSwingModel::operator delete(void* p_addr) {
    uOmSwingModel::getAllocator()->memFree(p_addr);
}

uOmSwingModel::uOmSwingModel() {
    mOmID = 0;
    mpControl = nullptr;
    mOmComp.mOmType = 2u;
    mpcPrv = nullptr;
    mpTree = nullptr;
}

uOmSwingModel::~uOmSwingModel() {
    if (mpcPrv == nullptr) {
        return;
    }
    delete mpcPrv;
    mpcPrv = nullptr;
}

void uOmSwingModel::setup() {
    this->cUnit::setup();
    u32 t0 = getHitLightToModel();
    mMaxLightNum = t0;
    mLightGroup = 1;
    mDrawMode = 813;
    mOmComp.setup(static_cast<uBaseModel*>(this));
    if (mpControl == nullptr) {
        if (mpTree != nullptr) {
            const cOmParam* t4 = mpTree->mpOmParam;
            if (t4 != nullptr) {
                rModel* prm = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(t4->mrModel.getResId(), 1u, false));
                setModel(prm);
                if (prm == nullptr) {
                    cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                    if (t5 != nullptr) {
                        mSwing.setSwing(static_cast<rSwingModel*>(t5));
                        t5->release();
                    }
                    if (t4->isOmStatus(4u)) {
                        setDepthBias(0.004f);
                        cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                        setDepthBiasTexture(static_cast<rTexture*>(t6));
                        if (t6 != nullptr) {
                            t6->release();
                        }
                    }
                } else {
                    prm->release();
                    cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                    if (t5 != nullptr) {
                        mSwing.setSwing(static_cast<rSwingModel*>(t5));
                        t5->release();
                    }
                    if (t4->isOmStatus(4u)) {
                        setDepthBias(0.004f);
                        cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                        setDepthBiasTexture(static_cast<rTexture*>(t6));
                        if (t6 != nullptr) {
                            t6->release();
                        }
                    }
                }
            }
        }
    } else {
        const cOmParam* t1 = mpControl->mpOmParam;
        if (t1 == nullptr) {
            if (mpTree != nullptr) {
                const cOmParam* t4 = mpTree->mpOmParam;
                if (t4 != nullptr) {
                    rModel* prm = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(t4->mrModel.getResId(), 1u, false));
                    setModel(prm);
                    if (prm == nullptr) {
                        cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                        if (t5 != nullptr) {
                            mSwing.setSwing(static_cast<rSwingModel*>(t5));
                            t5->release();
                        }
                        if (t4->isOmStatus(4u)) {
                            setDepthBias(0.004f);
                            cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                            setDepthBiasTexture(static_cast<rTexture*>(t6));
                            if (t6 != nullptr) {
                                t6->release();
                            }
                        }
                    } else {
                        prm->release();
                        cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                        if (t5 != nullptr) {
                            mSwing.setSwing(static_cast<rSwingModel*>(t5));
                            t5->release();
                        }
                        if (t4->isOmStatus(4u)) {
                            setDepthBias(0.004f);
                            cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                            setDepthBiasTexture(static_cast<rTexture*>(t6));
                            if (t6 != nullptr) {
                                t6->release();
                            }
                        }
                    }
                }
            }
        } else {
            cResource* t2 = sArchiveManager::getInstance()->createRes(t1->mrSwingModel.getResId(), 1u, false);
            if (t2 != nullptr) {
                mSwing.setSwing(static_cast<rSwingModel*>(t2));
                t2->release();
            }
            if (!t1->isOmStatus(4u)) {
                if (mpTree != nullptr) {
                    const cOmParam* t4 = mpTree->mpOmParam;
                    if (t4 != nullptr) {
                        rModel* prm = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(t4->mrModel.getResId(), 1u, false));
                        setModel(prm);
                        if (prm == nullptr) {
                            cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                            if (t5 != nullptr) {
                                mSwing.setSwing(static_cast<rSwingModel*>(t5));
                                t5->release();
                            }
                            if (t4->isOmStatus(4u)) {
                                setDepthBias(0.004f);
                                cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                                setDepthBiasTexture(static_cast<rTexture*>(t6));
                                if (t6 != nullptr) {
                                    t6->release();
                                }
                            }
                        } else {
                            prm->release();
                            cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                            if (t5 != nullptr) {
                                mSwing.setSwing(static_cast<rSwingModel*>(t5));
                                t5->release();
                            }
                            if (t4->isOmStatus(4u)) {
                                setDepthBias(0.004f);
                                cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                                setDepthBiasTexture(static_cast<rTexture*>(t6));
                                if (t6 != nullptr) {
                                    t6->release();
                                }
                            }
                        }
                    }
                }
            } else {
                setDepthBias(0.004f);
                cResource* t3 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                setDepthBiasTexture(static_cast<rTexture*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mpTree != nullptr) {
                    const cOmParam* t4 = mpTree->mpOmParam;
                    if (t4 != nullptr) {
                        rModel* prm = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(t4->mrModel.getResId(), 1u, false));
                        setModel(prm);
                        if (prm == nullptr) {
                            cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                            if (t5 != nullptr) {
                                mSwing.setSwing(static_cast<rSwingModel*>(t5));
                                t5->release();
                            }
                            if (t4->isOmStatus(4u)) {
                                setDepthBias(0.004f);
                                cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                                setDepthBiasTexture(static_cast<rTexture*>(t6));
                                if (t6 != nullptr) {
                                    t6->release();
                                }
                            }
                        } else {
                            prm->release();
                            cResource* t5 = sArchiveManager::getInstance()->createRes(t4->mrSwingModel.getResId(), 1u, false);
                            if (t5 != nullptr) {
                                mSwing.setSwing(static_cast<rSwingModel*>(t5));
                                t5->release();
                            }
                            if (t4->isOmStatus(4u)) {
                                setDepthBias(0.004f);
                                cResource* t6 = sArchiveManager::getInstance()->createRes(rTexture::DTI, "system\\texture\\XfPCFNoise", 1u, false);
                                setDepthBiasTexture(static_cast<rTexture*>(t6));
                                if (t6 != nullptr) {
                                    t6->release();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uOmSwingModel::move() {
    this->uBaseModel::move();
    mOmComp.move(static_cast<uBaseModel*>(this));
    updateLodDistance();
}

void uOmSwingModel::kill() {
    if (mOmComp.mphEfc[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mOmComp.mphEfc[1], 1u);
        mOmComp.mphEfc[1] = nullptr;
    }
    mOmComp.kill(static_cast<uBaseModel*>(this));
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uOmSwingModel::updateEfcHandle() {
    mOmComp.updateEfcHandle();
}

void uOmSwingModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCoord::applyWorldOffset(offset, absolute_offset);
}

void uOmSwingModel::updateLodDistance() {
    f32 t0 = sOmManager::getInstance()->mAQCLODScale;
    if (t0 > 0.0f) {
        s32 t1 = mpModel->mModelInfo.lowdist;
        mLODMidDist = (1.0f / t0) * static_cast<float>(mpModel->mModelInfo.middist);
        mLODLowDist = (1.0f / t0) * static_cast<float>(t1);
    }
}

f32 uOmSwingModel::getLodDist(f32 vdist, const MtVector3& cpos) {
    f32 returnDist = vdist;
    bool IsTarget = false;
    u32 TargetOmIdList[2] = {512130, 512131};
    u32 TargetOmIdNum = 2;
    if (mpControl != nullptr) {
        u32 ThisOmId = mpControl->getOmID();
        for (u32 TargetOmIdIdx = 0; TargetOmIdIdx < TargetOmIdNum; TargetOmIdIdx++) {
            if (TargetOmIdList[TargetOmIdIdx] == ThisOmId) {
                IsTarget = true;
                break;
            }
        }
    }
    if (IsTarget) {
        returnDist = (cpos - sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0)->getCameraPos()).length();
    }
    return returnDist;
}

const MtDTI& uOmSwingModel::getDTI() const {
    return uOmSwingModel::DTI;
}

