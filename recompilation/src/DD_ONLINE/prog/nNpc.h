#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nNpc { struct FuncReleaseTable; }
namespace nNpc { struct purposeVoiceLoadTbl; }
namespace nNpc { struct tActTurnParam; }
namespace nNpc { struct tTurnParam; }
namespace nNpc { struct voiceLoadTbl; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using f32 = float;
using u32 = unsigned int;

namespace nNpc {
    struct FuncReleaseTable
    {
    public:
        u32 FuncId;  // offset: 0x0
        u32 RelaseContentId;  // offset: 0x4
    };
}  // namespace nNpc

namespace nNpc {
    struct purposeVoiceLoadTbl
    {
    public:
        u32 Type;  // offset: 0x0
        u32 Category;  // offset: 0x4
    };
}  // namespace nNpc

namespace nNpc {
    struct tActTurnParam
    {
    public:
        tActTurnParam();
    public:
        f32 mBaseRot;  // offset: 0x0
        f32 mTargetRot;  // offset: 0x4
        f32 mTurnTimer;  // offset: 0x8
        f32 mTurnSpeed;  // offset: 0xc
        u32 mStartMotNo;  // offset: 0x10
        u32 mStartBankNo;  // offset: 0x14
        f32 mTurnStartTime;  // offset: 0x18
        bool mIsPlayMotEnd;  // offset: 0x1c
        bool mIsTurnEnd;  // offset: 0x1d
    };
}  // namespace nNpc

namespace nNpc {
    struct tTurnParam
    {
    public:
        u32 mBaseMotNo;  // offset: 0x0
        u32 mBankNo;  // offset: 0x4
        f32 mTurnStartTime90;  // offset: 0x8
        f32 mTurnSpeed90;  // offset: 0xc
        f32 mTurnStartTime180;  // offset: 0x10
        f32 mTurnSpeed180;  // offset: 0x14
        bool mIsPlayEnd;  // offset: 0x18
        bool mIsUseBase;  // offset: 0x19
    };
}  // namespace nNpc

namespace nNpc {
    struct voiceLoadTbl
    {
    public:
        u32 Type;  // offset: 0x0
        MT_CTSTR Tag;  // offset: 0x8
    };
}  // namespace nNpc

inline nNpc::tActTurnParam::tActTurnParam() {
    mBaseRot = 0.0f;
    mTargetRot = 0.0f;
    mTurnTimer = 0.0f;
    mTurnSpeed = 0.0f;
    mStartMotNo = 0;
    mStartBankNo = 0;
    mTurnStartTime = 0.0f;
    mIsPlayMotEnd = false;
    mIsTurnEnd = false;
}
