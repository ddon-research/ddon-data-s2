#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "sPadExt.h"

namespace nGUIActionPalette {
    enum GMD_TYPE
    {
        GMD_TYPE_COMMON = 0,
        GMD_TYPE_NORMAL = 1,
        GMD_TYPE_CUSTOM = 2,
    };
}  // namespace nGUIActionPalette

// Declarations
namespace nGUIActionPalette { struct stActData; }
namespace nGUIActionPalette { struct stActDataEx; }

// Type aliases from DWARF
using u32 = unsigned int;

namespace nGUIActionPalette {
    struct stActData
    {
    public:
        u32 mActNo;  // offset: 0x0
        u32 mMsgIdx;  // offset: 0x4
    };
}  // namespace nGUIActionPalette

namespace nGUIActionPalette {
    struct stActDataEx
    {
    public:
        u32 mActNo;  // offset: 0x0
        u32 mMsgIdx;  // offset: 0x4
        sPadExt::PAD_BTN_TYPE mBtn;  // offset: 0x8
        nGUIActionPalette::GMD_TYPE mType;  // offset: 0xc
        bool isLvCap;  // offset: 0x10
    };
}  // namespace nGUIActionPalette
