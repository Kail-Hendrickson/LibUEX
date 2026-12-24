#include <LibUEX.h>
#include <Common.h>

#ifdef __cplusplus
extern "C" {
#endif

VOID SetDTAMemorySaver(IN BOOL b);
UINT8 GetDTAValidSectors();
VOID SetDTAValidSectors(IN UINT8 ubyValue);

#ifdef __cplusplus
}
#endif