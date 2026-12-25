#include <LibUEX.h>
#include <Common.h>
#include "DiskTransferArea.h"

// True to enable the DTA memory saver by default
thread_local static I_DTA DiskTransferArea = (I_DTA){.MemorySaver = TRUE};


/////////////////////////////////////////////////
// getters                                     //
/////////////////////////////////////////////////


PCHAR GetDTAFilePath() {
    PCHAR Path = DiskTransferArea.FilePath;
	if(Path != NULL) return Path;
    SetLastError(ERROR_INVALID_INTERNAL_STATE);
    return NULL;
}

HANDLE GetDTARootHandle() {
    HANDLE h = DiskTransferArea.RootDirectoryHandle;
	if(h != NULL) return h;
    SetLastError(ERROR_INVALID_INTERNAL_STATE);
    return NULL;
}

PCHAR GetDTAFileName() {
    if((DiskTransferArea.ValidSectors & 1) == 1) {
        return DiskTransferArea.FileName;
    }
    if (DiskTransferArea.FilePath == NULL) {
        SetLastError(ERROR_INVALID_INTERNAL_STATE);
        return NULL;
    }
    SIZE_T PathLength = StringLength(DiskTransferArea.FilePath);
    if(PathLength == 1) return NULL;

    PCHAR LastSlash;
    if(DiskTransferArea.FilePath[PathLength - 1] == '/') {
        LastSlash = BoundedLastOccuranceOfCharacter(DiskTransferArea.FilePath, &DiskTransferArea.FilePath[PathLength - 2], '/');
    } else {
        LastSlash = LastOccuranceOfCharacter(DiskTransferArea.FilePath, '/');
    }

    if (LastSlash == NULL) {
        SetDTAValidSectors(GetDTAValidSectors() | 1);
        return DiskTransferArea.FilePath;
    }
    SetDTAValidSectors(GetDTAValidSectors() | 1);
    return LastSlash + 1;
}

DWORD GetDTAFileType() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
    return (DWORD)((DiskTransferArea.Stat.st_mode & S_IFMT) >> 12);
}

QWORD GetDTAInodeNumber() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (QWORD)DiskTransferArea.Stat.st_ino;
}

HANDLE GetDTAPermissions() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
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
    h->Perm = DiskTransferArea.Stat.st_mode & (S_ISUID | S_ISGID | S_ISVTX | S_IRWXU | S_IRWXG | S_IRWXO);
    return (HANDLE)h;
}

HANDLE GetDTAUserHandle() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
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
    h->Uid = DiskTransferArea.Stat.st_uid;
    return (HANDLE)h;
}

HANDLE GetDTAGroupHandle() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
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
    h->Gid = DiskTransferArea.Stat.st_gid;
    return (HANDLE)h;
}

}

SIZE_T GetDTAFileSize() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (SIZE_T)DiskTransferArea.Stat.st_size;
}

SIZE_T GetDTAHardLinkCount() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return 0;
        }
    }
	return (SIZE_T)DiskTransferArea.Stat.st_nlink;
}

NTIME_T GetDTAAccessTime() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DiskTransferArea.Stat.st_atim);
}

NTIME_T GetDTAModificationTime() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DiskTransferArea.Stat.st_mtim);
}

NTIME_T GetDTAStatusChangeTime() {
    if((DiskTransferArea.ValidSectors & 0b10) != 0b10) {
        INT64 Error = __syscall4(__SYSCALL_newfstatat,
            (INT64)GetHandleSource(DiskTransferArea.RootDirectoryHandle),
            (INT64)DiskTransferArea.FilePath,
            (INT64)&DiskTransferArea.Stat,
            (INT64)(
                ((DiskTransferArea.FollowSymLinks)?0:AT_SYMLINK_NOFOLLOW)
                | AT_EMPTY_PATH
                | AT_NO_AUTOMOUNT
            )
        );
        if(Error != 0) {
            SetLastError(Error);
            return (NTIME_T){0};
        }
    }
	return TimeSpecToNTIME_T(DiskTransferArea.Stat.st_ctim);
}


UINT8 GetDTAValidSectors() {
    return DiskTransferArea.ValidSectors;
}

BOOL GetDTAMemorySaver() {
    return DiskTransferArea.MemorySaver;
}

BOOL GetDTAFollowSymlinks() {
    return DiskTransferArea.FollowSymLinks;
}


/////////////////////////////////////////////////
// Setters                                     //
/////////////////////////////////////////////////

VOID SetDTAMemorySaver(IN BOOL b) {
    DiskTransferArea.MemorySaver = b;
    return;
}

VOID SetDTAFollowSymlinks(IN BOOL b) {
    DiskTransferArea.FollowSymLinks = b;
    return;
}

VOID SetDTAValidSectors(IN UINT8 ubyValue) {
    DiskTransferArea.ValidSectors = ubyValue;
    return;
}

VOID SetDTARootHandle(IN HANDLE h) {
    DiskTransferArea.RootDirectoryHandle = h;
    SetDTAValidSectors(0);
    return;
}

BOOL SetDTAFilePath(IN PCHAR sPath) {
    if(sPath == NULL) {
        SetLastError(ERROR_INVALID_ARGUMENT);
        return FALSE;
    }

    SIZE_T PathLength = StringLength(sPath) + 1;
    PCHAR OldPointer = NULL;

    // Unitialised check
    if(DiskTransferArea.FilePath == NULL || DiskTransferArea.FilePathLength == 0) {
        DiskTransferArea.FilePath = (PCHAR)AllocateMemory((PathLength > PATH_MAX)?PathLength:PATH_MAX);
        DiskTransferArea.FilePathLength = (PathLength > PATH_MAX)?PathLength:PATH_MAX;
    // Buffer too small check
    } else if (PathLength > DiskTransferArea.FilePathLength) {
        OldPointer = DiskTransferArea.FilePath;
        DiskTransferArea.FilePath = (PCHAR)ReallocateMemory(DiskTransferArea.FilePath, PathLength);
        DiskTransferArea.FilePathLength = PathLength;
    // (DTA Memory Saver Logic) Path len under PATH_MAX and buffer len is over PATH_MAX check
    } else if (PathLength <= PATH_MAX && DiskTransferArea.FilePathLength > PATH_MAX
    && DiskTransferArea.MemorySaver) {
        OldPointer = DiskTransferArea.FilePath;
        // Shrink to save memory
        DiskTransferArea.FilePath = (PCHAR)ReallocateMemory(DiskTransferArea.FilePath, PATH_MAX);
        DiskTransferArea.FilePathLength = PATH_MAX;
    }

    if(DiskTransferArea.FilePath == NULL) {
        if(OldPointer != NULL) ReleaseMemory(OldPointer);
        DiskTransferArea.FilePathLength = 0;
        SetDTAValidSectors(0);
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return FALSE;
    }

    SetDTAValidSectors(0);
    CopyMemory(DiskTransferArea.FilePath, sPath, PathLength);
    return TRUE;
}

VOID SetDTAStat(IN struct stat Stat) {
    DiskTransferArea.Stat = Stat;
    return;
}
