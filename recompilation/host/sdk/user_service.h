// The host stand-in for the PS4 SDK's `<user_service.h>`: the calls that the
// reconstruction's texts spell (sUserManager, sSound, MtNetAchievement), as SDK 2.500's
// `user_service/user_service_api.h` has it (C linkage). A unit declares it
// itself, since the SDK's header gives types that the reconstruction takes from DWARF;
// the enum SceUserServiceUserColor is written out as the integer that holds it.
// They have no definition, so a program's link traps each by name.
#pragma once

#include <cstddef>
#include <cstdint>

struct SceUserServiceEvent;
struct SceUserServiceLoginUserIdList;

extern "C" {
int32_t sceUserServiceGetLoginUserIdList(SceUserServiceLoginUserIdList* userIdList);
int32_t sceUserServiceGetEvent(SceUserServiceEvent* event);
int32_t sceUserServiceGetInitialUser(int32_t* userId);
int32_t sceUserServiceGetUserName(const int32_t userId, char* userName, const size_t size);
int32_t sceUserServiceGetUserColor(const int32_t userId, uint32_t* color);
int32_t sceUserServiceTerminate();
}
