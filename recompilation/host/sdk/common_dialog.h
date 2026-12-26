// The host stand-in for the PS4 SDK's `<common_dialog.h>`: only what the units
// use (sCommonDialog, MtNetMediator), spelled as SDK 2.500's
// `common_dialog/types.h` and `common_api.h` do (C linkage). The call has no
// definition, so a program's link traps it by name.
#pragma once

#include <cstdint>

typedef enum SceCommonDialogStatus {
    SCE_COMMON_DIALOG_STATUS_NONE = 0,
    SCE_COMMON_DIALOG_STATUS_INITIALIZED = 1,
    SCE_COMMON_DIALOG_STATUS_RUNNING = 2,
    SCE_COMMON_DIALOG_STATUS_FINISHED = 3
} SceCommonDialogStatus;

extern "C" {
int32_t sceCommonDialogInitialize();
}
