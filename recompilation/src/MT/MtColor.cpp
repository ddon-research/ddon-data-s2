// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtColor.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtColor MtColor::Red(255, 0, 0, 255);

MtColor MtColor::Green(0, 255, 0, 255);

MtColor MtColor::Yellow(255, 255, 0, 255);

MtColor MtColor::Pink(255, 0, 255, 255);

MtColor MtColor::White(255, 255, 255, 255);

MtColor MtColor::Black(0, 0, 0, 255);

MtColor MtColor::Gray(128, 128, 128, 255);

MtColor MtColor::Orange(255, 165, 0, 255);

MtColorHLS MtColorHLS::fromRGB(const MtColorF& c) {
    MtColorHLS hls;
    f32 x, v;
    if (c.g >= c.r) {
        v = c.g <= c.b ? c.b : c.g;
    } else {
        v = c.r <= c.b ? c.b : c.r;
    }
    if (c.r >= c.g) {
        x = c.b <= c.g ? c.b : c.g;
    } else {
        x = c.b <= c.r ? c.b : c.r;
    }
    hls.l = (v + x) * 0.5f;
    if (x == v) {
        hls.h = 0.0f;
        hls.s = 0.0f;
    } else {
        if (hls.l < 0.5f) {
            hls.s = (v - x) / (v + x);
        } else {
            hls.s = (v - x) / (2.0f - v - x);
        }
        if (c.r == v) {
            hls.h = (c.g - c.b) / (v - x);
        } else if (c.g == v) {
            hls.h = 2.0f + (c.b - c.r) / (v - x);
        } else {
            hls.h = 4.0f + (c.r - c.g) / (v - x);
        }
        if (hls.h < 0.0f) {
            hls.h += 6.0f;
        }
        if (hls.h >= 6.0f) {
            hls.h -= 6.0f;
        }
    }
    hls.a = c.a;
    return hls;
}

MtColorF MtColorHLS::toRGB() const {
    MtColorF c;
    f32 maxv = l <= 0.5f ? l * (1.0f + s) : l + s - l * s;
    f32 minv = 2.0f * l - maxv;
    if (s == 0.0f) {
        c.r = c.g = c.b = l;
    } else {
        f32 hh = h + 2.0f;
        if (hh >= 6.0f) {
            hh -= 6.0f;
        }
        if (hh < 0.0f) {
            hh += 6.0f;
        }
        if (hh < 1.0f) {
            c.r = minv + (maxv - minv) * hh;
        } else if (hh < 3.0f) {
            c.r = maxv;
        } else if (hh < 4.0f) {
            c.r = minv + (maxv - minv) * (4.0f - hh);
        } else {
            c.r = minv;
        }
        hh = h;
        if (hh < 1.0f) {
            c.g = minv + (maxv - minv) * hh;
        } else if (hh < 3.0f) {
            c.g = maxv;
        } else if (hh < 4.0f) {
            c.g = minv + (maxv - minv) * (4.0f - hh);
        } else {
            c.g = minv;
        }
        hh = h - 2.0f;
        if (hh >= 6.0f) {
            hh -= 6.0f;
        }
        if (hh < 0.0f) {
            hh += 6.0f;
        }
        if (hh < 1.0f) {
            c.b = minv + (maxv - minv) * hh;
        } else if (hh < 3.0f) {
            c.b = maxv;
        } else if (hh < 4.0f) {
            c.b = minv + (maxv - minv) * (4.0f - hh);
        } else {
            c.b = minv;
        }
    }
    c.a = a;
    return c;
}

