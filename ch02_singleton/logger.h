#ifndef LOGGER_H
#define LOGGER_H

typedef enum { FALSE = 0, TRUE = 1 } tBoolean;

enum eLogLevel {
  eNoLogging = 0,
  LOG_LEVEL_ERROR,
  LOG_LEVEL_WARN,
  LOG_LEVEL_INFO,
  LOG_LEVEL_DEBUG
};

#define NUM_LOG_SUBSYSTEMS 4

struct sLogStruct {
  tBoolean logOn;
  enum eLogLevel outputLevel[NUM_LOG_SUBSYSTEMS];
};

// Singleton accessor: creates/initializes once, returns the same instance on
// every call
struct sLogStruct* Logger_GetInstance(void);

// Your existing logger function
void Log_SetLevel(struct sLogStruct* logData, int subsystem,
                  enum eLogLevel level);

#endif // LOGGER_H
