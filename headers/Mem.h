#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif


PVOID AllocateMemory(IN SIZE_T cnszBytes);
PVOID ZeroAllocateMemory(IN SIZE_T cnszBytes);
PVOID ReallocateMemory(IN PVOID p, IN SIZE_T cnszBytes);
VOID ReleaseMemory(IN PVOID p);
PVOID ZeroMemory(IN PVOID p, IN SIZE_T szLen);
PVOID CopyMemory(IN PVOID pSrc, IN PVOID pDest, IN SIZE_T szLen);
PVOID MoveMemory(IN PVOID pSrc, IN PVOID pDest, IN SIZE_T szLen);
PVOID SetMemory(OUT PVOID pDest, IN CHAR c, IN SIZE_T szLen);
INT CompareMemory(PKVOID p1, PKVOID p2, SIZE_T szLen);


#ifdef __cplusplus
}
#endif