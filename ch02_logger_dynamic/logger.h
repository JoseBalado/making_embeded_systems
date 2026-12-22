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

// Forward declaration (incomplete type):
// Callers can pass pointers to sLogStruct, but cannot see or touch its members!
struct sLogStruct;

struct sLogStruct* Log_Create(void);
void Log_Enable(struct sLogStruct* logData, tBoolean enable);
void Log_SetLevel(struct sLogStruct* logData, int subsystem,
                  enum eLogLevel level);
void Log_Destroy(struct sLogStruct* logData);

#endif // LOGGER_H
