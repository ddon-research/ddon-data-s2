// The host stand-in for the PS4 SDK's `<np/np_party.h>`: the calls that the
// reconstruction's texts spell (MtNetCore, MtNetMediator), as SDK 2.500's header has
// them (C linkage). A unit declares them itself, from their ELF symbols, with
// the types from DWARF. They have no definition, so a program's link traps
// each by name.
#pragma once

struct SceNpPartyId;

extern "C" {
int sceNpPartyCheckCallback(void);
int sceNpPartyGetId(SceNpPartyId* const id);
}
