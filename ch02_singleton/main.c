#include "logger.h"
#include <stdio.h>

int main(void) {
  // 1. First call: initializes the singleton and returns its pointer
  struct sLogStruct* myLogger = Logger_GetInstance();
  myLogger->logOn = TRUE;
  Log_SetLevel(myLogger, 0, LOG_LEVEL_DEBUG);

  // 2. Second call: returns the exact same instance with previous settings
  // intact
  struct sLogStruct* sameLogger = Logger_GetInstance();

  printf("Logger address 1: %p\n", (void*)myLogger);
  printf("Logger address 2: %p\n", (void*)sameLogger);
  printf("logOn: %d, Subsystem 0 Level: %d\n", sameLogger->logOn,
         sameLogger->outputLevel[0]);

  return 0;
}
