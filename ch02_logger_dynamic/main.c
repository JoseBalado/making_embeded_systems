#include "logger.h"
#include <stdio.h>

int main(void) {
  struct sLogStruct* myLogger = Log_Create();
  if (myLogger == NULL) {
    return 1;
  }

  // myLogger->logOn = TRUE; // <-- COMPILE ERROR! "incomplete type"
  Log_Enable(myLogger, TRUE);
  Log_SetLevel(myLogger, 0, LOG_LEVEL_DEBUG);

  printf("Opaque logger initialized at address: %p\n", (void*)myLogger);

  Log_Destroy(myLogger);
  return 0;
}
