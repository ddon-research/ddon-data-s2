// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <assert.h>
#include <string.h>
#include "base.h"
#include "guibase.h"
#include "../wave/wave.h"
#include "../wave/wvpeer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_byte = unsigned char;
using slim_int = int;
extern "C" void slimPixelMapOptimizePeer(slim_int in_from_type, slim_int in_width, slim_int in_height, slim_byte* inout_pixels, slim_byte* inout_mask, slim_byte* in_palette, slim_int in_to_type);
extern "C" void snj_browser_cursor_set(void* tex);
extern "C" void snj_browser_cursor_set_pos(int x, int y);
extern "C" void snj_browser_cursor_show(int flg);
extern "C" unsigned int snj_browser_keyboard_modifiers();
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveBitBltPeer(TScreenContext in_context, slim_int in_src_x, slim_int in_src_y, void* in_bitmap, void* in_mask, slim_int in_bitmapwidth, slim_int in_bitmapheight, TRect* in_rect);
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveCopyAreaPeer(TScreenContext in_context, TRect* in_rect, slim_int in_dx, slim_int in_dy);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" slim_opaque waveCreateCursorShapePeer(TScreenContext in_context, void* in_bitmap, void* in_mask, slim_int in_width, slim_int in_height, slim_int in_hotspot_x, slim_int in_hotspot_y);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveDisposeCursorShapePeer(TScreenContext in_context, slim_opaque in_cursor);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveDrawLinePeer(TScreenContext in_context, slim_int in_x1, slim_int in_y1, slim_int in_x2, slim_int in_y2, TRect* in_clip, TColor in_color);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" void waveDrawScreenTextPeer(TScreenContext in_context, void* out_bitmap, slim_int in_rowbytes, slim_int in_x, slim_int in_y, slim_char* in_text, slim_int in_len, TColor in_color, slim_int in_font, TRect* in_clip_rect);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" void waveDrawTextPeer(TScreenContext in_context, slim_int in_x, slim_int in_y, slim_char* in_text, slim_int in_len, TColor in_color, slim_int in_font, TRect* in_clip_rect);
extern "C" void waveEventFinalizePeer();
using slim_bool = unsigned int;
extern "C" slim_bool waveEventInitializePeer();
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveFillArcPeer(TScreenContext in_context, TRect* in_r, slim_int in_angle_from, slim_int in_angle_relative, TRect* in_clip, TColor in_color);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveFillPolygonPeer(TScreenContext in_context, slim_int in_count, slim_int* in_points, TRect* in_clip, TColor in_color, slim_int in_xoff, slim_int in_yoff);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveFillRectPeer(TScreenContext in_context, TRect* in_rect, TColor in_color);
using TFontStyle = TFontStyle_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int waveFindFontPeer(TScreenContext in_context, slim_char* in_fontfamily, TFontStyle* in_fontstyle, slim_int in_charset);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveFrameArcPeer(TScreenContext in_context, TRect* in_r, slim_int in_angle_from, slim_int in_angle_relative, TRect* in_clip, TColor in_color);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveFramePolygonPeer(TScreenContext in_context, slim_int in_count, slim_int* in_points, slim_int in_rule, TRect* in_clip, TColor in_color, slim_int in_xoff, slim_int in_yoff);
using slim_word = unsigned int;
using TColor = slim_word;
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveFrameRectPeer(TScreenContext in_context, TRect* in_rect, TRect* in_clip, TColor in_color, slim_int in_thick);
using TFontMetrics = TFontMetrics_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveGetFontInfoPeer(TScreenContext in_context, slim_int in_font, TFontMetrics* out_metrics);
using TGraphicsCaps = TGraphicsCaps_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveGetGraphicsCapsPeer(TScreenContext in_context, TGraphicsCaps* out_caps);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" slim_int waveGetModifiersPeer(TScreenContext in_context);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveGetMousePosPeer(TScreenContext in_context, slim_int* out_x, slim_int* out_y);
using TEvent = TEvent_;
using slim_int = int;
extern "C" slim_int waveGetNextEventPeer(TEvent* out_event, slim_int in_sleep_msec);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveGetPixelMapTypePeer(TScreenContext in_context, slim_int* out_type, slim_int* out_type_alpha);
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveGetPixelsPeer(TScreenContext in_context, slim_int in_src_x, slim_int in_src_y, void* out_bitmap, slim_int in_rowbytes, TRect* in_rect);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int waveGetTextWidthPeer(TScreenContext in_context, slim_char* in_text, slim_int in_len, slim_int in_font);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveGraphicsFinalizePeer(TScreenContext in_context);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_bool = unsigned int;
extern "C" slim_bool waveGraphicsInitializePeer(TScreenContext in_context);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveLockScreenPeer(TScreenContext in_context, slim_int in_hint);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_bool = unsigned int;
extern "C" void* waveLockUnlockPixelMapPeer(TScreenContext in_screen, void* in_screen_buffer, void* * out_mask, void* * out_palette, slim_bool in_lock);
using slim_word = unsigned int;
using TColor = slim_word;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" TColor waveReduceColorPeer(TScreenContext in_context, TColor in_color);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveRefreshScreenPeer(TScreenContext in_context);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveSetCursorPosPeer(TScreenContext in_context, slim_int in_x, slim_int in_y);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
extern "C" void waveSetCursorShapePeer(TScreenContext in_context, slim_opaque in_cursor);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_bool = unsigned int;
extern "C" void waveShowCursorPeer(TScreenContext in_context, slim_bool in_show);
using TRect = TRect_;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveStretchBltPeer(TScreenContext in_context, TRect* in_src, void* in_bitmap, void* in_mask, slim_int in_bitmapwidth, slim_int in_bitmapheight, TRect* in_rect);
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using slim_int = int;
extern "C" void waveUnlockScreenPeer(TScreenContext in_context, slim_int in_hint);
using slim_word = unsigned int;
using TColor = slim_word;
extern "C" TColor wvpeer_reduce_color_argb16(TColor in_color);
using slim_word = unsigned int;
using TColor = slim_word;
extern "C" TColor wvpeer_reduce_color_rgab16(TColor in_color);
using slim_word = unsigned int;
using TColor = slim_word;
extern "C" TColor wvpeer_reduce_color_rgb16(TColor in_color);

TColor wvpeer_reduce_color_rgb16(TColor in_color) {
    return (((in_color & 248u) >> 3) | ((in_color & 64512u) >> 5)) | ((in_color & 0xF80000u) >> 8);
}

TColor wvpeer_reduce_color_argb16(TColor in_color) {
    if (in_color == 0xFF000000u) {
        return 32768;
    } else {
        return (((in_color & 248u) >> 3) | ((in_color & 63488u) >> 6)) | ((in_color & 0xF80000u) >> 9);
    }
}

TColor wvpeer_reduce_color_rgab16(TColor in_color) {
    if (in_color == 0xFF000000u) {
        return 0;
    } else {
        return ((((in_color & 248u) >> 3) | ((in_color & 63488u) >> 5)) | ((in_color & 0xF80000u) >> 8)) | 32u;
    }
}

__attribute__((weak)) slim_bool waveGraphicsInitializePeer(TScreenContext in_context) {
    DDON_STUB("waveGraphicsInitializePeer")
    return {};
}

__attribute__((weak)) void waveGraphicsFinalizePeer(TScreenContext in_context) {
    DDON_STUB("waveGraphicsFinalizePeer")
    /* stub */
}

__attribute__((weak)) void waveGetGraphicsCapsPeer(TScreenContext in_context, TGraphicsCaps* out_caps) {
    DDON_STUB("waveGetGraphicsCapsPeer")
    /* stub */
}

__attribute__((weak)) void waveLockScreenPeer(TScreenContext in_context, slim_int in_hint) {
    DDON_STUB("waveLockScreenPeer")
    /* stub */
}

__attribute__((weak)) void waveUnlockScreenPeer(TScreenContext in_context, slim_int in_hint) {
    DDON_STUB("waveUnlockScreenPeer")
    /* stub */
}

__attribute__((weak)) void* waveLockUnlockPixelMapPeer(TScreenContext in_screen, void* in_screen_buffer, void* * out_mask, void* * out_palette, slim_bool in_lock) {
    DDON_STUB("waveLockUnlockPixelMapPeer")
    return nullptr;
}

__attribute__((weak)) void waveRefreshScreenPeer(TScreenContext in_context) {
    DDON_STUB("waveRefreshScreenPeer")
    /* stub */
}

void waveGetPixelsPeer(TScreenContext in_context, slim_int in_src_x, slim_int in_src_y, void* out_bitmap, slim_int in_rowbytes, TRect* in_rect) {
}

__attribute__((weak)) TColor waveReduceColorPeer(TScreenContext in_context, TColor in_color) {
    DDON_STUB("waveReduceColorPeer")
    return {};
}

void waveFillRectPeer(TScreenContext in_context, TRect* in_rect, TColor in_color) {
}

void waveCopyAreaPeer(TScreenContext in_context, TRect* in_rect, slim_int in_dx, slim_int in_dy) {
}

__attribute__((weak)) void waveBitBltPeer(TScreenContext in_context, slim_int in_src_x, slim_int in_src_y, void* in_bitmap, void* in_mask, slim_int in_bitmapwidth, slim_int in_bitmapheight, TRect* in_rect) {
    DDON_STUB("waveBitBltPeer")
    /* stub */
}

void waveStretchBltPeer(TScreenContext in_context, TRect* in_src, void* in_bitmap, void* in_mask, slim_int in_bitmapwidth, slim_int in_bitmapheight, TRect* in_rect) {
}

__attribute__((weak)) slim_int waveFindFontPeer(TScreenContext in_context, slim_char* in_fontfamily, TFontStyle* in_fontstyle, slim_int in_charset) {
    DDON_STUB("waveFindFontPeer")
    return {};
}

void waveGetFontInfoPeer(TScreenContext in_context, slim_int in_font, TFontMetrics* out_metrics) {
    out_metrics->fAscent = in_font & 0xFFFFFF;
    out_metrics->fDescent = 0;
    out_metrics->fHeight = out_metrics->fAscent;
    out_metrics->fMinWidth = 1;
    out_metrics->fMaxWidth = out_metrics->fHeight;
}

__attribute__((weak)) slim_int waveGetTextWidthPeer(TScreenContext in_context, slim_char* in_text, slim_int in_len, slim_int in_font) {
    DDON_STUB("waveGetTextWidthPeer")
    return {};
}

void waveDrawTextPeer(TScreenContext in_context, slim_int in_x, slim_int in_y, slim_char* in_text, slim_int in_len, TColor in_color, slim_int in_font, TRect* in_clip_rect) {
}

__attribute__((weak)) void waveDrawScreenTextPeer(TScreenContext in_context, void* out_bitmap, slim_int in_rowbytes, slim_int in_x, slim_int in_y, slim_char* in_text, slim_int in_len, TColor in_color, slim_int in_font, TRect* in_clip_rect) {
    DDON_STUB("waveDrawScreenTextPeer")
    /* stub */
}

__attribute__((weak)) void waveFrameRectPeer(TScreenContext in_context, TRect* in_rect, TRect* in_clip, TColor in_color, slim_int in_thick) {
    DDON_STUB("waveFrameRectPeer")
    /* stub */
}

__attribute__((weak)) void waveDrawLinePeer(TScreenContext in_context, slim_int in_x1, slim_int in_y1, slim_int in_x2, slim_int in_y2, TRect* in_clip, TColor in_color) {
    DDON_STUB("waveDrawLinePeer")
    /* stub */
}

__attribute__((weak)) void waveFramePolygonPeer(TScreenContext in_context, slim_int in_count, slim_int* in_points, slim_int in_rule, TRect* in_clip, TColor in_color, slim_int in_xoff, slim_int in_yoff) {
    DDON_STUB("waveFramePolygonPeer")
    /* stub */
}

__attribute__((weak)) void waveFillPolygonPeer(TScreenContext in_context, slim_int in_count, slim_int* in_points, TRect* in_clip, TColor in_color, slim_int in_xoff, slim_int in_yoff) {
    DDON_STUB("waveFillPolygonPeer")
    /* stub */
}

__attribute__((weak)) void waveFrameArcPeer(TScreenContext in_context, TRect* in_r, slim_int in_angle_from, slim_int in_angle_relative, TRect* in_clip, TColor in_color) {
    DDON_STUB("waveFrameArcPeer")
    /* stub */
}

__attribute__((weak)) void waveFillArcPeer(TScreenContext in_context, TRect* in_r, slim_int in_angle_from, slim_int in_angle_relative, TRect* in_clip, TColor in_color) {
    DDON_STUB("waveFillArcPeer")
    /* stub */
}

slim_bool waveEventInitializePeer() {
    return 1;
}

void waveEventFinalizePeer() {
}

__attribute__((weak)) slim_int waveGetNextEventPeer(TEvent* out_event, slim_int in_sleep_msec) {
    DDON_STUB("waveGetNextEventPeer")
    return {};
}

__attribute__((weak)) void waveGetMousePosPeer(TScreenContext in_context, slim_int* out_x, slim_int* out_y) {
    DDON_STUB("waveGetMousePosPeer")
    /* stub */
}

slim_int waveGetModifiersPeer(TScreenContext in_context) {
    return static_cast<slim_int>(snj_browser_keyboard_modifiers());
}

__attribute__((weak)) slim_opaque waveCreateCursorShapePeer(TScreenContext in_context, void* in_bitmap, void* in_mask, slim_int in_width, slim_int in_height, slim_int in_hotspot_x, slim_int in_hotspot_y) {
    DDON_STUB("waveCreateCursorShapePeer")
    return {};
}

void waveDisposeCursorShapePeer(TScreenContext in_context, slim_opaque in_cursor) {
}

void waveSetCursorShapePeer(TScreenContext in_context, slim_opaque in_cursor) {
    snj_browser_cursor_set(static_cast<void*>(in_cursor));
}

void waveShowCursorPeer(TScreenContext in_context, slim_bool in_show) {
    snj_browser_cursor_show(static_cast<int>(in_show));
}

void waveSetCursorPosPeer(TScreenContext in_context, slim_int in_x, slim_int in_y) {
    snj_browser_cursor_set_pos(in_x, in_y);
}

__attribute__((weak)) void waveGetPixelMapTypePeer(TScreenContext in_context, slim_int* out_type, slim_int* out_type_alpha) {
    DDON_STUB("waveGetPixelMapTypePeer")
    /* stub */
}

void slimPixelMapOptimizePeer(slim_int in_from_type, slim_int in_width, slim_int in_height, slim_byte* inout_pixels, slim_byte* inout_mask, slim_byte* in_palette, slim_int in_to_type) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(in_to_type) <= 30) {
        if (((0x6000000u >> (static_cast<unsigned int>(in_to_type) & 31)) & 1u) == 0) {
            if (((0x18000000u >> (static_cast<unsigned int>(in_to_type) & 31)) & 1u) == 0) {
                if (((0x60000000u >> (static_cast<unsigned int>(in_to_type) & 31)) & 1u) == 0) {
                }
            }
        }
    }
}

