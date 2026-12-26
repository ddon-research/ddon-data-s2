#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTStandardBrowser_;
struct iTTabbedMenuHandler_;

// Declarations
struct iTBrowserMenu_;

// Type aliases from DWARF
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;

struct iTBrowserMenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TStandardBrowser fStandardBrowser;  // offset: 0x10
    slim_bool fIsShowing;  // offset: 0x18
};
