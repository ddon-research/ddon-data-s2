// The host stand-in for the PS4 SDK's `<content_export.h>`: only what the
// units call (sRender's photo export and its teardown), spelled as the SDK does
// (C linkage). The host defines the teardown alone.
#pragma once

#include <cstddef>
#include <cstdint>

#define SCE_CONTENT_EXPORT_LENGTH_TITLE (256)
#define SCE_CONTENT_EXPORT_LENGTH_COMMENT (256)
#define SCE_CONTENT_EXPORT_LENGTH_CONTENTTYPE (64)

extern "C" {
typedef int32_t (*sceContentExportDataProvideFunction)(void** data, size_t* datasize,
                                                       void* userdata);

typedef struct SceContentExportParam {
    char title[SCE_CONTENT_EXPORT_LENGTH_TITLE + 1];
    char comment[SCE_CONTENT_EXPORT_LENGTH_COMMENT + 1];
    char contenttype[SCE_CONTENT_EXPORT_LENGTH_CONTENTTYPE + 1];
} SceContentExportParam;

int32_t sceContentExportTerm();
int32_t sceContentExportStart();
int32_t sceContentExportFinish(int32_t expId);
int32_t sceContentExportFromData(int32_t expId, const SceContentExportParam* param,
                                 size_t cotentlength, sceContentExportDataProvideFunction func,
                                 void* userdata, char* path, size_t pathbuflen);
}
