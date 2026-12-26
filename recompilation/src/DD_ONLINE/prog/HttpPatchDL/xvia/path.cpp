// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "path.h"
#include "../../../../MT/MtFile.h"
#include "../../../../MT/MtFilePath.h"
#include "../../../../MT/MtString.h"
#include "../../../../generated/shared/app_content.h"
#include "../../../../generated/shared/directory.h"
#include "../../../../generated/shared/str.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern via::path::DrivePathInfo elf_DrivePaths_24fc7e0[2] __asm__("_ZN3via4pathL10DrivePathsE") __attribute__((visibility("hidden")));

__attribute__((weak)) MtString via::path::getMtFitDirectory(MT_CTSTR path) {
    DDON_STUB("via::path::getMtFitDirectory")
    __builtin_unreachable();
}

__attribute__((weak)) MtString via::path::getDirectoryName(MT_CTSTR path) {
    DDON_STUB("via::path::getDirectoryName")
    __builtin_unreachable();
}

__attribute__((weak)) u64 via::path::getMountPointAvailableSpace(via::path::DriveType mount_type, u32 mount_no) {
    DDON_STUB("via::path::getMountPointAvailableSpace")
    return {};
}

MtString via::path::getDrivePath(via::path::DriveType type, u32 driveNo) {
    const via::path::DrivePathInfo& info = ::elf_DrivePaths_24fc7e0[type];
    MtString ret;
    if (info.no_enable) {
        return ret.format("%s%d\\", info.path8, driveNo);
    }
    return info.len != 0 ? ret.format("%s\\", info.path8) : MtString("");
}

void via::path::setDrivePath(via::path::DriveType type, MT_CTSTR path, bool no_enable) {
    if (static_cast<int>(type) <= 1) {
        if (::via::str::length(path) <= 1023ul) {
            ::elf_DrivePaths_24fc7e0[type].len = static_cast<unsigned int>(::via::str::length(path));
            ::elf_DrivePaths_24fc7e0[type].no_enable = no_enable;
            ::strncpy(&::elf_DrivePaths_24fc7e0[type].path8[0], path, 1024ul);
        }
    }
}

bool via::path::formatMountPoint(const via::path::DriveType mount_type, MT_CTSTR path_str, u32 mount_no) {
    MtString format_path = getDrivePath(mount_type, mount_no);
    format_path.concat(path_str);
    MT_CTSTR t1 = format_path.ptr();
    if (!io::directory::remove(t1)) {
        return false;
    }
    return io::directory::create(t1);
}

