#include <LibUEX.h>
#include <Common.h>

#ifdef __cplusplus
extern "C" {
#endif

VOID SetDTAMemorySaver(IN BOOL b);
UINT8 GetDTAValidSectors();
VOID SetDTARootHandle(IN HANDLE h);
VOID SetDTAValidSectors(IN UINT8 ubyValue);
BOOL SetDTAFilePath(IN PCHAR sPath);
VOID SetDTAStat(IN struct stat Stat);

#ifdef __cplusplus
}
#endif