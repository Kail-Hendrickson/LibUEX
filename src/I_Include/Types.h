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

#ifdef __cplusplus
}
#endif