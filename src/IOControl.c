#include <LibUEX.h>
#include <Common.h>

INT32 IOControl(IN HANDLE h, IN UINT64 op, IN PVOID p) {
    if(!IsFileHandle(h)) {
        SetLastError(ERROR_INVALID_ARGUMENT);
        return FALSE;
    }
    INT64 Error = __syscall3(__SYSCALL_ioctl, GetHandleSource(h), (INT64)op, (INT64)p);
    if(Error >= 0) return TRUE;
    SetLastError(Error);
    return FALSE;
}