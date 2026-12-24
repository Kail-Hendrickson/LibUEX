#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL IsFileHandle(HANDLE h);
BOOL IsUserHandle(HANDLE h);
BOOL IsGroupHandle(HANDLE h);
BOOL IsPermissisonHandle(HANDLE h);

#ifdef __cplusplus
}
#endif