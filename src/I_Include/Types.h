#pragma once

#include <LibUEX.h>
#include <Common.h>

#define I_FileHandle_Id "File\0\0"
#define I_UserHandle_Id "User\0\0"
#define I_GroupHandle_Id "Group\0"
#define I_PermissisonHandle_Id "Perm\0\0"

#ifdef __cplusplus
extern "C" {
#endif

// All HANDLE internal structs must start with CHAR Id[HANDLE_ID_LENGTH]

typedef struct {
    CHAR Id[HANDLE_ID_LENGTH];
    INT32 Fd;
} I_FileHandle;

typedef struct {
    CHAR Id[HANDLE_ID_LENGTH];
    uid_t Uid;
} I_UserHandle;

typedef struct {
    CHAR Id[HANDLE_ID_LENGTH];
    gid_t Gid;
} I_GroupHandle;

typedef struct {
    CHAR Id[HANDLE_ID_LENGTH];
    mode_t Perm;
} I_PermissisonHandle;

typedef struct {
    BOOL MemorySaver;
    BOOL FollowSymLinks;
    UINT8 ValidSectors; // x1b == Sector 0 valid; 1xb == Sector 2 valid;
    /* DTA Sector 0 */ PCHAR FileName;
    /* DTA Sector 1 */ PCHAR FilePath;
    /*         ...> */ SIZE_T FilePathLength; // Does include the NULL terminator
    /* DTA Sector 2 */ struct stat Stat; // We keep the stat data so we can lazily derive the details
    /* DTA Sector 3 */ HANDLE RootDirectoryHandle;
} I_DTA; // DTA stands for Disk Transfer Area (msdos thing, mix of DTA and FCB ideas here)

always_inline static inline NTIME_T TimeSpecToNTIME_T(struct timespec time) {
    return (NTIME_T){(TIME_T)time.tv_sec, (UINT64)time.tv_nsec};
}

#ifdef __cplusplus
}
#endif