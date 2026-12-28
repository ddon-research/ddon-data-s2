// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpDDMrlMgr.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cDDMaterialCtrl.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rOutlineParamList.h"
#include "sEffectExt.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModel.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "uPlayer.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpDDMrlMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpDDMrlMgr::MyDTI cpDDMrlMgr::DTI("cpDDMrlMgr", &::cpComponent::DTI, 5152ul, 0u, 0u);

inline cpDDMrlMgr::cMaterialAnimationRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpDDMrlMgr::cMaterialAnimationRequestData::MyDTI cpDDMrlMgr::cMaterialAnimationRequestData::DTI("cpDDMrlMgr::cMaterialAnimationRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cpDDMrlMgr::MyDTI::newInstance() const {
    return new (16u) cpDDMrlMgr;
}

void* cpDDMrlMgr::operator new(size_t sz, u32 align) {
    return cpDDMrlMgr::getAllocator()->memAlloc(sz, align, cpDDMrlMgr::DTI.getID());
}

MtObject* cpDDMrlMgr::cMaterialAnimationRequestData::MyDTI::newInstance() const {
    return new (16u) cpDDMrlMgr::cMaterialAnimationRequestData;
}

void cpDDMrlMgr::move() {
    mShaderModePriority = 0;
    if (mShaderMode != mpDDMrlCtrl.mShaderMode) {
        mbDirtyShaderMode = true;
        mpDDMrlCtrl.setShaderMode(mShaderMode);
    }
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr && mShaderMode != mpDDMrlCtrlEquip[i]->mShaderMode) {
            mbDirtyShaderMode = true;
            mpDDMrlCtrlEquip[i]->setShaderMode(mShaderMode);
        }
    }
    if (mpDDMrlCtrl.mBaseShaderMode != 0) {
        mbDirtyBaseShaderMode = true;
    }
    if (mpDDMrlCtrl.mShaderMode != 0) {
        mbDirtyShaderMode = true;
    }
    if (mpDDMrlCtrl.mMaterialMode != 0) {
        mbDirtyMrlMode = true;
    } else {
        mbDirtyMrlMode = !mpDDMrlCtrl.getMaterialData(0)->isEnd();
        for (u32 i = 0; i < 16; i++) {
            if (mbDirtyMrlMode) {
                break;
            }
            if (mpDDMrlCtrlEquip[i] != nullptr) {
                mbDirtyMrlMode = !mpDDMrlCtrlEquip[i]->getMaterialData(0)->isEnd();
            }
        }
    }
    if (mpDDMrlCtrl.mClipMode != 0) {
        mbDirtyMrlMode = true;
    }
    if (mpDDMrlCtrl.mEmissionMode != 1) {
        mbDirtyMrlMode = true;
    }
    if (mpDDMrlCtrl.mOutlineMode != 0) {
        mbDirtyMrlMode = true;
    }
    if (!mbDirtyAnim && !mbDirtyBaseShaderMode && !mbDirtyShaderMode && !mbDirtyMrlMode && !mbDirtyOutline) {
        mbDirty = false;
        return;
    }
    mbDirty = true;
    mOutlineCtrl.update(this);
    updateMaterialAnimation();
    mpDDMrlCtrl.update();
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->update();
        }
    }
    bool dirty = isActionSomethingAnimation();
    if (dirty) {
        uBaseModel* pBaseModel = static_cast<uBaseModel*>(mpOwner);
        pBaseModel->setCacheMode(uBaseModel::CACHE_NONE);
    }
    mbDirtyAnim = dirty;
    mbDirtyBaseShaderMode = (mpDDMrlCtrl.getBaseShaderMode() != 0);
    mbDirtyShaderMode = (mpDDMrlCtrl.getShaderMode() != 0);
    mbDirtyMrlMode = (mpDDMrlCtrl.getMaterialMode() != 0);
    mbDirtyOutline = false;
    if (mbDirtyAnim || mbDirtyBaseShaderMode || mbDirtyShaderMode || mbDirtyMrlMode || mbDirtyOutline) {
        mbDirty = true;
    }
}

void cpDDMrlMgr::updateMaterialAnimation() {
    cDDMaterialCtrl::cShaderDataAnimation* sda = mpDDMrlCtrl.getAdvAnimData();
    cDDMaterialCtrl::cShaderDataAnimationToDefault* sdad = mpDDMrlCtrl.getRetAnimData();
    u32 NowNum = mNowMARD.length();
    u32 OldNum = mOldMARD.length();
    for (u32 NowIdx = 0; NowIdx < NowNum; NowIdx++) {
        cMaterialAnimationRequestData* pNow = mNowMARD.at(NowIdx);
        if (!pNow->mIsMaintenance) {
            sda->addRequestData(pNow->getName(), pNow->getMaterialId(), pNow->getSupFrame(), pNow->getReqFrame());
        }
    }
    for (u32 OldIdx = 0; OldIdx < OldNum; OldIdx++) {
        bool Request = true;
        cMaterialAnimationRequestData* pOld = mOldMARD.at(OldIdx);
        for (u32 NowIdx = 0; NowIdx < NowNum; NowIdx++) {
            cMaterialAnimationRequestData* pNow = mNowMARD.at(NowIdx);
            if (pOld->getMaterialId() == pNow->getMaterialId() &&
                strstr(pOld->getName(), pNow->getName()) != nullptr) {
                Request = false;
                break;
            }
        }
        if (Request) {
            sdad->addRequestData(pOld->getName(), pOld->getMaterialId(), pOld->getSupFrame(), pOld->getReqFrame());
        }
    }
    mOldMARD.deleteAll(true);
    for (u32 NowIdx = 0; NowIdx < NowNum; NowIdx++) {
        mOldMARD.add(new (16u) cMaterialAnimationRequestData(*mNowMARD.at(NowIdx)));
    }
    mNowMARD.deleteAll(true);
    OldNum = mOldMARD.length();
    for (u32 OldIdx = 0; OldIdx < OldNum; OldIdx++) {
        cMaterialAnimationRequestData* pOld = mOldMARD.at(OldIdx);
        if (strstr(pOld->getName(), "Death") != nullptr) {
            requestMaterialAnimation("Death", 0, nullptr);
            break;
        }
    }
    if (OldNum == 0 || (OldNum == 1 && strstr(mOldMARD.at(0)->getName(), "Animation") != nullptr)) {
        requestMaterialAnimation("Animation", 0, nullptr);
    }
}

void cpDDMrlMgr::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpDDMrlMgr::setOwner(MtObject* pOwner) {
    mOwnerModelKind = 0;
    cpComponent::setOwner(pOwner);
    if (pOwner->isKindOf(uBaseModel::DTI)) {
        mpDDMrlCtrl.setOwner(static_cast<uBaseModel*>(pOwner));
    }
    if (pOwner->isKindOf(uDDOModel::DTI)) {
        mOwnerModelKind |= MOK_DDOMODEL;
    }
    if (pOwner->isKindOf(uPlayer::DTI)) {
        mOwnerModelKind |= MOK_PLAYER;
    }
    if (pOwner->isKindOf(uEnemy::DTI)) {
        mOwnerModelKind |= MOK_ENEMY;
    }
    if (pOwner->isKindOf(uHumanEnemy::DTI)) {
        mOwnerModelKind |= MOK_HUMANENEMY;
    }
    if (pOwner->isKindOf(uDDOActorModel::DTI)) {
        mOwnerModelKind |= MOK_ACTORMODEL;
    }
    if (pOwner->isKindOf(uHuman::DTI)) {
        mOwnerModelKind |= MOK_HUMAN;
    }
    if (pOwner->isKindOf(uWeapon::DTI)) {
        mOwnerModelKind |= MOK_WEAPON;
    }
    if (mOwnerModelKind == 0) {
        mOwnerModelKind = MOK_OTHER;
    }
    mpDDMrlCtrl.setOwnerModelKind(mOwnerModelKind);
}

void cpDDMrlMgr::setCommonStateMrlCtrl() {
    if (mbDirty) {
        if (mpOwner != nullptr) {
            mpDDMrlCtrl.setCommonState();
            for (unsigned int i0_3 = 0; i0_3 != 16; i0_3 = i0_3 + 1u) {
                if (mpDDMrlCtrlEquip[i0_3] != nullptr) {
                    mpDDMrlCtrlEquip[i0_3]->cDDMaterialCtrl::setCommonState();
                }
            }
        }
    }
}

void cpDDMrlMgr::initDDMaterialCtrl() {
    mpDDMrlCtrl.init();
    mbDirtyMrlMode = true;
    mbDirty = true;
    mbDirtyAnim = true;
    mbDirtyBaseShaderMode = true;
    mbDirtyShaderMode = true;
    mbDirtyOutline = false;
}

void cpDDMrlMgr::setup() {
    mpDDMrlCtrl.mControlEnable = 0xFFFFFFFF;
}

void cpDDMrlMgr::requestMaterialMode(u32 set) {
    mbDirtyMrlMode = true;
    mpDDMrlCtrl.setMaterialMode(set);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setMaterialMode(set);
        }
    }
}

void cpDDMrlMgr::resetMaterialMode() {
    mbDirtyMrlMode = true;
    mpDDMrlCtrl.setMaterialMode(0u);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setMaterialMode(0u);
        }
    }
}

void cpDDMrlMgr::setDefaultMaterialMode(u32 set) {
    mpDDMrlCtrl.mDefMaterialMode = set;
}

void cpDDMrlMgr::requestBlackModel() {
    mbDirtyMrlMode = true;
    mpDDMrlCtrl.setMaterialMode(1u);
    mpDDMrlCtrl.setDataMaterialDiffuseColor(MtVector4::Zero);
    mpDDMrlCtrl.setDataMaterialSpecularColor(MtVector4::Zero);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setMaterialMode(1u);
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setDataMaterialDiffuseColor(MtVector4::Zero);
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setDataMaterialSpecularColor(MtVector4::Zero);
        }
    }
}

void cpDDMrlMgr::requestDeadShader() {
    mbDirtyMrlMode = true;
    mbDirtyBaseShaderMode = true;
    bool isEnemy = (mOwnerModelKind & MOK_ENEMY) != 0;
    if (isExistAnimation("Death")) {
        if (isEnemy) {
            mpDDMrlCtrl.setBaseShaderMode(0);
        }
        requestMaterialAnimationDead();
        return;
    }
    mpDDMrlCtrl.setMaterialMode(2);
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->setMaterialMode(2);
        }
    }
    if (isEnemy) {
        mpDDMrlCtrl.setBaseShaderMode(2);
    }
}

bool cpDDMrlMgr::isEndDeadShader() {
    mbDirty = true;
    bool ret = false;
    if ((mOwnerModelKind & 4) != 0) {
        ret = static_cast<cDDMaterialCtrl::cShaderDataDamage*>(mpDDMrlCtrl.mBaseShaderData.getBuffer()[2])->isEnd();
    }
    if ((mOwnerModelKind & 0x20) != 0) {
        ret = static_cast<cDDMaterialCtrl::cShaderDataMaterial*>(mpDDMrlCtrl.mMaterialData.getBuffer()[2])->isEnd();
    }
    return ret;
}

void cpDDMrlMgr::requestAilmentShader(u32 type, u32 prio) {
    if (mShaderModePriority > prio) {
        return;
    }
    mShaderModePriority = prio;
    mShaderMode = type;
    MtTypedArray<uDDOModel> TargetArray;
    getTargetModelArray(&TargetArray, false);
    u32 TargetNum = TargetArray.length();
    for (u32 TargetIdx = 0; TargetIdx < TargetNum; TargetIdx++) {
        TargetArray.at(TargetIdx)->mpDDMrlMgr->requestAilmentShader(type, prio);
    }
}

void cpDDMrlMgr::getTargetModelArray(MtTypedArray<uDDOModel>* pTargetArray, bool isAddThis) {
    cpEquip* equip = nullptr;
    if (mOwnerModelKind & MOK_DDOMODEL) {
        uDDOModel* owner = static_cast<uDDOModel*>(getOwner());
        equip = static_cast<cpEquip*>(owner->getRootComponent()->find(cpEquip::DTI, true, true));
        if (isAddThis) {
            pTargetArray->add(owner);
        }
        if (mOwnerModelKind & MOK_PLAYER) {
            uPlayer* pl = static_cast<uPlayer*>(getOwner());
            for (u32 i = 0; i < pl->mSpecialEquipArray.length(); i++) {
                pTargetArray->add(pl->getSpecialEquipArray(i));
            }
        }
    }
    if (mOwnerModelKind & MOK_ACTORMODEL) {
        uDDOActorModel* owner = static_cast<uDDOActorModel*>(getOwner());
        equip = static_cast<cpEquip*>(owner->getRootComponent()->find(cpEquip::DTI, true, true));
    }
    getTargetModelArray(pTargetArray, equip);
}

void cpDDMrlMgr::requestBloodStainPhase(u32 phase) {
    if (mpDDMrlCtrl.mBaseShaderMode == 4 || (mOwnerModelKind & 4) == 0) {
        return;
    }
    mbDirtyBaseShaderMode = true;
    mpDDMrlCtrl.getBloodStainData()->requestPhase(phase);
    mpDDMrlCtrl.setBaseShaderMode(3);
}

void cpDDMrlMgr::requestHakuryuStonePhase(u32 phase) {
    mbDirtyBaseShaderMode = true;
    mpDDMrlCtrl.getHakuryuStoneData()->requestPhase(phase);
    mpDDMrlCtrl.setBaseShaderMode(4);
}

void cpDDMrlMgr::requestEnchantMaterialAnimation(u32 elemType) {
    if (elemType <= 1u) {
        mbDirtyMrlMode = true;
        mpDDMrlCtrl.setMaterialMode(0u);
        for (unsigned int i0_3 = 0; i0_3 != 16; i0_3 = i0_3 + 1u) {
            if (mpDDMrlCtrlEquip[i0_3] != nullptr) {
                mpDDMrlCtrlEquip[i0_3]->cDDMaterialCtrl::setMaterialMode(0u);
            }
        }
    } else {
        mbDirtyMrlMode = true;
        mpDDMrlCtrl.setMaterialMode(elemType + 1u);
        for (u32 i = 0; i != 16; i = i + 1u) {
            if (mpDDMrlCtrlEquip[i] != nullptr) {
                mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setMaterialMode(elemType + 1u);
            }
        }
    }
}

void cpDDMrlMgr::resetEnchantMaterialAnimation() {
    mbDirtyMrlMode = true;
    mpDDMrlCtrl.setMaterialMode(0u);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setMaterialMode(0u);
        }
    }
}

void cpDDMrlMgr::requestAlchemyShellLevel(u32 level) {
    mbDirtyMrlMode = true;
    static_cast<cDDMaterialCtrl::cShaderDataMaterialAlchemyShell*>(mpDDMrlCtrl.mMaterialData.mpArray[18])->requestLevel(level);
    mpDDMrlCtrl.setMaterialMode(18u);
}

void cpDDMrlMgr::setStonePassageFrame(f32 set) {
    static_cast<cDDMaterialCtrl::cShaderDataStone*>(mpDDMrlCtrl.mShaderData[5])->setPassageFrame(set);
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i]) {
            static_cast<cDDMaterialCtrl::cShaderDataStone*>(mpDDMrlCtrlEquip[i]->mShaderData[5])->setPassageFrame(set);
        }
    }
}

void cpDDMrlMgr::setGoldPassageFrame(f32 set) {
    static_cast<cDDMaterialCtrl::cShaderDataGold*>(mpDDMrlCtrl.mShaderData[6])->setPassageFrame(set);
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i]) {
            static_cast<cDDMaterialCtrl::cShaderDataGold*>(mpDDMrlCtrlEquip[i]->mShaderData[6])->setPassageFrame(set);
        }
    }
}

void cpDDMrlMgr::setErosionLevel(s32 setLevel) {
    static_cast<cDDMaterialCtrl::cShaderDataErosion*>(mpDDMrlCtrl.mShaderData.mpArray[7])->requestLevel(setLevel);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            static_cast<cDDMaterialCtrl::cShaderDataErosion*>(mpDDMrlCtrlEquip[i]->mShaderData.::MtArray::mpArray[7])->requestLevel(setLevel);
        }
    }
}

void cpDDMrlMgr::setToDefaultFrame(u32 set) {
    mpDDMrlCtrl.getToDefaultData()->setEndFrame(static_cast<f32>(set));
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->getToDefaultData()->setEndFrame(static_cast<f32>(set));
        }
    }
}

void cpDDMrlMgr::requestMaterialAnimation(MT_CTSTR name, u32 MaterialId, MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>* pTgtArray) {
    cMaterialAnimationRequestData* pAddMARD = new (16u) cMaterialAnimationRequestData;
    if (pAddMARD) {
        if (isExistSameDataFromOld(name, MaterialId) || isActionAnimation(name, MaterialId)) {
            pAddMARD->setIsMaintenance(true);
        }
        if (strstr(pAddMARD->getName(), "Death") != nullptr) {
            pAddMARD->setSupFrame(0.0f);
        }
        pAddMARD->setName(name);
        pAddMARD->setMaterialId(MaterialId);
        mbDirtyAnim = true;
        if (pTgtArray) {
            pTgtArray->add(pAddMARD);
        } else {
            mNowMARD.add(pAddMARD);
        }
    }
}

bool cpDDMrlMgr::isActionAnimation(MT_CTSTR name, u32 MaterialId) {
    mbDirtyMrlMode = true;
    uBaseModel* bm = static_cast<uBaseModel*>(getOwner());
    if (bm == nullptr) {
        return false;
    }
    for (u32 MaterialIndex = 0; MaterialIndex < bm->getMaterialNum(); MaterialIndex++) {
        nDraw::Material* mate = bm->getMaterial(MaterialIndex);
        nDraw::Animation* anim = mate->getAnimationData();
        if (MaterialId == 0 || mate->getID() == MaterialId) {
            if (anim) {
                s32 animIndex = anim->getNo(name);
                if (animIndex == -1) {
                    continue;
                }
                for (u32 SlotIndex = 0; SlotIndex < 4; SlotIndex++) {
                    s32 animActIdx = mate->getAnimation(static_cast<nDraw::Material::SLOT_TYPE>(SlotIndex));
                    if (animIndex == animActIdx) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cpDDMrlMgr::isExistSameDataFromOld(MT_CTSTR name, u32 MaterialId) {
    u32 OldNum = mOldMARD.length();
    for (u32 OldIdx = 0; OldIdx < OldNum; OldIdx++) {
        if (mOldMARD.at(OldIdx)->isSameData(name, MaterialId)) {
            return true;
        }
    }
    return false;
}

void cpDDMrlMgr::requestMaterialAnimation(u32 num, u32 MaterialId) {
    requestMaterialAnimation(cpDDMrlMgr::ANIM_NAME_TBL[num], MaterialId, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
}

void cpDDMrlMgr::requestMaterialAnimationWeakPoint(u32 num) {
    if (num != 3) {
        if (num == 2) {
            requestMaterialAnimation("Weakpoint2", 0u, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
        } else {
            if (num == 1) {
                requestMaterialAnimation("Weakpoint1", 0u, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
            }
        }
    } else {
        requestMaterialAnimation("Weakpoint3", 0u, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
    }
}

void cpDDMrlMgr::requestMaterialAnimationPartsbreak(u32 Id) {
    if (Id == 0) {
        return;
    }
    requestMaterialAnimation(cpDDMrlMgr::ANIM_NAME_TBL[(Id <= 9u) ? (Id + 7u) : 8u], 0u, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
}

void cpDDMrlMgr::requestMaterialAnimationLevel(u32 PartsId, u32 LevelId) {
    if (PartsId <= 9u) {
        if (LevelId <= 4u) {
            requestMaterialAnimation(cpDDMrlMgr::ANIM_NAME_TBL[LevelId + 17u], PartsId + (cDDMaterialCtrl::cShaderDataAnimation::MRL_ANIM_LEVEL_START_MATERIAL_ID), static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
        }
    }
}

void cpDDMrlMgr::requestOutlineMode(u32 mode) {
    mpDDMrlCtrl.setOutlineMode(mode);
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            mpDDMrlCtrlEquip[i]->cDDMaterialCtrl::setOutlineMode(mode);
        }
    }
}

void cpDDMrlMgr::setOutlineColor(MtVector4& endOCol, MtVector4& endICol) {
    cDDMaterialCtrl::cShaderDataOutline* pOlData = mpDDMrlCtrl.getOutlineData();
    pOlData->setOColor(endOCol);
    pOlData->setIColor(endICol);
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            pOlData = mpDDMrlCtrlEquip[i]->getOutlineData();
            pOlData->setOColor(endOCol);
            pOlData->setIColor(endICol);
        }
    }
}

void cpDDMrlMgr::setOutlineParam(u32 mode, u32 blendT, u32 colT, MtVector4& colO, MtVector4& colI, f32 balanceOffset, f32 balanceScale, f32 balance) {
    requestOutlineMode(mode);
    setOutlineColor(colO, colI);
    cDDMaterialCtrl::cShaderDataOutline* pOlData = mpDDMrlCtrl.getOutlineData();
    pOlData->setBlendType(blendT);
    pOlData->setColorType(colT);
    pOlData->setBalanceOffset(balanceOffset);
    pOlData->setBalanceScale(balanceScale);
    pOlData->setBalance(balance);
    for (u32 i = 0; i < 16; i++) {
        if (mpDDMrlCtrlEquip[i] != nullptr) {
            pOlData = mpDDMrlCtrlEquip[i]->getOutlineData();
            pOlData->setBlendType(blendT);
            pOlData->setColorType(colT);
            pOlData->setBalanceOffset(balanceOffset);
            pOlData->setBalanceScale(balanceScale);
            pOlData->setBalance(balance);
        }
    }
}

void cpDDMrlMgr::requestOutline(sEffectExt::OUTLINE type) {
    mbDirty = true;
    mbDirtyOutline = true;
    mOutlineCtrl.request(type);
    MtTypedArray<uDDOModel> TargetArray;
    getTargetModelArray(&TargetArray, false);
    u32 TargetNum = TargetArray.length();
    for (u32 TargetIdx = 0; TargetIdx < TargetNum; TargetIdx++) {
        TargetArray.at(TargetIdx)->mpDDMrlMgr->requestOutline(type);
    }
}

void cpDDMrlMgr::setOutlineTypeSdl(u32 type) {
    mSdlOutlineRequestNo = type;
    if (type <= 39u) {
        requestOutline(static_cast<sEffectExt::OUTLINE>(type));
    }
}

void cpDDMrlMgr::releaseDDMrlCtrlEquip(cDDMaterialCtrl* set) {
    u32 i = 0;
    cDDMaterialCtrl* * p1 = &mpDDMrlCtrlEquip[0];
    do {
        if (set == (*p1)) {
            *p1 = nullptr;
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 15u);
}

void cpDDMrlMgr::setDDMrlCtrlEquip(cDDMaterialCtrl* set) {
    u32 i = 0;
    cDDMaterialCtrl* * p1 = &mpDDMrlCtrlEquip[0];
    do {
        if ((*p1) == nullptr) {
            *p1 = set;
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 15u);
}

cpDDMrlMgr::cpDDMrlMgr() {
    mpDDMrlCtrlEquip[0] = nullptr;
    mpDDMrlCtrlEquip[1] = nullptr;
    mpDDMrlCtrlEquip[2] = nullptr;
    mpDDMrlCtrlEquip[3] = nullptr;
    mpDDMrlCtrlEquip[4] = nullptr;
    mpDDMrlCtrlEquip[5] = nullptr;
    mpDDMrlCtrlEquip[6] = nullptr;
    mpDDMrlCtrlEquip[7] = nullptr;
    mpDDMrlCtrlEquip[8] = nullptr;
    mpDDMrlCtrlEquip[9] = nullptr;
    mpDDMrlCtrlEquip[10] = nullptr;
    mpDDMrlCtrlEquip[11] = nullptr;
    mpDDMrlCtrlEquip[12] = nullptr;
    mpDDMrlCtrlEquip[13] = nullptr;
    mpDDMrlCtrlEquip[14] = nullptr;
    mpDDMrlCtrlEquip[15] = nullptr;
    mShaderMode = 0;
    mShaderModePriority = 0;
    mOwnerModelKind = 0;
    mSdlOutlineRequestNo = 40;
    mbDirtyMrlMode = false;
    mbDirtyOutline = false;
    mbDirty = false;
    mbDirtyAnim = false;
    mbDirtyBaseShaderMode = false;
    mbDirtyShaderMode = false;
}

cpDDMrlMgr::~cpDDMrlMgr() {
    if (mNowMARD.mLength != 0) {
        u32 v0_0 = mNowMARD.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNowMARD.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNowMARD.mpArray[i0_3];
                v1_0 = mNowMARD.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNowMARD.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNowMARD.mpArray));
    }
    mNowMARD.mpArray = nullptr;
    mNowMARD.mBufsiz = 0;
    mNowMARD.mLength = 0;
    if (mOldMARD.mLength != 0) {
        u32 v3_0 = mOldMARD.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mOldMARD.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mOldMARD.mpArray[i3_3];
                v4_0 = mOldMARD.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOldMARD.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOldMARD.mpArray));
    }
    mOldMARD.mpArray = nullptr;
    mOldMARD.mBufsiz = 0;
    mOldMARD.mLength = 0;
}

void cpDDMrlMgr::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDDMaterialCtrl", reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::getDDMrlCtrl), reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::setDDMrlCtrl), 160u, reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::getDDMrlCtrlNum), reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::setDDMrlCtrlNum));
    s << MtProperty(static_cast<MtObject*>(this), "SetToDefaultFrame", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::setToDefaultFrame), 0u, 20u);
    s << MtProperty(static_cast<MtObject*>(this), "RequestMaterialMode", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::requestMaterialMode), 0u, 12u);
    s << MtProperty(static_cast<MtObject*>(this), "RequestHakuryuStonePhase0", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::requestHakuryuStonePhase), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "RequestHakuryuStonePhase1", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::requestHakuryuStonePhase), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "RequestHakuryuStonePhase2", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::requestHakuryuStonePhase), 0u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "RequestHakuryuStonePhase3", static_cast<MT_MFUNC32>(&::cpDDMrlMgr::requestHakuryuStonePhase), 0u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSdlOutlineRequestNo", reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::getOutlineTypeSdl), reinterpret_cast<MT_MFUNC>(&::cpDDMrlMgr::setOutlineTypeSdl), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01a58930 __attribute__((used)) = &cpDDMrlMgr::getDDMrlCtrl;

void cpDDMrlMgr::setDDMrlCtrl(cDDMaterialCtrl* ptr, u32 set) {
}

static auto ddon_emit_0x01a58950 __attribute__((used)) = &cpDDMrlMgr::getDDMrlCtrlNum;

void cpDDMrlMgr::setDDMrlCtrlNum(u32 set) {
}

static auto ddon_emit_0x01a58970 __attribute__((used)) = &cpDDMrlMgr::getOutlineTypeSdl;

void cpDDMrlMgr::requestElementEmMode(u32 Element) {
    unsigned int i0_3;
    if (Element != 1) {
        mpDDMrlCtrl.setMaterialMode(Element + 17u);
        return;
    } else {
        mbDirtyMrlMode = true;
        mpDDMrlCtrl.setMaterialMode(0u);
        i0_3 = 0;
    }
    for (;;) {
        if (mpDDMrlCtrlEquip[i0_3] != nullptr) {
            mpDDMrlCtrlEquip[i0_3]->cDDMaterialCtrl::setMaterialMode(0u);
        }
        if ((i0_3 + 1u) != 16) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
}

void cpDDMrlMgr::getTargetModelArray(MtTypedArray<uDDOModel>* pTargetArray, cpEquip* pEquip) {
    if (pEquip == nullptr) {
        return;
    }
    for (u32 wpIndex = 0; wpIndex < 4; wpIndex++) {
        uWeapon* weapon = pEquip->getWeapon(wpIndex);
        if (weapon != nullptr) {
            pTargetArray->add(weapon);
        }
    }
    for (u32 arIndex = 0; arIndex < 7; arIndex++) {
        uArmor* armor = pEquip->getArmor(arIndex);
        if (armor != nullptr) {
            pTargetArray->add(armor);
        }
    }
    uDDOModel* pSpeEquip[6] = {
        pEquip->getHair(),
        pEquip->getBeard(),
        pEquip->getMakeup(),
        pEquip->getUnderwear(),
        pEquip->getUnderwear2(),
        pEquip->getLantern(),
    };
    for (u32 i = 0; i < 6; i++) {
        if (pSpeEquip[i] != nullptr) {
            pTargetArray->add(pSpeEquip[i]);
        }
    }
}

const MtDTI& cpDDMrlMgr::getDTI() const {
    return cpDDMrlMgr::DTI;
}

const MtDTI& cpDDMrlMgr::cMaterialAnimationRequestData::getDTI() const {
    return cpDDMrlMgr::cMaterialAnimationRequestData::DTI;
}

template MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>::~MtTypedArray();

