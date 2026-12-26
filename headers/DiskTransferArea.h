#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif


SIZE_T SizeOfDTA(VOID);
VOID RedirectDTAOperations(PVOID pDTA);
VOID StopRedirectDTAOperations(VOID);

// Getters
HANDLE GetDTARootHandle();
PCHAR GetDTAFilePath();
PCHAR GetDTAFileName();
DWORD GetDTAFileType();
QWORD GetDTAInodeNumber();
HANDLE GetDTAPermissions();
HANDLE GetDTAUserHandle();
HANDLE GetDTAGroupHandle();
SIZE_T GetDTAFileSize();
SIZE_T GetDTAHardLinkCount();
NTIME_T GetDTAAccessTime();
NTIME_T GetDTAModificationTime();
NTIME_T GetDTAStatusChangeTime();
BOOL GetDTAMemorySaver();
BOOL GetDTAFollowSymlinks();

// Setters
VOID SetDTAMemorySaver(IN BOOL b);
VOID SetDTAFollowSymlinks(IN BOOL b);


#ifdef __cplusplus
}
#endif