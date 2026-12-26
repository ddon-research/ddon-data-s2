// The host stand-in for the PS4 SDK's `<np/np_auth.h>`: the calls that the
// reconstruction's texts spell (MtNetMediator), as SDK 2.500's header has them (C
// linkage). A unit declares them itself, from their ELF symbols, with the types
// from DWARF. They have no definition, so a program's link traps each by
// name.
#pragma once

struct SceNpAuthCreateAsyncRequestParameter;
struct SceNpAuthGetAuthorizationCodeParameter;
struct SceNpAuthorizationCode;

extern "C" {
int sceNpAuthCreateAsyncRequest(const SceNpAuthCreateAsyncRequestParameter* pParam);
int sceNpAuthDeleteRequest(int reqId);
int sceNpAuthPollAsync(int reqId, int* pResult);
int sceNpAuthGetAuthorizationCode(int reqId, const SceNpAuthGetAuthorizationCodeParameter* pParam,
                                  SceNpAuthorizationCode* pAuthCode, int* pIssuerId);
}
