#ifndef DATA_INPUT_H
#define DATA_INPUT_H

#include <stdio.h>
#include <stdlib.h>
#include "data_structures.h"

/**
 * @brief Load club and team data from CSV file
 *
 * @param filename Path to CSV file
 * @return int 0 on success, -1 on failure
 */
int load_club_data_csv(const char* filename);

/**
 * @brief Load club and team data from JSON file
 *
 * @param filename Path to JSON file
 * @return int 0 on success, -1 on failure
 */
int load_club_data_json(const char* filename);

/**
 * @brief Load season configuration from text file
 *
 * @param filename Path to config file
 * @return int 0 on success, -1 on failure
 */
int load_season_config(const char* filename);

/**
 * @brief Validate loaded data for consistency
 *
 * @return int 0 if valid, -1 if invalid
 */
int validate_data(void);

/**
 * @brief Export schedule data to file
 *
 * @param filename Output filename
 * @param format Export format (csv, json, ical)
 * @return int 0 on success, -1 on failure
 */
int export_schedule(const char* filename, const char* format);

/**
 * @brief Get pointer to global app data (for testing)
 *
 * @return AppData* Pointer to app data
 */
AppData* get_app_data(void);

/**
 * @brief Clear all loaded data (for testing)
 */
void clear_app_data(void);

#endif /* DATA_INPUT_H */