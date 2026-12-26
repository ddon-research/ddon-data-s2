#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTFixedString_;
struct iTWWWImage_;
struct slim_handle_;

// Declarations
struct TPageThumbnailCacheKey_;
struct TPageThumbnail_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using TWWWImage = iTWWWImage_* *;
using slim_handle = slim_handle_*;
using slim_int = int;

struct TPageThumbnailCacheKey_
{
public:
    TURLString fURL;  // offset: 0x0
};

struct TPageThumbnail_
{
public:
    slim_int fFormat;  // offset: 0x0
    TWWWImage fImage;  // offset: 0x8
    slim_handle fData;  // offset: 0x10
    slim_int fDataSize;  // offset: 0x18
};
