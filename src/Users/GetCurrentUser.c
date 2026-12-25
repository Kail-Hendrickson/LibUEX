#include <LibUEX.h>
#include <Common.h>

HANDLE GetCurrentUser(VOID) {
    I_UserHandle* h = (I_UserHandle*)AllocateMemory(sizeof(I_UserHandle));
    if (h == NULL) {
        SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
        return (HANDLE)NULL;
    }
    CopyMemory(h->Id, I_UserHandle_Id, HANDLE_ID_LENGTH);
    h->Uid = __syscall0(__SYSCALL_getuid);
    return (HANDLE)h;
}