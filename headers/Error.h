#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif


INT64 GetLastError(VOID);
VOID SetLastError(INT64 IN lErrorCode);
PCHAR GetLastExtendedErrorInformation(VOID);
VOID SetLastExtendedErrorInformation(PKCHAR pData);


#ifdef __cplusplus
}
#endif