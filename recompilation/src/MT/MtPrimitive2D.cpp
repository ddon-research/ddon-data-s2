// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtPrimitive2D.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(8) unsigned char MtPoint_Zero_bytes[8] __asm__("_ZN7MtPoint4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtPointF_Zero_bytes[8] __asm__("_ZN8MtPointF4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtRange_Zero_bytes[8] __asm__("_ZN7MtRange4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtRangeF_Zero_bytes[8] __asm__("_ZN8MtRangeF4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtRangeU16_Zero_bytes[4] __asm__("_ZN10MtRangeU164ZeroE") = {0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtRect_Zero_bytes[16] __asm__("_ZN6MtRect4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtRectF_Zero_bytes[16] __asm__("_ZN7MtRectF4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(8) unsigned char MtSize_Zero_bytes[8] __asm__("_ZN6MtSize4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char MtSizeF_Zero_bytes[8] __asm__("_ZN7MtSizeF4ZeroE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

u32 MtRect::tessellate(const MtRect& src, MtRect* dest_rects) {
    if (src.r <= l || src.b <= t || src.l >= r || src.t >= b) {
        dest_rects[0] = MtRect(l, t, r, b);
        return 1;
    }
    
    if (src.l > l && src.t > t && src.r < r && src.b < b) {
        dest_rects[0] = MtRect(l, t, src.l, b);
        dest_rects[1] = MtRect(src.r, t, r, b);
        dest_rects[2] = MtRect(src.l, t, src.r, src.t);
        dest_rects[3] = MtRect(src.l, src.b, src.r, b);
        return 4;
    }
    
    if (src.l <= l && src.t <= t && src.r >= r && src.b >= b) {
        return 0;
    }
    
    if (src.t <= t && src.b <= b) {
        if (src.l > l && src.r < r) {
            dest_rects[0] = MtRect(l, src.b, r, b);
            dest_rects[1] = MtRect(l, t, src.l, src.b);
            dest_rects[2] = MtRect(src.r, t, r, src.b);
            return 3;
        }
        if (src.l > l) {
            dest_rects[0] = MtRect(l, src.b, r, b);
            dest_rects[1] = MtRect(l, t, src.l, src.b);
            return 2;
        }
        if (src.r < r) {
            dest_rects[0] = MtRect(l, src.b, r, b);
            dest_rects[1] = MtRect(src.r, t, r, src.b);
            return 2;
        }
        dest_rects[0] = MtRect(l, src.b, r, b);
        return 1;
    }
    
    if (src.b >= b && src.t >= t) {
        if (src.l > l && src.r < r) {
            dest_rects[0] = MtRect(l, t, r, src.t);
            dest_rects[1] = MtRect(l, src.t, src.l, b);
            dest_rects[2] = MtRect(src.r, src.t, r, b);
            return 3;
        }
        if (src.l > l) {
            dest_rects[0] = MtRect(l, t, r, src.t);
            dest_rects[1] = MtRect(l, src.t, src.l, b);
            return 2;
        }
        if (src.r < r) {
            dest_rects[0] = MtRect(l, t, r, src.t);
            dest_rects[1] = MtRect(src.r, src.t, r, b);
            return 2;
        }
        dest_rects[0] = MtRect(l, t, r, src.t);
        return 1;
    }
    
    if (src.l <= l && src.r >= r) {
        dest_rects[0] = MtRect(l, src.b, r, b);
        dest_rects[1] = MtRect(l, t, r, src.t);
        return 2;
    }
    
    if (src.l > l && src.r < r) {
        dest_rects[0] = MtRect(l, t, src.l, b);
        dest_rects[1] = MtRect(src.r, t, r, b);
        return 2;
    }
    
    if (src.l > l) {
        if (src.t > t || src.b < b) {
            dest_rects[0] = MtRect(l, t, src.l, b);
            dest_rects[1] = MtRect(src.l, t, r, src.t);
            dest_rects[2] = MtRect(src.l, src.b, r, b);
            return 3;
        }
        dest_rects[0] = MtRect(l, t, src.l, b);
        return 1;
    }
    
    if (src.r < r) {
        if (src.t > t || src.b < b) {
            dest_rects[0] = MtRect(src.r, t, r, b);
            dest_rects[1] = MtRect(l, t, src.r, src.t);
            dest_rects[2] = MtRect(l, src.b, src.r, b);
            return 3;
        }
        dest_rects[0] = MtRect(src.r, t, r, b);
        return 1;
    }
    
    return 0;
}

