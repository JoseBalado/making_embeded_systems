#include "logger.h"
#include <stdio.h>

int main(void) {
  // 1. Initialize the logger (sets logOn = TRUE and defaults all levels)
  Log_Init();

  // 2. Change the log level for subsystem 0 to DEBUG
  Log_SetLevel(0, LOG_LEVEL_DEBUG);

  // Note: Doing 'gLogData.logOn = FALSE;' here would cause a compiler error
  // because gLogData is 'static' (private) to logger.c!

  printf("Done\n");

  return 0;
}
