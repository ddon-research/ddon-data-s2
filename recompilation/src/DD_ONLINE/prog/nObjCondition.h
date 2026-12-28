#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace nObjCondition { struct stOcdActiveInfo; }

namespace nObjCondition {
    enum CUSTOM_REQ_PRIORITY
    {
        REQ_PRIORITY_NORMAL = 0,
        REQ_PRIORITY_MIN = -10000,
        REQ_PRIORITY_INVALID = -20000,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum IMMUNE_BOOST_LV
    {
        IMMUNE_BOOST_LV_0 = 0,
        IMMUNE_BOOST_LV_1 = 1,
        IMMUNE_BOOST_LV_2 = 2,
        IMMUNE_BOOST_LV_3 = 3,
        IMMUNE_BOOST_LV_4 = 4,
        IMMUNE_BOOST_LV_5 = 5,
        IMMUNE_BOOST_LV_6 = 6,
        IMMUNE_BOOST_LV_7 = 7,
        IMMUNE_BOOST_LV_MAX = 7,
        IMMUNE_BOOST_LV_NUM = 8,
        IMMUNE_BOOST_LV_INVALID = 9,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_CLASS_PRIORITY
    {
        OCD_CLASS_A = 0,
        OCD_CLASS_A_SUB = 1,
        OCD_CLASS_B = 2,
        OCD_CLASS_C = 3,
        OCD_CLASS_D = 4,
        OCD_CLASS_NUM = 5,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_IMMUNE_MODE
    {
        OCD_IMMUNE_MODE_NORMAL = 0,
        OCD_IMMUNE_MODE_BOOST = 1,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_MODE
    {
        OCD_MODE_NONE = 0,
        OCD_MODE_ACTIVE = 1,
        OCD_MODE_NUM = 2,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_MODE_REQ_RESULT
    {
        OCD_RESULT_NONE = 0,
        OCD_RESULT_INIT = 1,
        OCD_RESULT_INIT_AND_ACTION = 2,
        OCD_RESULT_INIT_FAILED = 3,
        OCD_RESULT_END = 4,
        OCD_RESULT_END_AND_ACTION = 5,
        OCD_RESULT_MULTI = 6,
        OCD_RESULT_TIME_END = 7,
        OCD_RESULT_TIME_END_AND_ACTION = 8,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_REASON
    {
        OCD_REASON_NONE = 0,
        OCD_REASON_HIT = 1,
        OCD_REASON_SCROLL = 2,
        OCD_REASON_NUM = 3,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_REQEST_OPTION
    {
        OCD_REQEST_FORCE = 1,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_REQ_MODE
    {
        OCD_REQ_NONE = 0,
        OCD_REQ_INIT = 1,
        OCD_REQ_END = 2,
        OCD_REQ_MULTI = 3,
        OCD_REQ_TIME_END = 4,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_START_TIMING
    {
        TIMING_OCD_GENERATED = 0,
        TIMING_OCD_DAMAGE_RECOVER = 1,
        TIMING_OCD_DOWN = 2,
        TIMING_OCD_AFTER_WARP = 3,
    };
}  // namespace nObjCondition

namespace nObjCondition {
    enum OCD_SYSTEM_FLAG
    {
        SYSTEM_FLAG_SE_OFF = 1,
        SYSTEM_FLAG_EFF_OFF = 2,
        SYSTEM_FLAG_UI_OFF = 4,
        SYSTEM_FLAG_CYCLE_EFF_OFF = 8,
    };
}  // namespace nObjCondition

// Declarations
namespace nObjCondition { struct stOcdActiveData; }

// Type aliases from DWARF
using u8 = unsigned char;

namespace nObjCondition {
    struct stOcdActiveData
    {
    public:
        stOcdActiveData();
        void reset(bool isImuneReset);
        void copy(const nObjCondition::stOcdActiveData& src, bool isImuneCopy);
        void setInfo(const nObjCondition::stOcdActiveInfo& info, bool isImmuneCopy);
    public:
        u8 mActiveLv;  // offset: 0x0
        u8 mImmuneLv;  // offset: 0x1
    };
}  // namespace nObjCondition

// Included after the classes: the generic bodies below need these complete.
#include "nOcdMsg.h"

#include <string.h>
inline void nObjCondition::stOcdActiveData::copy(const nObjCondition::stOcdActiveData& src, bool isImuneCopy) {
    mActiveLv = src.mActiveLv;
    if (isImuneCopy) {
        mImmuneLv = src.mImmuneLv;
    }
}

inline void nObjCondition::stOcdActiveData::reset(bool isImuneReset) {
    if (isImuneReset) {
        memset(this, 0, sizeof(*this));
    } else {
        mActiveLv = 0;
    }
}

inline void nObjCondition::stOcdActiveData::setInfo(const nObjCondition::stOcdActiveInfo& info, bool isImmuneCopy) {
    mActiveLv = info.mActiveLv;
    if (isImmuneCopy) { mImmuneLv = info.mImmuneLv; }
}

inline nObjCondition::stOcdActiveData::stOcdActiveData() : mActiveLv(0), mImmuneLv(0) {
}
