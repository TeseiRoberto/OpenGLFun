
/**
 * @file logging.hpp
 * Defines macro used to log info, warning and error messages okn stdout/stderr
*/


#ifndef OGLFUN_LOGGING_H
#define OGLFUN_LOGGING_H

#include <stdio.h>

namespace oglfun {


// Define ANSI escape codes for colored text
#define GREEN_TEXT_COLOR        "\e[0;32m"
#define YELLOW_TEXT_COLOR       "\e[0;33m"
#define RED_TEXT_COLOR          "\e[0;31m"
#define WHITE_TEXT_COLOR        "\e[0;37m"


// Define log headers
#define INFO_LOG_HEADER         "[ " GREEN_TEXT_COLOR "INFO" WHITE_TEXT_COLOR " ] "
#define WARN_LOG_HEADER         "[ " YELLOW_TEXT_COLOR "WARNING" WHITE_TEXT_COLOR " ] "
#define ERROR_LOG_HEADER        "[ " RED_TEXT_COLOR "ERROR" WHITE_TEXT_COLOR " ] "


// Define log macros
#define LOG_INFO(fmt, ...)      fprintf(stdout, INFO_LOG_HEADER fmt "\n", ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)      fprintf(stderr, WARN_LOG_HEADER fmt "\n", ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...)     fprintf(stderr, ERROR_LOG_HEADER fmt "\n", ##__VA_ARGS__)


} // namespace oglfun

#endif // OGLFUN_LOGGING_H

