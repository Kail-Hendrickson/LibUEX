#include <LibUEX.h>
#include <Common.h>

INT64 GetHandleSource(HANDLE h) {
    if(BoundedCompareStrings((PCHAR)h, I_FileHandle_Id, HANDLE_ID_LENGTH)) {
        return ((I_FileHandle*)h)->Fd;
    }

    if(BoundedCompareStrings((PCHAR)h, I_UserHandle_Id, HANDLE_ID_LENGTH)) {
        return ((I_UserHandle*)h)->Uid;
    }

    if(BoundedCompareStrings((PCHAR)h, I_GroupHandle_Id, HANDLE_ID_LENGTH)) {
        return ((I_GroupHandle*)h)->Gid;
    }

    if(BoundedCompareStrings((PCHAR)h, I_PermissisonHandle_Id, HANDLE_ID_LENGTH)) {
        return ((I_PermissisonHandle*)h)->Perm;
    }

    SetLastError(ERROR_INVALID_ARGUMENT);
    return 0;
}

BOOL IsFileHandle(HANDLE h) {
    return BoundedCompareStrings((PCHAR)h, I_FileHandle_Id, HANDLE_ID_LENGTH);
}

BOOL IsUserHandle(HANDLE h) {
    return BoundedCompareStrings((PCHAR)h, I_UserHandle_Id, HANDLE_ID_LENGTH);
}

BOOL IsGroupHandle(HANDLE h) {
    return BoundedCompareStrings((PCHAR)h, I_GroupHandle_Id, HANDLE_ID_LENGTH);
}

BOOL IsPermissisonHandle(HANDLE h) {
    return BoundedCompareStrings((PCHAR)h, I_PermissisonHandle_Id, HANDLE_ID_LENGTH);
}
