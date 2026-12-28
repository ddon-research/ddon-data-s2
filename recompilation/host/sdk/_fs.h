// The host stand-in for the PS4 SDK's `<_fs.h>`: only what the units call
// (MtFile's seek, write and truncate), spelled as the SDK does (C linkage).
// The definitions are the host's, on the host's file descriptors. Its read,
// open, stat, unlink and close have none, so a program's link traps each by
// name. `sceKernelCheckReachability` (sFile), `sceKernelRename`,
// `sceKernelMkdir` and `sceKernelRmdir` (MtFile) have none either. The flags are SDK 2.500's
// numbers, not the host's, and `SceKernelMode` is the PS4's 16-bit `mode_t`.
// `SCE_KERNEL_S_IRWXU` is the value that the SDK's expression over
// `<sys/stat.h>`'s bits has. `SCE_OK` is `<sceerror.h>`'s, which the SDK's own
// headers bring with this one.
#pragma once

#include <sys/stat.h>
#include <sys/types.h>

#include <cstddef>
#include <cstdint>

#define SCE_OK 0
#define SCE_KERNEL_S_IRWXU 0777

#define SCE_KERNEL_O_RDONLY 0x0000
#define SCE_KERNEL_O_WRONLY 0x0001
#define SCE_KERNEL_O_RDWR 0x0002
#define SCE_KERNEL_O_CREAT 0x0200
#define SCE_KERNEL_O_TRUNC 0x0400

extern "C" {
typedef struct stat SceKernelStat;
typedef uint16_t SceKernelMode;

int sceKernelOpen(const char* path, int flags, SceKernelMode mode);
int sceKernelUnlink(const char* path);
int sceKernelStat(const char* path, SceKernelStat* sb);
int sceKernelFstat(int fd, SceKernelStat* sb);
off_t sceKernelLseek(int fildes, off_t offset, int whence);
ssize_t sceKernelRead(int d, void* buf, size_t nbytes);
ssize_t sceKernelWrite(int d, const void* buf, size_t nbytes);
int sceKernelClose(int d);
int sceKernelFtruncate(int fd, off_t length);
int sceKernelCheckReachability(const char* path);
int sceKernelRename(const char* from, const char* to);
int sceKernelMkdir(const char* path, SceKernelMode mode);
int sceKernelRmdir(const char* path);
}
