#include <stdlib.h> // Needed for malloc() and free()
#include "logger.h"

struct sLogStruct* LogInit(void) {
    int i;
    struct sLogStruct *logData = malloc(sizeof(*logData));
    
    // Always check if malloc failed (returns NULL if out of RAM!)
    if (logData != NULL) {
        logData->logOn = FALSE;
        for (i = 0; i < NUM_LOG_SUBSYSTEMS; i++) {
            logData->outputLevel[i] = eNoLogging;
        }
    }
    return logData;
}

void Log_SetLevel(struct sLogStruct* logData, int subsystem, enum eLogLevel level) {
    if (logData != NULL && subsystem >= 0 && subsystem < NUM_LOG_SUBSYSTEMS) {
        logData->outputLevel[subsystem] = level;
    }
}

void Log_Destroy(struct sLogStruct* logData) {
    free(logData); // Returns the heap memory back to the system
}
