// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "directory.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtString.h"
#include "../../DD_ONLINE/prog/HttpPatchDL/xvia/path.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) bool io::directory::exist(MT_CTSTR src) {
    DDON_STUB("io::directory::exist")
    return {};
}

__attribute__((weak)) bool io::directory::create(MT_CTSTR src) {
    MtFile::createDirectoryEx(via::path::getMtFitDirectory(src).ptr());
    return MtFile::createDirectory(src);
}

__attribute__((weak)) bool io::directory::remove(MT_CTSTR src) {
    DDON_STUB("io::directory::remove")
    return {};
}

