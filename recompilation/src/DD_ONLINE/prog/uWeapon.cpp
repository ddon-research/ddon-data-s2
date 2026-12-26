// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uWeapon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cDelegate.h"
#include "cOcdBase.h"
#include "cOcdEnchant.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rDDOModelMontage.h"
#include "../../XFramework/rModel.h"
#include "rNpcConstItem.h"
#include "rWeaponOffset.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCnsWeapon.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uWeapon::getDTI() const {
    return uWeapon::DTI;
}

uWeapon::~uWeapon() {
    if (mCnsWeapon.mLength != 0) {
        u32 v0_0 = mCnsWeapon.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCnsWeapon.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCnsWeapon.mpArray[i0_3];
                v1_0 = mCnsWeapon.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCnsWeapon.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsWeapon.mpArray));
    }
    mCnsWeapon.mpArray = nullptr;
    mCnsWeapon.mBufsiz = 0;
    mCnsWeapon.mLength = 0;
    if (mpModelRes != nullptr) {
        mpModelRes->release();
        mpModelRes = nullptr;
    }
    if (mpMontage != nullptr) {
        mpMontage->release();
        mpMontage = nullptr;
    }
}

uWeapon* uWeapon::createWeaponModel(nWeapon::WEAPON_CATEGORY wepCategory, cWeaponResTable* pWepResData, uModel* pParent, nWeapon::MODEL_TYPE model_type, u8 partsPatern, s8 colorPatern) {
    uWeapon* pWpn = uWeapon::createWeaponModelCore(static_cast<u32>(wepCategory), pWepResData, pParent, model_type, partsPatern, static_cast<s8>(static_cast<unsigned int>(colorPatern)));
    if (pWpn != nullptr) {
        pWpn->mWepCategory = wepCategory;
    }
    return pWpn;
}

uWeapon* uWeapon::createWeaponModel(nWeapon::OTHER_MODEL_INDEX index, cWeaponResTable* pWepResData, uModel* pParent, u8 partsPatern, s8 colorPatern) {
    return uWeapon::createWeaponModelCore(static_cast<u32>(index), pWepResData, pParent, nWeapon::MODEL_TYPE_OTHER, partsPatern, static_cast<s8>(static_cast<unsigned int>(colorPatern)));
}

uWeapon* uWeapon::createWeaponModel(nWeapon::NPC_ITEM_INDEX index, uModel* pParent) {
    cNpcConstItem* pConstItem = sNpcManager::getInstance()->getNpcConstItem(static_cast<u32>(index));
    u32 mtag = pConstItem->getMTag();
    u32 offset = pConstItem->getOffset();
    uWeapon* pWpn = uWeapon::createWeaponModelCore(offset, sGame::getInstance()->getWepResData(mtag, 0u), pParent, nWeapon::MODEL_TYPE_OTHER, static_cast<u8>(0), static_cast<s8>(-1));
    return pWpn;
}

uWeapon* uWeapon::createWeaponModelCore(u32 index, cWeaponResTable* pWepResData, uModel* pParent, nWeapon::MODEL_TYPE model_type, u8 partsPatern, s8 colorPatern) {
    uWeapon* pWeapon = nullptr;
    if (pWepResData == nullptr) {
        return nullptr;
    }
    ARC_TAGID ArcTagId = rArchiveListArray::convTagId(pWepResData->getArcTag());
    if (sArchiveManager::getInstance()->getTagLoadState(ArcTagId) != 0) {
        return nullptr;
    }
    rModel* pMod;
    if (model_type == nWeapon::MODEL_TYPE_PRIMARY || model_type == nWeapon::MODEL_TYPE_OTHER) {
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(pWepResData->getModelResId(), 1u, false));
    } else {
        pMod = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(pWepResData->getModelResId2(), 1u, false));
    }
    if (pMod == nullptr) {
        return nullptr;
    }
    pWeapon = static_cast<uWeapon*>(sUnitManager::newDDOModel(uWeapon::DTI, nullptr).mpUnit);
    if (pWeapon != nullptr) {
        pWeapon->mpOwner = pParent;
        pWeapon->setModel(pMod);
        pWeapon->setParent(pParent, 0);
        pWeapon->mpWepResData = pWepResData;
        pWeapon->setParts(partsPatern);
        pWeapon->setColor(colorPatern);
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        bool result = sArchiveManager::getInstance()->isEnableArcRes(ArcTagId, SearchId);
        if (result) {
            rDDOModelMontage* pMontage = static_cast<rDDOModelMontage*>(sArchiveManager::getInstance()->createRes(ArcTagId, SearchId, 1u, false));
            if (pMontage != nullptr) {
                pWeapon->mpMontage = pMontage;
                pMontage->addRef();
                pWeapon->mHideInfo = pMontage->getHideInfo(partsPatern);
                pWeapon->mModelType = pMontage->getModelType();
                pMontage->release();
            }
        }
        pWeapon->mpModelRes = pMod;
        pMod->addRef();
        rWeaponOffset* pWeaponOffset = nullptr;
        switch (model_type) {
        case nWeapon::MODEL_TYPE_PRIMARY:
            pWeaponOffset = static_cast<rWeaponOffset*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_PRIMARY_WPN_OFS", 1u, false));
            break;
        case nWeapon::MODEL_TYPE_SECONDARY:
            pWeaponOffset = static_cast<rWeaponOffset*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_SECONDARY_WPN_OFS", 1u, false));
            break;
        case nWeapon::MODEL_TYPE_OTHER:
            pWeaponOffset = static_cast<rWeaponOffset*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_OTHER_WPN_OFS", 1u, false));
            break;
        }
        if (pWeaponOffset != nullptr) {
            cWeaponOffset* pData = pWeaponOffset->getData(index);
            if (pData != nullptr) {
                pWeapon->mConstType = pData->mConstType;
                pWeapon->mCnsJointNo[0] = pData->mJntNo;
                pWeapon->mCnsRot[0] = pData->mRot * 0.0174532924f;
                pWeapon->mCnsTrans[0] = pData->mOfs;
                pWeapon->mCnsFat[0] = pData->mFat;
                pWeapon->mCnsJointNo[1] = pData->mJntNoHold;
                pWeapon->mCnsRot[1] = pData->mRotHold * 0.0174532924f;
                pWeapon->mCnsTrans[1] = pData->mOfsHold;
                pWeapon->mCnsFat[1] = pData->mFatHold;
                pWeapon->mCnsJointNo[2] = pData->mJntNoDamage;
                pWeapon->mCnsRot[2] = pData->mRotDamage * 0.0174532924f;
                pWeapon->mCnsTrans[2] = pData->mOfsDamage;
                pWeapon->mCnsFat[2] = pData->mFatDamage;
                pWeapon->mCnsJointNo[3] = pData->mJntNoSpecial;
                pWeapon->mCnsRot[3] = pData->mRotSpecial * 0.0174532924f;
                pWeapon->mCnsTrans[3] = pData->mOfsSpecial;
                pWeapon->mCnsFat[3] = pData->mFatSpecial;
            }
            pWeaponOffset->release();
        }
        if (pParent != nullptr) {
            pWeapon->setDrawView(pParent->getDrawView());
            sUnit* pUnit = sUnit::getInstance();
            pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(pParent->getMoveLine())), pWeapon, sUnitExt::GPT_PLAYER_SUB1);
        }
    }
    pMod->release();
    return pWeapon;
}

void uWeapon::setup() {
    this->uDDOModel::setup();
    if (mpOwner != nullptr) {
        mLightGroup = mpOwner->getLightGroup();
        mDrawMode = mpOwner->mDrawMode;
        if (mpOwner->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpOwner);
            pDDOModel->callbackSetMotion.cDelegateCore<void, void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::add(static_cast<MtObject*>(this), &::uWeapon::callbackSetMotion, "");
        }
    }
    if (mJointNum != 0) {
        for (unsigned int i0_11 = 0;;) {
            Joint* t0 = mJoint;
            if ((&t0[i0_11]) != nullptr) {
                uCnsWeapon* t1 = new (16u) uCnsWeapon;
                if (t1 != nullptr) {
                    t1->set(static_cast<uModel*>(this), t0[i0_11].mNo, 1000u);
                    t1->mpWeapon = this;
                    u32 t2 = mCnsWeapon.mLength;
                    u32 t3 = mCnsWeapon.mBufsiz;
                    if (t2 < t3) {
                        mCnsWeapon.mLength = t2 + 1u;
                        mCnsWeapon.mpArray[t2] = static_cast<MtObject*>(t1);
                    } else {
                        void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                        memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                        memcpy(t4, static_cast<const void*>(mCnsWeapon.mpArray), static_cast<size_t>(mCnsWeapon.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsWeapon.mpArray));
                        mCnsWeapon.mpArray = static_cast<MtObject* *>(t4);
                        mCnsWeapon.mBufsiz = t3 + 32u;
                        u32 t5 = mCnsWeapon.mLength;
                        mCnsWeapon.mLength = t5 + 1u;
                        mCnsWeapon.mpArray[t5] = static_cast<MtObject*>(t1);
                    }
                }
            }
            if ((i0_11 + 1u) < mJointNum) {
                i0_11 += 1u;
            } else {
                break;
            }
        }
    }
    uModel* v3_11 = mpOwner;
    if (v3_11 != nullptr) {
        const MtDTI& t6 = v3_11->getDTI();
        MT_CTSTR v3_1 = uHuman::DTI.mName;
        const MtDTI* v3_0 = &t6;
        unsigned int i5_3;
        uHuman* pHOwner;
        const MtDTI* v6_0;
        for (;;) {
            if (v3_1 != v3_0->mName) {
                if (v3_0->mpParent != nullptr) {
                    v3_0 = v3_0->mpParent;
                } else {
                    break;
                }
            } else {
                static_cast<uHuman*>(v3_11)->requestCraftEnchantMode(static_cast<uDDOModel*>(this), false);
                static_cast<uHuman*>(v3_11)->connectCraftEnchantMode();
                i5_3 = 8193;
                pHOwner = static_cast<uHuman*>(v3_11);
                for (;;) {
                    if (pHOwner->getOcdCtrlPtr()->isOcdActive(i5_3)) {
                        cOcdBase* pOcdBase = pHOwner->getOcdCtrlPtr()->getObjCondition(i5_3);
                        if (pOcdBase != nullptr) {
                            const MtDTI& t7 = pOcdBase->getDTI();
                            MT_CTSTR v6_1 = cOcdEnchant::DTI.mName;
                            v6_0 = &t7;
                            for (;;) {
                                if (v6_1 != v6_0->mName) {
                                    if (v6_0->mpParent != nullptr) {
                                        v6_0 = v6_0->mpParent;
                                    } else {
                                        break;
                                    }
                                } else {
                                    static_cast<cOcdEnchant*>(pOcdBase)->resetEffect();
                                    if (pHOwner->isBakeWep()) {
                                        pHOwner->mFlgBakeWepEnchantFinish = false;
                                    } else {
                                        static_cast<cOcdEnchant*>(pOcdBase)->callEnchantEffect();
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    if ((i5_3 + 1u) != 8198) {
                        i5_3 += 1u;
                    } else {
                        goto loop_d59907_end;
                    }
                }
                break;
            }
        }
        loop_d59907_end:;
    }
    callbackUpdateMatrix();
}

void uWeapon::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", reinterpret_cast<s32*>(&mMode), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", reinterpret_cast<s32*>(&mStatus), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWepCategory", reinterpret_cast<s32*>(&mWepCategory), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsJointNo", &mCnsJointNo[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsRot", &mCnsRot[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsTrans", &mCnsTrans[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsFat", &mCnsFat[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeaponScale", &mWeaponScale, 0u, 0u);
}

void uWeapon::move() {
    if (mpOwner == nullptr) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
        if ((t1 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
            return;
        }
    } else {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpOwner) + 16)) & 0x3FF0000u) | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFC00FFFFu);
        this->uDDOModel::move();
        moveMotion();
        const MtDTI& t0 = mpOwner->getDTI();
        MT_CTSTR v0_1 = uDDOActorModelPl::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                static_cast<uDDOActorModelPl*>(mpOwner)->setWeaponDisp(this);
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

void uWeapon::moveAfter() {
    this->uDDOModel::moveAfter();
    if (mpOwner == nullptr) {
        return;
    }
    mTransparency = mpOwner->getTransparency();
    mDrawMode = mpOwner->mDrawMode;
}

void uWeapon::kill() {
    this->uDDOModel::kill();
}

void uWeapon::updatePtr() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isEnable()) {
        return;
    }
    mpOwner = nullptr;
}

__attribute__((weak)) void uWeapon::updateOffset() {
    DDON_STUB("uWeapon::updateOffset")
    /* stub */
}

void uWeapon::callbackUpdateMatrix() {
    // Approximate from the ELF
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    if (mpOwner == nullptr) {
        return;
    } else {
        updateOffset();
        const MtDTI& t0 = mpOwner->getDTI();
        v0_1 = uHuman::DTI.mName;
        v0_0 = &t0;
    }
    for (;;) {
        if (v0_1 == v0_0->mName) {
            uHuman* pHuman = static_cast<uHuman*>(mpOwner);
            if (pHuman->mpCharacterEdit != nullptr) {
                if (pHuman->mpCharacterEdit->mpResource != nullptr) {
                    mWeaponScale = pHuman->mpCharacterEdit->getHeightScale();
                }
            }
            u32 t1 = mOffsetNo;
            float t2 = _FSin(mCnsRot[t1].x, 0u, 0);
            float t3 = _FSin(mCnsRot[t1].y, 0u, 0);
            float t4 = _FSin(mCnsRot[t1].z, 0u, 0);
            float t5 = _FSin(mCnsRot[t1].x, 1u, 0);
            float t6 = _FSin(mCnsRot[t1].y, 1u, 0);
            float t7 = _FSin(mCnsRot[t1].z, 1u, 0);
            mOffsetRot.m[0].x = t6 * t7;
            mOffsetRot.m[0].y = t4 * t6;
            mOffsetRot.m[0].z = -t3;
            mOffsetRot.m[0].w = 0.0f;
            mOffsetRot.m[1].x = (t2 * (t3 * t7)) - (t4 * t5);
            mOffsetRot.m[1].y = (t2 * (t3 * t4)) + (t5 * t7);
            mOffsetRot.m[1].z = t2 * t6;
            mOffsetRot.m[1].w = 0.0f;
            mOffsetRot.m[2].x = (t2 * t4) + (t5 * (t3 * t7));
            mOffsetRot.m[2].y = (t5 * (t3 * t4)) - (t2 * t7);
            mOffsetRot.m[2].z = t5 * t6;
            mOffsetRot.m[2].w = 0.0f;
            mOffsetRot.m[3].x = 0.0f;
            mOffsetRot.m[3].y = 0.0f;
            mOffsetRot.m[3].z = 0.0f;
            mOffsetRot.m[3].w = 1.0f;
            mOffsetTrans.x = mCnsTrans[mOffsetNo].x;
            mOffsetTrans.y = mCnsTrans[mOffsetNo].y;
            mOffsetTrans.z = mCnsTrans[mOffsetNo].z;
            mOffsetTrans.pad_ = 0.0f;
            mCnsJntNo = static_cast<u32>(mCnsJointNo[mOffsetNo]);
            mFatRate = mCnsFat[mOffsetNo];
            updateLocalMatrix();
            updateWorldMatrix();
            updateBoundary();
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    u32 t1 = mOffsetNo;
    float t2 = _FSin(mCnsRot[t1].x, 0u, 0);
    float t3 = _FSin(mCnsRot[t1].y, 0u, 0);
    float t4 = _FSin(mCnsRot[t1].z, 0u, 0);
    float t5 = _FSin(mCnsRot[t1].x, 1u, 0);
    float t6 = _FSin(mCnsRot[t1].y, 1u, 0);
    float t7 = _FSin(mCnsRot[t1].z, 1u, 0);
    mOffsetRot.m[0].x = t6 * t7;
    mOffsetRot.m[0].y = t4 * t6;
    mOffsetRot.m[0].z = -t3;
    mOffsetRot.m[0].w = 0.0f;
    mOffsetRot.m[1].x = (t2 * (t3 * t7)) - (t4 * t5);
    mOffsetRot.m[1].y = (t2 * (t3 * t4)) + (t5 * t7);
    mOffsetRot.m[1].z = t2 * t6;
    mOffsetRot.m[1].w = 0.0f;
    mOffsetRot.m[2].x = (t2 * t4) + (t5 * (t3 * t7));
    mOffsetRot.m[2].y = (t5 * (t3 * t4)) - (t2 * t7);
    mOffsetRot.m[2].z = t5 * t6;
    mOffsetRot.m[2].w = 0.0f;
    mOffsetRot.m[3].x = 0.0f;
    mOffsetRot.m[3].y = 0.0f;
    mOffsetRot.m[3].z = 0.0f;
    mOffsetRot.m[3].w = 1.0f;
    mOffsetTrans.x = mCnsTrans[mOffsetNo].x;
    mOffsetTrans.y = mCnsTrans[mOffsetNo].y;
    mOffsetTrans.z = mCnsTrans[mOffsetNo].z;
    mOffsetTrans.pad_ = 0.0f;
    mCnsJntNo = static_cast<u32>(mCnsJointNo[mOffsetNo]);
    mFatRate = mCnsFat[mOffsetNo];
    updateLocalMatrix();
    updateWorldMatrix();
    updateBoundary();
}

void uWeapon::callbackSetMotion(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
}

u32 uWeapon::getNpcItemArcTag(u32 index) {
    cNpcConstItem* pConstItem = sNpcManager::getInstance()->getNpcConstItem(index);
    u32 mtag = pConstItem->getMTag();
    cWeaponResTable* pWepResData = sGame::getInstance()->getWepResData(mtag, 0u);
    if (pWepResData != nullptr) {
        return rArchiveListArray::convTagId(pWepResData->mArcTag.ptr());
    } else {
        return 0;
    }
}

void uWeapon::setParts(u8 partsPatern) {
    if (mpWepResData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(mpWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        setParts(ArcTagId, SearchId, partsPatern);
    }
}

void uWeapon::setColor(s8 colorPatern) {
    if (mpWepResData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(mpWepResData->getArcTag());
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MONTAGE");
        setColor(ArcTagId, SearchId, colorPatern);
    }
}

inline uWeapon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWeapon::MyDTI uWeapon::DTI("uWeapon", &::uDDOModel::DTI, 9696ul, 0u, 0u);

MtObject* uWeapon::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uWeapon;
}

template MtTypedArray<uCnsWeapon>::~MtTypedArray();

