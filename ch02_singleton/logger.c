#include "logger.h"
#include <stddef.h> // For NULL

// In C, you achieve the exact same Singleton pattern by declaring a static
// struct inside the .c file (so no other file can instantiate or see it
// directly), and exposing a GetInstance() function in the .h file that
// initializes it once and returns &gLogData.

// Inside logger.c: static struct sLogStruct gLogData; (private)
// Inside logger.h: struct sLogStruct* Logger_GetInstance(void); (public)

static struct sLogStruct gLogData;
static tBoolean isInitialized = FALSE;

struct sLogStruct* Logger_GetInstance(void) {
  if (isInitialized == FALSE) {
    int i;
    gLogData.logOn = FALSE;
    for (i = 0; i < NUM_LOG_SUBSYSTEMS; i++) {
      gLogData.outputLevel[i] = eNoLogging;
    }
    isInitialized = TRUE;
  }
  return &gLogData;
}

void Log_SetLevel(struct sLogStruct* logData, int subsystem,
                  enum eLogLevel level) {
  if (logData != NULL && subsystem >= 0 && subsystem < NUM_LOG_SUBSYSTEMS) {
    logData->outputLevel[subsystem] = level;
  }
}
