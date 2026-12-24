#include <LibUEX.h>
#include <Common.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"

PCHAR LastOccuranceOfCharacter(IN PKCHAR s, IN CHAR c) {
    PKCHAR Last = NULL;
    UCHAR Target = (UCHAR)c;

    while(*s) {
        if ((UCHAR)*s == Target)
            Last = s;
        s++;
    }

    if(Target == '\0') return (PCHAR)s;

    return (PCHAR)Last;
}

// [Start, End]
PCHAR BoundedLastOccuranceOfCharacter(IN PKCHAR Start, IN PKCHAR End, IN CHAR c) {
    if (End < Start) return NULL;

    UCHAR Target = (UCHAR)c;

    for (PKCHAR p = End; p != Start; p--) 
        if ((UCHAR)*p == Target) return p;

    return ((UCHAR)*Start == Target) ? Start : NULL;
}

#pragma GCC diagnostic pop