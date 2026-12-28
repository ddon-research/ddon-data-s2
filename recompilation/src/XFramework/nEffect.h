#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtPrimitive2D.h"

// Forward declarations
class MtColor;
struct MtFloat2;
struct MtFloat3;
class MtRange;
class MtRangeF;
class MtRangeU16;
class MtVector3;
class MtVector4;

// Declarations
namespace nEffect { struct KEYFRAME_COLOR; }
namespace nEffect { struct KEYFRAME_COMMON; }
namespace nEffect { struct KEYFRAME_F32; }
namespace nEffect { struct KEYFRAME_FIX_ANGLE_VECTOR3; }
namespace nEffect { struct KEYFRAME_INDEX; }
namespace nEffect { struct KEYFRAME_U32; }
namespace nEffect { struct KEYFRAME_VECTOR2; }
namespace nEffect { struct KEYFRAME_VECTOR3; }
namespace nEffect { class KeyframeTag; }
namespace nEffect { class SimpleCurve; }

// Type aliases from DWARF
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nEffect {
    struct KEYFRAME_COMMON
    {
    public:
        u32 Frame;  // offset: 0x0
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_F32 : public nEffect::KEYFRAME_COMMON
    {
    public:
        f32 calc(f32 Rate);
    public:
        MtRangeF Param;  // offset: 0x4
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_FIX_ANGLE_VECTOR3 : public nEffect::KEYFRAME_COMMON
    {
    public:
        MtVector3 calc(u32* pRandom);
    public:
        MtRange Param[3];  // offset: 0x4
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_INDEX
    {
    public:
        u8* getKeyframeParam() const;
        u32 getKeyframeFrame(u32 DataSize, u32 DataNo) const;
    public:
        u32 KeyframeNum : 8;  // offset: 0x0
        u32 FixAngleFlag : 1;  // offset: 0x0
        u32 SingleParamFlag : 1;  // offset: 0x0
        u32 Reserved0601 : 6;  // offset: 0x0
        u32 Reserved0802 : 8;  // offset: 0x0
        u32 RefType : 3;  // offset: 0x0
        u32 InpType : 3;  // offset: 0x0
        u32 LoopFlag : 1;  // offset: 0x0
        u32 InitOnlyFlag : 1;  // offset: 0x0
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_U32 : public nEffect::KEYFRAME_COMMON
    {
    public:
        u32 calc(u32 Random);
    public:
        MtRangeU16 Param;  // offset: 0x4
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_VECTOR2 : public nEffect::KEYFRAME_COMMON
    {
    public:
        MtFloat2 calc(const MtFloat2& Rate);
        MtVector3 calcVector(const MtFloat2& Rate);
    public:
        MtRangeF Param[2];  // offset: 0x4
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_VECTOR3 : public nEffect::KEYFRAME_COMMON
    {
    public:
        MtVector3 calc(const MtFloat3& Rate);
    public:
        MtRangeF Param[3];  // offset: 0x4
    };
}  // namespace nEffect

namespace nEffect {
    class KeyframeTag
    {
    public:
        void calcTag(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame);
        void calcTagFix8(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame);
        u32 getKeyframeNum() const;
        u32 getLoopFlag() const;
        u32 getStatus() const;
        u32 getDataNo() const;
        f32 getInpRate() const;
        s32 getIntInpRate() const;
    private:
        u32 mKeyframeNum;  // offset: 0x0
        u32 mDataNo;  // offset: 0x4
        u32 mLoopFlag;  // offset: 0x8
        u32 mStatus;  // offset: 0xc
        s32 mIntInpRate;  // offset: 0x10
        f32 mInpRate;  // offset: 0x14
    };
}  // namespace nEffect

namespace nEffect {
    class SimpleCurve
    {
    public:
        SimpleCurve();
        SimpleCurve(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3);
        bool operator==(const nEffect::SimpleCurve&) const;
        bool operator!=(const nEffect::SimpleCurve&) const;
        f32 getValue(f32 x) const;
        u32 getIndex(f32 x, f32 y);
        void sort();
        f32 getX(u32) const;
        void setX(f32, u32);
        f32 getY(u32) const;
        void setY(f32, u32);
        bool getLoopFlag() const;
        void setLoopFlag(bool);
    private:
        f32 mX[3];  // offset: 0x0
        u32 mLoopFlag;  // offset: 0xc
        f32 mY[4];  // offset: 0x10
    public:
        static const u32 MAX_COUNT = 4;
        static const nEffect::SimpleCurve Zero;
        static const nEffect::SimpleCurve One;
        static const nEffect::SimpleCurve Linear;
    };
}  // namespace nEffect

namespace nEffect {
    struct KEYFRAME_COLOR : public nEffect::KEYFRAME_COMMON
    {
    public:
        MtVector4 calcVector(f32);
        MtVector4 calcVector(u32 Rate);
        MtVector4 calcVector();
        MtColor calcColor(f32);
        MtColor calcColor(u32 Rate);
    public:
        MtColor Param[2];  // offset: 0x4
    };
}  // namespace nEffect

inline nEffect::SimpleCurve::SimpleCurve() {
}

inline MtColor nEffect::KEYFRAME_COLOR::calcColor(u32 Rate) {
    // unproven
    return MtColor::lerp(Param[0], Param[1], static_cast<s32>(Rate));
}

inline f32 nEffect::KEYFRAME_F32::calc(f32 Rate) {
    return Param.s + Param.r * Rate;
}

inline MtVector3 nEffect::KEYFRAME_FIX_ANGLE_VECTOR3::calc(u32* pRandom) {
    // unproven
    return MtVector3(Param[0].calcRange(pRandom[0]), Param[1].calcRange(pRandom[1]), Param[2].calcRange(pRandom[2])) * 0.00153398083f;
}

inline u32 nEffect::KEYFRAME_INDEX::getKeyframeFrame(u32 DataSize, u32 DataNo) const {
    // unproven
    return reinterpret_cast<const nEffect::KEYFRAME_COMMON*>(getKeyframeParam() + DataSize * DataNo)->Frame;
}

inline u8* nEffect::KEYFRAME_INDEX::getKeyframeParam() const {
    return const_cast<u8*>(reinterpret_cast<const u8*>(this + 1));
}

inline u32 nEffect::KEYFRAME_U32::calc(u32 Random) {
    return Param.calcRange(Random);
}

inline MtFloat2 nEffect::KEYFRAME_VECTOR2::calc(const MtFloat2& Rate) {
    // unproven
    return MtFloat2(Param[0].calcRange(Rate.x), Param[1].calcRange(Rate.y));
}

inline MtVector3 nEffect::KEYFRAME_VECTOR3::calc(const MtFloat3& Rate) {
    // unproven
    return MtVector3(Param[0].calcRange(Rate.x), Param[1].calcRange(Rate.y), Param[2].calcRange(Rate.z));
}

inline u32 nEffect::KeyframeTag::getDataNo() const {
    // unproven
    return mDataNo;
}

inline f32 nEffect::KeyframeTag::getInpRate() const {
    // unproven
    return mInpRate;
}

inline s32 nEffect::KeyframeTag::getIntInpRate() const {
    // unproven
    return mIntInpRate;
}

inline u32 nEffect::KeyframeTag::getStatus() const {
    // unproven
    return mStatus;
}

inline bool nEffect::SimpleCurve::getLoopFlag() const {
    return mLoopFlag != 0;
}
