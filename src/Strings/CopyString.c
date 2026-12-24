#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR CopyString(PCHAR sDest, PKCHAR sSrc) {
	CopyMemory(sDest, sSrc, StringLength(sSrc) + 1);
}

PCHAR BoundedCopyString(PCHAR sDest, PKCHAR sSrc, SIZE_T szLength) {
    SIZE_T Len = StringLength(sSrc);
    Len = (Len > szLength) ? szLength : Len;

    CopyMemory(sDest, sSrc, Len);
    SetMemory(sDest + Len, '\0', (Len < szLength) ? szLength - Len : 0);

    return sDest;
}

#pragma GCC diagnostic pop