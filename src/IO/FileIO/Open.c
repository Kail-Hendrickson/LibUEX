#include <LibUEX.h>
#include <Common.h>

INT TranslateOpenFlags(INT iFlags) {
    INT out = iFlags;
    // Strip O_CREAT
    out &= ~O_CREAT;
    // Strip O_TMPFILE
    out &= ~O_TMPFILE;
}

HANDLE Open(IN PKCHAR ksPath, IN INT iFlags) {
    INT64 out = __syscall3(__SYSCALL_open, (INT64)ksPath, (INT64)TranslateOpenFlags(iFlags), 0);
    if(out >= 0) {
        I_FileHandle* h = (I_FileHandle*)AllocateMemory(sizeof(I_FileHandle));
        if (h == NULL) {
            __syscall1(__SYSCALL_close, out);
            SetLastError(ERROR_FAILED_MEMORY_ALLOCATION);
            return (HANDLE)NULL;
        }
        CopyMemory(h->Id, I_FileHandle_Id, HANDLE_ID_LENGTH);
        h->Fd = out;
        return (HANDLE)h;
    }
    SetLastError(out);
    return NULL;
}