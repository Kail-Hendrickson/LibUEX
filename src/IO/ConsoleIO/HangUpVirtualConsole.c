#include <LibUEX.h>
#include <Common.h>

BOOL HangUpVirtualConsole(VOID) {
    INT64 Error = __syscall0(__SYSCALL_vhangup);
    if(Error == 0) return TRUE;
    SetLastError(Error);
    return FALSE;
}