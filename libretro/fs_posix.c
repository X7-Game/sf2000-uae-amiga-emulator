/*
 * POSIX replacements for the firmware fs_* calls used by the per-game
 * config code (only fopen/open/read/write/lseek/mkdir are needed here).
 */
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdint.h>
#include <stddef.h>

#define SF_O_RDONLY 0x0000
#define SF_O_WRONLY 0x0001
#define SF_O_RDWR   0x0002
#define SF_O_CREAT  0x0100
#define SF_O_TRUNC  0x0200

static int sf_flags_to_posix(int sf_flags)
{
    int posix = sf_flags & 0x0003;
    if (sf_flags & SF_O_CREAT) posix |= O_CREAT;
    if (sf_flags & SF_O_TRUNC) posix |= O_TRUNC;
    return posix;
}

int fs_open(const char *path, int flags, int perms)
{
    return open(path, sf_flags_to_posix(flags), (mode_t)perms);
}

int fs_close(int fd)
{
    return close(fd);
}

ssize_t fs_read(int fd, void *buf, size_t count)
{
    return read(fd, buf, count);
}

ssize_t fs_write(int fd, const void *buf, size_t count)
{
    return write(fd, buf, count);
}

int64_t fs_lseek(int fd, int64_t offset, int whence)
{
    return (int64_t)lseek(fd, (off_t)offset, whence);
}

int fs_mkdir(const char *path, int mode)
{
    return mkdir(path, (mode_t)mode);
}

int fs_sync(const char *path)
{
    (void)path;
    sync();
    return 0;
}
