#include <LibUEX.h>
#include <Common.h>
#include "DiskTransferArea.h"

// True to enable the DTA memory saver by default
thread_local static I_DTA DiskTransferArea = (I_DTA){TRUE, 0, NULL, NULL, 0, {0}};


/////////////////////////////////////////////////
// getters                                     //
/////////////////////////////////////////////////


PCHAR GetDTAFilePath() {
    PCHAR Path = DiskTransferArea.FilePath;
	if(Path != NULL) return Path;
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
        if (LastSlash == NULL) {
            SetLastError(ERROR_INVALID_PATH);
            return NULL;
        }
        goto Exit;
    }
    LastSlash = LastOccuranceOfCharacter(DiskTransferArea.FilePath, '/');
    if (LastSlash == NULL) {
        SetLastError(ERROR_INVALID_PATH);
        return NULL;
    }
    
    Exit:
    SetDTAValidSectors(GetDTAValidSectors() | 1);
    return LastSlash + 1;
}


UINT8 GetDTAValidSectors() {
    return DiskTransferArea.ValidSectors;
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

