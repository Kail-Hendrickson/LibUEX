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


UINT8 GetDTAValidSectors() {
    return DiskTransferArea.ValidSectors;
}

BOOL GetDTAMemorySaver() {
    return DiskTransferArea.MemorySaver;
}


/////////////////////////////////////////////////
// Setters                                     //
/////////////////////////////////////////////////

VOID SetDTAMemorySaver(IN BOOL b) {
    DiskTransferArea.MemorySaver = b;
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
