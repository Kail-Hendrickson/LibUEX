#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR CatenateStrings(PCHAR sDest, PKCHAR sSrc) {
    SIZE_T sDestLen = StringLength(sDest);
    SIZE_T sSrcLen = StringLength(sSrc);

    CopyMemory(sDest + sDestLen, sSrc, sSrcLen + 1);

    return sDest;
}

PCHAR BoundedCatenateStrings(PCHAR sDest, PKCHAR sSrc, SIZE_T szLength) {
    SIZE_T sDestLen = StringLength(sDest);
    SIZE_T sSrcLen = StringLength(sSrc);

    sSrcLen = (sSrcLen > szLength) ? szLength : sSrcLen;

    CopyMemory(sDest + sDestLen, sSrc, sSrcLen);
    sDest[sDestLen + sSrcLen] = '\0';

    return sDest;
}

#pragma GCC diagnostic pop