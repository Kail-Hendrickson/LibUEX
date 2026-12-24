#include <LibUEX.h>
#include <Common.h>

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
