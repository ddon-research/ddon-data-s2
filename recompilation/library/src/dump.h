// The field dump's helpers (field-dump.h). On Windows, the forced include host/windows-lp64.h
// spells `long` as 8 bytes for the reconstruction's own declarations; the helpers spell the
// platform's own types (`long long` among them), so they are read without it.
#pragma once

#if defined(long)
#undef long
#include "field-dump.h"
#define long __int64
#else
#include "field-dump.h"
#endif
