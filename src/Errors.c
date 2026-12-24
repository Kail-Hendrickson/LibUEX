#include <LibUEX.h>
#include <Common.h>

thread_local INT64 CommonError = 0;
thread_local CHAR CommonExtendedErrorInformation[256] = {0};

VOID SetLastError(INT64 IN lErrorCode) {
    CommonError = lErrorCode;
}

VOID SetLastExtendedErrorInformation(PKCHAR pData) {
    CopyString(CommonExtendedErrorInformation, pData);
}

INT64 GetLastError(VOID) {
    return CommonError;
}

PCHAR GetLastExtendedErrorInformation(VOID) {
    return CommonExtendedErrorInformation;
}