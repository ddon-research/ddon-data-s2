// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uDDOActorModelPl.h"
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
#include "../../XFramework/cDraw.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpBakeJointHuman.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpJointEx2.h"
#include "cpJointOrder.h"
#include "cpMotionFilter.h"
#include "cpRootComponent.h"
#include "cpTinyChain.h"
#include "nCharacterData.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rItemList.h"
#include "rJointOrder.h"
#include "rNpcEditData.h"
#include "rNpcLedgerList.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "sContextManager.h"
#include "sEventManager.h"
#include "sItemManager.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModel.h"
#include "../../XFramework/uFullbodyIKHuman2.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uDDOActorModelPl::getDTI() const {
    return uDDOActorModelPl::DTI;
}

uDDOActorModelPl::uDDOActorModelPl() {
    mEnable = true;
    mUnitType = UNIT_MY_PLAYER;
    mUnitNo = 0u;
    mSex = 0u;
    mpCharacterEdit = nullptr;
    mpEquip = nullptr;
    mpBakeJoint = nullptr;
    mWeaponHold = WPN_HOLD_NORMAL;
    mWeaponHoldOld = WPN_HOLD_NORMAL;
    mWeaponCategory = 0u;
    mWpnDispOff = 0u;
    mpFBIK = new (16u) uFullbodyIKHuman2;
    mIsMyPlayer = true;
    mPlayerNo = 0u;
    mpContext = nullptr;
    createComponent();
    mpCharacterEdit = static_cast<cpCharacterEdit*>(mComponentMgr.find(cpCharacterEdit::DTI, true));
    mpEquip = static_cast<cpEquip*>(mComponentMgr.find(cpEquip::DTI, true));
    mpTinyChain = static_cast<cpTinyChain*>(mComponentMgr.find(cpTinyChain::DTI, true));
    mpBakeJoint = static_cast<cpBakeJointHuman*>(mComponentMgr.find(cpBakeJointHuman::DTI, true));
    mpJointOrder = static_cast<cpJointOrder*>(mComponentMgr.find(cpJointOrder::DTI, true));
    mpMotionFilter = static_cast<cpMotionFilter*>(mComponentMgr.find(cpMotionFilter::DTI, true));
    mpNpcEquipRes = nullptr;
    mBakeJointType = 10u;
    mBakeJointTypeOld = 0u;
}

uDDOActorModelPl::~uDDOActorModelPl() {
    if (mpFBIK != nullptr) {
        delete mpFBIK;
        mpFBIK = nullptr;
    }
    if (mpNpcEquipRes == nullptr) {
        return;
    }
    mpNpcEquipRes->release();
    mpNpcEquipRes = nullptr;
}

__attribute__((weak)) void uDDOActorModelPl::setup() {
    DDON_STUB("uDDOActorModelPl::setup")
    /* stub */
}

void uDDOActorModelPl::move() {
    this->uDDOActorModel::move();
    if (!mEnable) {
        return;
    } else {
        if (mpCharacterEdit != nullptr) {
            if (mpMotionFilter != nullptr) {
                if (mpCharacterEdit->mpResource != nullptr) {
                    if (mpCharacterEdit->mpResource->mpEditParam != nullptr) {
                        f32 t0 = mpCharacterEdit->mpResource->mpEditParam->mMotionFilter.getValue();
                        mpMotionFilter->mSex = mpCharacterEdit->mpResource->mpEditParam->mBodyType;
                        mpMotionFilter->setManWoman(t0);
                        mpMotionFilter->update();
                    }
                }
            }
        }
        uFullbodyIKHuman2::Node* v3_0;
        if (mpFBIK == nullptr) {
            goto region_8d2f19;
        } else {
            if (mWeaponCategory != 3) {
                goto region_8d2e74;
            } else {
                if (mWeaponHold == 3) {
                    uFullbodyIKHuman2::Node* t1 = mpFBIK->getNode(uFullbodyIKHuman2::JT_RIGHT_HAND);
                    if (t1 != nullptr) {
                        t1->mActive = true;
                        t1->mpEffTgtModel = static_cast<uModel*>(this);
                        t1->mEffTgtJntNo = 153;
                        t1->mEffTgtAlign = true;
                    }
                    uFullbodyIKHuman2::Node* t2 = mpFBIK->getNode(uFullbodyIKHuman2::JT_LEFT_HAND);
                    if (t2 == nullptr) {
                        goto region_8d2e74;
                    } else {
                        t2->mActive = true;
                        t2->mpEffTgtModel = static_cast<uModel*>(this);
                        t2->mEffTgtJntNo = 154;
                        v3_0 = t2;
                    }
                } else {
                    if (mWeaponHoldOld != 3) {
                        goto region_8d2e74;
                    } else {
                        uFullbodyIKHuman2::Node* t3 = mpFBIK->getNode(uFullbodyIKHuman2::JT_RIGHT_HAND);
                        if (t3 != nullptr) {
                            t3->mActive = false;
                            t3->mpEffTgtModel = nullptr;
                            t3->mEffTgtJntNo = 255;
                            t3->mEffTgtAlign = false;
                        }
                        uFullbodyIKHuman2::Node* t4 = mpFBIK->getNode(uFullbodyIKHuman2::JT_LEFT_HAND);
                        if (t4 == nullptr) {
                            goto region_8d2e74;
                        } else {
                            t4->mActive = false;
                            t4->mpEffTgtModel = nullptr;
                            t4->mEffTgtJntNo = 255;
                            v3_0 = t4;
                        }
                    }
                }
            }
        }
        v3_0->mEffTgtAlign = true;
        region_8d2e74:;
        if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_RIGHT_HAND)->mActive) {
            if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_LEFT_HAND)->mActive) {
                if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_RIGHT_FOOT)->mActive) {
                    if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_LEFT_FOOT)->mActive) {
                        if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_CENTER)->mActive) {
                            if (!mpFBIK->getNode(uFullbodyIKHuman2::JT_LOOK_AT)->mActive) {
                                goto region_8d2f19;
                            }
                        }
                    }
                }
            }
        }
        mpFBIK->updateFullbodyIK();
        region_8d2f19:;
        if (mpEquip != nullptr) {
            uWeapon* t5 = mpEquip->getWeapon(0u);
            if (t5 != nullptr) {
                t5->callbackUpdateMatrix();
            }
            uWeapon* t6 = mpEquip->getWeapon(1u);
            if (t6 != nullptr) {
                t6->callbackUpdateMatrix();
            }
            uWeapon* t7 = mpEquip->getWeapon(2u);
            if (t7 != nullptr) {
                t7->callbackUpdateMatrix();
            }
            uWeapon* t8 = mpEquip->getWeapon(3u);
            if (t8 != nullptr) {
                t8->callbackUpdateMatrix();
            }
            uWeapon* t9 = mpEquip->getLantern();
            if (t9 != nullptr) {
                t9->callbackUpdateMatrix();
            }
        }
        mWeaponHoldOld = mWeaponHold;
        if (mBakeJointType != mBakeJointTypeOld) {
            if (mpBakeJoint != nullptr) {
                mpBakeJoint->requestBake(mBakeJointType, 2);
            }
        }
        u32 v12_3 = mBakeJointType;
        mBakeJointTypeOld = v12_3;
        return;
    }
}

void uDDOActorModelPl::moveAfter() {
    this->uDDOActorModel::moveAfter();
}

void uDDOActorModelPl::draw(cDraw* pDraw) {
    if (!mEnable) {
        return;
    }
    if (mpBakeJoint != nullptr) {
        if (mpBakeJoint->isBaked()) {
            if (mpBakeJoint != nullptr) {
                if (1.0f > mTransparency) {
                    mDissolveEnable = 1;
                } else {
                    mDissolveEnable = 0;
                }
                mpBakeJoint->drawBake(pDraw);
            } else {
                this->uDDOActorModel::draw(pDraw);
            }
        } else {
            this->uDDOActorModel::draw(pDraw);
        }
    } else {
        this->uDDOActorModel::draw(pDraw);
    }
}

void uDDOActorModelPl::createComponent() {
    cpCharacterEdit* pEditComp = new(16) cpCharacterEdit();
    if (pEditComp) {
        pEditComp->setParent(mComponentMgr.getRootComponent());
        pEditComp->setOwner(this);
    }
    cpEquip* pEquipComp = new(16) cpEquip();
    if (pEquipComp) {
        pEquipComp->setParent(mComponentMgr.getRootComponent());
        pEquipComp->setOwner(this);
        if (pEditComp) {
            pEditComp->setEquipComponent(pEquipComp);
        }
    }
    cpComponent* pComp = new(16) cpTinyChain();
    if (pComp) {
        pComp->setParent(mComponentMgr.getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new(16) cpBakeJointHuman();
    if (pComp) {
        pComp->setParent(mComponentMgr.getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new(16) cpJointOrder();
    if (pComp) {
        pComp->setParent(mComponentMgr.getRootComponent());
        pComp->setOwner(this);
    }
}

__attribute__((weak)) void uDDOActorModelPl::initCharacterEdit() {
    DDON_STUB("uDDOActorModelPl::initCharacterEdit")
    /* stub */
}

void uDDOActorModelPl::initWeapon() {
    if (mpEquip == nullptr) {
        return;
    }
    switch (mUnitType) {
    case UNIT_MY_PLAYER:
    case UNIT_OTHER_PLAYER:
    case UNIT_MAIN_PAWN: {
        if (sPlayerManager::getInstance() == nullptr) {
            break;
        }
        u32 Num = cEquipData::getEquipCategoryNum();
        for (u32 i = 0; i < Num; i++) {
            nCharacterData::EQUIP_SLOT_TYPE equipCate = cEquipData::convIndexToEquipCate(i);
            if (equipCate > nCharacterData::EQUIP_SLOT_WEP_SUB) {
                continue;
            }
            u16 itemId = cContextInterface::getContextEquip(mpContext).getEquip(equipCate, 1, true);
            cWeaponResTable* pResTable = cPlayerLoadManager::getWeaponArcTagEx(itemId, mSex);
            if (pResTable == nullptr) {
                continue;
            }
            nWeapon::WEAPON_CATEGORY wepCategory = nWeapon::HAND;
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
            u32 index = 0;
            u8 partsNo1 = 0;
            u8 partsNo2 = 0;
            s8 colorNo1 = -1;
            s8 colorNo2 = -1;
            if (pParam != nullptr) {
                wepCategory = static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory());
                index = cEquipData::convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(pParam->getEquipCategory()));
                partsNo1 = pParam->getModelParts();
                colorNo1 = pParam->getMaterialColNo();
                const cItemParam* pItemParam = cContextInterface::getContextEquip(mpContext).getEquipParam(equipCate, 1, true);
                if (pItemParam != nullptr && pItemParam->getColorNo() > 2) {
                    colorNo1 = pItemParam->getColorNo() + 7;
                }
                if (wepCategory != nWeapon::BOW) {
                    partsNo2 = partsNo1;
                    colorNo2 = colorNo1;
                }
            }
            uWeapon* pWpn0 = uWeapon::createWeaponModel(wepCategory, pResTable, this, nWeapon::MODEL_TYPE_PRIMARY, partsNo1, colorNo1);
            uWeapon* pWpn1 = uWeapon::createWeaponModel(wepCategory, pResTable, this, nWeapon::MODEL_TYPE_SECONDARY, partsNo2, colorNo2);
            mpEquip->setWeapon(index, pWpn0);
            mpEquip->setWeapon(index + 2, pWpn1);
        }
        break;
    }
    case UNIT_NPC: {
        u32 itemIdTbl[4] = {};
        if (mpNpcEquipRes != nullptr) {
            itemIdTbl[0] = mpNpcEquipRes->mWepMain;
            itemIdTbl[1] = mpNpcEquipRes->mWepSub;
        }
        for (u32 i = 0; i < 4; i++) {
            u16 itemId = itemIdTbl[i];
            if (itemId == 0) {
                continue;
            }
            cWeaponResTable* pResTable = cPlayerLoadManager::getWeaponArcTagEx(itemId, mSex);
            if (pResTable == nullptr) {
                continue;
            }
            nWeapon::WEAPON_CATEGORY wepCategory;
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
            if (pParam == nullptr) {
                continue;
            }
            wepCategory = static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory());
            uWeapon* pWpn0 = uWeapon::createWeaponModel(wepCategory, pResTable, this, nWeapon::MODEL_TYPE_PRIMARY, 0, -1);
            uWeapon* pWpn1 = uWeapon::createWeaponModel(wepCategory, pResTable, this, nWeapon::MODEL_TYPE_SECONDARY, 0, -1);
            if (pParam->getEquipCategory() == nCharacterData::EQUIP_SLOT_WEP_MAIN) {
                mpEquip->setWeapon(0, pWpn0);
                mpEquip->setWeapon(2, pWpn1);
            } else {
                mpEquip->setWeapon(1, pWpn0);
                mpEquip->setWeapon(3, pWpn1);
            }
        }
        break;
    }
    }
}

__attribute__((weak)) void uDDOActorModelPl::initEquip() {
    DDON_STUB("uDDOActorModelPl::initEquip")
    /* stub */
}

void uDDOActorModelPl::createGunUnit() {
    for (u32 i = 1; i < 16u; i++) {
        const cEquipData equipData = cContextInterface::getContextEquipConst(mpContext);
        const cItemParam* pItemParam = equipData.getEquipParam(i, nCharacterData::EQUIP_TYPE_VISUAL, true);
        u16 itemNo = pItemParam->getItemNo();
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemNo);
        if (pParam != nullptr) {
            s8 colorPatern;
            if (pItemParam->getColorNo() >= 3) {
                colorPatern = pItemParam->getColorNo() + 7;
            } else {
                colorPatern = pParam->getMaterialColNo();
            }
            if (i <= nCharacterData::EQUIP_SLOT_WEP_SUB) {
                nWeapon::WEAPON_CATEGORY wepCategory = static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory());
                if (wepCategory == nWeapon::GUN) {
                    u32 index = cEquipData::convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(pParam->getEquipCategory()));
                    cWeaponResTable* pResTable = cPlayerLoadManager::getWeaponArcTagEx(pParam->getItemId(), mSex);
                    if (pResTable != nullptr) {
                        uWeapon* pWpn0 = uWeapon::createWeaponModel(wepCategory, pResTable, this, static_cast<nWeapon::MODEL_TYPE>(0), pParam->getModelParts(), colorPatern);
                        mpEquip->setWeapon(index, pWpn0);
                    }
                }
            }
        }
    }
}

s32 uDDOActorModelPl::getArmorIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    switch (static_cast<unsigned int>(category - 3)) {
        case 0:
        {
            return 2;
        }
        case 1:
        {
            return 3;
        }
        case 2:
        {
            return 0;
        }
        case 3:
        {
            return 4;
        }
        case 4:
        {
            return 5;
        }
        case 5:
        {
            return 1;
        }
        case 6:
        {
            return 6;
        }
        default:
        {
            return -1;
        }
    }
}

bool uDDOActorModelPl::isOkMrlCtrl() {
    // Approximate from the ELF
    cpCharacterEdit* pedit = static_cast<cpCharacterEdit*>(mComponentMgr.getRootComponent()->find(cpCharacterEdit::DTI, true, true));
    if (pedit != nullptr) {
        if (pedit->isLoading()) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void uDDOActorModelPl::createProperty(MtPropertyList& s) {
    this->uDDOActorModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnitType", &mUnitType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnitNo", &mUnitNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMyPlayer", &mIsMyPlayer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPlayerNo", &mPlayerNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeaponHold", &mWeaponHold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeaponCategory", &mWeaponCategory, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWpnDispOff", &mWpnDispOff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBakeJointType", &mBakeJointType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCharacterEdit", reinterpret_cast<MtObject* *>(&mpCharacterEdit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFBIK", reinterpret_cast<MtObject* *>(&mpFBIK), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NpcEquip", "resource", reinterpret_cast<MT_MFUNC>(&::uDDOActorModelPl::getNpcEquipRes), reinterpret_cast<MT_MFUNC>(&::uDDOActorModelPl::setNpcEquipRes), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAlbedoCtrl", static_cast<MtObject*>(&mAlbedoCtrl[0]), 32u, 24u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlbedoBlendCtrl", static_cast<MtObject*>(&mAlbedoBlendCtrl[0]), 32u, 24u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmissionCtrl", static_cast<MtObject*>(&mEmissionCtrl[0]), 32u, 24u);
}

__attribute__((weak)) void uDDOActorModelPl::setCommonState(cDraw* pdraw) {
    DDON_STUB("uDDOActorModelPl::setCommonState")
    /* stub */
}

void uDDOActorModelPl::updateWorldMatrix() {
    cJointOrder* pJointOrder;
    if (mJointNum != 0) {
        if (mpBakeJoint != nullptr) {
            if (mpBakeJoint->isBaked()) {
                if (mpJointOrder != nullptr) {
                    if (mpJointOrder->getResource() != nullptr) {
                        pJointOrder = mpJointOrder->getResource()->getData(mpBakeJoint->getBakeType());
                        if (pJointOrder != nullptr) {
                            if (pJointOrder->mpJointTable == nullptr) {
                                this->uModel::updateWorldMatrix();
                                return;
                            } else {
                                u32 v0_0 = mJointNum;
                                if (v0_0 != 0) {
                                    Joint* p0_1 = mJoint;
                                    for (u32 i = 0;;) {
                                        if (p0_1 != nullptr) {
                                            p0_1->mWmat.m[3] = mWmat.m[3];
                                        }
                                        if ((i + 1u) < v0_0) {
                                            p0_1 += 1;
                                            i += 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                        } else {
                            this->uModel::updateWorldMatrix();
                            return;
                        }
                    } else {
                        this->uModel::updateWorldMatrix();
                        return;
                    }
                } else {
                    this->uModel::updateWorldMatrix();
                    return;
                }
            } else {
                this->uModel::updateWorldMatrix();
                return;
            }
        } else {
            this->uModel::updateWorldMatrix();
            return;
        }
    } else {
        this->uBaseModel::updateWorldMatrix();
        return;
    }
    this->uBaseModel::updateWorldMatrix();
    updateJointWorldMatrixEx(pJointOrder->mpJointTable, pJointOrder->mNum, 0u);
}

void uDDOActorModelPl::calcWMat(uModel::Joint* pwk) {
    this->uModel::calcWMat(pwk);
}

void uDDOActorModelPl::calcWMatScaleInherit(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleInherit(pwk);
}

void uDDOActorModelPl::calcWMatScaleGlobal(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleGlobal(pwk);
}

void uDDOActorModelPl::calcWMatNoScale(uModel::Joint* pwk) {
    this->uModel::calcWMatNoScale(pwk);
}

__attribute__((weak)) void uDDOActorModelPl::updateJointWorldMatrixEx(const u8* jointTable, const u32 jointNum, const u32 updateWorldMode) {
    DDON_STUB("uDDOActorModelPl::updateJointWorldMatrixEx")
    /* stub */
}

void uDDOActorModelPl::setWeaponDisp(uWeapon* pWpn) {
    if (mpEquip != nullptr) {
        if (pWpn != nullptr) {
            unsigned int i0_3 = 0;
            for (cpEquip* v0_5 = mpEquip;;) {
                if (pWpn == v0_5->getWeapon(i0_3)) {
                    if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pWpn) + 16);
                        if (((mWpnDispOff >> (i0_3 & 31u)) & 1u) == 0) {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pWpn) + 16) = t0 | 2048u;
                            if ((t0 & 18439u) == 18434) {
                                if (((t0 | 2048u) & 18439u) != 18434) {
                                    pWpn->callbackChangeVisibleTrueToFalse();
                                }
                            }
                        } else {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pWpn) + 16) = t0 & 0xFFFFF7FFu;
                            if ((t0 & 18439u) == 18434) {
                                pWpn->callbackChangeVisibleTrueToFalse();
                            }
                        }
                    } else {
                        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pWpn) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pWpn) + 16) = t1 & 0xFFFFF7FFu;
                        if ((t1 & 18439u) == 18434) {
                            pWpn->callbackChangeVisibleTrueToFalse();
                        }
                    }
                }
                if (i0_3 == 3) {
                    break;
                } else {
                    i0_3 += 1u;
                    v0_5 = mpEquip;
                }
            }
        }
    }
}

rNpcEditData* uDDOActorModelPl::getNpcEquipRes() const {
    return mpNpcEquipRes;
}

void uDDOActorModelPl::setNpcEquipRes(rNpcEditData* pRes) {
    if (pRes == mpNpcEquipRes) {
        return;
    }
    if (mpNpcEquipRes != nullptr) {
        mpNpcEquipRes->release();
        mpNpcEquipRes = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    mpNpcEquipRes = pRes;
    pRes->addRef();
    initWeapon();
    initEquip();
}

inline uDDOActorModelPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModelPl::MyDTI uDDOActorModelPl::DTI("uDDOActorModelPl", &::uDDOActorModel::DTI, 12144ul, 0u, 0u);

MtObject* uDDOActorModelPl::MyDTI::newInstance() const {
    return new (16u) uDDOActorModelPl;
}

const MtDTI& uDDOActorModelPl::cColorCtrl::getDTI() const {
    return uDDOActorModelPl::cColorCtrl::DTI;
}

void uDDOActorModelPl::cColorCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "MaterialID", &mMatNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Color", &mColor, 0u, 0u);
}

inline uDDOActorModelPl::cColorCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModelPl::cColorCtrl::MyDTI uDDOActorModelPl::cColorCtrl::DTI("uDDOActorModelPl::cColorCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* uDDOActorModelPl::cColorCtrl::MyDTI::newInstance() const {
    return new (16u) uDDOActorModelPl::cColorCtrl;
}

