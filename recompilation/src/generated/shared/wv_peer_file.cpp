// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <stdio.h>
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" void file_peer_finalize();
using slim_int = int;
extern "C" slim_int file_peer_initialize();
using slim_int = int;
extern "C" void slimFileClosePeer(slim_int in_desc);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int slimFileDeletePeer(slim_char* in_fname);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int slimFileOpenPeer(slim_char* in_fname, slim_int in_flag);
using slim_int = int;
extern "C" slim_int slimFileReadPeer(slim_int in_desc, void* out_buf, slim_int in_len);
using slim_int = int;
extern "C" slim_int slimFileSeekPeer(slim_int in_desc, slim_int in_offset, slim_int in_origin);
using slim_int = int;
extern "C" slim_int slimFileWritePeer(slim_int in_desc, void* in_buf, slim_int in_len);

using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_char* alloc_file_name(slim_char* in_fname, slim_int w) __asm__("alloc_file_name");
static __attribute__((used)) slim_char* alloc_file_name(slim_char* in_fname, slim_int w) {
    DDON_STUB("alloc_file_name")
    return nullptr;
}

slim_int file_peer_initialize() {
    return 0;
}

void file_peer_finalize() {
}

__attribute__((weak)) slim_int slimFileOpenPeer(slim_char* in_fname, slim_int in_flag) {
    DDON_STUB("slimFileOpenPeer")
    return {};
}

void slimFileClosePeer(slim_int in_desc) {
    sceKernelClose(in_desc);
}

slim_int slimFileReadPeer(slim_int in_desc, void* out_buf, slim_int in_len) {
    return static_cast<slim_int>(static_cast<unsigned int>(sceKernelRead(in_desc, out_buf, in_len)));
}

slim_int slimFileWritePeer(slim_int in_desc, void* in_buf, slim_int in_len) {
    ssize_t t0 = sceKernelWrite(in_desc, in_buf, in_len);
    if (t0 <= -1l) {
        return -1;
    } else {
        return static_cast<slim_int>(static_cast<unsigned int>(t0));
    }
}

slim_int slimFileDeletePeer(slim_char* in_fname) {
    return -1;
}

slim_int slimFileSeekPeer(slim_int in_desc, slim_int in_offset, slim_int in_origin) {
    if (in_origin != 2) {
        if (in_origin != 1) {
            if (in_origin == 0) {
                off_t t0 = sceKernelLseek(in_desc, in_offset, 0);
                if (t0 <= -1l) {
                    return -1;
                } else {
                    return static_cast<slim_int>(static_cast<unsigned int>(t0));
                }
            } else {
                return -1;
            }
        } else {
            off_t t0 = sceKernelLseek(in_desc, in_offset, 1);
            if (t0 <= -1l) {
                return -1;
            } else {
                return static_cast<slim_int>(static_cast<unsigned int>(t0));
            }
        }
    } else {
        off_t t0 = sceKernelLseek(in_desc, in_offset, 2);
        if (t0 <= -1l) {
            return -1;
        } else {
            return static_cast<slim_int>(static_cast<unsigned int>(t0));
        }
    }
}

