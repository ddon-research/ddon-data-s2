#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TWWWAutoCrawler_;
struct iTFixedString_;
struct iTStandardBrowser_;
struct iTString_;

// Declarations
struct TSaveLinkTargetInfo_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using TURLString = TFixedString;
using TWWWAutoCrawler = TWWWAutoCrawler_;

struct TSaveLinkTargetInfo_
{
public:
    TURLString fUrl;  // offset: 0x0
    TStandardBrowser fStdBrowser;  // offset: 0x8
    TString fFileName;  // offset: 0x10
    TString fStatusString;  // offset: 0x18
    TWWWAutoCrawler* fCrawler;  // offset: 0x20
};
