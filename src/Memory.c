#include <LibUEX.h>
#include <Common.h>
#include <mimalloc.h>

#ifdef __GNUC__
typedef __attribute__((__may_alias__)) SIZE_T WT;
#define WS (sizeof(WT))
#endif

PVOID AllocateMemory(SIZE_T IN cnszBytes) {
    return mi_malloc(cnszBytes);
}

PVOID ZeroAllocateMemory(SIZE_T IN cnszBytes) {
    return mi_zalloc(cnszBytes);
}

PVOID ReallocateMemory(PVOID IN p, SIZE_T IN cnszBytes) {
    return mi_realloc(p, cnszBytes);
}

VOID ReleaseMemory(PVOID IN p) {
    mi_free(p);
    return;
}

