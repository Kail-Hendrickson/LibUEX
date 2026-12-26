#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif


INT64 GetHandleSource(HANDLE h);
BOOL IsFileHandle(HANDLE h);
BOOL IsUserHandle(HANDLE h);
BOOL IsGroupHandle(HANDLE h);
BOOL IsPermissisonHandle(HANDLE h);
// BOOL CloseHandle(IN HANDLE h);
// HANDLE GetHandleInformation(IN HANDLE h);
// HANDLE DuplicateHandle(IN HANDLE h);


#ifdef __cplusplus
}
#endif