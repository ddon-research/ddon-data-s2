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

bool io::directory::exist(MT_CTSTR src) {
    s32 len = strlen(src);
    MT_STR path = new MT_CHAR[len + 1];
    strcpy(path, src);
    if (path[len - 1] == '/' || path[len - 1] == '\\') {
        path[len - 1] = '\0';
    }
    bool ret = MtFile::isExist(path);
    delete[] path;
    return ret;
}

bool io::directory::create(MT_CTSTR src) {
    MtFile::createDirectoryEx(via::path::getMtFitDirectory(src).ptr());
    return MtFile::createDirectory(src);
}

bool io::directory::remove(MT_CTSTR src) {
    s32 len = strlen(src);
    MT_STR path = new MT_CHAR[len + 1];
    strcpy(path, src);
    if (path[len - 1] == '/' || path[len - 1] == '\\') {
        path[len - 1] = '\0';
    }
    bool ret = MtFile::removeDirectoryEx(via::path::getMtFitDirectory(src));
    delete[] path;
    return ret;
}

