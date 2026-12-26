// The host stand-in for the PS4 SDK's `<sceavplayer.h>`: only what the units
// call (uMovie), spelled as SDK 2.500's header does, with the one call of its
// `<sceavplayer_ex.h>`, a name the reconstruction has a header of its own for. The
// calls have no definition: the host plays no movie, and a program's link traps
// each by name.
#pragma once

#include <cstdint>

extern "C" {
typedef void* SceAvPlayerHandle;
typedef struct SceAvPlayerFrameInfoEx SceAvPlayerFrameInfoEx;

bool sceAvPlayerIsActive(SceAvPlayerHandle h);
int32_t sceAvPlayerPause(SceAvPlayerHandle h);
int32_t sceAvPlayerResume(SceAvPlayerHandle h);
int32_t sceAvPlayerClose(SceAvPlayerHandle h);
bool sceAvPlayerGetVideoDataEx(SceAvPlayerHandle h, SceAvPlayerFrameInfoEx* videoInfo);
}
