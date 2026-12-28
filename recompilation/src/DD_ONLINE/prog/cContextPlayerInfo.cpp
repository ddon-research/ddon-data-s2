// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cContextPlayerInfo.h"
#include "../../generated/shared/GpCourseEffect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Skill.h"
#include "cContext.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEquipData.h"
#include "cOcdGoodStatusHuman.h"
#include "cOcdParamRes.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpJob04.h"
#include "cpJob07.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nAbility.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAbilityList.h"
#include "rCalcDamage.h"
#include "rHumanEnemyCustomSkill.h"
#include "rPlayerExpTable.h"
#include "rTbl2.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sObjCollision.h"
#include "sPlayerManager.h"
#include "sWeatherManager.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cContextPlayerInfo::cAbility::MyDTI::newInstance() const {
    return new (16u) cContextPlayerInfo::cAbility;
}

void cContextPlayerInfo::cAbility::createProperty(MtPropertyList& s) {
}

MtObject* cContextPlayerInfo::MyDTI::newInstance() const {
    return new (16u) cContextPlayerInfo;
}

cContextPlayerInfo::cContextPlayerInfo() : mpOwner(nullptr), mpOwnerContext(nullptr) {
    reset();
    setId(4u);
    setWeakHpMax(0.0f);
    setNoBadHpMax(0.0f);
}

cContextPlayerInfo::~cContextPlayerInfo() {
    mChargeEffectUID.clearRefChargeEffect();
}

void cContextPlayerInfo::reset() {
    mBaseInfo.setMaxHP(1.0f);
    mBaseInfo.setFinalMaxHP(1.0f);
    mBaseInfo.setHP(1.0f);
    mBaseInfo.setMaxStamina(1.0f);
    mBaseInfo.setFinalMaxStamina(1.0f);
    mBaseInfo.setStamina(1.0f);
    mJobInfoList.fill(nJobParam::cJobInfo());
    mBaseInfo.setMaxHP(700.0f);
    mBaseInfo.setFinalMaxHP(700.0f);
    mBaseInfo.setHP(700.0f);
    mBaseInfo.setMaxStamina(1000.0f);
    mBaseInfo.setFinalMaxStamina(1000.0f);
    mBaseInfo.setStamina(1000.0f);
    mBaseInfo.setLostPower(120);
    mBaseInfo.setAbilityCapacity(10);
    mBaseInfo.setAbilityCapaLv(1);
    mBaseInfo.setLostNum(3);
    mBaseInfo.setMaxLostNum(3);
    setCurrentJob(nHuman::JOB_ID_NONE);
    for (u32 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        mJobInfoList[i].setLv(0);
        mJobInfoList[i].setExp(0);
        mJobInfoList[i].setAtk(20);
        mJobInfoList[i].setDef(20);
        mJobInfoList[i].setMAtk(20);
        mJobInfoList[i].setMDef(20);
        mJobInfoList[i].setStrength(20);
        mJobInfoList[i].setConstitution(20);
        mJobInfoList[i].setGuts(20);
        mJobInfoList[i].setJobPoint(2000);
    }
    for (u32 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        mFinalJobInfoList[i] = mJobInfoList[i];
    }
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        for (s32 k = 0; k < 20; k++) {
            setCustomSkillLv(nHuman::HM_SKILL_LV_NONE, nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i)), k);
        }
    }
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        for (s32 k = 0; k < 10; k++) {
            setNormalSkillLv(nHuman::HM_SKILL_LV_NONE, nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i)), k);
        }
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            mCustomSkillPalletL[i][j] = nHuman::CUSTOM_SKILL_ID_NONE;
            mCustomSkillPalletR[i][j] = nHuman::CUSTOM_SKILL_ID_NONE;
        }
    }
    mCurrentSkillPallet = nHuman::CUSTOM_SKILL_GROUP_1;
    for (u32 i = 0; i < 471; i++) {
        mAbilityLevelList[i] = 0;
    }
    resetAbility();
    initRefChargeEffect();
}

void cContextPlayerInfo::resetAbility() {
    mAbilityInfoList.elems[0].mIsEnable = true;
    mAbilityInfoList.elems[0].mIsUsed = false;
    mAbilityInfoList.elems[0].mLevel = 1;
    mAbilityInfoList.elems[0].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[1].mIsEnable = true;
    mAbilityInfoList.elems[1].mIsUsed = false;
    mAbilityInfoList.elems[1].mLevel = 1;
    mAbilityInfoList.elems[1].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[2].mIsEnable = true;
    mAbilityInfoList.elems[2].mIsUsed = false;
    mAbilityInfoList.elems[2].mLevel = 1;
    mAbilityInfoList.elems[2].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[3].mIsEnable = true;
    mAbilityInfoList.elems[3].mIsUsed = false;
    mAbilityInfoList.elems[3].mLevel = 1;
    mAbilityInfoList.elems[3].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[4].mIsEnable = true;
    mAbilityInfoList.elems[4].mIsUsed = false;
    mAbilityInfoList.elems[4].mLevel = 1;
    mAbilityInfoList.elems[4].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[5].mIsEnable = true;
    mAbilityInfoList.elems[5].mIsUsed = false;
    mAbilityInfoList.elems[5].mLevel = 1;
    mAbilityInfoList.elems[5].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[6].mIsEnable = true;
    mAbilityInfoList.elems[6].mIsUsed = false;
    mAbilityInfoList.elems[6].mLevel = 1;
    mAbilityInfoList.elems[6].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[7].mIsEnable = true;
    mAbilityInfoList.elems[7].mIsUsed = false;
    mAbilityInfoList.elems[7].mLevel = 1;
    mAbilityInfoList.elems[7].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[8].mIsEnable = true;
    mAbilityInfoList.elems[8].mIsUsed = false;
    mAbilityInfoList.elems[8].mLevel = 1;
    mAbilityInfoList.elems[8].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[9].mIsEnable = true;
    mAbilityInfoList.elems[9].mIsUsed = false;
    mAbilityInfoList.elems[9].mAbilityId = nAbility::ABILITY_ID_NONE;
    mAbilityInfoList.elems[9].mLevel = 1;
}

void cContextPlayerInfo::initRefChargeEffect() {
    if ((sGame::mpInstance) == nullptr) {
        return;
    } else {
        if (mpOwnerContext == nullptr) {
            return;
        } else {
            const MtDTI& t0 = mpOwnerContext->getDTI();
            MT_CTSTR v0_1 = cContextInstNpc::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 == v0_0->mName) {
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
            const MtDTI& t1 = mpOwnerContext->getDTI();
            MT_CTSTR v2_1 = cContextInstHmEm::DTI.mName;
            for (const MtDTI* v2_0 = &t1;;) {
                if (v2_1 == v2_0->mName) {
                    return;
                } else {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        mChargeEffectUID.setUIDNum(sGame::getInstance()->getGPCourseEffectParamVec().mLength);
                        return;
                    }
                }
            }
        }
    }
}

u16 cContextPlayerInfo::getLevel() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return getJobInfo(getCurrentJob()).getLv();
    }
    return 0;
}

u16 cContextPlayerInfo::getLevelJob(u8 job) const {
    if (isSafeJobCheck(job)) {
        return getJobInfo(job).getLv();
    }
    return 0;
}

void cContextPlayerInfo::recoverHP() {
    mBaseInfo.setHP(getFinalMaxHP());
    if (mpOwnerContext) {
        cContextInterface::setHp(mpOwnerContext, nullptr, mBaseInfo.getHP(), 0);
        cContextInterface::setHpWhite(mpOwnerContext, nullptr, mBaseInfo.getHP());
    }
}

void cContextPlayerInfo::recoverBadStatus() {
    if (mpOwner != nullptr) {
        for (u32 i = 0x1001; i < 0x1020; i++) {
            u32 id = i;
            mpOwner->getOcdCtrlPtr()->reqOcdCureForce(id);
        }
    } else {
        cContextInstHm* pInst = mpOwnerContext;
        if (pInst != nullptr) {
            for (u32 i = 0x1001; i < 0x1020; i++) {
                u32 id = i;
                nObjCondition::stOcdActiveData actData;
                actData.reset(true);
                cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
            }
        }
    }
}

void cContextPlayerInfo::recoverBadStatusInLobby() {
    cContextInstHm* pInst = mpOwnerContext;
    if (pInst != nullptr) {
        for (u32 i = 0x1001; i != 0x1020; i++) {
            nObjCondition::stOcdActiveData actData;
            actData.reset(true);
            cContextInterface::setOcdActiveData(pInst, nullptr, i, actData, false);
        }
    }
}

void cContextPlayerInfo::recoverBadStatusInSafeArea() {
    cContextInstHm* pInst = mpOwnerContext;
    if (pInst == nullptr) {
        return;
    }
    
    const u32 cure_tbl[3] = {0x101b, 0x101c, 0x101d};
    const u32 count = sizeof(cure_tbl) / sizeof(cure_tbl[0]);
    for (u32 i = 0; i < count; ++i) {
        const u32 id = cure_tbl[i];
        alignas(nObjCondition::stOcdActiveData) u8 t1[sizeof(nObjCondition::stOcdActiveData)] = {};
        // workaround
        const nObjCondition::stOcdActiveData& actData =
            *reinterpret_cast<const nObjCondition::stOcdActiveData*>(t1);
        cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
    }
}

void cContextPlayerInfo::recoverOcdPlayStartContents() {
    if (mpOwner) {
        for (u32 i = 0; i < 27; i++) {
            u32 id = i + 1;
            if (id == 13) {
                continue;
            }
            mpOwner->getOcdCtrlPtr()->reqOcdCureForce(id);
        }
        for (u32 i = 1; i < 32; i++) {
            u32 id = 0x1000 + i;
            mpOwner->getOcdCtrlPtr()->reqOcdCureForce(id);
        }
        for (u32 i = 1; i < 6; i++) {
            u32 id = 0x2000 + i;
            mpOwner->getOcdCtrlPtr()->reqOcdCureForce(id);
        }
        for (u32 i = 1; i < 10; i++) {
            u32 id = 0x3000 + i;
            if (i == 3 || i == 6 || i == 7) {
                continue;
            }
            mpOwner->getOcdCtrlPtr()->reqOcdCureForce(id);
        }
    } else {
        cContextInstHm* pInst = mpOwnerContext;
        if (pInst) {
            for (u32 i = 0; i < 27; i++) {
                u32 id = i + 1;
                if (id == 13) {
                    continue;
                }
                alignas(2) nObjCondition::stOcdActiveData actData;
                actData.reset(true);
                cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
            }
            for (u32 i = 1; i < 32; i++) {
                u32 id = 0x1000 + i;
                alignas(2) nObjCondition::stOcdActiveData actData;
                actData.reset(true);
                cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
            }
            for (u32 i = 1; i < 6; i++) {
                u32 id = 0x2000 + i;
                alignas(2) nObjCondition::stOcdActiveData actData;
                actData.reset(true);
                cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
            }
            for (u32 i = 1; i < 10; i++) {
                u32 id = 0x3000 + i;
                if (i == 3 || i == 6 || i == 7) {
                    continue;
                }
                alignas(2) nObjCondition::stOcdActiveData actData;
                actData.reset(true);
                cContextInterface::setOcdActiveData(pInst, nullptr, id, actData, false);
            }
        }
    }
}

void cContextPlayerInfo::setHP(f32 hp, bool isWriteContext) {
    mBaseInfo.setHP(hp);
    bool isCheck = true;
    if (mpOwnerContext != nullptr && mpOwnerContext->getDTI() == cContextInstNpc::DTI) {
        isCheck = false;
    }
    if (cContextInterface::getHumanType(mpOwnerContext) == cContextInstHm::HM_TYPE_HUMAN_ENEMY) {
        isCheck = false;
    }
    if (sPlayerManager::getInstance()->isCheckHpMaxOver()) {
        isCheck = false;
    }
    if (isCheck) {
        if (mBaseInfo.getHP() > getFinalMaxHP()) {
            mBaseInfo.setHP(getFinalMaxHP());
        }
    }
    if (isWriteContext && mpOwnerContext != nullptr) {
        cContextInterface::setHp(mpOwnerContext, nullptr, mBaseInfo.getHP(), 0);
        f32 nowWhite = cContextInterface::getHpWhite(mpOwnerContext, nullptr);
        if (mBaseInfo.getHP() > nowWhite) {
            cContextInterface::setHpWhite(mpOwnerContext, nullptr, mBaseInfo.getHP());
        }
    }
}

void cContextPlayerInfo::setContextHP(f32 hp) {
    if (sPlayerManager::getInstance()->isCheckHpMaxOver()) {
        if (hp > getFinalMaxHP()) {
            hp = getFinalMaxHP();
        }
    }
    if (mpOwnerContext != nullptr) {
        bool isCheck = mpOwnerContext->getDTI() == cContextInstNpc::DTI;
        if (cContextInterface::getHumanType(mpOwnerContext) != cContextInstHm::HM_TYPE_HUMAN_ENEMY && !isCheck) {
            f32 whiteHP = cContextInterface::getHpWhite(mpOwnerContext, nullptr);
            if (hp > whiteHP) {
                hp = whiteHP;
            }
            cContextInterface::setHp(mpOwnerContext, nullptr, hp, 0);
        }
    }
}

f32 cContextPlayerInfo::getContextWhiteHP() const {
    if (mpOwnerContext != nullptr) {
        return cContextInterface::getHpWhite(mpOwnerContext, nullptr);
    }
    return 0.0f;
}

void cContextPlayerInfo::setContextWhiteHP(f32 hp) {
    if (sPlayerManager::getInstance()->isCheckHpMaxOver()) {
        if (hp > getFinalMaxHP()) {
            hp = getFinalMaxHP();
        }
    }
    if (mpOwnerContext != nullptr) {
        f32 HP = cContextInterface::getHp(mpOwnerContext, nullptr, 0);
        if (hp < HP) {
            hp = HP;
        }
        cContextInterface::setHpWhite(mpOwnerContext, nullptr, hp);
    }
}

u32 cContextPlayerInfo::getNeedExp(u32 level) {
    cPlayerExpTable* pPlayerExpTable = sGame::getInstance()->getPlayerExpTable(level);
    const u32 max_level = sGame::getInstance()->getPlayerLvMax();
    if (level < max_level) {
        return pPlayerExpTable->mNeedExp;
    } else {
        return 0;
    }
}

void cContextPlayerInfo::setBaseInfo(const nJobParam::cHumanBaseInfo& info) {
    mBaseInfo = info;
    calcStatus(0xff);
    setContextHP(info.getHP());
}

__attribute__((weak)) void cContextPlayerInfo::calcStatus(u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::calcStatus")
    /* stub */
}

void cContextPlayerInfo::setExp(nHuman::JOB_ENUM jobNo, u64 exp, u64 addExp, u64 extraExp, bool ui) {
    u32 index = nHuman::getJobArrayIndex(jobNo);
    mJobInfoList.elems[(index <= 9u) ? index : 0u].mExp_pri = exp;
    if (addExp == 0) {
        return;
    }
    if (!ui) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->addGainInfoQueue(0u, static_cast<s32>(static_cast<unsigned int>(addExp)), static_cast<s32>(static_cast<unsigned int>(extraExp)));
}

void cContextPlayerInfo::setJobPoint(nHuman::JOB_ENUM jobNo, u64 jp) {
    u32 index = nHuman::getJobArrayIndex(jobNo);
    mJobInfoList.elems[(index <= 9u) ? index : 0u].mJobPoint_pri = jp;
}

u32 cContextPlayerInfo::getLostPower() const {
    cContextInstHm* pInst = mpOwnerContext;
    if (pInst != nullptr) {
        if (!cContextInterface::isNpc(pInst)) {
            if (!cContextInterface::isPawn(pInst)) {
                return 15;
            } else {
                return 45;
            }
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return 15;
    }
}

void cContextPlayerInfo::setCustomSkillLv(const nHuman::CUSTOM_SKILL_ENUM id, nHuman::HM_SKILL_LV lv) {
    if (nHuman::isEnableCustomSkillId(id) && getCurrentJob() <= 10 && getCurrentJob() != 0) {
        u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(getCurrentJob()));
        u32 customIndex = nHuman::getCustomSkillIdArrayIndex(id);
        setCustomSkillLv(lv, jobIndex, customIndex);
    }
}

void cContextPlayerInfo::setCustomSkillLvJob(const nHuman::JOB_ENUM job, const nHuman::CUSTOM_SKILL_ENUM id, nHuman::HM_SKILL_LV lv) {
    if (job < nHuman::JOB_ID_END && getCurrentJob() != 0) {
        if (nHuman::isEnableCustomSkillId(id)) {
            u32 jobIndex = nHuman::getJobArrayIndex(job);
            u32 customIndex = nHuman::getCustomSkillIdArrayIndex(id);
            setCustomSkillLv(lv, jobIndex, customIndex);
        }
    }
}

void cContextPlayerInfo::resetCustomSkillLv(nHuman::JOB_ENUM job) {
    if (job < nHuman::JOB_ID_END && job != nHuman::JOB_ID_ERROR) {
        u32 jobIndex = nHuman::getJobArrayIndex(job);
        for (u32 i = 0; i < 20; i++) {
            setCustomSkillLv(static_cast<nHuman::HM_SKILL_LV>(0), jobIndex, i);
        }
    }
}

void cContextPlayerInfo::resetCustomSkillLv() {
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        resetCustomSkillLv(static_cast<nHuman::JOB_ENUM>(i));
    }
}

void cContextPlayerInfo::setNormalSkillLv(const nHuman::GROW_NORMAL_SKILL_ENUM id, nHuman::HM_SKILL_LV lv) {
    if (id <= 10 && getCurrentJob() <= 10) {
        u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(getCurrentJob()));
        u32 normalIndex = nHuman::getNormalSkillIdArrayIndex(id);
        setNormalSkillLv(lv, jobIndex, normalIndex);
    }
}

void cContextPlayerInfo::setNormalSkillLvJob(const nHuman::JOB_ENUM job, const nHuman::GROW_NORMAL_SKILL_ENUM id, nHuman::HM_SKILL_LV lv) {
    if (job > nHuman::JOB_ID_10 || job == nHuman::JOB_ID_ERROR || id > nHuman::GROW_NORMAL_SKILL_ID_09) {
        return;
    }
    u32 jobIndex = nHuman::getJobArrayIndex(job);
    u32 normalIndex = nHuman::getNormalSkillIdArrayIndex(id);
    setNormalSkillLv(lv, jobIndex, normalIndex);
}

void cContextPlayerInfo::resetNormalSkillLv(const nHuman::JOB_ENUM job) {
    if (job <= 10 && job != 0) {
        u32 jobIndex = nHuman::getJobArrayIndex(job);
        for (u32 i = 0; i < 10; i++) {
            setNormalSkillLv(static_cast<nHuman::HM_SKILL_LV>(0), jobIndex, i);
        }
    }
}

void cContextPlayerInfo::resetNormalSkillLv() {
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; ++i) {
        resetNormalSkillLv(static_cast<nHuman::JOB_ENUM>(i));
    }
}

void cContextPlayerInfo::setCustomSkillPalletL(const nHuman::CUSTOM_SKILL_ENUM id, nHuman::CUSTOM_SKILL_PALLET index, nHuman::CUSTOM_SKILL_GROUP group) {
    if (id != nHuman::CUSTOM_SKILL_ID_NONE && id > nHuman::CUSTOM_SKILL_ID_NUM) {
        return;
    }
    if (index == nHuman::CUSTOM_SKILL_PALLET_NONE || index >= nHuman::CUSTOM_SKILL_PALLET_NUM) {
        return;
    }
    if (group == nHuman::CSUTOM_SKILL_GROUP_CURRENT) {
        group = mCurrentSkillPallet;
    }
    if (group == nHuman::CUSTOM_SKILL_GROUP_NONE || group >= nHuman::CUSTOM_SKILL_GROUP_NUM) {
        return;
    }
    mCustomSkillPalletL[index][group] = id;
}

void cContextPlayerInfo::setCustomSkillPalletR(const nHuman::CUSTOM_SKILL_ENUM id, nHuman::CUSTOM_SKILL_PALLET index, nHuman::CUSTOM_SKILL_GROUP group) {
    if (id != nHuman::CUSTOM_SKILL_ID_NONE && id > nHuman::CUSTOM_SKILL_ID_NUM) {
        return;
    }
    if (index == nHuman::CUSTOM_SKILL_PALLET_NONE || index >= nHuman::CUSTOM_SKILL_PALLET_NUM) {
        return;
    }
    if (group == nHuman::CSUTOM_SKILL_GROUP_CURRENT) {
        group = mCurrentSkillPallet;
    }
    if (group == nHuman::CUSTOM_SKILL_GROUP_NONE || group >= nHuman::CUSTOM_SKILL_GROUP_NUM) {
        return;
    }
    mCustomSkillPalletR[index][group] = id;
}

void cContextPlayerInfo::resetCustomSkillPallet() {
    for (u32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            mCustomSkillPalletL[i][j] = nHuman::CUSTOM_SKILL_ID_NONE;
        }
    }
    for (u32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            mCustomSkillPalletR[i][j] = nHuman::CUSTOM_SKILL_ID_NONE;
        }
    }
}

void cContextPlayerInfo::removeReceiveCustomSkill(u8 slotNo, u8 job, nHuman::CUSTOM_SKILL_GROUP group) {
    if (mCurrentJob_pri != job) {
        return;
    }
    if (group == nHuman::CSUTOM_SKILL_GROUP_CURRENT) {
        group = mCurrentSkillPallet;
    }
    if (group == nHuman::CUSTOM_SKILL_GROUP_NONE || group >= nHuman::CUSTOM_SKILL_GROUP_NUM) {
        return;
    }
    u8 slot = 0;
    nHuman::CSGroupConvertCSMsg2Info(slotNo, group, slot);
    switch (slot) {
    case 1:
        mCustomSkillPalletL[nHuman::CUSTOM_SKILL_PALLET_1][group] = nHuman::CUSTOM_SKILL_ID_NONE;
        break;
    case 2:
        mCustomSkillPalletL[nHuman::CUSTOM_SKILL_PALLET_2][group] = nHuman::CUSTOM_SKILL_ID_NONE;
        break;
    case 3:
        mCustomSkillPalletR[nHuman::CUSTOM_SKILL_PALLET_1][group] = nHuman::CUSTOM_SKILL_ID_NONE;
        break;
    case 4:
        mCustomSkillPalletR[nHuman::CUSTOM_SKILL_PALLET_2][group] = nHuman::CUSTOM_SKILL_ID_NONE;
        break;
    }
}

void cContextPlayerInfo::setNowCustomSkillGroup(nHuman::CUSTOM_SKILL_GROUP group) {
    if (group == nHuman::CUSTOM_SKILL_GROUP_NONE) {
        return;
    }
    if (group <= 1) {
        mCurrentSkillPallet = group;
        uHuman* pHm = getOwner();
        if (pHm != nullptr) {
            if (pHm->isMaster()) {
                if (pHm->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->updateFKeyPaletteGuide();
                }
            }
        }
    }
}

void cContextPlayerInfo::setReceiveCustomSkill(CDataSetAcquirementParam* pSkill, nHuman::CUSTOM_SKILL_GROUP group) {
    if (pSkill == nullptr) {
        return;
    }
    if (getCurrentJob() != pSkill->m_ucJob) {
        return;
    }
    if (pSkill->m_ucAcquirementLv == 0) {
        return;
    }
    nHuman::CUSTOM_SKILL_ENUM id = static_cast<nHuman::CUSTOM_SKILL_ENUM>(pSkill->m_unAcquirementNo);
    nHuman::HM_SKILL_LV lv = static_cast<nHuman::HM_SKILL_LV>(pSkill->m_ucAcquirementLv);
    u8 slot = 0;
    nHuman::CSGroupConvertCSMsg2Info(pSkill->m_ucSlotNo, group, slot);
    switch (slot) {
    case 1:
        setCustomSkillPalletL(id, nHuman::CUSTOM_SKILL_PALLET_1, group);
        break;
    case 2:
        setCustomSkillPalletL(id, nHuman::CUSTOM_SKILL_PALLET_2, group);
        break;
    case 3:
        setCustomSkillPalletR(id, nHuman::CUSTOM_SKILL_PALLET_1, group);
        break;
    case 4:
        setCustomSkillPalletR(id, nHuman::CUSTOM_SKILL_PALLET_2, group);
        break;
    default:
        return;
    }
    setCustomSkillLv(id, lv);
}

void cContextPlayerInfo::setReceiveCustomSkill(u8 job, u8 revid, u8 revlv, u8 slot, nHuman::CUSTOM_SKILL_GROUP group) {
    if (getCurrentJob() != job) {
        return;
    }
    if (revlv == 0) {
        return;
    }
    nHuman::CUSTOM_SKILL_ENUM id = static_cast<nHuman::CUSTOM_SKILL_ENUM>(revid);
    nHuman::HM_SKILL_LV lv = static_cast<nHuman::HM_SKILL_LV>(revlv);
    const u8 slot_src = slot;
    nHuman::CSGroupConvertCSMsg2Info(slot_src, group, slot);
    switch (slot) {
    case 1:
        setCustomSkillPalletL(id, nHuman::CUSTOM_SKILL_PALLET_1, group);
        break;
    case 2:
        setCustomSkillPalletL(id, nHuman::CUSTOM_SKILL_PALLET_2, group);
        break;
    case 3:
        setCustomSkillPalletR(id, nHuman::CUSTOM_SKILL_PALLET_1, group);
        break;
    case 4:
        setCustomSkillPalletR(id, nHuman::CUSTOM_SKILL_PALLET_2, group);
        break;
    default:
        return;
    }
    setCustomSkillLv(id, lv);
}

void cContextPlayerInfo::setReceiveNormalSkillLv(CDataNormalSkillParam* pNormal) {
    if (pNormal == nullptr) {
        return;
    }
    if (pNormal->m_ucJob != getCurrentJob()) {
        return;
    }
    setNormalSkillLv(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(pNormal->m_unSkillNo), nHuman::HM_SKILL_LV_01);
}

bool cContextPlayerInfo::setAbility(nAbility::ABILITY_ID id, s32 lv, nAbility::ABILITY_SLOT slot) {
    if (static_cast<int>(slot) > 0) {
        if (static_cast<unsigned int>(slot - 1) <= 9) {
            if (mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].isEnable()) {
                if (static_cast<unsigned int>(id + 1) > 1) {
                    if (static_cast<unsigned int>(id) <= 470) {
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mAbilityId = id;
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mLevel = lv;
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mIsUsed = true;
                        calcStatus(mCurrentJob_pri);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cContextPlayerInfo::setAbilityNotCalcStatus(nAbility::ABILITY_ID id, s32 lv, nAbility::ABILITY_SLOT slot) {
    if (static_cast<int>(slot) > 0) {
        if (static_cast<unsigned int>(slot - 1) <= 9) {
            if (mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].isEnable()) {
                if (static_cast<unsigned int>(id + 1) > 1) {
                    if (static_cast<unsigned int>(id) <= 470) {
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mAbilityId = id;
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mLevel = lv;
                        mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mIsUsed = true;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void cContextPlayerInfo::setAbilityLevelUp(nAbility::ABILITY_ID id, s32 lv) {
    if (mAbilityInfoList.elems[0].mAbilityId == id) {
        mAbilityInfoList.elems[0].mLevel = lv;
    }
    if (mAbilityInfoList.elems[1].mAbilityId == id) {
        mAbilityInfoList.elems[1].mLevel = lv;
    }
    if (mAbilityInfoList.elems[2].mAbilityId == id) {
        mAbilityInfoList.elems[2].mLevel = lv;
    }
    if (mAbilityInfoList.elems[3].mAbilityId == id) {
        mAbilityInfoList.elems[3].mLevel = lv;
    }
    if (mAbilityInfoList.elems[4].mAbilityId == id) {
        mAbilityInfoList.elems[4].mLevel = lv;
    }
    if (mAbilityInfoList.elems[5].mAbilityId == id) {
        mAbilityInfoList.elems[5].mLevel = lv;
    }
    if (mAbilityInfoList.elems[6].mAbilityId == id) {
        mAbilityInfoList.elems[6].mLevel = lv;
    }
    if (mAbilityInfoList.elems[7].mAbilityId == id) {
        mAbilityInfoList.elems[7].mLevel = lv;
    }
    if (mAbilityInfoList.elems[8].mAbilityId == id) {
        mAbilityInfoList.elems[8].mLevel = lv;
    }
    if (mAbilityInfoList.elems[9].mAbilityId == id) {
        mAbilityInfoList.elems[9].mLevel = lv;
    }
    calcStatus(mCurrentJob_pri);
}

bool cContextPlayerInfo::getAbility(nAbility::ABILITY_SLOT slot, nAbility::ABILITY_ID& id, s32& lv) const {
    if (static_cast<int>(slot) > 0) {
        if (static_cast<unsigned int>(slot - 1) <= 9) {
            if (mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].isEnable()) {
                if (mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mIsUsed) {
                    id = mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mAbilityId;
                    lv = mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mLevel;
                    return true;
                }
            }
            id = nAbility::ABILITY_ID_NONE;
            lv = 1;
        }
    }
    return false;
}

__attribute__((weak)) bool cContextPlayerInfo::checkAbility(nAbility::ABILITY_ID id, s32& lv, s32& val, u32 index) const {
    DDON_STUB("cContextPlayerInfo::checkAbility")
    return {};
}

bool cContextPlayerInfo::checkAbilityEquip(nAbility::ABILITY_ID id, s32& lv) const {
    bool isExistEq = false;
    s32 aAblityLvEq = -1;
    cEquipData& equipData = cContextInterface::getContextEquip(mpOwnerContext);
    MtTypedArray<nEquipAbilityInfo::cEquipAbilityData> equipAbilityList;
    equipData.getItemAbilityData(equipAbilityList);
    u32 equipAblityNum = equipAbilityList.length();
    for (u32 i = 0; i < equipAblityNum; i++) {
        nEquipAbilityInfo::cEquipAbilityData* pData = equipAbilityList[i];
        if (pData != nullptr) {
            s32 ablityLvEqTemp = pData->getLv();
            u32 ablityIdEqTemp = pData->getID();
            if (ablityIdEqTemp == id) {
                if (!isExistEq) {
                    isExistEq = true;
                    aAblityLvEq = ablityLvEqTemp;
                } else if (ablityLvEqTemp >= aAblityLvEq) {
                    aAblityLvEq = ablityLvEqTemp;
                }
            }
        }
    }
    lv = aAblityLvEq;
    return isExistEq;
}

void cContextPlayerInfo::makeFinalAbilityList(cContextPlayerInfo::AbilityArray& dstList) {
    for (u32 i = 0; i < nAbility::ABILITY_SLOT_NUM; i++) {
        cAbility& info = dstList[i];
        const cAbility& srcAbility = mAbilityInfoList[i];
        info.copy(srcAbility);
    }
    for (u32 i = 0; i < nAbility::ABILITY_SLOT_NUM; i++) {
        cAbility& info = dstList[i];
        const cAbility& srcAbility = mAbilityInfoList[i];
        if (!srcAbility.isEnable() || !srcAbility.isUsed()) {
            info.clear();
            continue;
        }
        s32 equipLv = -1;
        if (checkAbilityEquip(info.mAbilityId, equipLv)) {
            if (equipLv > info.mLevel) {
                info.mLevel = equipLv;
            }
        }
    }
}

bool cContextPlayerInfo::removeAbility(nAbility::ABILITY_SLOT slot) {
    if (static_cast<int>(slot) > 0) {
        if (static_cast<unsigned int>(slot - 1) <= 9) {
            if (mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].isUsed()) {
                mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mLevel = 0;
                mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mAbilityId = nAbility::ABILITY_ID_NONE;
                mAbilityInfoList.elems[static_cast<unsigned int>(slot - 1)].mIsUsed = false;
                return true;
            }
        }
    }
    return false;
}

s32 cContextPlayerInfo::getAbilityParamNum(nAbility::ABILITY_ID id) const {
    if (static_cast<unsigned int>(id + 1) > 1) {
        if (static_cast<unsigned int>(id) <= 470) {
            const cAbilityData* pAbilityData = sGame::getInstance()->getAbilityData(id);
            if (pAbilityData != nullptr) {
                return static_cast<s32>(pAbilityData->getParamNum());
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

s32 cContextPlayerInfo::getAbilityParamType(nAbility::ABILITY_ID id, u32 index) const {
    if (static_cast<unsigned int>(id + 1) > 1) {
        if (static_cast<unsigned int>(id) <= 470) {
            const cAbilityData* t0 = sGame::getInstance()->getAbilityData(id);
            if (t0 != nullptr) {
                const cAbilityParam* pAbility = t0->getAbilityParam(static_cast<s32>(index));
                if (pAbility != nullptr) {
                    return pAbility->getParamType();
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) const cAbilityParam* cContextPlayerInfo::checkOwnerAbility(nAbility::ABILITY_ID id, s32* level) {
    DDON_STUB("cContextPlayerInfo::checkOwnerAbility")
    return nullptr;
}

bool cContextPlayerInfo::checkDying() const {
    struct Local {
        static inline f32 getContextHP(const cContextPlayerInfo* self) {
            if (self->mpOwnerContext != nullptr) {
                return cContextInterface::getHp(self->mpOwnerContext, nullptr, 0);
            }
            return 0.0f;
        }
    };
    bool ret = false;
    f32 hpRate = Local::getContextHP(this) / getFinalMaxHP();
    if (hpRate < 0.2f) {
        ret = true;
    }
    return ret;
}

void cContextPlayerInfo::updateAbility() {
    calcStatus(mCurrentJob_pri);
}

bool cContextPlayerInfo::checkValidAbility(const nAbility::ABILITY_ID AbilityId) {
    struct Local {
        static inline f32 getContextHP(const cContextPlayerInfo* self) {
            if (self->mpOwnerContext != nullptr) {
                return cContextInterface::getHp(self->mpOwnerContext, nullptr, 0);
            }
            return 0.0f;
        }
    };
    bool ret = true;
    switch (AbilityId) {
    case nAbility::ABILITY_0008:
    case nAbility::ABILITY_0041:
    case nAbility::ABILITY_0092:
    case nAbility::ABILITY_0136:
    case nAbility::ABILITY_0183:
    case nAbility::ABILITY_0187:
    case nAbility::ABILITY_0191: {
        f32 hpRate = Local::getContextHP(this) / getFinalMaxHP();
        ret = false;
        if (hpRate >= sPlayerManager::getInstance()->getHpAbilityHighBorder()) {
            ret = true;
        }
        break;
    }
    case nAbility::ABILITY_0009:
    case nAbility::ABILITY_0042:
    case nAbility::ABILITY_0093:
    case nAbility::ABILITY_0137:
    case nAbility::ABILITY_0166:
    case nAbility::ABILITY_0184:
    case nAbility::ABILITY_0188:
    case nAbility::ABILITY_0192:
        ret = checkDying();
        break;
    case nAbility::ABILITY_0010:
    case nAbility::ABILITY_0043:
    case nAbility::ABILITY_0094:
    case nAbility::ABILITY_0138:
    case nAbility::ABILITY_0185:
    case nAbility::ABILITY_0189:
    case nAbility::ABILITY_0193: {
        f32 staminaRate = getStamina() / getFinalMaxStamina();
        ret = false;
        if (staminaRate >= sPlayerManager::getInstance()->getStaminaAbilityHighBorder()) {
            ret = true;
        }
        break;
    }
    case nAbility::ABILITY_0178: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            if (pHm->getJob() == nHuman::JOB_ID_07) {
                if (pHm->mpJob07->getFuryLevel() == 2) {
                    ret = true;
                }
            }
        }
        break;
    }
    case nAbility::ABILITY_0238:
    case nAbility::ABILITY_0239:
        ret = sWeatherManager::getInstance()->getWeatherPhase() == sWeatherManager::WEATHER_PHASE_NIGHT;
        break;
    case nAbility::ABILITY_0240:
    case nAbility::ABILITY_0241:
        ret = sWeatherManager::getInstance()->isWeatherMoonAgeNew();
        break;
    case nAbility::ABILITY_0242:
    case nAbility::ABILITY_0243:
        ret = sWeatherManager::getInstance()->isWeatherMoonAgeFullMoon();
        break;
    case nAbility::ABILITY_0244:
    case nAbility::ABILITY_0245:
        ret = sWeatherManager::getInstance()->isWeatherAttrFlag(1);
        break;
    case nAbility::ABILITY_0310: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            ret = pHm->isBowAim();
        }
        break;
    }
    case nAbility::ABILITY_0326: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            if (pHm->getJob() == nHuman::JOB_ID_04 && pHm->mpJob04 != nullptr) {
                ret = pHm->mpJob04->isHealingCircle();
            }
        }
        break;
    }
    case nAbility::ABILITY_0331: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            if (pHm->getJob() == nHuman::JOB_ID_04 && pHm->mpJob04 != nullptr) {
                ret = pHm->mpJob04->isHealingCircle() || pHm->mpJob04->isHealingCircle();
            }
        }
        break;
    }
    case nAbility::ABILITY_0346: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            ret = pHm->isDashAction();
        }
        break;
    }
    case nAbility::ABILITY_0358: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            u32 act_no = pHm->getActMgrPtr()->getActionNo();
            switch (pHm->getJob()) {
            case nHuman::JOB_ID_04:
                if (act_no == nHuman::ACT_JOB_04_FLOATING || act_no == nHuman::ACT_JOB_04_VERTICAL_FLOATING) {
                    ret = true;
                }
                break;
            case nHuman::JOB_ID_06:
                if (act_no == nHuman::ACT_JOB_06_FLOATING || act_no == nHuman::ACT_JOB_06_VERTICAL_FLOATING) {
                    ret = true;
                }
                break;
            }
        }
        break;
    }
    case nAbility::ABILITY_0394: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            ret = pHm->getTankerIsTargetedByEnemy() || pHm->getTankerIsTargetedByEnemyOld();
        }
        break;
    }
    case nAbility::ABILITY_0441:
    case nAbility::ABILITY_0442:
    case nAbility::ABILITY_0443:
    case nAbility::ABILITY_0444:
    case nAbility::ABILITY_0445:
    case nAbility::ABILITY_0446:
        ret = false;
        break;
    case nAbility::ABILITY_0423: {
        uHuman* pHm = getOwner();
        ret = false;
        if (pHm != nullptr) {
            ret = pHm->isRescuing();
        }
        break;
    }
    default:
        break;
    }
    return ret;
}

__attribute__((weak)) void cContextPlayerInfo::applyAbility(const cAbilityParam* pAbilityParam, s32 abilityLv, f32& addHP, f32& addStamina, nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::applyAbility")
    /* stub */
}

void cContextPlayerInfo::calcGoodStatus(nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    if (jobNo == nHuman::JOB_ID_ERROR || jobNo == nHuman::JOB_ID_NONE) {
        return;
    }
    u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(jobNo));
    f32 adjustParam = 0.0f;
    if (isOcdActive(nObjCondition::OCD_GOOD_POWER)) {
        const cOcdStatusParamRes* pStatusParam = nullptr;
        if (mpOwner != nullptr && mpOwner->getBeFlag() == cUnit::BEFLAG_MOVE) {
            if (mpOwner->getOcdCtrlPtr() != nullptr) {
                pStatusParam = mpOwner->getOcdCtrlPtr()->getOcdStatusParamResData(nObjCondition::OCD_GOOD_POWER);
            }
        } else {
            pStatusParam = sPlayerManager::getInstance()->getOcdStatusParamRes(nObjCondition::OCD_GOOD_POWER);
        }
        if (pStatusParam != nullptr) {
            adjustParam = pStatusParam->getFreeParam0();
            adjustParam *= mJobInfoList[jobIndex].getStrength();
            addJobInfo.setStrength(addJobInfo.getStrength() + (adjustParam - mJobInfoList[jobIndex].getStrength()));
        }
    }
    if (isOcdActive(nObjCondition::OCD_GOOD_ENDURANCE)) {
        const cOcdStatusParamRes* pStatusParam = nullptr;
        if (mpOwner != nullptr && mpOwner->getBeFlag() == cUnit::BEFLAG_MOVE) {
            if (mpOwner->getOcdCtrlPtr() != nullptr) {
                pStatusParam = mpOwner->getOcdCtrlPtr()->getOcdStatusParamResData(nObjCondition::OCD_GOOD_ENDURANCE);
            }
        } else {
            pStatusParam = sPlayerManager::getInstance()->getOcdStatusParamRes(nObjCondition::OCD_GOOD_ENDURANCE);
        }
        if (pStatusParam != nullptr) {
            adjustParam = pStatusParam->getFreeParam0();
            adjustParam *= mJobInfoList[jobIndex].getConstitution();
            addJobInfo.setConstitution(addJobInfo.getConstitution() + (adjustParam - mJobInfoList[jobIndex].getConstitution()));
        }
    }
    if (isOcdActive(nObjCondition::OCD_GOOD_GUTS)) {
        const cOcdStatusParamRes* pStatusParam = nullptr;
        if (mpOwner != nullptr && mpOwner->getBeFlag() == cUnit::BEFLAG_MOVE) {
            if (mpOwner->getOcdCtrlPtr() != nullptr) {
                pStatusParam = mpOwner->getOcdCtrlPtr()->getOcdStatusParamResData(nObjCondition::OCD_GOOD_GUTS);
            }
        } else {
            pStatusParam = sPlayerManager::getInstance()->getOcdStatusParamRes(nObjCondition::OCD_GOOD_GUTS);
        }
        if (pStatusParam != nullptr) {
            adjustParam = pStatusParam->getFreeParam0();
            adjustParam *= mJobInfoList[jobIndex].getGuts();
            addJobInfo.setGuts(addJobInfo.getGuts() + (adjustParam - mJobInfoList[jobIndex].getGuts()));
        }
    }
    if (mpOwner != nullptr && isOcdActive(nObjCondition::OCD_HUMAN_ELEMENT_COVER)) {
        cpOcdCtrl* pOcdCtrl = mpOwner->getOcdCtrl();
        if (pOcdCtrl != nullptr) {
            const cOcdElementCover* pOcdClass = static_cast<const cOcdElementCover*>(pOcdCtrl->getObjCondition(nObjCondition::OCD_HUMAN_ELEMENT_COVER));
            if (pOcdClass != nullptr) {
                f32 rate = pOcdClass->getAdjsutRate();
                switch (pOcdClass->getElemnentType()) {
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    addJobInfo.setSpreadResist(addJobInfo.getSpreadResist() + static_cast<u8>(rate));
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    addJobInfo.setFreezeResist(addJobInfo.getFreezeResist() + static_cast<u8>(rate));
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    addJobInfo.setShockResist(addJobInfo.getShockResist() + static_cast<u8>(rate));
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    addJobInfo.setAbsorbResist(addJobInfo.getAbsorbResist() + static_cast<u8>(rate));
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    addJobInfo.setDarkElmResist(addJobInfo.getDarkElmResist() + static_cast<u8>(rate));
                    break;
                default:
                    break;
                }
            }
        }
    }
}

void cContextPlayerInfo::calcBadStatus(nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    if (jobNo == nHuman::JOB_ID_ERROR || jobNo == nHuman::JOB_ID_NONE) {
        return;
    }
    u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(jobNo));
    if (mpOwner != nullptr && mpOwner->isEnable()) {
        f32 adjustParam = 0.0f;
        if (isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY)) {
            const cOcdStatusParamRes* pStatusParam = nullptr;
            if (mpOwner != nullptr && mpOwner->getBeFlag() == cUnit::BEFLAG_MOVE) {
                if (mpOwner->getOcdCtrlPtr() != nullptr) {
                    pStatusParam = mpOwner->getOcdCtrlPtr()->getOcdStatusParamResData(nObjCondition::OCD_BAD_SOFT_BODY);
                }
            } else {
                pStatusParam = sPlayerManager::getInstance()->getOcdStatusParamRes(nObjCondition::OCD_BAD_SOFT_BODY);
            }
            if (pStatusParam != nullptr) {
                adjustParam = pStatusParam->getFreeParam0();
                adjustParam *= mJobInfoList[jobIndex].getConstitution();
                u32 con = addJobInfo.getConstitution() + (adjustParam - mJobInfoList[jobIndex].getConstitution());
                addJobInfo.setConstitution(con);
            }
        }
    }
    if (isOcdActive(nObjCondition::OCD_BAD_WET)) {
        addJobInfo.setIceResist(-mJobInfoList[jobIndex].getIceResist());
        addJobInfo.setThunderResist(-mJobInfoList[jobIndex].getThunderResist());
    }
    if (isOcdActive(nObjCondition::OCD_BAD_OIL)) {
        addJobInfo.setFireResist(-mJobInfoList[jobIndex].getFireResist());
    }
}

bool cContextPlayerInfo::isOcdActive(u32 OcdUID) const {
    if (mpOwner != nullptr) {
        if ((mpOwner->mBeFlag & 7u) == 2) {
            if (mpOwner->getOcdCtrlPtr() != nullptr) {
                if (mpOwner->getOcdCtrlPtr()->isRecoverEnd() && !mpOwner->getOcdCtrlPtr()->mIsCallKill) {
                    return mpOwner->getOcdCtrlPtr()->isOcdActive(OcdUID);
                }
            }
        }
    }
    return cContextInterface::getOcdActiveData(static_cast<const cContextInstance*>(mpOwnerContext), static_cast<const cContextCharacter*>(nullptr), OcdUID).mActiveLv != 0;
}

bool cContextPlayerInfo::isChargeEffect(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.isChargeEffect(static_cast<s32>(chargeId));
}

u32 cContextPlayerInfo::getChargeEffectParam0(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.getChargeEffectParam0(static_cast<s32>(chargeId));
}

__attribute__((weak)) void cContextPlayerInfo::setContextCalcParam() {
    DDON_STUB("cContextPlayerInfo::setContextCalcParam")
    /* stub */
}

u32 cContextPlayerInfo::getShieldStaggerTotal() const {
    u32 shield = cContextInterface::getContextEquip(mpOwnerContext).getShieldStagger();
    s32 level;
    s32 param;
    if (checkAbility(nAbility::ABILITY_0088, level, param, 0)) {
        shield *= static_cast<f32>(param) / 100.0f;
    }
    if (checkAbility(nAbility::ABILITY_0301, level, param, 0)) {
        shield *= static_cast<f32>(param) / 100.0f;
    }
    return shield;
}

void cContextPlayerInfo::setChargeEffectUID(u32 chargeUID, bool flag) {
    mChargeEffectUID.setChargeEffectUID(chargeUID, flag);
}

u32 cContextPlayerInfo::getChargeEffectParam1(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.getChargeEffectParam1(static_cast<s32>(chargeId));
}

void cContextPlayerInfo::setHumanEnemyCustomSkill(u32 preset) {
    const cHumanEnemyCustomSkill* pCs = sEnemyManager::getInstance()->getHumanEnemyCustomSkill(preset);
    if (pCs == nullptr) {
        return;
    }
    mCustomSkillPalletL[nHuman::CUSTOM_SKILL_PALLET_1][mCurrentSkillPallet] = static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill0);
    mCustomSkillPalletL[nHuman::CUSTOM_SKILL_PALLET_2][mCurrentSkillPallet] = static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill1);
    mCustomSkillPalletR[nHuman::CUSTOM_SKILL_PALLET_1][mCurrentSkillPallet] = static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill2);
    mCustomSkillPalletR[nHuman::CUSTOM_SKILL_PALLET_2][mCurrentSkillPallet] = static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill3);
    setCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill0), static_cast<nHuman::HM_SKILL_LV>(pCs->mCustomLevel0));
    setCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill1), static_cast<nHuman::HM_SKILL_LV>(pCs->mCustomLevel1));
    setCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill2), static_cast<nHuman::HM_SKILL_LV>(pCs->mCustomLevel2));
    setCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCs->mCustomSkill3), static_cast<nHuman::HM_SKILL_LV>(pCs->mCustomLevel3));
}

f32 cContextPlayerInfo::getWeight() const {
    if (getOwner() == nullptr) {
        return 0.0f;
    }
    u16 weight = getOwner()->getContextInterface().getContextEquipConst().getWeight();
    if ((getOwner()->getContextInterface().getContextEquipConst().getAwakeParam() & 8) != 0) {
        f32 subWeight = static_cast<f32>(weight) * sPlayerManager::getInstance()->getHumanAdjustParam(149);
        if (weight >= subWeight) {
            weight -= subWeight;
        } else {
            weight = 0;
        }
    }
    if (getOwner()->isHuman()) {
        s32 level;
        s32 param;
        uHuman* pHm = getOwner();
        if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0460, level, param, 0)) {
            f32 hoseiWeight = param;
            if (weight >= hoseiWeight) {
                weight -= hoseiWeight;
            } else {
                weight = 0;
            }
        }
    }
    return weight;
}

nHuman::WEIGHT_TYPE cContextPlayerInfo::getWeightType(const f32 weight) {
    u32 i = 19;
    do {
        if (static_cast<unsigned int>(static_cast<long>(sPlayerManager::getInstance()->getHumanAdjustParam(i))) >= static_cast<unsigned int>(static_cast<long>(weight))) {
            return static_cast<nHuman::WEIGHT_TYPE>(i - 19u);
        }
        i += 1u;
    } while (i <= 24u);
    return nHuman::WEIGHT_OVER;
}

u32 cContextPlayerInfo::getAttackUI() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[mCurrentJob_pri - 1].getAtk();
    }
    return 0;
}

u32 cContextPlayerInfo::getMgcAttackUI() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getMAtk();
    }
    return 0;
}

u32 cContextPlayerInfo::getDefenseTotal() const {
    switch (mCurrentJob_pri) {
    case nHuman::JOB_ID_ERROR:
    case nHuman::JOB_ID_NONE:
        return 0;
    default:
        break;
    }
    if (mCurrentJob_pri > nHuman::JOB_ID_NUM) {
        return 0;
    }
    u32 t1 = mCurrentJob_pri - nHuman::JOB_ID_TOP;
    if (t1 >= nHuman::JOB_ID_NUM) {
        t1 = 0;
    }
    const u32 t2 = mFinalJobInfoList.elems[t1].mDef_pri;
    return t2 + cContextInterface::getContextEquip(mpOwnerContext).mStDefense;
}

u32 cContextPlayerInfo::getMgcDefenseTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        cContextInterface& inter = mpOwner->getContextInterface();
        return mFinalJobInfoList[getCurrentJob() - 1].getMDef() + cContextInterface::getContextEquip(mpOwnerContext).getMagicDefense();
    }
    return 0;
}

u32 cContextPlayerInfo::getStrengthTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getStrength() + cContextInterface::getContextEquip(mpOwnerContext).getPowerRev();
    }
    return 0;
}

u32 cContextPlayerInfo::getDownPowerTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getDownPower() + cContextInterface::getContextEquip(mpOwnerContext).getChanceNum();
    }
    return 0;
}

u32 cContextPlayerInfo::getShakePowerTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getShakePower();
    }
    return 0;
}

u32 cContextPlayerInfo::getStanPowerTotal() const {
    switch (mCurrentJob_pri) {
    case 0:
    case 0xFF:
        return 0;
    default:
        break;
    }
    if (mCurrentJob_pri > 10) {
        return 0;
    }
    const u32 t1 = mFinalJobInfoList.elems[
        (static_cast<u32>(mCurrentJob_pri - 1) > 9u)
            ? 0u
            : static_cast<u32>(mCurrentJob_pri - 1)].mStanPower_pri;
    return t1 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamU16[23];
}

u32 cContextPlayerInfo::getConstitutionTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getConstitution();
    }
    return 0;
}

u32 cContextPlayerInfo::getGutsTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getGuts();
    }
    return 0;
}

s16 cContextPlayerInfo::getFireResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return static_cast<s16>(static_cast<unsigned long>(mFinalJobInfoList[getCurrentJob() - 1].getFireResist()) + static_cast<unsigned long>(cContextInterface::getContextEquip(mpOwnerContext).mKindParamS16[0]));
    }
    return 0;
}

s16 cContextPlayerInfo::getIceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return static_cast<s16>(static_cast<unsigned long>(mFinalJobInfoList[getCurrentJob() - 1].getIceResist()) + static_cast<unsigned long>(cContextInterface::getContextEquip(mpOwnerContext).mKindParamS16[1]));
    }
    return 0;
}

s16 cContextPlayerInfo::getThunderResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getThunderResist() + static_cast<s64>(cContextInterface::getContextEquip(mpOwnerContext).mKindParamS16[2]);
    }
    return 0;
}

s16 cContextPlayerInfo::getHolyResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getHolyResist() + static_cast<s64>(cContextInterface::getContextEquip(mpOwnerContext).mKindParamS16[3]);
    }
    return 0;
}

s16 cContextPlayerInfo::getDarkResistTotal() const {
    switch (mCurrentJob_pri) {
    case 0:
    case 0xFF:
        return 0;
    default:
        if (mCurrentJob_pri <= 10) {
            return static_cast<s16>(static_cast<unsigned long>(mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mDarkResist_pri) + static_cast<unsigned long>(cContextInterface::getContextEquip(mpOwnerContext).mKindParamS16[4]));
        }
        return 0;
    }
}

s16 cContextPlayerInfo::getSpreadResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getSpreadResist() + cContextInterface::getContextEquip(mpOwnerContext).getSpredDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getFreezeResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getFreezeResist() + cContextInterface::getContextEquip(mpOwnerContext).getFreezeDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getShockResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getShockResist() + cContextInterface::getContextEquip(mpOwnerContext).getShockDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getAbsorbResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getAbsorbResist() + cContextInterface::getContextEquip(mpOwnerContext).getCrossDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getDarkElmResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getDarkElmResist() + cContextInterface::getContextEquip(mpOwnerContext).getBlindDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getPoisonResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getPoisonResist() + cContextInterface::getContextEquip(mpOwnerContext).getPoisonDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getSlowResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getSlowResist() + cContextInterface::getContextEquip(mpOwnerContext).getSlowDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getSleepResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getSleepResist() + cContextInterface::getContextEquip(mpOwnerContext).getSleepDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getStunResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getStunResist() + cContextInterface::getContextEquip(mpOwnerContext).getStanDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getWetResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getWetResist() + cContextInterface::getContextEquip(mpOwnerContext).getWaterDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getOilResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getOilResist() + cContextInterface::getContextEquip(mpOwnerContext).getOilDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getSealResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getSealResist() + cContextInterface::getContextEquip(mpOwnerContext).getSealDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getCurseResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getCurseResist() + cContextInterface::getContextEquip(mpOwnerContext).getCurseDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getSoftResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getSoftResist() + cContextInterface::getContextEquip(mpOwnerContext).getSoftBodyDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getStoneResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getStoneResist() + cContextInterface::getContextEquip(mpOwnerContext).getStoneDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getGoldResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getGoldResist() + cContextInterface::getContextEquip(mpOwnerContext).getGoldDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getFireReduceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getFireReduceResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallFireDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getIceReduceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getIceReduceResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallIceDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getThunderReduceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getThunderReduceResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallThunderDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getHolyReduceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getHolyReduceResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallSaintDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getDarkReduceResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getDarkReduceResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallBlindDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getAtkDownResistTotal() const {
    const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mAtkDownResist_pri;
    return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[21]));
}

s16 cContextPlayerInfo::getDefDownResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getDefDownResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallDefenceDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getMAtkDownResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getMAtkDownResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallMagicAttackDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getMDefDownResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getMDefDownResist() + cContextInterface::getContextEquip(mpOwnerContext).getFallMagicDefenceDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getErosionResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getErosionResist() + cContextInterface::getContextEquip(mpOwnerContext).getErosionDef();
    }
    return 0;
}

s16 cContextPlayerInfo::getItemSealResistTotal() const {
    if (isSafeJobCheck(getCurrentJob())) {
        return mFinalJobInfoList[getCurrentJob() - 1].getItemSealResist() + cContextInterface::getContextEquip(mpOwnerContext).getItemSealDef();
    }
    return 0;
}

bool rJobBaseParam::loadData(MtDataReader& in, nJobParam::cJobInfo* pData) {
    pData->mLv_pri = in.readU16();
    pData->mExp_pri = in.readU64();
    pData->mAtk_pri = in.readU32();
    pData->mDef_pri = in.readU32();
    pData->mMAtk_pri = in.readU32();
    pData->mMDef_pri = in.readU32();
    pData->mStrength_pri = in.readU32();
    pData->mDownPower_pri = in.readU32();
    pData->mShakePower_pri = in.readU32();
    pData->mStanPower_pri = in.readU32();
    pData->mConstitution_pri = in.readU32();
    pData->mGuts_pri = in.readU32();
    pData->mJobPoint_pri = in.readU64();
    pData->mFireResist_pri = in.readS16();
    pData->mIceResist_pri = in.readS16();
    pData->mThunderResist_pri = in.readS16();
    pData->mHolyResist_pri = in.readS16();
    pData->mDarkResist_pri = in.readS16();
    pData->mSpreadResist_pri = in.readU8();
    pData->mFreezeResist_pri = in.readU8();
    pData->mShockResist_pri = in.readU8();
    pData->mAbsorbResist_pri = in.readU8();
    pData->mDarkElmResist_pri = in.readU8();
    pData->mPoisonResist_pri = in.readU8();
    pData->mSlowResist_pri = in.readU8();
    pData->mSleepResist_pri = in.readU8();
    pData->mStunResist_pri = in.readU8();
    pData->mWetResist_pri = in.readU8();
    pData->mOilResist_pri = in.readU8();
    pData->mSealResist_pri = in.readU8();
    pData->mCurseResist_pri = in.readU8();
    pData->mSoftResist_pri = in.readU8();
    pData->mStoneResist_pri = in.readU8();
    pData->mGoldResist_pri = in.readU8();
    pData->mFireReduceResist_pri = in.readU8();
    pData->mIceReduceResist_pri = in.readU8();
    pData->mThunderReduceResist_pri = in.readU8();
    pData->mHolyReduceResist_pri = in.readU8();
    pData->mDarkReduceResist_pri = in.readU8();
    pData->mAtkDownResist_pri = in.readU8();
    pData->mDefDownResist_pri = in.readU8();
    pData->mMAtkDownResist_pri = in.readU8();
    pData->mMDefDownResist_pri = in.readU8();
    pData->mErosionResist_pri = in.readU8();
    pData->mItemSealResist_pri = in.readU8();
    return true;
}

MtObject* rJobBaseParam::MyDTI::newInstance() const {
    return new (16u) rJobBaseParam;
}

const MtDTI& cContextPlayerInfo::cAbility::getDTI() const {
    return cContextPlayerInfo::cAbility::DTI;
}

const MtDTI& cContextPlayerInfo::getDTI() const {
    return cContextPlayerInfo::DTI;
}

const MtDTI& rJobBaseParam::getDTI() const {
    return rJobBaseParam::DTI;
}

MT_CTSTR rJobBaseParam::getExt() const {
    return "jobbase";
}

u32 rJobBaseParam::getDataVersion() const {
    return 263;
}

inline cContextPlayerInfo::cAbility::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextPlayerInfo::cAbility::MyDTI cContextPlayerInfo::cAbility::DTI("cContextPlayerInfo::cAbility", &::MtObject::DTI, 24ul, 0u, 0u);

inline cContextPlayerInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextPlayerInfo::MyDTI cContextPlayerInfo::DTI("cContextPlayerInfo", &::cContext::DTI, 5784ul, 0x50040000u, 0u);

inline rJobBaseParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rJobBaseParam::MyDTI rJobBaseParam::DTI("rJobBaseParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

