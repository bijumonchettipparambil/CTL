#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>

#include "ctl_log.h"

/**
 * @brief Global state variable for logging framework, defaulted to level INFO.
 */

static ctl_log_level_t ctl_log_current_level = CTL_LOG_INFO;

/**
 * @brief Text labels for logging levels supported by the logging framework.
 */
static const char* ctl_log_error_txt = "[ERROR]";
static const char* ctl_log_warn_txt = "[WARN]";
static const char* ctl_log_info_txt = "[INFO]";
static const char* ctl_log_debug_txt = "[DEBUG]";
static const char* ctl_log_invalid_txt = "[INVALID]";

/**
  * Static helper function forward declaration.
  */
static const char* ctl_log_level_to_string(const ctl_log_level_t level);
static int ctl_is_message_within_log_level(const ctl_log_level_t message_log_level);

/**
 * @brief Set the application logging level to the desired value.
 * @param new_level the desired new logging level.
 * Notes:
 * - The framework defaults to INFO, unless the user calls this function to set desired level.
 * - Calling this function with a new logging level, updates the level to new value.
 */
void ctl_set_log_level(const ctl_log_level_t new_level)
{
    const char* current_level = ctl_log_level_to_string(ctl_log_current_level);

    fprintf(stdout, "%s Logging level changed from %s to %s.\n", 
            current_level,
            current_level, ctl_log_level_to_string(new_level));
    ctl_log_current_level = new_level;
}

/**
 * @brief Standard message logging function of the logging framework to be used for producing logs.
 * @param level logging level of the message.
 * @param file name of the file from which the log is generated.
 * @param function name of the function from which the log is generated.
 * @param line line number of the file from which the log is generated.
 * @param formatter the format string to be applied against the variadic arguments.
 * @param ... the variadic list of arguments to be logged.
 */
void ctl_log_message(const ctl_log_level_t level, const char* file, const char* function, 
        const int line, const char* formatter, ...)
{
    // If message level is outside current logging level, do nothing
    if (!ctl_is_message_within_log_level(level))
        return;
    
    fprintf(stderr, "%s %s.%s.%d: ", ctl_log_level_to_string(level), file, function, line);
    va_list args;
    va_start(args, formatter);
    vfprintf(stderr, formatter, args);
    va_end(args);
}

/**
 * @brief Convert an enum to the corresponding text label.
 * @param log_level enum to be converted to text. 
 * Notes:
 * - If an invalid logging level enum is supplied, returns "INVALID".
 */
static const char* ctl_log_level_to_string(const ctl_log_level_t level)
{
    switch (level)
    {
        case CTL_LOG_ERROR: return ctl_log_error_txt;
        case CTL_LOG_WARN: return ctl_log_warn_txt;
        case CTL_LOG_INFO: return ctl_log_info_txt;
        case CTL_LOG_DEBUG: return ctl_log_debug_txt;
        default: return ctl_log_invalid_txt; 
    }
}

/**
 * @brief Check if the current the message log level is within the current log level.
 * @param message_log_level log level of the message.
 * @return 1 (true) if message log level is within current log level.
 */
static int ctl_is_message_within_log_level(const ctl_log_level_t message_log_level)
{
    return ctl_log_current_level >= message_log_level; 
}
