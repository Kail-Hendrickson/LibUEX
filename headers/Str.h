#pragma once

#include "BaseTsd.h"
#include "ComDef.h"

#ifdef __cplusplus
extern "C" {
#endif

// String Manipulation
PCHAR CopyString(IN OUT PCHAR sDest, IN PKCHAR sSrc);
PCHAR BoundedCopyString(IN OUT PCHAR sDest, IN PKCHAR sSrc, IN SIZE_T szLength);
PCHAR CatenateStrings(IN OUT PCHAR sDest, IN PKCHAR sSrc);
PCHAR BoundedCatenateStrings(IN OUT PCHAR sDest, IN PKCHAR sSrc, IN SIZE_T szLength);
// String Examination
SIZE_T StringLength(IN PKCHAR s);

#ifdef __cplusplus
}
#endif