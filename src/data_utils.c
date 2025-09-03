#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "../include/data_utils.h"
#include "../include/data_structures.h"

/**
 * @brief Trim whitespace from string
 */
char* trim(char* str) {
    if (!str) return NULL;

    // Trim leading whitespace
    while (*str && isspace(*str)) str++;

    // Trim trailing whitespace
    char* end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';

    return str;
}

/**
 * @brief Parse date string in YYYY-MM-DD format to time_t
 */
time_t parse_date(const char* date_str) {
    if (!date_str) return (time_t)-1;

    int year, month, day;
    if (sscanf(date_str, "%d-%d-%d", &year, &month, &day) != 3) {
        return (time_t)-1;
    }

    struct tm tm = {0};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = 0;
    tm.tm_min = 0;
    tm.tm_sec = 0;
    tm.tm_isdst = -1; // Let system determine DST

    return mktime(&tm);
}

/**
 * @brief Convert string to PreferenceLevel enum
 */
PreferenceLevel string_to_preference_level(const char* str) {
    if (!str) return PREFERENCE_ACCEPTABLE;
    if (strcmp(str, "REQUIRED") == 0) return PREFERENCE_REQUIRED;
    if (strcmp(str, "PREFERRED") == 0) return PREFERENCE_PREFERRED;
    if (strcmp(str, "ACCEPTABLE") == 0) return PREFERENCE_ACCEPTABLE;
    if (strcmp(str, "AVOID") == 0) return PREFERENCE_AVOID;
    if (strcmp(str, "FORBIDDEN") == 0) return PREFERENCE_FORBIDDEN;
    return PREFERENCE_ACCEPTABLE; // Default
}

/**
 * @brief Parse a single line of CSV data
 */
char** parse_csv_line(char* line, int* num_fields) {
    if (!line || !num_fields) return NULL;

    *num_fields = 0;
    char** fields = NULL;
    char* token = strtok(line, ",");
    int capacity = 10;

    fields = malloc(capacity * sizeof(char*));
    if (!fields) return NULL;

    while (token) {
        if (*num_fields >= capacity) {
            capacity *= 2;
            char** new_fields = realloc(fields, capacity * sizeof(char*));
            if (!new_fields) {
                free(fields);
                return NULL;
            }
            fields = new_fields;
        }

        fields[*num_fields] = trim(token);
        (*num_fields)++;
        token = strtok(NULL, ",");
    }

    return fields;
}