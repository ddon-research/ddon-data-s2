// The host stand-in for the PS4 SDK's `<system_service.h>`: only what the
// units call (sApp's language, aInit's start, sSound's start and end), spelled as SDK 2.500's
// header does (C linkage), with `SceSystemServiceParamId` written out as the `int32_t` it names.
// They have no definition, so a program's link traps each by name.
#pragma once

#include <cstdint>

extern "C" {
int32_t sceSystemServiceParamGetInt(int32_t paramId, int32_t* value);
int32_t sceSystemServiceHideSplashScreen();
int32_t sceSystemServiceDisableMusicPlayer();
int32_t sceSystemServiceReenableMusicPlayer();
}
