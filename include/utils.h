#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Print usage information for the application
 */
void print_usage(void);

/**
 * @brief Safe memory allocation with error checking
 *
 * @param size Size of memory to allocate
 * @return void* Pointer to allocated memory or NULL on failure
 */
void* safe_malloc(size_t size);

/**
 * @brief Safe string duplication
 *
 * @param str String to duplicate
 * @return char* Duplicated string or NULL on failure
 */
char* safe_strdup(const char* str);

/**
 * @brief Log a message with timestamp
 *
 * @param level Log level (INFO, WARN, ERROR)
 * @param message Message to log
 */
void log_message(const char* level, const char* message);

#endif /* UTILS_H */