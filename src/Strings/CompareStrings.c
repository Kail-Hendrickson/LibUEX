#include <LibUEX.h>
#include <Common.h>

INT CompareStrings(PKCHAR s1, PKCHAR s2) {
    while(*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (UCHAR)*s1 - (UCHAR)*s2;
}

INT BoundedCompareStrings(PKCHAR s1, PKCHAR s2, SIZE_T szLength) {
    while(szLength > 0) {
        UCHAR c1 = (UCHAR)*s1;
        UCHAR c2 = (UCHAR)*s2;

        if(c1 != c2) return c1 - c2;
        if(c1 == '\0') return 0;

        s1++;
        s2++;
        szLength--;
    }
    return 0;
}