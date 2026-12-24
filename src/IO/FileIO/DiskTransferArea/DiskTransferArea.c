#include <LibUEX.h>
#include <Common.h>
#include "DiskTransferArea.h"

// True to enable the DTA memory saver by default
thread_local static I_DTA DiskTransferArea = (I_DTA){TRUE, 0, NULL, NULL, 0, {0}};

