#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR FirstOccuranceOfSubstring(IN PKCHAR sSrc, IN PKCHAR sSubstring) {
    SIZE_T SubStrLen = StringLength(sSubstring);
    if(SubStrLen == 0) return (PCHAR)sSrc;
    SIZE_T SrcStrLen = StringLength(sSrc);
    if(SubStrLen > SrcStrLen) return NULL;

    for(SIZE_T ix = 0; ix <= SrcStrLen - SubStrLen; ix++) {
        if(CompareMemory(sSrc + ix, sSubstring, SubStrLen) == 0) 
            return (PCHAR)(sSrc + ix);
    }
    return NULL;
}

// [Start, End]
PCHAR BoundedFirstOccuranceOfSubstring(IN PKCHAR Start, IN PKCHAR End, IN PKCHAR sSubstring) {
    if (End < Start) return NULL;

    SIZE_T SubStrLen = StringLength(sSubstring);
    if (SubStrLen == 0) return Start;
    SIZE_T SrcStrLen = (SIZE_T)(End - Start) + 1;
    if (SubStrLen > SrcStrLen) return NULL;

    for (SIZE_T ix = 0; ix <= SrcStrLen - SubStrLen; ix++) {
        if (CompareMemory(Start + ix, sSubstring, SubStrLen) == 0)
            return Start + ix;
    }
    return NULL;
}

#pragma GCC diagnostic pop