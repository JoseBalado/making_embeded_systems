#include "logger.h"

// Allocates memory for gLogData (private to this file)
static struct sLogStruct gLogData;

void Log_Init(void) {
  gLogData.logOn = TRUE;

  for (int i = 0; i < NUM_LOG_SUBSYSTEMS; i++) {
    gLogData.outputLevel[i] = LOG_LEVEL_INFO;
  }
}

void Log_SetLevel(int subsystem, enum eLogLevel level) {
  if (subsystem >= 0 && subsystem < NUM_LOG_SUBSYSTEMS) {
    gLogData.outputLevel[subsystem] = level;
  }
}
