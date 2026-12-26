// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "MtDebug.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtDebug::setAbortHandler(void(*tout)(MT_CTSTR, void*), void* param) {
    mAbortHandler = (tout == nullptr) ? (&::MtDebug::defaultAbortHandler) : tout;
    mAbortParam = (tout == nullptr) ? static_cast<void*>(nullptr) : param;
}

void MtDebug::abort(MT_CTSTR format, ...) {
    va_list marker;
    MT_CHAR buf[1024];
    va_start(marker, format);
    vsnprintf(buf, sizeof(buf) - 1, format, marker);
    if (mAbortHandler != nullptr) {
        mAbortHandler(buf, mAbortParam);
    }
    exit(1);
}

void MtDebug::defaultTraceHandler(MT_CTSTR buf, void*) {
}

void MtDebug::defaultWarningHandler(MT_CTSTR buf, void*) {
}

void MtDebug::defaultErrorHandler(MT_CTSTR buf, void*) {
}

void MtDebug::defaultAbortHandler(MT_CTSTR buf, void*) {
}

void MtDebug::defaultInfoHandler(MT_CTSTR buf, void*) {
}

