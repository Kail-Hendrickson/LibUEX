#include <LibUEX.h>
#include <Common.h>
#include "DiskTransferArea.h"

// True to enable the DTA memory saver by default
thread_local static I_DTA DiskTransferArea = (I_DTA){.MemorySaver = TRUE};
thread_local static I_DTA* DTARedirect = NULL;
thread_local BOOL RedirectDTA = TRUE; 
    /* ^- To be set temporarily by DTA setting operations such as 
    Open to prevent overwriting an external DTA store */


SIZE_T SizeOfDTA(VOID) {
    return sizeof(I_DTA);
}

VOID RedirectDTAOperations(PVOID pDTA) {
    DTARedirect = pDTA;
    return;
}

VOID StopRedirectDTAOperations(VOID) {
    DTARedirect = NULL;
    return;
}


/////////////////////////////////////////////////
// getters                                     //
/////////////////////////////////////////////////


PCHAR GetDTAFilePath() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    PCHAR Path = DTAInstance->FilePath;
	if(Path != NULL) return Path;
    SetLastError(ERROR_INVALID_INTERNAL_STATE);
    return NULL;
}

HANDLE GetDTARootHandle() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    HANDLE h = DTAInstance->RootDirectoryHandle;
	if(h != NULL) return h;
    SetLastError(ERROR_INVALID_INTERNAL_STATE);
    return NULL;
}

PCHAR GetDTAFileName() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 1) == 1) {
        return DTAInstance->FileName;
    }
    if (DTAInstance->FilePath == NULL) {
        SetLastError(ERROR_INVALID_INTERNAL_STATE);
        return NULL;
    }
    SIZE_T PathLength = StringLength(DTAInstance->FilePath);
    if(PathLength == 1) return NULL;

    PCHAR LastSlash;
    if(DTAInstance->FilePath[PathLength - 1] == '/') {
        LastSlash = BoundedLastOccuranceOfCharacter(DTAInstance->FilePath, &DTAInstance->FilePath[PathLength - 2], '/');
    } else {
        LastSlash = LastOccuranceOfCharacter(DTAInstance->FilePath, '/');
    }

    if (LastSlash == NULL) {
        SetDTAValidSectors(GetDTAValidSectors() | 1);
        return DTAInstance->FilePath;
    }
    SetDTAValidSectors(GetDTAValidSectors() | 1);
    return LastSlash + 1;
}

DWORD GetDTAFileType() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
    return (DWORD)((DTAInstance->Stat.st_mode & S_IFMT) >> 12);
}

QWORD GetDTAInodeNumber() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (QWORD)DTAInstance->Stat.st_ino;
}

HANDLE GetDTAPermissions() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	I_PermissisonHandle* h = (I_PermissisonHandle*)AllocateMemory(sizeof(I_PermissisonHandle));
    if (h == NULL) {
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return (HANDLE)NULL;
    }
    CopyMemory(h->Id, I_PermissisonHandle_Id, HANDLE_ID_LENGTH);
    h->Perm = DTAInstance->Stat.st_mode & (S_ISUID | S_ISGID | S_ISVTX | S_IRWXU | S_IRWXG | S_IRWXO);
    return (HANDLE)h;
}

HANDLE GetDTAUserHandle() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	I_UserHandle* h = (I_UserHandle*)AllocateMemory(sizeof(I_UserHandle));
    if (h == NULL) {
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return (HANDLE)NULL;
    }
    CopyMemory(h->Id, I_UserHandle_Id, HANDLE_ID_LENGTH);
    h->Uid = DTAInstance->Stat.st_uid;
    return (HANDLE)h;
}

HANDLE GetDTAGroupHandle() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	I_GroupHandle* h = (I_GroupHandle*)AllocateMemory(sizeof(I_GroupHandle));
    if (h == NULL) {
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return (HANDLE)NULL;
    }
    CopyMemory(h->Id, I_GroupHandle_Id, HANDLE_ID_LENGTH);
    h->Gid = DTAInstance->Stat.st_gid;
    return (HANDLE)h;
}

}

SIZE_T GetDTAFileSize() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (SIZE_T)DTAInstance->Stat.st_size;
}

SIZE_T GetDTAHardLinkCount() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (SIZE_T)DTAInstance->Stat.st_nlink;
}

NTIME_T GetDTAAccessTime() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DTAInstance->Stat.st_atim);
}

NTIME_T GetDTAModificationTime() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DTAInstance->Stat.st_mtim);
}

NTIME_T GetDTAStatusChangeTime() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if((DTAInstance->ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DTAInstance->RootDirectoryHandle),
            (INT64)DTAInstance->FilePath,
            (INT64)&DTAInstance->Stat,
            (INT64)(
                ((DTAInstance->FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DTAInstance->Stat.st_ctim);
}


UINT8 GetDTAValidSectors() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    return DTAInstance->ValidSectors;
}

BOOL GetDTAMemorySaver() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    return DTAInstance->MemorySaver;
}

BOOL GetDTAFollowSymlinks() {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    return DTAInstance->FollowSymLinks;
}


/////////////////////////////////////////////////
// Setters                                     //
/////////////////////////////////////////////////


VOID SetDTAMemorySaver(IN BOOL b) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    DTAInstance->MemorySaver = b;
    return;
}

VOID SetDTAFollowSymlinks(IN BOOL b) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    DTAInstance->FollowSymLinks = b;
    return;
}

VOID SetDTAValidSectors(IN UINT8 ubyValue) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    DTAInstance->ValidSectors = ubyValue;
    return;
}

VOID SetDTARootHandle(IN HANDLE h) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    DTAInstance->RootDirectoryHandle = h;
    SetDTAValidSectors(0);
    return;
}

BOOL SetDTAFilePath(IN PCHAR sPath) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    if(sPath == NULL) {
        SetLastError(ERROR_INVALID_ARGUMENT);
        return FALSE;
    }

    SIZE_T PathLength = StringLength(sPath) + 1;
    PCHAR OldPointer = NULL;

    // Unitialised check
    if(DTAInstance->FilePath == NULL || DTAInstance->FilePathLength == 0) {
        DTAInstance->FilePath = (PCHAR)AllocateMemory((PathLength > PATH_MAX)?PathLength:PATH_MAX);
        DTAInstance->FilePathLength = (PathLength > PATH_MAX)?PathLength:PATH_MAX;
    // Buffer too small check
    } else if (PathLength > DTAInstance->FilePathLength) {
        OldPointer = DTAInstance->FilePath;
        DTAInstance->FilePath = (PCHAR)ReallocateMemory(DTAInstance->FilePath, PathLength);
        DTAInstance->FilePathLength = PathLength;
    // (DTA Memory Saver Logic) Path len under PATH_MAX and buffer len is over PATH_MAX check
    } else if (PathLength <= PATH_MAX && DTAInstance->FilePathLength > PATH_MAX
    && DTAInstance->MemorySaver) {
        OldPointer = DTAInstance->FilePath;
        // Shrink to save memory
        DTAInstance->FilePath = (PCHAR)ReallocateMemory(DTAInstance->FilePath, PATH_MAX);
        DTAInstance->FilePathLength = PATH_MAX;
    }

    if(DTAInstance->FilePath == NULL) {
        if(OldPointer != NULL) ReleaseMemory(OldPointer);
        DTAInstance->FilePathLength = 0;
        SetDTAValidSectors(0);
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return FALSE;
    }

    SetDTAValidSectors(0);
    CopyMemory(DTAInstance->FilePath, sPath, PathLength);
    return TRUE;
}

VOID SetDTAStat(IN struct stat Stat) {
    I_DTA* DTAInstance = (DTARedirect == NULL && RedirectDTA == TRUE)?&DiskTransferArea:DTARedirect;
    DTAInstance->Stat = Stat;
    return;
}
