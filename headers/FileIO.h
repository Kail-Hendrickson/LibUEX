#pragma once

#include "BaseTsd.h"
#include "ComDef.h"
#include "VaArgs.h"

#ifdef __cplusplus
extern "C" {
#endif


HANDLE Open(IN PKCHAR ksPath, IN INT iFlags);


#ifdef __cplusplus
}
#endif