// The host stand-in for the PS4 SDK's `<sceerror.h>`: the one name it has, as
// SDK 2.500 numbers it. `_fs.h` defines it too, with the same text.
#pragma once

#if !defined(SCE_OK)
#define SCE_OK 0
#endif
