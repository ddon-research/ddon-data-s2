#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nHuman.h"

// Forward declarations
class BitReader;
class BitWriter;
class MtAllocator;
class MtDTI;
class MtPropertyList;
class sContextManager;

// Declarations
namespace nJobParam { class cHumanBaseInfo; }
namespace nJobParam { class cJobInfo; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nJobParam {
    class cHumanBaseInfo : public ::MtObject
    {
        friend class ::sContextManager;
    public:
        enum
        {
            HP_INIT = 0,
            HP_LVUP_ADD = 1,
            STM_INIT = 2,
            STM_LVUP_ADD = 3,
            LOST_INIT = 4,
            LOST_LVUP_ADD = 5,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        cHumanBaseInfo();
        virtual ~cHumanBaseInfo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        f32 getHP() const;
        void setHP(f32 NewValue);
        f32 getMaxHP() const;
        void setMaxHP(f32 NewValue);
        void setFinalMaxHP(f32 hp);
        f32 getFinalMaxHP() const;
        f32 getFinalMaxHPCheatCheck() const;
    private:
        f32 getFinalMaxHPPrivate() const;
        void setFinalMaxHPPrivate(f32 NewValue);
        u32 getFinalMaxHPCheatCheckPrivate() const;
        void setFinalMaxHPCheatCheckPrivate(u32 NewValue);
    public:
        f32 getLogInHpWhite() const;
        void setLogInHpWhite(f32 NewValue);
        f32 getStamina() const;
        void setStamina(f32 NewValue);
        f32 getMaxStamina() const;
        void setMaxStamina(f32 NewValue);
        f32 getFinalMaxStamina() const;
        void setFinalMaxStamina(f32 NewValue);
        u32 getLostPower() const;
        void setLostPower(u32 NewValue);
        u16 getLostLv() const;
        void setLostLv(u16 NewValue = 1);
        s32 getAbilityCapacity() const;
        void setAbilityCapacity(s32 NewValue);
        u16 getAbilityCapaLv() const;
        void setAbilityCapaLv(u16 NewValue);
        u32 getLostNum() const;
        void setLostNum(u32 NewValue);
        u32 getMaxLostNum() const;
        void setMaxLostNum(u32 NewValue);
        f32 getGainHp() const;
        void setGainHp(f32 NewValue);
        f32 getGainStamina() const;
        void setGainStamina(f32 NewValue);
        u32 getGainAtk() const;
        void setGainAtk(u32 NewValue);
        u32 getGainDef() const;
        void setGainDef(u32 NewValue);
        u32 getGainMAtk() const;
        void setGainMAtk(u32 NewValue);
        u32 getGainMDef() const;
        void setGainMDef(u32 NewValue);
        bool serialize(BitWriter& w) const;
        bool deserialize(BitReader& r, u32 version);
        void copyData(const nJobParam::cHumanBaseInfo& src);
        void init();
        void initHp();
        void initStamina();
        void initLostPower();
    private:
        void setFinalMaxHPCheatCheck(f32 hp);
    public:
        f32 mHP_pri;  // offset: 0x8
        f32 mMaxHP_pri;  // offset: 0xc
        f32 mFinalMaxHP_pri;  // offset: 0x10
    private:
        u32 mFinalMaxHPCheatCheck_pri;  // offset: 0x14
        f32 mLogInHpWhite_pri;  // offset: 0x18
    public:
        f32 mStamina_pri;  // offset: 0x1c
        f32 mMaxStamina_pri;  // offset: 0x20
        f32 mFinalMaxStamina_pri;  // offset: 0x24
        u32 mLostPower_pri;  // offset: 0x28
        u16 mLostLv_pri;  // offset: 0x2c
        s32 mAbilityCapacity_pri;  // offset: 0x30
        u16 mAbilityCapaLv_pri;  // offset: 0x34
        u32 mLostNum_pri;  // offset: 0x38
        u32 mMaxLostNum_pri;  // offset: 0x3c
        f32 mGainHp_pri;  // offset: 0x40
        f32 mGainStamina_pri;  // offset: 0x44
        u32 mGainAtk_pri;  // offset: 0x48
        u32 mGainDef_pri;  // offset: 0x4c
        u32 mGainMAtk_pri;  // offset: 0x50
        u32 mGainMDef_pri;  // offset: 0x54
        static MyDTI DTI;
    };
}  // namespace nJobParam

namespace nJobParam {
    class cJobInfo : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        cJobInfo();
        nJobParam::cJobInfo operator+(const nJobParam::cJobInfo& src);
        u16 getLv() const;
        void setLv(u16 NewValue);
        u64 getExp() const;
        void setExp(u64 NewValue);
        u32 getAtk() const;
        void setAtk(u32 NewValue);
        u32 getDef() const;
        void setDef(u32 NewValue);
        u32 getMAtk() const;
        void setMAtk(u32 NewValue);
        u32 getMDef() const;
        void setMDef(u32 NewValue);
        u32 getStrength() const;
        void setStrength(u32 NewValue);
        u32 getDownPower() const;
        void setDownPower(u32 NewValue);
        u32 getShakePower() const;
        void setShakePower(u32 NewValue);
        u32 getStanPower() const;
        void setStanPower(u32 NewValue);
        u32 getConstitution() const;
        void setConstitution(u32 NewValue);
        u32 getGuts() const;
        void setGuts(u32 NewValue);
        u64 getJobPoint() const;
        void setJobPoint(u64 NewValue);
        s16 getFireResist() const;
        void setFireResist(s16 NewValue);
        s16 getIceResist() const;
        void setIceResist(s16 NewValue);
        s16 getThunderResist() const;
        void setThunderResist(s16 NewValue);
        s16 getHolyResist() const;
        void setHolyResist(s16 NewValue);
        s16 getDarkResist() const;
        void setDarkResist(s16 NewValue);
        u8 getSpreadResist() const;
        void setSpreadResist(u8 NewValue);
        u8 getFreezeResist() const;
        void setFreezeResist(u8 NewValue);
        u8 getShockResist() const;
        void setShockResist(u8 NewValue);
        u8 getAbsorbResist() const;
        void setAbsorbResist(u8 NewValue);
        u8 getDarkElmResist() const;
        void setDarkElmResist(u8 NewValue);
        u8 getPoisonResist() const;
        void setPoisonResist(u8 NewValue);
        u8 getSlowResist() const;
        void setSlowResist(u8 NewValue);
        u8 getSleepResist() const;
        void setSleepResist(u8 NewValue);
        u8 getStunResist() const;
        void setStunResist(u8 NewValue);
        u8 getWetResist() const;
        void setWetResist(u8 NewValue);
        u8 getOilResist() const;
        void setOilResist(u8 NewValue);
        u8 getSealResist() const;
        void setSealResist(u8 NewValue);
        u8 getCurseResist() const;
        void setCurseResist(u8 NewValue);
        u8 getSoftResist() const;
        void setSoftResist(u8 NewValue);
        u8 getStoneResist() const;
        void setStoneResist(u8 NewValue);
        u8 getGoldResist() const;
        void setGoldResist(u8 NewValue);
        u8 getFireReduceResist() const;
        void setFireReduceResist(u8 NewValue);
        u8 getIceReduceResist() const;
        void setIceReduceResist(u8 NewValue);
        u8 getThunderReduceResist() const;
        void setThunderReduceResist(u8 NewValue);
        u8 getHolyReduceResist() const;
        void setHolyReduceResist(u8 NewValue);
        u8 getDarkReduceResist() const;
        void setDarkReduceResist(u8 NewValue);
        u8 getAtkDownResist() const;
        void setAtkDownResist(u8 NewValue);
        u8 getDefDownResist() const;
        void setDefDownResist(u8 NewValue);
        u8 getMAtkDownResist() const;
        void setMAtkDownResist(u8 NewValue);
        u8 getMDefDownResist() const;
        void setMDefDownResist(u8 NewValue);
        u8 getErosionResist() const;
        void setErosionResist(u8 NewValue);
        u8 getItemSealResist() const;
        void setItemSealResist(u8 NewValue);
        bool serialize(BitWriter& w) const;
        bool deserialize(BitReader& r, u32 version);
        void copyData(const nJobParam::cJobInfo& src);
        void initJobStatus(nHuman::JOB_ENUM job);
        bool isSetParam() const;
    public:
        u16 mLv_pri;  // offset: 0x8
        u64 mExp_pri;  // offset: 0x10
        u32 mAtk_pri;  // offset: 0x18
        u32 mDef_pri;  // offset: 0x1c
        u32 mMAtk_pri;  // offset: 0x20
        u32 mMDef_pri;  // offset: 0x24
        u32 mStrength_pri;  // offset: 0x28
        u32 mDownPower_pri;  // offset: 0x2c
        u32 mShakePower_pri;  // offset: 0x30
        u32 mStanPower_pri;  // offset: 0x34
        u32 mConstitution_pri;  // offset: 0x38
        u32 mGuts_pri;  // offset: 0x3c
        u64 mJobPoint_pri;  // offset: 0x40
        s16 mFireResist_pri;  // offset: 0x48
        s16 mIceResist_pri;  // offset: 0x4a
        s16 mThunderResist_pri;  // offset: 0x4c
        s16 mHolyResist_pri;  // offset: 0x4e
        s16 mDarkResist_pri;  // offset: 0x50
        u8 mSpreadResist_pri;  // offset: 0x52
        u8 mFreezeResist_pri;  // offset: 0x53
        u8 mShockResist_pri;  // offset: 0x54
        u8 mAbsorbResist_pri;  // offset: 0x55
        u8 mDarkElmResist_pri;  // offset: 0x56
        u8 mPoisonResist_pri;  // offset: 0x57
        u8 mSlowResist_pri;  // offset: 0x58
        u8 mSleepResist_pri;  // offset: 0x59
        u8 mStunResist_pri;  // offset: 0x5a
        u8 mWetResist_pri;  // offset: 0x5b
        u8 mOilResist_pri;  // offset: 0x5c
        u8 mSealResist_pri;  // offset: 0x5d
        u8 mCurseResist_pri;  // offset: 0x5e
        u8 mSoftResist_pri;  // offset: 0x5f
        u8 mStoneResist_pri;  // offset: 0x60
        u8 mGoldResist_pri;  // offset: 0x61
        u8 mFireReduceResist_pri;  // offset: 0x62
        u8 mIceReduceResist_pri;  // offset: 0x63
        u8 mThunderReduceResist_pri;  // offset: 0x64
        u8 mHolyReduceResist_pri;  // offset: 0x65
        u8 mDarkReduceResist_pri;  // offset: 0x66
        u8 mAtkDownResist_pri;  // offset: 0x67
        u8 mDefDownResist_pri;  // offset: 0x68
        u8 mMAtkDownResist_pri;  // offset: 0x69
        u8 mMDefDownResist_pri;  // offset: 0x6a
        u8 mErosionResist_pri;  // offset: 0x6b
        u8 mItemSealResist_pri;  // offset: 0x6c
        static MyDTI DTI;
    };
}  // namespace nJobParam

inline void* nJobParam::cHumanBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nJobParam::cHumanBaseInfo::cHumanBaseInfo() {
    this->mHP_pri = 0.0f;
    this->mMaxHP_pri = 0.0f;
    this->::nJobParam::cHumanBaseInfo::setFinalMaxHP(100.0f);
    this->mLostLv_pri = 0;
    this->mFinalMaxStamina_pri = 0.0f;
    this->mLostPower_pri = 0;
    this->mStamina_pri = 0.0f;
    this->mMaxStamina_pri = 0.0f;
    this->mAbilityCapacity_pri = 10;
    this->mAbilityCapaLv_pri = 0;
    this->mLogInHpWhite_pri = 0.0f;
    this->mGainMAtk_pri = 0;
    this->mGainMDef_pri = 0;
    this->mGainAtk_pri = 0;
    this->mGainDef_pri = 0;
    this->mGainHp_pri = 0.0f;
    this->mGainStamina_pri = 0.0f;
    this->mLostNum_pri = 0;
    this->mMaxLostNum_pri = 0;
}

inline nJobParam::cHumanBaseInfo::~cHumanBaseInfo() {
    return;
}

inline f32 nJobParam::cHumanBaseInfo::getHP() const {
    return this->mHP_pri;
}

inline void nJobParam::cHumanBaseInfo::setHP(f32 NewValue) {
    this->mHP_pri = NewValue;
}

inline f32 nJobParam::cHumanBaseInfo::getMaxHP() const {
    return this->mMaxHP_pri;
}

inline f32 nJobParam::cHumanBaseInfo::getFinalMaxHPPrivate() const {
    return this->mFinalMaxHP_pri;
}

inline void nJobParam::cHumanBaseInfo::setFinalMaxHPPrivate(f32 NewValue) {
    this->mFinalMaxHP_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getFinalMaxHPCheatCheckPrivate() const {
    return this->mFinalMaxHPCheatCheck_pri;
}

inline f32 nJobParam::cHumanBaseInfo::getStamina() const {
    return this->mStamina_pri;
}

inline void nJobParam::cHumanBaseInfo::setStamina(f32 NewValue) {
    this->mStamina_pri = NewValue;
}

inline f32 nJobParam::cHumanBaseInfo::getFinalMaxStamina() const {
    return this->mFinalMaxStamina_pri;
}

inline u32 nJobParam::cHumanBaseInfo::getLostPower() const {
    return this->mLostPower_pri;
}

inline void nJobParam::cHumanBaseInfo::setLostLv(u16 NewValue) {
    this->mLostLv_pri = 1;
}

inline s32 nJobParam::cHumanBaseInfo::getAbilityCapacity() const {
    return this->mAbilityCapacity_pri;
}

inline u32 nJobParam::cHumanBaseInfo::getLostNum() const {
    return this->mLostNum_pri;
}

inline void nJobParam::cHumanBaseInfo::setLostNum(u32 NewValue) {
    this->mLostNum_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getMaxLostNum() const {
    return this->mMaxLostNum_pri;
}

inline void nJobParam::cHumanBaseInfo::setMaxLostNum(u32 NewValue) {
    this->mMaxLostNum_pri = NewValue;
}

inline f32 nJobParam::cHumanBaseInfo::getGainHp() const {
    return this->mGainHp_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainHp(f32 NewValue) {
    this->mGainHp_pri = NewValue;
}

inline f32 nJobParam::cHumanBaseInfo::getGainStamina() const {
    return this->mGainStamina_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainStamina(f32 NewValue) {
    this->mGainStamina_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getGainAtk() const {
    return this->mGainAtk_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainAtk(u32 NewValue) {
    this->mGainAtk_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getGainDef() const {
    return this->mGainDef_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainDef(u32 NewValue) {
    this->mGainDef_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getGainMAtk() const {
    return this->mGainMAtk_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainMAtk(u32 NewValue) {
    this->mGainMAtk_pri = NewValue;
}

inline u32 nJobParam::cHumanBaseInfo::getGainMDef() const {
    return this->mGainMDef_pri;
}

inline void nJobParam::cHumanBaseInfo::setGainMDef(u32 NewValue) {
    this->mGainMDef_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setFinalMaxHPCheatCheck(f32 hp) {
    this->mFinalMaxHPCheatCheck_pri = static_cast<unsigned int>(~static_cast<long>(hp));
}

inline void* nJobParam::cJobInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nJobParam::cJobInfo::cJobInfo() {
    this->mLv_pri = 0;
    this->mItemSealResist_pri = 0;
    this->mDefDownResist_pri = 0;
    this->mMAtkDownResist_pri = 0;
    this->mMDefDownResist_pri = 0;
    this->mErosionResist_pri = 0;
    this->mStoneResist_pri = 0;
    this->mGoldResist_pri = 0;
    this->mFireReduceResist_pri = 0;
    this->mIceReduceResist_pri = 0;
    this->mThunderReduceResist_pri = 0;
    this->mHolyReduceResist_pri = 0;
    this->mDarkReduceResist_pri = 0;
    this->mAtkDownResist_pri = 0;
    this->mSlowResist_pri = 0;
    this->mSleepResist_pri = 0;
    this->mStunResist_pri = 0;
    this->mWetResist_pri = 0;
    this->mOilResist_pri = 0;
    this->mSealResist_pri = 0;
    this->mCurseResist_pri = 0;
    this->mSoftResist_pri = 0;
    this->mDarkResist_pri = 0;
    this->mSpreadResist_pri = 0;
    this->mFreezeResist_pri = 0;
    this->mShockResist_pri = 0;
    this->mAbsorbResist_pri = 0;
    this->mDarkElmResist_pri = 0;
    this->mPoisonResist_pri = 0;
    this->mFireResist_pri = 0;
    this->mIceResist_pri = 0;
    this->mThunderResist_pri = 0;
    this->mHolyResist_pri = 0;
    this->mJobPoint_pri = 0;
    this->mConstitution_pri = 0;
    this->mGuts_pri = 0;
    this->mShakePower_pri = 0;
    this->mStanPower_pri = 0;
    this->mStrength_pri = 0;
    this->mDownPower_pri = 0;
    this->mMAtk_pri = 0;
    this->mMDef_pri = 0;
    this->mAtk_pri = 0;
    this->mDef_pri = 0;
    this->mExp_pri = 0;
}

inline u16 nJobParam::cJobInfo::getLv() const {
    return this->mLv_pri;
}

inline u64 nJobParam::cJobInfo::getExp() const {
    return this->mExp_pri;
}

inline u32 nJobParam::cJobInfo::getAtk() const {
    return this->mAtk_pri;
}

inline u32 nJobParam::cJobInfo::getDef() const {
    return this->mDef_pri;
}

inline u32 nJobParam::cJobInfo::getMAtk() const {
    return this->mMAtk_pri;
}

inline u32 nJobParam::cJobInfo::getMDef() const {
    return this->mMDef_pri;
}

inline u32 nJobParam::cJobInfo::getStrength() const {
    return this->mStrength_pri;
}

inline void nJobParam::cJobInfo::setStrength(u32 NewValue) {
    this->mStrength_pri = NewValue;
}

inline u32 nJobParam::cJobInfo::getDownPower() const {
    return this->mDownPower_pri;
}

inline u32 nJobParam::cJobInfo::getShakePower() const {
    return this->mShakePower_pri;
}

inline void nJobParam::cJobInfo::setShakePower(u32 NewValue) {
    this->mShakePower_pri = NewValue;
}

inline u32 nJobParam::cJobInfo::getStanPower() const {
    return this->mStanPower_pri;
}

inline u32 nJobParam::cJobInfo::getConstitution() const {
    return this->mConstitution_pri;
}

inline u32 nJobParam::cJobInfo::getGuts() const {
    return this->mGuts_pri;
}

inline u64 nJobParam::cJobInfo::getJobPoint() const {
    return this->mJobPoint_pri;
}

inline s16 nJobParam::cJobInfo::getFireResist() const {
    return this->mFireResist_pri;
}

inline s16 nJobParam::cJobInfo::getIceResist() const {
    return this->mIceResist_pri;
}

inline s16 nJobParam::cJobInfo::getThunderResist() const {
    return this->mThunderResist_pri;
}

inline s16 nJobParam::cJobInfo::getHolyResist() const {
    return this->mHolyResist_pri;
}

inline s16 nJobParam::cJobInfo::getDarkResist() const {
    return this->mDarkResist_pri;
}

inline u8 nJobParam::cJobInfo::getSpreadResist() const {
    return this->mSpreadResist_pri;
}

inline u8 nJobParam::cJobInfo::getFreezeResist() const {
    return this->mFreezeResist_pri;
}

inline u8 nJobParam::cJobInfo::getShockResist() const {
    return this->mShockResist_pri;
}

inline u8 nJobParam::cJobInfo::getAbsorbResist() const {
    return this->mAbsorbResist_pri;
}

inline u8 nJobParam::cJobInfo::getDarkElmResist() const {
    return this->mDarkElmResist_pri;
}

inline u8 nJobParam::cJobInfo::getPoisonResist() const {
    return this->mPoisonResist_pri;
}

inline u8 nJobParam::cJobInfo::getSlowResist() const {
    return this->mSlowResist_pri;
}

inline u8 nJobParam::cJobInfo::getSleepResist() const {
    return this->mSleepResist_pri;
}

inline u8 nJobParam::cJobInfo::getStunResist() const {
    return this->mStunResist_pri;
}

inline u8 nJobParam::cJobInfo::getWetResist() const {
    return this->mWetResist_pri;
}

inline u8 nJobParam::cJobInfo::getOilResist() const {
    return this->mOilResist_pri;
}

inline u8 nJobParam::cJobInfo::getSealResist() const {
    return this->mSealResist_pri;
}

inline u8 nJobParam::cJobInfo::getCurseResist() const {
    return this->mCurseResist_pri;
}

inline u8 nJobParam::cJobInfo::getSoftResist() const {
    return this->mSoftResist_pri;
}

inline u8 nJobParam::cJobInfo::getStoneResist() const {
    return this->mStoneResist_pri;
}

inline u8 nJobParam::cJobInfo::getGoldResist() const {
    return this->mGoldResist_pri;
}

inline u8 nJobParam::cJobInfo::getFireReduceResist() const {
    return this->mFireReduceResist_pri;
}

inline u8 nJobParam::cJobInfo::getIceReduceResist() const {
    return this->mIceReduceResist_pri;
}

inline u8 nJobParam::cJobInfo::getThunderReduceResist() const {
    return this->mThunderReduceResist_pri;
}

inline u8 nJobParam::cJobInfo::getHolyReduceResist() const {
    return this->mHolyReduceResist_pri;
}

inline u8 nJobParam::cJobInfo::getDarkReduceResist() const {
    return this->mDarkReduceResist_pri;
}

inline u8 nJobParam::cJobInfo::getAtkDownResist() const {
    return this->mAtkDownResist_pri;
}

inline u8 nJobParam::cJobInfo::getDefDownResist() const {
    return this->mDefDownResist_pri;
}

inline u8 nJobParam::cJobInfo::getMAtkDownResist() const {
    return this->mMAtkDownResist_pri;
}

inline u8 nJobParam::cJobInfo::getMDefDownResist() const {
    return this->mMDefDownResist_pri;
}

inline u8 nJobParam::cJobInfo::getErosionResist() const {
    return this->mErosionResist_pri;
}

inline u8 nJobParam::cJobInfo::getItemSealResist() const {
    return this->mItemSealResist_pri;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* nJobParam::cHumanBaseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nJobParam::cHumanBaseInfo::DTI);
}

inline f32 nJobParam::cHumanBaseInfo::getLogInHpWhite() const {
    return mLogInHpWhite_pri;
}

inline void* nJobParam::cHumanBaseInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::nJobParam::cHumanBaseInfo::DTI.getID());
}

inline void nJobParam::cHumanBaseInfo::setAbilityCapaLv(u16 NewValue) {
    // unproven
    mAbilityCapaLv_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setAbilityCapacity(s32 NewValue) {
    // unproven
    mAbilityCapacity_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setFinalMaxStamina(f32 NewValue) {
    mFinalMaxStamina_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setLogInHpWhite(f32 NewValue) {
    
    // unproven
    mLogInHpWhite_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setLostPower(u32 NewValue) {
    mLostPower_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setMaxHP(f32 NewValue) {
    // unproven
    mMaxHP_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::setMaxStamina(f32 NewValue) {
    // unproven
    mMaxStamina_pri = NewValue;
}

inline void nJobParam::cJobInfo::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nJobParam::cJobInfo::DTI)->memFree(p_addr);
}

inline void* nJobParam::cJobInfo::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nJobParam::cJobInfo::DTI)->memAlloc(sz, align, ::nJobParam::cJobInfo::DTI.::MtDTI::getID());
}

inline void nJobParam::cJobInfo::setAbsorbResist(u8 NewValue) {
    mAbsorbResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setAtk(u32 NewValue) {
    mAtk_pri = NewValue;
}

inline void nJobParam::cJobInfo::setAtkDownResist(u8 NewValue) {
    mAtkDownResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setConstitution(u32 NewValue) {
    mConstitution_pri = NewValue;
}

inline void nJobParam::cJobInfo::setCurseResist(u8 NewValue) {
    mCurseResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDarkElmResist(u8 NewValue) {
    mDarkElmResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDarkReduceResist(u8 NewValue) {
    mDarkReduceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDarkResist(s16 NewValue) {
    mDarkResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDef(u32 NewValue) {
    // unproven
    mDef_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDefDownResist(u8 NewValue) {
    mDefDownResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setDownPower(u32 NewValue) {
    // unproven
    mDownPower_pri = NewValue;
}

inline void nJobParam::cJobInfo::setErosionResist(u8 NewValue) {
    mErosionResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setExp(u64 NewValue) {
    // unproven
    mExp_pri = NewValue;
}

inline void nJobParam::cJobInfo::setFireReduceResist(u8 NewValue) {
    mFireReduceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setFireResist(s16 NewValue) {
    mFireResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setFreezeResist(u8 NewValue) {
    mFreezeResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setGoldResist(u8 NewValue) {
    mGoldResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setGuts(u32 NewValue) {
    mGuts_pri = NewValue;
}

inline void nJobParam::cJobInfo::setHolyReduceResist(u8 NewValue) {
    mHolyReduceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setHolyResist(s16 NewValue) {
    mHolyResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setIceReduceResist(u8 NewValue) {
    mIceReduceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setIceResist(s16 NewValue) {
    mIceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setItemSealResist(u8 NewValue) {
    mItemSealResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setJobPoint(u64 NewValue) {
    mJobPoint_pri = NewValue;
}

inline void nJobParam::cJobInfo::setLv(u16 NewValue) {
    mLv_pri = NewValue;
}

inline void nJobParam::cJobInfo::setMAtk(u32 NewValue) {
    // unproven
    mMAtk_pri = NewValue;
}

inline void nJobParam::cJobInfo::setMAtkDownResist(u8 NewValue) {
    mMAtkDownResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setMDef(u32 NewValue) {
    // unproven
    mMDef_pri = NewValue;
}

inline void nJobParam::cJobInfo::setMDefDownResist(u8 NewValue) {
    mMDefDownResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setOilResist(u8 NewValue) {
    mOilResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setPoisonResist(u8 NewValue) {
    mPoisonResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setSealResist(u8 NewValue) {
    mSealResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setShockResist(u8 NewValue) {
    mShockResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setSleepResist(u8 NewValue) {
    mSleepResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setSlowResist(u8 NewValue) {
    mSlowResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setSoftResist(u8 NewValue) {
    mSoftResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setSpreadResist(u8 NewValue) {
    mSpreadResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setStanPower(u32 NewValue) {
    // unproven
    mStanPower_pri = NewValue;
}

inline void nJobParam::cJobInfo::setStoneResist(u8 NewValue) {
    mStoneResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setStunResist(u8 NewValue) {
    mStunResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setThunderReduceResist(u8 NewValue) {
    mThunderReduceResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setThunderResist(s16 NewValue) {
    mThunderResist_pri = NewValue;
}

inline void nJobParam::cJobInfo::setWetResist(u8 NewValue) {
    mWetResist_pri = NewValue;
}

inline void nJobParam::cHumanBaseInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nJobParam::cHumanBaseInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* nJobParam::cJobInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::nJobParam::cJobInfo::DTI);
}

inline void* nJobParam::cJobInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nJobParam::cJobInfo::DTI)->memAlloc(sz, align, ::nJobParam::cJobInfo::DTI.::MtDTI::getID());
}
