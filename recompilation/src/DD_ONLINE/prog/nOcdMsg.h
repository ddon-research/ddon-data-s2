#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cContextCharacter;
class cpHpDamageCtrl;

namespace nObjCondition {
    enum OCD_BAD_TYPE
    {
        OCD_BAD_TYPE_INIT = 4097,
        OCD_BAD_POISON = 4097,
        OCD_BAD_SLOW = 4098,
        OCD_BAD_SLEEP = 4099,
        OCD_BAD_FAINT = 4100,
        OCD_BAD_WET = 4101,
        OCD_BAD_OIL = 4102,
        OCD_BAD_SEAL = 4103,
        OCD_BAD_CURSE = 4104,
        OCD_BAD_SOFT_BODY = 4105,
        OCD_BAD_STONE = 4106,
        OCD_BAD_GOLD = 4107,
        OCD_BAD_SPREAD = 4108,
        OCD_BAD_FREEZE = 4109,
        OCD_BAD_ELECTRIC = 4110,
        OCD_BAD_HOLY_ABSORP = 4111,
        OCD_BAD_BLIND = 4112,
        OCD_BAD_FIRE_DEF = 4113,
        OCD_BAD_ICE_DEF = 4114,
        OCD_BAD_ELECTRIC_DEF = 4115,
        OCD_BAD_HOLY_DEF = 4116,
        OCD_BAD_DARK_DEF = 4117,
        OCD_BAD_PHYS_ATK = 4118,
        OCD_BAD_PHYS_DEF = 4119,
        OCD_BAD_MGC_ATK = 4120,
        OCD_BAD_MGC_DEF = 4121,
        OCD_BAD_SLEEP_CHANCE_TIME = 4122,
        OCD_BAD_EROSION_LV1 = 4123,
        OCD_BAD_EROSION_LV2 = 4124,
        OCD_BAD_EROSION_LV3 = 4125,
        OCD_BAD_EROSION_LVMAX = 4126,
        OCD_BAD_ITEM_SEAL = 4127,
        OCD_BAD_TYPE_END = 4128,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_BANK
    {
        OCD_BANK0 = 0,
        OCD_BANK1 = 1,
        OCD_BANK2 = 2,
        OCD_BANK3 = 3,
        OCD_BANK4 = 4,
        OCD_BANK5 = 5,
        OCD_BANK6 = 6,
        OCD_BANK_NUM = 7,
        OCD_BANK_SHIFT = 12,
        OCD_BANK0_B = 0,
        OCD_BANK1_B = 4096,
        OCD_BANK2_B = 8192,
        OCD_BANK3_B = 12288,
        OCD_BANK4_B = 16384,
        OCD_BANK5_B = 20480,
        OCD_BANK6_B = 24576,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_COMMON_BANK
    {
        OCD_COMMON_BANK_INIT = 0,
        OCD_BANK_GOOD = 0,
        OCD_BANK_BAD = 1,
        OCD_BANK_ENCHANT = 2,
        OCD_BANK_HUMAN = 3,
        OCD_BANK_ENEMY = 4,
        OCD_BANK_USE_NUM = 5,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_ENCHANT_TYPE
    {
        OCD_ENCHANT_TYPE_INIT = 8193,
        OCD_ENCHANT_FIRE = 8193,
        OCD_ENCHANT_ICE = 8194,
        OCD_ENCHANT_THUNDER = 8195,
        OCD_ENCHANT_HOLY = 8196,
        OCD_ENCHANT_DARK = 8197,
        OCD_ENCHANT_TYPE_END = 8198,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_ENEMY_TYPE
    {
        OCD_ENEMY_TYPE_INIT = 16385,
        OCD_ENEMY_PHYS_MAGIC_CHANGE = 16385,
        OCD_ENEMY_EROSION_CANCEL = 16386,
        OCD_ENEMY_RAGE_SHRINK_AFTER_CHANCE = 16387,
        OCD_ENEMY_TYPE_END = 16388,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_GOOD_TYPE
    {
        OCD_GOOD_TYPE_INIT = 1,
        OCD_GOOD_PHYS_ATK = 1,
        OCD_GOOD_PHYS_DEF = 2,
        OCD_GOOD_MGC_ATK = 3,
        OCD_GOOD_MGC_DEF = 4,
        OCD_GOOD_POWER = 5,
        OCD_GOOD_ENDURANCE = 6,
        OCD_GOOD_GUTS = 7,
        OCD_GOOD_FIRE_DEF = 8,
        OCD_GOOD_ICE_DEF = 9,
        OCD_GOOD_ELECTRIC_DEF = 10,
        OCD_GOOD_HOLY_DEF = 11,
        OCD_GOOD_DARK_DEF = 12,
        OCD_GOOD_ABILITY098 = 13,
        OCD_GOOD_ICE_ATK = 14,
        OCD_GOOD_ELECTRIC_ATK = 15,
        OCD_GOOD_HORY_ATK = 16,
        OCD_GOOD_DARK_ATK = 17,
        OCD_GOOD_HIT_POINT = 18,
        OCD_GOOD_STAMINA = 19,
        OCD_GOOD_MIND_WEAK = 20,
        OCD_GOOD_WEIGHT = 21,
        OCD_GOOD_CRAFT_TIME = 22,
        OCD_GOOD_CRAFT_LUCK = 23,
        OCD_GOOD_EXP_LUCK = 24,
        OCD_GOOD_MONEY_LUCK = 25,
        OCD_GOOD_EROSION_ENDURANCE = 26,
        OCD_GOOD_ABILITY370 = 27,
        OCD_GOOD_TYPE_END = 28,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_HUMAN_TYPE
    {
        OCD_HUMAN_TYPE_INIT = 12289,
        OCD_HUMAN_ATTACK_CIRCLE = 12289,
        OCD_HUMAN_DEFENSE_CIRCLE = 12290,
        OCD_HUMAN_LANTHANUM = 12291,
        OCD_HUMAN_EXPLOSIVE_ARROW = 12292,
        OCD_HUMAN_ELEMENT_COVER = 12293,
        OCD_HUMAN_WEAKENING = 12294,
        OCD_HUMAN_GOLD_STONE_BUFF = 12295,
        OCD_HUMAN_IRON_CIRCLE = 12296,
        OCD_HUMAN_SOLACE_CIRCLE = 12297,
        OCD_HUMAN_TYPE_END = 12298,
    };
}  // namespace nObjCondition

// Declarations
namespace nObjCondition { struct stHolyAbsorpReqInfo; }
namespace nObjCondition { struct stHolyAbsorpReqMsg; }
namespace nObjCondition { struct stOcdActiveInfo; }
namespace nObjCondition { struct stOcdActiveMsg; }

// Type aliases from DWARF
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nObjCondition {

    enum
    {
        OCD_GOOD_TYPE_INIT_INDEX = 0,
        OCD_GOOD_TYPE_END_INDEX = 28,
        OCD_BAD_TYPE_INIT_INDEX = 28,
        OCD_BAD_TYPE_END_INDEX = 60,
        OCD_ENCHANT_TYPE_INIT_INDEX = 60,
        OCD_ENCHANT_TYPE_END_INDEX = 66,
        OCD_HUMAN_TYPE_INIT_INDEX = 60,
        OCD_HUMAN_TYPE_END_INDEX = 70,
        OCD_ENEMY_TYPE_INIT_INDEX = 70,
        OCD_ENEMY_TYPE_END_INDEX = 74,
        OCD_GOOD_TYPE_NUM = 27,
        OCD_BAD_TYPE_NUM = 31,
        OCD_ENCHANT_TYPE_NUM = 5,
        OCD_HUMAN_TYPE_NUM = 9,
        OCD_ENEMY_TYPE_NUM = 3,
        OCD_ALL_NUM = 75,
    };

    enum
    {
        OCD_DAMAGE_EFECTSE_SPAN_HIT = 10,
        OCD_DAMAGE_EFECTSE_SPAN_SCROLL = 60,
        OCD_DAMAGE_EFECTSE_SPAN_NONE = -1,
        OCD_ACTIVE_SPAN_HIT = 60,
        OCD_ACTIVE_SPAN_SCROLL = 60,
        OCD_ACTIVE_SPAN_ZONE = 30,
        OCD_ACTIVE_SPAN_NONE = -1,
    };

}  // namespace nObjCondition

namespace nObjCondition {
    struct stHolyAbsorpReqMsg
    {
        friend class ::cContextCharacter;
        friend class ::cpHpDamageCtrl;
    public:
        stHolyAbsorpReqMsg();
        void clear();
        void copy(const nObjCondition::stHolyAbsorpReqMsg& msg);
        void setAtkUID(u32 atkUID);
        void setDfdUID(u32 dfdUID);
        void setHealVal(u16 heal);
        u32 getAtkUID() const;
        u32 getDfdUID() const;
        u16 getHealVal() const;
    private:
        u32 mAtkUID;  // offset: 0x0
        u32 mDfdUID;  // offset: 0x4
        u16 mHealVal;  // offset: 0x8
    };
}  // namespace nObjCondition

namespace nObjCondition {
    struct stOcdActiveInfo
    {
    public:
        stOcdActiveInfo();
        void reset();
        void copy(const nObjCondition::stOcdActiveInfo&);
    public:
        u8 mBank;  // offset: 0x0
        u8 mIndex;  // offset: 0x1
        u8 mActiveLv;  // offset: 0x2
        u8 mImmuneLv;  // offset: 0x3
    };
}  // namespace nObjCondition

namespace nObjCondition {
    struct stOcdActiveMsg
    {
    public:
        stOcdActiveMsg();
        void copy(const nObjCondition::stOcdActiveMsg& src);
        void reset();
        void setOcdActiveMsg(const nObjCondition::stOcdActiveMsg& src);
        void clearStandby();
    public:
        u8 mOcdUIDMsg;  // offset: 0x0
        u8 mOcdActiveLvMsg;  // offset: 0x1
        bool mIsStandby;  // offset: 0x2
    };
}  // namespace nObjCondition

namespace nObjCondition {
    struct stHolyAbsorpReqInfo
    {
        friend class ::cContextCharacter;
        friend class ::cpHpDamageCtrl;
    public:
        stHolyAbsorpReqInfo();
        void clear();
        void setReqMsg(const nObjCondition::stHolyAbsorpReqMsg& msg);
        const nObjCondition::stHolyAbsorpReqMsg& getReqMsg() const;
        bool isSeted() const;
    private:
        nObjCondition::stHolyAbsorpReqMsg mReqMsg;  // offset: 0x0
        bool mIsSeted;  // offset: 0xc
    };
}  // namespace nObjCondition

inline bool nObjCondition::stHolyAbsorpReqInfo::isSeted() const {
    return this->mIsSeted;
}

#include <string.h>
inline void nObjCondition::stHolyAbsorpReqInfo::clear() {
    mReqMsg.clear();
    mIsSeted = false;
}

inline const nObjCondition::stHolyAbsorpReqMsg& nObjCondition::stHolyAbsorpReqInfo::getReqMsg() const {
    return mReqMsg;
}

inline void nObjCondition::stHolyAbsorpReqInfo::setReqMsg(const nObjCondition::stHolyAbsorpReqMsg& msg) {
    mReqMsg.copy(msg);
    mIsSeted = true;
}

inline nObjCondition::stHolyAbsorpReqInfo::stHolyAbsorpReqInfo() {
    clear();
}

inline void nObjCondition::stHolyAbsorpReqMsg::clear() {
    mAtkUID = 0;
    mDfdUID = 0;
    mHealVal = 0;
}

inline void nObjCondition::stHolyAbsorpReqMsg::copy(const nObjCondition::stHolyAbsorpReqMsg& msg) {
    mAtkUID = msg.mAtkUID;
    mDfdUID = msg.mDfdUID;
    mHealVal = msg.mHealVal;
}

inline u32 nObjCondition::stHolyAbsorpReqMsg::getAtkUID() const {
    return mAtkUID;
}

inline u16 nObjCondition::stHolyAbsorpReqMsg::getHealVal() const {
    return mHealVal;
}

inline void nObjCondition::stHolyAbsorpReqMsg::setAtkUID(u32 atkUID) {
    mAtkUID = atkUID;
}

inline void nObjCondition::stHolyAbsorpReqMsg::setDfdUID(u32 dfdUID) {
    mDfdUID = dfdUID;
}

inline void nObjCondition::stHolyAbsorpReqMsg::setHealVal(u16 heal) {
    mHealVal = heal;
}

inline nObjCondition::stHolyAbsorpReqMsg::stHolyAbsorpReqMsg() {
    clear();
}

inline void nObjCondition::stOcdActiveInfo::reset() {
    memset(this, 0, sizeof(*this));
}

inline nObjCondition::stOcdActiveInfo::stOcdActiveInfo() {
    reset();
}

inline void nObjCondition::stOcdActiveMsg::copy(const nObjCondition::stOcdActiveMsg& src) {
    mOcdUIDMsg = src.mOcdUIDMsg;
    mOcdActiveLvMsg = src.mOcdActiveLvMsg;
}

inline void nObjCondition::stOcdActiveMsg::reset() {
    // unproven
    mOcdUIDMsg = 0u;
    mOcdActiveLvMsg = 0u;
    mIsStandby = false;
}

inline void nObjCondition::stOcdActiveMsg::setOcdActiveMsg(const nObjCondition::stOcdActiveMsg& src) {
    copy(src);
    mIsStandby = true;
}

inline nObjCondition::stOcdActiveMsg::stOcdActiveMsg() : mOcdUIDMsg(0), mOcdActiveLvMsg(0), mIsStandby(false) {
}
