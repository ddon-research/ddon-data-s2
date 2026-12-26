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

const MtDTI& cContextPlayerInfo::getDTI() const {
    return cContextPlayerInfo::DTI;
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

__attribute__((weak)) void cContextPlayerInfo::reset() {
    DDON_STUB("cContextPlayerInfo::reset")
    /* stub */
}

__attribute__((weak)) u16 cContextPlayerInfo::getLevel() const {
    DDON_STUB("cContextPlayerInfo::getLevel")
    return {};
}

__attribute__((weak)) u16 cContextPlayerInfo::getLevelJob(u8 job) const {
    DDON_STUB("cContextPlayerInfo::getLevelJob")
    return {};
}

void cContextPlayerInfo::setBaseInfo(const nJobParam::cHumanBaseInfo& info) {
    mBaseInfo = info;
    calcStatus(0xff);
    setContextHP(info.getHP());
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

__attribute__((weak)) void cContextPlayerInfo::setHP(f32 hp, bool isWriteContext) {
    DDON_STUB("cContextPlayerInfo::setHP")
    /* stub */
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

__attribute__((weak)) f32 cContextPlayerInfo::getContextWhiteHP() const {
    DDON_STUB("cContextPlayerInfo::getContextWhiteHP")
    return {};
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

__attribute__((weak)) bool cContextPlayerInfo::checkDying() const {
    DDON_STUB("cContextPlayerInfo::checkDying")
    return {};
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

__attribute__((weak)) void cContextPlayerInfo::recoverOcdPlayStartContents() {
    DDON_STUB("cContextPlayerInfo::recoverOcdPlayStartContents")
    /* stub */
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

__attribute__((weak)) bool cContextPlayerInfo::checkAbility(nAbility::ABILITY_ID id, s32& lv, s32& val, u32 index) const {
    DDON_STUB("cContextPlayerInfo::checkAbility")
    return {};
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

__attribute__((weak)) void cContextPlayerInfo::applyAbility(const cAbilityParam* pAbilityParam, s32 abilityLv, f32& addHP, f32& addStamina, nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::applyAbility")
    /* stub */
}

__attribute__((weak)) bool cContextPlayerInfo::checkValidAbility(const nAbility::ABILITY_ID AbilityId) {
    DDON_STUB("cContextPlayerInfo::checkValidAbility")
    return {};
}

void cContextPlayerInfo::updateAbility() {
    calcStatus(mCurrentJob_pri);
}

__attribute__((weak)) void cContextPlayerInfo::setContextCalcParam() {
    DDON_STUB("cContextPlayerInfo::setContextCalcParam")
    /* stub */
}

__attribute__((weak)) void cContextPlayerInfo::calcStatus(u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::calcStatus")
    /* stub */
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

__attribute__((weak)) void cContextPlayerInfo::calcGoodStatus(nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::calcGoodStatus")
    /* stub */
}

__attribute__((weak)) void cContextPlayerInfo::calcBadStatus(nJobParam::cJobInfo& addJobInfo, u32 jobNo) {
    DDON_STUB("cContextPlayerInfo::calcBadStatus")
    /* stub */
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

__attribute__((weak)) void cContextPlayerInfo::makeFinalAbilityList(cContextPlayerInfo::AbilityArray& dstList) {
    DDON_STUB("cContextPlayerInfo::makeFinalAbilityList")
    /* stub */
}

__attribute__((weak)) void cContextPlayerInfo::setReceiveCustomSkill(CDataSetAcquirementParam* pSkill, nHuman::CUSTOM_SKILL_GROUP group) {
    DDON_STUB("cContextPlayerInfo::setReceiveCustomSkill")
    /* stub */
}

__attribute__((weak)) void cContextPlayerInfo::setReceiveCustomSkill(u8 job, u8 revid, u8 revlv, u8 slot, nHuman::CUSTOM_SKILL_GROUP group) {
    DDON_STUB("cContextPlayerInfo::setReceiveCustomSkill")
    /* stub */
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

__attribute__((weak)) void cContextPlayerInfo::resetCustomSkillLv() {
    DDON_STUB("cContextPlayerInfo::resetCustomSkillLv")
    /* stub */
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

__attribute__((weak)) void cContextPlayerInfo::resetNormalSkillLv() {
    DDON_STUB("cContextPlayerInfo::resetNormalSkillLv")
    /* stub */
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

void cContextPlayerInfo::setChargeEffectUID(u32 chargeUID, bool flag) {
    mChargeEffectUID.setChargeEffectUID(chargeUID, flag);
}

bool cContextPlayerInfo::isChargeEffect(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.isChargeEffect(static_cast<s32>(chargeId));
}

u32 cContextPlayerInfo::getChargeEffectParam0(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.getChargeEffectParam0(static_cast<s32>(chargeId));
}

u32 cContextPlayerInfo::getChargeEffectParam1(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.getChargeEffectParam1(static_cast<s32>(chargeId));
}

__attribute__((weak)) void cContextPlayerInfo::setHumanEnemyCustomSkill(u32 preset) {
    DDON_STUB("cContextPlayerInfo::setHumanEnemyCustomSkill")
    /* stub */
}

__attribute__((weak)) f32 cContextPlayerInfo::getWeight() const {
    DDON_STUB("cContextPlayerInfo::getWeight")
    return {};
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
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                return mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getAtk();
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getMgcAttackUI() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                return mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getMAtk();
            }
        }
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
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                u32 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getMDef();
                return t0 + cContextInterface::getContextEquip(mpOwnerContext).mStMagicDefense;
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getStrengthTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                u32 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getStrength();
                return t0 + cContextInterface::getContextEquip(mpOwnerContext).mStPowerRev;
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getDownPowerTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                u32 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getDownPower();
                return t0 + cContextInterface::getContextEquip(mpOwnerContext).mStChanceNum;
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getShakePowerTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                return mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getShakePower();
            }
        }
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
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                return mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getConstitution();
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getGutsTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                return mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].getGuts();
            }
        }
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
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mSpreadResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[10]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getFreezeResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mFreezeResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[11]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getShockResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mShockResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[12]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getAbsorbResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mAbsorbResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[13]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getDarkElmResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mDarkElmResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[3]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getPoisonResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mPoisonResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[0]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getSlowResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mSlowResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[1]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getSleepResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mSleepResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[4]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getStunResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mStunResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[14]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getWetResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mWetResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[5]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getOilResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mOilResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[2]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getSealResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mSealResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[6]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getCurseResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mCurseResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[15]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getSoftResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mSoftResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[7]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getStoneResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mStoneResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[8]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getGoldResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mGoldResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[9]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getFireReduceResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mFireReduceResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[16]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getIceReduceResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mIceReduceResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[17]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getThunderReduceResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mThunderReduceResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[18]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getHolyReduceResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mHolyReduceResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[19]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getDarkReduceResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mDarkReduceResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[20]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getAtkDownResistTotal() const {
    const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mAtkDownResist_pri;
    return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[21]));
}

s16 cContextPlayerInfo::getDefDownResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mDefDownResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[22]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getMAtkDownResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mMAtkDownResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[23]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getMDefDownResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mMDefDownResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[24]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getErosionResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mErosionResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[25]));
            }
        }
    }
    return 0;
}

s16 cContextPlayerInfo::getItemSealResistTotal() const {
    // Approximate from the ELF
    if (mCurrentJob_pri != 0) {
        if (mCurrentJob_pri != 0xFF) {
            if (mCurrentJob_pri <= 10) {
                const u8 t0 = mFinalJobInfoList.elems[(static_cast<unsigned int>(mCurrentJob_pri - 1) <= 9) ? static_cast<unsigned int>(mCurrentJob_pri - 1) : 0u].mItemSealResist_pri;
                return static_cast<s16>(static_cast<unsigned short>(t0 + cContextInterface::getContextEquip(mpOwnerContext).mKindParamS8[26]));
            }
        }
    }
    return 0;
}

u32 cContextPlayerInfo::getShieldStaggerTotal() const {
    // Approximate from the ELF
    cContextInstHm* t0 = mpOwnerContext;
    cEquipData& t1 = cContextInterface::getContextEquip(t0);
    u32 shield = t1.getShieldStagger();
    s32 level;
    s32 param;
    if (checkAbility(nAbility::ABILITY_0088, level, param, 0u)) {
        s32 t4 = param;
        float t5 = 100.0f;
        if (checkAbility(nAbility::ABILITY_0301, level, param, 0u)) {
            return static_cast<unsigned int>(static_cast<long>((static_cast<float>(param) / 100.0f) * static_cast<float>(static_cast<unsigned int>(static_cast<long>((static_cast<float>(t4) / t5) * static_cast<float>(shield))))));
        } else {
            return static_cast<unsigned int>(static_cast<long>((static_cast<float>(t4) / t5) * static_cast<float>(shield)));
        }
    } else {
        if (checkAbility(nAbility::ABILITY_0301, level, param, 0u)) {
            return static_cast<unsigned int>(static_cast<long>((static_cast<float>(param) / 100.0f) * static_cast<float>(shield)));
        } else {
            return shield;
        }
    }
}

MtObject* cContextPlayerInfo::MyDTI::newInstance() const {
    return new (16u) cContextPlayerInfo;
}

const MtDTI& cContextPlayerInfo::cAbility::getDTI() const {
    return cContextPlayerInfo::cAbility::DTI;
}

void cContextPlayerInfo::cAbility::createProperty(MtPropertyList& s) {
}

MtObject* cContextPlayerInfo::cAbility::MyDTI::newInstance() const {
    return new (16u) cContextPlayerInfo::cAbility;
}

const MtDTI& rJobBaseParam::getDTI() const {
    return rJobBaseParam::DTI;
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

MT_CTSTR rJobBaseParam::getExt() const {
    return "jobbase";
}

u32 rJobBaseParam::getDataVersion() const {
    return 263;
}

MtObject* rJobBaseParam::MyDTI::newInstance() const {
    return new (16u) rJobBaseParam;
}

inline cContextPlayerInfo::cAbility::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextPlayerInfo::cAbility::MyDTI cContextPlayerInfo::cAbility::DTI("cContextPlayerInfo::cAbility", &::MtObject::DTI, 24ul, 0u, 0u);

inline cContextPlayerInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextPlayerInfo::MyDTI cContextPlayerInfo::DTI("cContextPlayerInfo", &::cContext::DTI, 5784ul, 0x50040000u, 0u);

inline rJobBaseParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rJobBaseParam::MyDTI rJobBaseParam::DTI("rJobBaseParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

