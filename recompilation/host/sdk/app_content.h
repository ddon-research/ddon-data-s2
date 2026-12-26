// The host stand-in for the PS4 SDK's `<app_content.h>`: the calls that the
// reconstruction's texts spell (sFile), as SDK 2.500's header has them (C linkage), with
// `SceAppContentTemporaryDataOption` written out as the `uint32_t` it names. A
// unit declares it itself, since the reconstruction has a header of this name, with the
// types from DWARF. They have no definition, so a program's link traps each by
// name.
#pragma once

#include <cstdint>

struct SceAppContentMountPoint;

extern "C" {
int32_t sceAppContentDownloadDataFormat(const SceAppContentMountPoint* mountPoint);
int32_t sceAppContentTemporaryDataMount2(uint32_t option, SceAppContentMountPoint* mountPoint);
}
