#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    FALSE = 0,
    TRUE  = 1
} tBoolean;

enum eLogLevel {
    eNoLogging = 0, // Matches the book's constant name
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

// Updated API: Returns a pointer to the allocated struct, and passes it into functions
struct sLogStruct* LogInit(void);
void Log_SetLevel(struct sLogStruct* logData, int subsystem, enum eLogLevel level);
void Log_Destroy(struct sLogStruct* logData);

#endif // LOGGER_H
