#pragma once

#include <cstdint>
#include <cstddef>

enum SceNpWebApiHttpMethod
{
    SCE_NP_WEBAPI_HTTP_METHOD_GET = 0,
    SCE_NP_WEBAPI_HTTP_METHOD_POST = 1,
    SCE_NP_WEBAPI_HTTP_METHOD_PUT = 2,
    SCE_NP_WEBAPI_HTTP_METHOD_DELETE = 3,
};

// Declarations
struct SceNpWebApiContentParameter;
struct SceNpWebApiPushEventDataType;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using __uint8_t = unsigned char;
using size_t = _Sizet;
using uint8_t = __uint8_t;

struct SceNpWebApiContentParameter
{
public:
    size_t contentLength;  // offset: 0x0
    const char* pContentType;  // offset: 0x8
    uint8_t reserved[16];  // offset: 0x10
};

struct SceNpWebApiPushEventDataType
{
public:
    char val[65];  // offset: 0x0
};
