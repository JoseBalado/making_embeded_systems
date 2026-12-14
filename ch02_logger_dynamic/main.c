#include <stdio.h>
#include "logger.h"

int main(void) {
    // 1. Allocate and initialize the logger on the heap
    struct sLogStruct *myLogger = LogInit();
    if (myLogger == NULL) {
        return 1; // Out of memory
    }

    // 2. Pass the pointer into other logger functions
    myLogger->logOn = TRUE;
    Log_SetLevel(myLogger, 0, LOG_LEVEL_DEBUG);

    printf("Dynamic logger initialized at address: %p\n", (void*)myLogger);

    // 3. Free the allocated memory (otherwise AddressSanitizer will report a leak!)
    Log_Destroy(myLogger);

    return 0;
}
