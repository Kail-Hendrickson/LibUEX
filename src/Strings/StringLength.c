#include <LibUEX.h>
#include <Common.h>

SIZE_T StringLength(IN PKCHAR s) {
    SIZE_T Len = 0;
    while (s[Len] != '\0') Len++;
    return Len;
}