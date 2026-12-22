#include "logger.h"
#include <stdlib.h>

#define NUM_LOG_SUBSYSTEMS 4

// Full definition lives strictly inside logger.c
struct sLogStruct {
  tBoolean logOn;
  enum eLogLevel outputLevel[NUM_LOG_SUBSYSTEMS];
};

struct sLogStruct* Log_Create(void) {
  struct sLogStruct* logData = malloc(sizeof(*logData));

  if (logData != NULL) {
    logData->logOn = FALSE;
    for (int i = 0; i < NUM_LOG_SUBSYSTEMS; i++) {
      logData->outputLevel[i] = eNoLogging;
    }
  }
  return logData;
}

void Log_Enable(struct sLogStruct* logData, tBoolean enable) {
  if (logData != NULL) {
    logData->logOn = enable;
  }
}

void Log_SetLevel(struct sLogStruct* logData, int subsystem,
                  enum eLogLevel level) {
  if (logData != NULL && subsystem >= 0 && subsystem < NUM_LOG_SUBSYSTEMS) {
    logData->outputLevel[subsystem] = level;
  }
}

void Log_Destroy(struct sLogStruct* logData) {
  free(logData);
}
