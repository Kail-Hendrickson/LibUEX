#pragma once

#include <LibUEX.h>

#ifdef __cplusplus
typedef unsigned long pthread_t;
#else
typedef struct __pthread * pthread_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef int ipc_pid_t;

typedef int daddr_t;

typedef struct {
	int	val[2];
} fsid_t;

typedef long long loff_t;
typedef unsigned long long uoff_t;

typedef int timer_t;
typedef int clockid_t;
typedef PCHAR caddr_t;

typedef long ptrdiff_t;
typedef long ssize_t;
typedef long intptr_t;
typedef long regoff_t;
typedef long time_t;
typedef INT64 suseconds_t;

typedef unsigned mode_t;
typedef unsigned int nlink_t;
typedef INT64 off_t;
typedef UINT64 ino_t;
typedef UINT64 dev_t;
typedef long blksize_t;
typedef INT64 blkcnt_t;
typedef UINT64 fsblkcnt_t;
typedef UINT64 fsfilcnt_t;
typedef unsigned short reclen_t;

typedef unsigned wint_t;
typedef unsigned long wctype_t;

typedef int clockid_t;
typedef long clock_t;
struct timeval {time_t tv_sec; suseconds_t tv_usec;};
struct timespec {time_t tv_sec; long tv_nsec;};

typedef int pid_t;
typedef unsigned id_t;
typedef unsigned uid_t;
typedef unsigned gid_t;
typedef int key_t;
typedef unsigned useconds_t;

typedef int pthread_once_t;
typedef unsigned pthread_key_t;
typedef int pthread_spinlock_t;

typedef unsigned socklen_t;
typedef unsigned short sa_family_t;

struct stat {
    dev_t st_dev;
    ino_t st_ino;
    mode_t st_mode;
    nlink_t st_nlink;
    uid_t st_uid;
    gid_t st_gid;
    dev_t st_rdev;
    off_t st_size;
    blksize_t st_blksize;
    blkcnt_t st_blocks;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
};

struct statfs {
	unsigned long f_type, __pad0, f_bsize, __pad1;
	fsblkcnt_t f_blocks, f_bfree, f_bavail;
	fsfilcnt_t f_files, f_ffree;
	fsid_t f_fsid;
	unsigned long f_namelen, __pad2, f_frsize, __pad3;
	unsigned long f_flags, __pad4;
	unsigned long long f_spare[4];
};

#ifdef __cplusplus
}
#endif