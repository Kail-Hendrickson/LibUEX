#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif

HANDLE GetDTARootHandle();
PCHAR GetDTAFilePath();
PCHAR GetDTAFileName();
BOOL GetDTAMemorySaver()

VOID SetDTAMemorySaver(IN BOOL b);

#ifdef __cplusplus
}
#endif