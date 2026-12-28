// The host stand-in for the PS4 SDK's `<libhttp.h>`: the one call that the
// reconstruction's texts spell (cHttpClient_C), as SDK 2.500's header has it (C
// linkage). A unit declares it itself, since the SDK's header gives types that the
// reconstruction takes from DWARF. It has no definition, so a program's link traps
// it by name.
#pragma once

extern "C" int sceHttpCreateTemplate(int libhttpCtxId, const char* userAgent, int httpVer,
                                     int isAutoProxyConf);
