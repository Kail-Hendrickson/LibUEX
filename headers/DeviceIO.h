#pragma once

#include "BaseTsd.h"
#include "ComDef.h"
#include "VaArgs.h"

#ifdef __cplusplus
extern "C" {
#endif


INT IOControl(IN HANDLE h, IN UINT64 op, IN PVOID p);


#ifdef __cplusplus
}
#endif