// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uArmor.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "cpSoftBody.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rDDOModelMontage.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "../../XFramework/rModel.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uArmor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uArmor::MyDTI uArmor::DTI("uArmor", &::uDDOModel::DTI, 9424ul, 0u, 0u);

MtObject* uArmor::MyDTI::newInstance() const {
    return new (16u) uArmor;
}

uArmor* uArmor::createArmorModel(cWeaponResTable* pWepResData, uModel* pParent, u8 partsPatern, s8 colorPatern) {
    if (pParent != nullptr && pParent->getMoveLine() == NOT_CHAINED) {
        return nullptr;
    }
    if (pWepResData == nullptr) {
        return nullptr;
    }
    uArmor* pArmor = nullptr;
    ARC_TAGID ArcTagId = rArchiveListArray::convTagId(pWepResData->getArcTag());
    if (sArchiveManager::getInstance()->getTagLoadState(ArcTagId) != 0) {
        return nullptr;
    }
    rModel* pModelRes = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(pWepResData->getModelResId(), 1u, false));
    rDeformWeightMap* pDwmRes = static_cast<rDeformWeightMap*>(sArchiveManager::getInstance()->createRes(pWepResData->mpDeformWeightMapRes.getResId(), 1u, false));
    if (pModelRes == nullptr) {
        return nullptr;
    }
    pArmor = createArmorModel(pParent, pModelRes, pDwmRes);
    if (pArmor != nullptr) {
        pArmor->setArchiveInfo(pWepResData);
        pArmor->mPartsPatern = partsPatern;
        pArmor->mColorPatern = colorPatern;
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        bool result = sArchiveManager::getInstance()->isEnableArcRes(ArcTagId, SearchId);
        if (result) {
            rDDOModelMontage* pMontage = static_cast<rDDOModelMontage*>(sArchiveManager::getInstance()->createRes(ArcTagId, SearchId, 1u, false));
            if (pMontage != nullptr) {
                pArmor->mpMontage = pMontage;
                pMontage->addRef();
                pArmor->mHideInfo = pMontage->getHideInfo(partsPatern);
                pArmor->mModelType = pMontage->getModelType();
                if (pMontage->isModelTypeNP(partsPatern)) {
                    pArmor->mMontageType = 1u;
                }
                pArmor->mOtherInfo = 0;
                if (!pMontage->isPlayExpression(partsPatern)) {
                    pArmor->mOtherInfo |= 1 << OTHER_INFO_NOT_PLAY_EXPRESSION;
                }
                if (pMontage->isBodyShakeBust(partsPatern)) {
                    pArmor->mOtherInfo |= 1 << OTHER_INFO_SHAKE_BUST;
                }
                pMontage->release();
            }
        }
    }
    pModelRes->release();
    if (pDwmRes != nullptr) {
        pDwmRes->release();
    }
    return pArmor;
}

uArmor* uArmor::createArmorModel(uModel* pParent, rModel* pModelRes, rDeformWeightMap* pDwm) {
    if (pParent == nullptr) {
        return nullptr;
    }
    if (pParent->getMoveLine() == NOT_CHAINED || pModelRes == nullptr) {
        return nullptr;
    }
    // workaround
    uArmor* pArmor = static_cast<uArmor*>(sUnitManager::newDDOModel(uArmor::DTI, nullptr).mpUnit);
    if (pArmor == nullptr) {
        return nullptr;
    }
    pArmor->mpModelRes = pModelRes;
    pModelRes->addRef();
    if (pDwm != nullptr) {
        pArmor->mpDwmRes = pDwm;
        pDwm->addRef();
    }
    pArmor->mpOwner = pParent;
    sUnit* t0 = sUnit::getInstance();
    t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(pParent->getMoveLine())), pArmor, sUnitExt::GPT_PLAYER_SUB1);
    return pArmor;
}

uArmor* uArmor::createArmorModelHumanEnemy(cWeaponResTable* pWepResData, uModel* pParent) {
    if (pParent == nullptr || pParent->getMoveLine() == NOT_CHAINED || pWepResData == nullptr) {
        return nullptr;
    }
    uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(pParent->cast(uHumanEnemy::DTI));
    if (pHmEm == nullptr) {
        return nullptr;
    }
    rModel* pModelRes = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(pWepResData->getModelResId(), 1u, false));
    rDeformWeightMap* pDwmRes = static_cast<rDeformWeightMap*>(sArchiveManager::getInstance()->createRes(pWepResData->mpDeformWeightMapRes.getResId(), 1u, false));
    if (pModelRes == nullptr) {
        return nullptr;
    }
    uArmor* pArmor = createArmorModel(pParent, pModelRes, pDwmRes);
    if (pArmor != nullptr) {
        pArmor->setArchiveInfo(pWepResData);
        pArmor->mUseHumanEnemyMontage = true;
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(pWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        bool result = sArchiveManager::getInstance()->isEnableArcRes(ArcTagId, SearchId);
        if (result) {
            rDDOModelMontage* pMontage = static_cast<rDDOModelMontage*>(sArchiveManager::getInstance()->createRes(ArcTagId, SearchId, 1u, false));
            if (pMontage != nullptr) {
                uDDOModel* pHm = static_cast<uDDOModel*>(pParent);
                u32 type = 0;
                u32 monNum = pMontage->getMontageNum();
                if (monNum >= 2) {
                    u32 monRandom = pHm->getContextInterface().getMontageRandom();
                    type = monRandom % monNum;
                }
                pArmor->mPartsPatern = static_cast<u8>(type);
                pArmor->mColorPatern = -1;
                pArmor->mpMontage = pMontage;
                pMontage->addRef();
                pArmor->mMontageType = 1;
                pArmor->mHideInfo = pMontage->getHideInfo(type);
                pArmor->mModelType = static_cast<u8>(pMontage->getModelType());
                pArmor->mOtherInfo = 0;
                if (!pMontage->isPlayExpression(type)) {
                    pArmor->mOtherInfo |= (1 << OTHER_INFO_NOT_PLAY_EXPRESSION);
                }
                if (pMontage->isBodyShakeBust(type)) {
                    pArmor->mOtherInfo |= (1 << OTHER_INFO_SHAKE_BUST);
                }
                pMontage->release();
            }
        }
    }
    pModelRes->release();
    if (pDwmRes != nullptr) {
        pDwmRes->release();
    }
    return pArmor;
}

uArmor::~uArmor() {
    if (mpModelRes != nullptr) {
        mpModelRes->release();
        mpModelRes = nullptr;
    }
    if (mpDwmRes != nullptr) {
        mpDwmRes->release();
        mpDwmRes = nullptr;
    }
    if (mpMontage == nullptr) {
        return;
    }
    mpMontage->release();
    mpMontage = nullptr;
}

void uArmor::setup() {
    this->uDDOModel::setup();
    if (mpModelRes != nullptr) {
        setModel(mpModelRes);
    }
    if (mpOwner != nullptr) {
        setParent(static_cast<uCoord*>(mpOwner), -1);
        if (mpOwner != nullptr) {
            mLightGroup = mpOwner->getLightGroup();
            mDrawMode = mpOwner->mDrawMode;
        }
    }
    if (mpDwmRes != nullptr) {
        if (mpSoftBody != nullptr) {
            mpSoftBody->setSoftBody(static_cast<uModel*>(this), mpDwmRes, 1u);
        }
    }
    if (mUseHumanEnemyMontage) {
        if (mpMontage != nullptr) {
            mpMontage->applyMontage(static_cast<uModel*>(this), mPartsPatern);
        }
    } else {
        setParts(mPartsPatern);
        setColor(mColorPatern);
    }
}

void uArmor::setParts(u8 partsPatern) {
    if (mpWepResData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(mpWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        setParts(ArcTagId, SearchId, partsPatern);
    }
}

void uArmor::setColor(s8 colorPatern) {
    if (mpWepResData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(mpWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        setColor(ArcTagId, SearchId, colorPatern);
    }
}

void uArmor::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSimSoftBody", reinterpret_cast<MtObject* *>(&mpSimSoftBody), 0u, 0u);
}

void uArmor::createComponent() {
    this->uDDOModel::createComponent();
    cpSoftBody* t0 = new (16u) cpSoftBody;
    if (t0 == nullptr) {
        return;
    }
    t0->setParent(mComponentMgr.getRootComponent());
    t0->setOwner(static_cast<MtObject*>(this));
}

void uArmor::move() {
    if (mpOwner == nullptr) {
        setDraw(false);
        return;
    }
    setDrawView(mpOwner->getDrawView());
    uDDOModel::move();
    switch (mRno0) {
    case 0:
        mRno0++;
        break;
    case 1:
        mRno0++;
        if (mpSoftBody != nullptr) {
            mpSoftBody->setActive(true);
        }
        break;
    }
    if (mChangeColor) {
        u32 MatNum = getMaterialNum();
        for (u32 i = 0; i < MatNum; i++) {
            nDraw::Material* pMrl = getMaterial(i);
            if (pMrl != nullptr) {
                if (pMrl->mID == 5) {
                    pMrl->setVectorF(0x5B801801u, mColor);
                }
            }
        }
    }
}

void uArmor::updatePtr() {
    this->uDDOModel::updatePtr();
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpSimSoftBody == nullptr) {
        return;
    }
    if (mpSimSoftBody->isEnable()) {
        return;
    }
    mpSimSoftBody = nullptr;
}

void uArmor::kill() {
    setModel(static_cast<rModel*>(nullptr));
    mpOwner = nullptr;
    if (mpSimSoftBody != nullptr) {
        mpSimSoftBody->kill();
        mpSimSoftBody = nullptr;
    }
    this->uDDOModel::kill();
}

void uArmor::callbackUpdateMatrix() {
    updateLocalMatrix();
    updateWorldMatrix();
    uModel* v0_8 = mpOwner;
    if (v0_8 != nullptr) {
        u32 v0_6 = v0_8->mJointNum;
        if (v0_6 != 0) {
            u32 v0_7 = mJointNum;
            if (v0_7 != 0) {
                Joint* p0_4 = mJoint;
                for (unsigned int i0_5 = 0;;) {
                    if (p0_4 != nullptr) {
                        const u8 t0 = v0_8->mJointTable[p0_4->mNo];
                        if (t0 != 0xFF) {
                            Joint* t1 = v0_8->mJoint;
                            if ((&t1[t0]) != nullptr) {
                                if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p0_4) + 160)) >> 8) & 255u) != 255) {
                                    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p0_4) + 160)) >> 8) & 255u) < v0_6) {
                                        p0_4->mWmat.m[0].x = t1[t0].mWmat.m[0].x;
                                        p0_4->mWmat.m[0].y = t1[t0].mWmat.m[0].y;
                                        p0_4->mWmat.m[0].z = t1[t0].mWmat.m[0].z;
                                        p0_4->mWmat.m[0].w = t1[t0].mWmat.m[0].w;
                                        p0_4->mWmat.m[1] = t1[t0].mWmat.m[1];
                                        p0_4->mWmat.m[2] = t1[t0].mWmat.m[2];
                                        p0_4->mWmat.m[3] = t1[t0].mWmat.m[3];
                                    }
                                } else {
                                    p0_4->mWmat.m[0].x = t1[t0].mWmat.m[0].x;
                                    p0_4->mWmat.m[0].y = t1[t0].mWmat.m[0].y;
                                    p0_4->mWmat.m[0].z = t1[t0].mWmat.m[0].z;
                                    p0_4->mWmat.m[0].w = t1[t0].mWmat.m[0].w;
                                    p0_4->mWmat.m[1] = t1[t0].mWmat.m[1];
                                    p0_4->mWmat.m[2] = t1[t0].mWmat.m[2];
                                    p0_4->mWmat.m[3] = t1[t0].mWmat.m[3];
                                }
                            }
                        }
                    }
                    if ((i0_5 + 1u) < v0_7) {
                        p0_4 += 1;
                        i0_5 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    updateBoundary();
}

void uArmor::moveAfter() {
    this->uDDOModel::moveAfter();
    if (isEnable()) {
        callbackUpdateMatrix();
        if (mpOwner != nullptr) {
            mTransparency = mpOwner->getTransparency();
            mDrawMode = mpOwner->mDrawMode;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpOwner) + 16);
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((t0 & 18439u) == 18434) ? (t1 | 2048u) : (t1 & 0xFFFFF7FFu);
            if ((t1 & 18439u) == 18434) {
                if (((((t0 & 18439u) == 18434) ? (t1 | 2048u) : (t1 & 0xFFFFF7FFu)) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    }
}

void uArmor::draw(cDraw* pDraw) {
    this->uDDOModel::draw(pDraw);
}

void uArmor::setParts() {
    if (mpWepResData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(mpWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        setParts(ArcTagId, SearchId, mPartsPatern);
    }
}

const MtDTI& uArmor::getDTI() const {
    return uArmor::DTI;
}

