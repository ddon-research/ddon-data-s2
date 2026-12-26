#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceWebBrowserDialogCallbackInitParam;
struct SceWebBrowserDialogCallbackResultParam;
struct SceWebBrowserDialogImeParam;
struct SceWebBrowserDialogPredeterminedContentParam;
struct SceWebBrowserDialogResult;
struct SceWebBrowserDialogWebViewParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceWebBrowserCallbackParamType = int32_t;
using _Sizet = long unsigned int;
using __uint32_t = unsigned int;
using size_t = _Sizet;
using uint32_t = __uint32_t;

struct SceWebBrowserDialogCallbackInitParam
{
public:
    size_t size;  // offset: 0x0
    SceWebBrowserCallbackParamType type;  // offset: 0x8
    const char* data;  // offset: 0x10
    char reserved[32];  // offset: 0x18
};

struct SceWebBrowserDialogCallbackResultParam
{
public:
    size_t size;  // offset: 0x0
    SceWebBrowserCallbackParamType type;  // offset: 0x8
    char data[2048];  // offset: 0xc
    char reserved[32];  // offset: 0x80c
};

struct SceWebBrowserDialogImeParam
{
public:
    size_t size;  // offset: 0x0
    uint32_t option;  // offset: 0x8
    char reserved[256];  // offset: 0xc
};

struct SceWebBrowserDialogPredeterminedContentParam
{
public:
    size_t size;  // offset: 0x0
    const char* domain[20];  // offset: 0x8
    char reserved[256];  // offset: 0xa8
};

struct SceWebBrowserDialogResult
{
public:
    int32_t result;  // offset: 0x0
    SceWebBrowserDialogCallbackResultParam* callbackResultParam;  // offset: 0x8
    char reserved[240];  // offset: 0x10
};

struct SceWebBrowserDialogWebViewParam
{
public:
    size_t size;  // offset: 0x0
    uint32_t option;  // offset: 0x8
    char reserved[256];  // offset: 0xc
};
