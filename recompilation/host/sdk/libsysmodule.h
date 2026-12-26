// The host stand-in for the PS4 SDK's `<libsysmodule.h>`: only
// what the units call, spelled as SDK 2.500's header does (C linkage, the module id a `uint16_t`).
// `~sApp` unloads its modules and sMovie loads one; the definitions are the host's.
#pragma once

#include <stdint.h>

// The modules the units name, as SDK 2.500's header numbers them.
#define SCE_SYSMODULE_JPEG_DEC 0x008a
#define SCE_SYSMODULE_LIBIME 0x0095
#define SCE_SYSMODULE_IME_DIALOG 0x0096
#define SCE_SYSMODULE_SAVE_DATA_DIALOG 0x00a0
#define SCE_SYSMODULE_MESSAGE_DIALOG 0x00a4
#define SCE_SYSMODULE_MOUSE 0x00a9
#define SCE_SYSMODULE_WEB_BROWSER_DIALOG 0x00ab
#define SCE_SYSMODULE_ERROR_DIALOG 0x00ac

extern "C" {
int sceSysmoduleLoadModule(uint16_t id);
int sceSysmoduleUnloadModule(uint16_t id);
}
