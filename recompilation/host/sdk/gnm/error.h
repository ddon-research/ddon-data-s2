// The host stand-in for the PS4 SDK's `<gnm/error.h>`: the one macro that the
// recorded texts spell (BaseGfxContext), in the form that SDK 2.500's header gives it
// in a release build, which evaluates nothing (`SCE_GNM_ASSERT_MSG_DUMMY`).
#pragma once

#define SCE_GNM_ASSERT_MSG_INLINE(cond, format, ...) \
    do {                                             \
        (void)(1 ? (void)0 : ((void)(cond)));        \
    } while (0)
