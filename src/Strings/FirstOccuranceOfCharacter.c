#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR FirstOccuranceOfCharacter(IN PKCHAR s, IN CHAR c)  {
    UCHAR Target = (UCHAR)c;

    for (;; s++) {
        if ((UCHAR)*s == Target) return (PCHAR)s;
        if (*s == '\0') return NULL;
    }
}

// [Start, End]
PCHAR BoundedFirstOccuranceOfCharacter(IN PKCHAR Start, IN PKCHAR End, IN CHAR c) {
    if (End < Start) return NULL;
    UCHAR Target = (UCHAR)c;

    for (PKCHAR p = Start; p <= End; p++) 
        if ((UCHAR)*p == Target) return p;

    return NULL;
}

#pragma GCC diagnostic pop