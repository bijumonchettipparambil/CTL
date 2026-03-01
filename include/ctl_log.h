#ifndef CTL_LOG_H_
#define CTL_LOG_H_

/**
  *
  * Enum defining the different logging levels supported by the logging framework.
  *
  */
typedef enum
{
    CTL_LOG_ERROR = 0,
    CTL_LOG_WARN = 1,
    CTL_LOG_INFO = 2,
    CTL_LOG_DEBUG = 3

} ctl_log_level_t;

/**
  *
  * Set the application logging level to the desired value.
  *
  * @param new_level the desired new logging level.
  *
  * Notes:
  * - The framework defaults to INFO, unless the user calls this function to set desired level.
  * - Calling this function with a new logging level, updates the level to new value.
  */
void ctl_set_log_level(const ctl_log_level_t new_level);

/**
  *
  * Standard message logging function of the logging framework to be used for producing logs.
  *
  * @param level logging level of the message.
  * @param file name of the file from which the log is generated.
  * @param function name of the function from which the log is generated.
  * @param line line number of the file from which the log is generated.
  * @param formatter the formatter string to be applied against the variadic arguments.
  * @param ... the variadic list of arguments to be logged.
  *
  */
void ctl_log_message(const ctl_log_level_t level, const char* file, const char* function, const int line, const char* formatter, ...);

/**
  *
  * Macro for logging.
  *
  */
#define CTL_LOG(level,...) \
   ctl_log_message(level, __FILE__, __func__, __LINE__, __VA_ARGS__)

#endif
