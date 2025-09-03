#ifndef DATA_UTILS_H
#define DATA_UTILS_H

#include <time.h>
#include "data_structures.h"

/**
 * @brief Trim whitespace from string
 */
char* trim(char* str);

/**
 * @brief Parse date string in YYYY-MM-DD format to time_t
 */
time_t parse_date(const char* date_str);

/**
 * @brief Convert string to PreferenceLevel enum
 */
PreferenceLevel string_to_preference_level(const char* str);

/**
 * @brief Parse a single line of CSV data
 */
char** parse_csv_line(char* line, int* num_fields);

#endif /* DATA_UTILS_H */