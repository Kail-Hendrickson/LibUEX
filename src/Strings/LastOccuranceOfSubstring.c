#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR LastOccuranceOfSubstring(IN PKCHAR sSrc, IN PKCHAR sSubstring) {
    SIZE_T SubStrLen = StringLength(sSubstring);
    if(SubStrLen == 0) return (PCHAR)(sSrc + StringLength(sSrc));
    SIZE_T SrcStrLen = StringLength(sSrc);
    if(SubStrLen > SrcStrLen) return NULL;

    for(SIZE_T ix = SrcStrLen - SubStrLen + 1; ix-- > 0; ) {
        if(CompareMemory(sSrc + ix, sSubstring, SubStrLen) == 0)
            return (PCHAR)(sSrc + ix);
    }
    return NULL;
}

// [Start, End]
PCHAR BoundedLastOccuranceOfSubstring(IN PKCHAR Start, IN PKCHAR End, IN PKCHAR sSubstring) {
    if (End < Start) return NULL;

    SIZE_T SubStrLen = StringLength(sSubstring);
    if (SubStrLen == 0) return End;
    SIZE_T SrcStrLen = (SIZE_T)(End - End) + 1;
    if (SubStrLen > SrcStrLen) return NULL;

    for (SIZE_T ix = SrcStrLen - SubStrLen + 1; ix-- > 0; ) {
        if (CompareMemory(Start + ix, sSubstring, SubStrLen) == 0)
            return Start + ix;
    }
    return NULL;
}

#pragma GCC diagnostic pop