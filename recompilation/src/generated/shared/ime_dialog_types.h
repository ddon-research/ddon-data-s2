#pragma once

#include <cstdint>
#include <cstddef>

typedef enum
{
    SCE_IME_DIALOG_END_STATUS_OK = 0,
    SCE_IME_DIALOG_END_STATUS_USER_CANCELED = 1,
    SCE_IME_DIALOG_END_STATUS_ABORTED = 2,
} SceImeDialogEndStatus;
