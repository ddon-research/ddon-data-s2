// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nJobParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "sGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nJobParam::cHumanBaseInfo::getDTI() const {
    return nJobParam::cHumanBaseInfo::DTI;
}

void nJobParam::cHumanBaseInfo::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "HP", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getHP), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setHP), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "最大HP", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getFinalMaxHP), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "スタミナ", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getStamina), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setStamina), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "最大スタミナ", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getFinalMaxStamina), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "最大ロストタイマー", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getLostPower), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_S32, "アビリティコスト許容量", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getAbilityCapacity), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "復活回数", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getLostNum), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setLostNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "最大復活回数", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getMaxLostNum), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setMaxLostNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "オーブHP", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainHp), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainHp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "オーブStamina", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainStamina), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainStamina), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "オーブAtk", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainAtk), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainAtk), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "オーブDef", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainDef), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainDef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "オーブMAtk", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainMAtk), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainMAtk), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "オーブMDef", reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::getGainMDef), reinterpret_cast<MT_MFUNC>(&::nJobParam::cHumanBaseInfo::setGainMDef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01962960 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getHP;

static auto ddon_emit_0x01962920 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setHP;

static auto ddon_emit_0x019629f0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getStamina;

static auto ddon_emit_0x01962930 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setStamina;

static auto ddon_emit_0x019629e0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getFinalMaxStamina;

static auto ddon_emit_0x01962a00 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getLostPower;

static auto ddon_emit_0x01962a10 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getAbilityCapacity;

static auto ddon_emit_0x01962a20 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getLostNum;

static auto ddon_emit_0x01962940 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setLostNum;

static auto ddon_emit_0x01962a30 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getMaxLostNum;

static auto ddon_emit_0x01962950 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setMaxLostNum;

static auto ddon_emit_0x019629c0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainHp;

static auto ddon_emit_0x01962a40 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainHp;

static auto ddon_emit_0x019629d0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainStamina;

static auto ddon_emit_0x01962a50 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainStamina;

static auto ddon_emit_0x01962980 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainAtk;

static auto ddon_emit_0x01962a60 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainAtk;

static auto ddon_emit_0x01962990 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainDef;

static auto ddon_emit_0x01962a70 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainDef;

static auto ddon_emit_0x019629a0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainMAtk;

static auto ddon_emit_0x01962a80 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainMAtk;

static auto ddon_emit_0x019629b0 __attribute__((used)) = &nJobParam::cHumanBaseInfo::getGainMDef;

static auto ddon_emit_0x01962a90 __attribute__((used)) = &nJobParam::cHumanBaseInfo::setGainMDef;

void nJobParam::cHumanBaseInfo::copyData(const nJobParam::cHumanBaseInfo& src) {
    *this = src;
}

void nJobParam::cHumanBaseInfo::init() {
    if ((::sGame::mpInstance) == nullptr) {
        return;
    }
    mMaxHP_pri = (::sGame::mpInstance)->::sGame::getBaseParam(0u);
    mHP_pri = ::sGame::getInstance()->getBaseParam(0u);
    setFinalMaxHP(getMaxHP());
    if ((::sGame::mpInstance) == nullptr) {
        return;
    }
    mStamina_pri = (::sGame::mpInstance)->::sGame::getBaseParam(2u);
    mMaxStamina_pri = ::sGame::getInstance()->getBaseParam(2u);
    mFinalMaxStamina_pri = mMaxStamina_pri;
    if ((::sGame::mpInstance) == nullptr) {
        return;
    }
    mLostPower_pri = static_cast<unsigned int>(static_cast<long>((::sGame::mpInstance)->::sGame::getBaseParam(4u)));
    mLostLv_pri = 1;
}

MtObject* nJobParam::cHumanBaseInfo::MyDTI::newInstance() const {
    return new (16u) cHumanBaseInfo;
}

void nJobParam::cJobInfo::operator delete(void* p_addr) {
    ::nJobParam::cJobInfo::getAllocator()->memFree(p_addr);
}

nJobParam::cJobInfo nJobParam::cJobInfo::operator+(const nJobParam::cJobInfo& src) {
    cJobInfo retValue;
    
    retValue.setLv(getLv());
    retValue.setExp(getExp() + src.getExp());
    retValue.setAtk(getAtk() + src.getAtk());
    retValue.setDef(getDef() + src.getDef());
    retValue.setMAtk(getMAtk() + src.getMAtk());
    retValue.setMDef(getMDef() + src.getMDef());
    retValue.setStrength(getStrength() + src.getStrength());
    retValue.setDownPower(getDownPower() + src.getDownPower());
    retValue.setShakePower(getShakePower() + src.getShakePower());
    retValue.setStanPower(getStanPower() + src.getStanPower());
    retValue.setConstitution(getConstitution() + src.getConstitution());
    retValue.setGuts(getGuts() + src.getGuts());
    retValue.setJobPoint(getJobPoint() + src.getJobPoint());
    retValue.setFireResist(getFireResist() + src.getFireResist());
    retValue.setIceResist(getIceResist() + src.getIceResist());
    retValue.setThunderResist(getThunderResist() + src.getThunderResist());
    retValue.setHolyResist(getHolyResist() + src.getHolyResist());
    retValue.setDarkResist(getDarkResist() + src.getDarkResist());
    retValue.setSpreadResist(getSpreadResist() + src.getSpreadResist());
    retValue.setFreezeResist(getSlowResist() + src.getFreezeResist());
    retValue.setShockResist(getSleepResist() + src.getShockResist());
    retValue.setAbsorbResist(getSealResist() + src.getAbsorbResist());
    retValue.setDarkElmResist(getCurseResist() + src.getDarkElmResist());
    retValue.setPoisonResist(getPoisonResist() + src.getPoisonResist());
    retValue.setSlowResist(getSlowResist() + src.getSlowResist());
    retValue.setSleepResist(getSleepResist() + src.getSleepResist());
    retValue.setStunResist(getStunResist() + src.getStunResist());
    retValue.setWetResist(getWetResist() + src.getWetResist());
    retValue.setOilResist(getOilResist() + src.getOilResist());
    retValue.setSealResist(getSealResist() + src.getSealResist());
    retValue.setCurseResist(getCurseResist() + src.getCurseResist());
    retValue.setSoftResist(getSoftResist() + src.getSoftResist());
    retValue.setStoneResist(getStoneResist() + src.getStoneResist());
    retValue.setGoldResist(getGoldResist() + src.getGoldResist());
    retValue.setFireReduceResist(getFireReduceResist() + src.getFireReduceResist());
    retValue.setIceReduceResist(getIceReduceResist() + src.getIceReduceResist());
    retValue.setThunderReduceResist(getThunderReduceResist() + src.getThunderReduceResist());
    retValue.setHolyReduceResist(getHolyReduceResist() + src.getHolyReduceResist());
    retValue.setDarkReduceResist(getDarkReduceResist() + src.getDarkReduceResist());
    retValue.setAtkDownResist(getAtkDownResist() + src.getAtkDownResist());
    retValue.setDefDownResist(getDefDownResist() + src.getDefDownResist());
    retValue.setMAtkDownResist(getMAtkDownResist() + src.getMAtkDownResist());
    retValue.setMDefDownResist(getMDefDownResist() + src.getMDefDownResist());
    retValue.setErosionResist(getErosionResist() + src.getErosionResist());
    retValue.setItemSealResist(getItemSealResist() + src.getItemSealResist());
    return retValue;
}

void nJobParam::cJobInfo::copyData(const nJobParam::cJobInfo& src) {
    ::memcpy(static_cast<void*>(&mLv_pri), static_cast<const void*>(&src.mLv_pri), 101ul);
}

void nJobParam::cJobInfo::initJobStatus(nHuman::JOB_ENUM job) {
    if (::sGame::getInstance() == nullptr) {
        return;
    }
    rJobBaseParam* pPar = ::sGame::getInstance()->getJobBaseParam();
    if (pPar == nullptr) {
        return;
    }
    nJobParam::cJobInfo* info = pPar->getData(::nHuman::getJobArrayIndex(job));
    if (info == nullptr) {
        return;
    }
    mLv_pri = info->getLv();
    mExp_pri = info->getExp();
    mAtk_pri = info->mAtk_pri;
    mDef_pri = info->mDef_pri;
    mMAtk_pri = info->mMAtk_pri;
    mMDef_pri = info->mMDef_pri;
    mStrength_pri = info->mStrength_pri;
    mDownPower_pri = info->mDownPower_pri;
    mShakePower_pri = info->mShakePower_pri;
    mStanPower_pri = info->mStanPower_pri;
    mConstitution_pri = info->getConstitution();
    mGuts_pri = info->getGuts();
    mJobPoint_pri = info->getJobPoint();
    mFireResist_pri = info->getFireResist();
    mIceResist_pri = info->getIceResist();
    mThunderResist_pri = info->getThunderResist();
    mHolyResist_pri = info->getHolyResist();
    mDarkResist_pri = info->getDarkResist();
    mSpreadResist_pri = info->getSpreadResist();
    mFreezeResist_pri = info->getFreezeResist();
    mShockResist_pri = info->getShockResist();
    mAbsorbResist_pri = info->getAbsorbResist();
    mDarkElmResist_pri = info->getDarkElmResist();
    mPoisonResist_pri = info->getPoisonResist();
    mSlowResist_pri = info->getSlowResist();
    mSleepResist_pri = info->getSleepResist();
    mStunResist_pri = info->getStunResist();
    mWetResist_pri = info->getWetResist();
    mOilResist_pri = info->getOilResist();
    mSealResist_pri = info->getSealResist();
    mCurseResist_pri = info->getCurseResist();
    mSoftResist_pri = info->getSoftResist();
    mStoneResist_pri = info->getStoneResist();
    mGoldResist_pri = info->getGoldResist();
    mFireReduceResist_pri = info->getFireReduceResist();
    mIceReduceResist_pri = info->getIceReduceResist();
    mThunderReduceResist_pri = info->getThunderReduceResist();
    mHolyReduceResist_pri = info->getHolyReduceResist();
    mDarkReduceResist_pri = info->getDarkReduceResist();
    mAtkDownResist_pri = info->getAtkDownResist();
    mDefDownResist_pri = info->getDefDownResist();
    mMAtkDownResist_pri = info->getMAtkDownResist();
    mMDefDownResist_pri = info->getMDefDownResist();
    mErosionResist_pri = info->getErosionResist();
    mItemSealResist_pri = info->getItemSealResist();
}

MtObject* nJobParam::cJobInfo::MyDTI::newInstance() const {
    return new (16u) ::nJobParam::cJobInfo;
}

inline nJobParam::cJobInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nJobParam::cJobInfo::MyDTI nJobParam::cJobInfo::DTI("nJobParam::cJobInfo", &::MtObject::DTI, 112ul, 0u, 0u);

inline nJobParam::cHumanBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nJobParam::cHumanBaseInfo::MyDTI nJobParam::cHumanBaseInfo::DTI("nJobParam::cHumanBaseInfo", &::MtObject::DTI, 88ul, 0u, 0u);

