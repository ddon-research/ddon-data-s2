// The C headers that the PS4 SDK's own library headers include, so that the
// game's sources use what they declare without naming them. No other C++
// library includes them from the same places: every host's forced header
// includes this one, and a header that a new source misses is added here once.
#pragma once

// The C math library the game links, declared in every unit as the PS4's
// headers do. The SDK's Dinkumware `<memory>` includes `<xmemory0>`, then
// `<limits>`, then `<ymath.h>` and `<cmath>` (and through it `<math.h>`), so a
// unit that includes `MtStlAllocator.h` sees `sinf` and `cosf` at global scope
// (`cPawnActInterBase::setResultAngle` calls both). libstdc++'s and libc++'s
// `<memory>` include no math header. `M_LN2` and its like, which
// `sSyncPoint.h` uses, stand in MinGW's `<math.h>` only with this macro.
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#include <math.h>

// The same `<limits>` includes `<cfloat>`, and through it `<float.h>`, so a
// unit with `MtStlAllocator.h` compares with `FLT_EPSILON`
// (`cHumanActBowBase`'s motion blend, `cCameraGameMot`'s) without naming it.
#include <float.h>

// The SDK's `<yvals.h>`, which every header of its C and C++ libraries
// includes, includes `<stdarg.h>`, so a unit with `<stdio.h>` alone calls
// `va_start` (`sNpcManager::setUTF8Msg`); the hosts' `<stdio.h>` declare only
// `va_list`.
#include <stdarg.h>
