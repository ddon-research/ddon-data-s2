// The host stand-in for the PS4 SDK's `<user_service.h>`: the calls that the
// reconstruction's texts spell (sUserManager, sSound), as SDK 2.500's
// `user_service/user_service_api.h` has it (C linkage). A unit declares it
// itself, since the SDK's header gives types that the reconstruction takes from DWARF.
// They have no definition, so a program's link traps each by name.
#pragma once

#include <cstdint>

struct SceUserServiceEvent;
struct SceUserServiceLoginUserIdList;

extern "C" {
int32_t sceUserServiceGetLoginUserIdList(SceUserServiceLoginUserIdList* userIdList);
int32_t sceUserServiceGetEvent(SceUserServiceEvent* event);
}
