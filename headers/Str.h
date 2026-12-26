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
INT CompareStrings(IN PKCHAR s1, IN PKCHAR s2);
INT BoundedCompareStrings(IN PKCHAR s1, IN PKCHAR s2, IN SIZE_T szLength);
PCHAR FirstOccuranceOfCharacter(IN PKCHAR s, IN CHAR c);
PCHAR BoundedFirstOccuranceOfCharacter(IN PKCHAR s1, IN PKCHAR s2, IN CHAR c);
PCHAR LastOccuranceOfCharacter(IN PKCHAR s, IN CHAR c);
PCHAR BoundedLastOccuranceOfCharacter(IN PKCHAR s1, IN PKCHAR s2, IN CHAR c);
PCHAR FirstOccuranceOfSubstring(IN PKCHAR sSrc, IN PKCHAR sSubstring);
PCHAR BoundedFirstOccuranceOfSubstring(IN PKCHAR sSrc1, IN PKCHAR sSrc2, IN PKCHAR sSubstring);
PCHAR LastOccuranceOfSubstring(IN PKCHAR sSrc, IN PKCHAR sSubstring);
PCHAR BoundedLastOccuranceOfSubstring(IN PKCHAR sSrc1, IN PKCHAR sSrc2, IN PKCHAR sSubstring);


#ifdef __cplusplus
}
#endif