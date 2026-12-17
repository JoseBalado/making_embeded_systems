#ifndef LOGGER_H
#define LOGGER_H

// 1. Missing type: Custom boolean (or you could use #include <stdbool.h> and
// 'bool')
typedef enum { FALSE = 0, TRUE = 1 } tBool;

// 2. Missing enum: Defines the severity levels for logs
enum eLogLevel {
  LOG_LEVEL_OFF = 0,
  LOG_LEVEL_ERROR,
  LOG_LEVEL_WARN,
  LOG_LEVEL_INFO,
  LOG_LEVEL_DEBUG,
};

// 3. Missing macro: Defines the array size (how many subsystems exist)
#define NUM_LOG_SUBSYSTEMS 4

// 4. The Struct Blueprint (using a struct tag to match your original second
// line)
struct sLogStruct {
  tBool logOn;
  enum eLogLevel outputLevel[NUM_LOG_SUBSYSTEMS];
};

// Function prototypes so other files can interact with the private data
void Log_Init(void);
void Log_SetLevel(int subsystem, enum eLogLevel level);

#endif
