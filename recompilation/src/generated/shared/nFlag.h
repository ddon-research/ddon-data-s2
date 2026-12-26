#pragma once

#include <cstdint>
#include <cstddef>

namespace nFlag {
    enum STATUS_FLAG
    {
        STATUS_AREA_CHANGE = 0,
        STATUS_TALK = 1,
        STATUS_DUMMY = 2,
        STATUS_EVENT_FADE_OUT = 3,
        STATUS_EVENT_FADE_IN_START = 4,
        STATUS_EVENT_FADE_IN_END = 5,
        STATUS_EVENT_FADE_OUT_START = 6,
        STATUS_EVENT_FADE_OUT_END = 7,
        STATUS_LOADING = 8,
        STATUS_NO_FADE_OM = 9,
        STATUS_DROP_ITEM = 10,
        STATUS_SKIP_DIALOG = 11,
        STATUS_LOADING_SIMPLE = 12,
        STATUS_FLAG_NUM = 64,
    };
}  // namespace nFlag

namespace nFlag {
    enum SYSTEM_FIX_FLAG
    {
        SYSTEM_FIX_FIRST_STAGE = 0,
        SYSTEM_FIX_JUMP_OUT_POST = 1,
        SYSTEM_FIX_BARRICADE = 2,
        SYSTEM_FIX_EM_INVINCIBLE = 3,
        SYSTEM_FIX_FSM_BGM_CTRL = 4,
        SYSTEM_FIX_EVENT = 5,
        SYSTEM_FIX_EVENT_FSM = 6,
        SYSTEM_FIX_EVENT_NO_NPC = 7,
        SYSTEM_FIX_EVENT_NO_ENEMY = 8,
        SYSTEM_FIX_WARP = 9,
        SYSTEM_FIX_PASS_TITLE = 10,
        SYSTEM_FIX_PL_STOP_INGAME = 11,
        SYSTEM_FIX_PROMOTION = 12,
        SYSTEM_FIX_OP_MOVIE = 13,
        SYSTEM_FIX_PL_INVISIBLE = 14,
        SYSTEM_FIX_BTN_GUIDE_ENDURE = 15,
        SYSTEM_FIX_BTN_GUIDE_ENDURE_FAILING = 16,
        SYSTEM_FIX_BTN_GUIDE_BREAKAWAY = 17,
        SYSTEM_FIX_BTN_GUIDE_SHAKE = 18,
        SYSTEM_FIX_WAIT_FADE_DEMO_START = 19,
        SYSTEM_FIX_MOVED_SERVER_IN_STAGE = 20,
        SYSTEM_FIX_FLAG_NUM = 32,
    };
}  // namespace nFlag

namespace nFlag {

}  // namespace nFlag
