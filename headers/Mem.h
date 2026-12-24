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

#ifdef __cplusplus
}
#endif