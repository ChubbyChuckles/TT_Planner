#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/data_input.h"
#include "../include/data_structures.h"
#include "../include/data_utils.h"
#include "../include/rule_engine.h"

// Global data storage (declared extern in header)
AppData app_data = {0};

/**
 * @brief Load season configuration from text file
 * Format:
 * start_date=YYYY-MM-DD
 * end_date=YYYY-MM-DD
 * slot=day_of_week,start_time,end_time
 * blackout=YYYY-MM-DD
 */
int load_season_config(const char* filename) {
    if (!filename) return -1;

    FILE* file = fopen(filename, "r");
    if (!file) return -1;

    // Allocate season
    Season* season = malloc(sizeof(Season));
    if (!season) {
        fclose(file);
        return -1;
    }

    season->start_date = 0;
    season->end_date = 0;
    season->num_slots = 0;
    season->available_slots = NULL;
    season->num_blackout_dates = 0;
    season->blackout_dates = NULL;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "start_date=", 11) == 0) {
            season->start_date = parse_date(line + 11);
        } else if (strncmp(line, "end_date=", 9) == 0) {
            season->end_date = parse_date(line + 9);
        } else if (strncmp(line, "slot=", 5) == 0) {
            // Parse slot=day,start,end
            int day, start, end;
            if (sscanf(line + 5, "%d,%d,%d", &day, &start, &end) == 3) {
                season->available_slots = realloc(season->available_slots, (season->num_slots + 1) * sizeof(TimeSlot));
                if (!season->available_slots) {
                    free(season);
                    fclose(file);
                    return -1;
                }
                season->available_slots[season->num_slots].day_of_week = day;
                season->available_slots[season->num_slots].start_time = start;
                season->available_slots[season->num_slots].end_time = end;
                season->num_slots++;
            }
        } else if (strncmp(line, "blackout=", 9) == 0) {
            // Parse blackout date
            time_t date = parse_date(line + 9);
            if (date != (time_t)-1) {
                season->blackout_dates = realloc(season->blackout_dates, (season->num_blackout_dates + 1) * sizeof(time_t));
                if (!season->blackout_dates) {
                    free(season->available_slots);
                    free(season);
                    fclose(file);
                    return -1;
                }
                season->blackout_dates[season->num_blackout_dates] = date;
                season->num_blackout_dates++;
            }
        }
    }

    fclose(file);

    // Validate required fields
    if (season->start_date == 0 || season->end_date == 0) {
        free(season->available_slots);
        free(season->blackout_dates);
        free(season);
        return -1;
    }

    // Set in app_data
    app_data.season = season;
    return 0;
}

/**
 * @brief Export schedule data (placeholder)
 */
int export_schedule(const char* filename, const char* format) {
    (void)filename; // Suppress unused parameter warning
    (void)format;   // Suppress unused parameter warning
    // TODO: Implement export functionality
    return -1;
}

/**
 * @brief Get pointer to global app data
 */
AppData* get_app_data(void) {
    return &app_data;
}

/**
 * @brief Clear all loaded data (for testing)
 */
void clear_app_data(void) {
    // Free clubs and their teams
    for (int i = 0; i < app_data.num_clubs; i++) {
        Club* club = app_data.clubs[i];
        free(club->name);
        free(club->contact);
        free(club->venue);
        for (int j = 0; j < club->num_teams; j++) {
            free(club->teams[j]->name);
            free(club->teams[j]);
        }
        free(club->teams);
        free(club);
    }
    free(app_data.clubs);

    // Free divisions and their teams
    for (int i = 0; i < app_data.num_divisions; i++) {
        Division* division = app_data.divisions[i];
        free(division->name);
        free(division->teams); // Teams are freed above
        free(division);
    }
    free(app_data.divisions);

    // Free preferences
    for (int i = 0; i < app_data.num_preferences; i++) {
        free(app_data.preferences[i]->parameters);
        free(app_data.preferences[i]);
    }
    free(app_data.preferences);

    // Free season
    if (app_data.season) {
        free(app_data.season->available_slots);
        free(app_data.season->blackout_dates);
        free(app_data.season);
    }

    // Free nodes
    for (int i = 0; i < app_data.num_nodes; i++) {
        delete_node(app_data.nodes[i]);
    }
    free(app_data.nodes);

    // Free connections
    free(app_data.connections);

    // Reset counters
    app_data.num_clubs = 0;
    app_data.clubs = NULL;
    app_data.num_divisions = 0;
    app_data.divisions = NULL;
    app_data.num_matches = 0;
    app_data.matches = NULL;
    app_data.num_preferences = 0;
    app_data.preferences = NULL;
    app_data.season = NULL;
    app_data.num_nodes = 0;
    app_data.nodes = NULL;
    app_data.num_connections = 0;
    app_data.connections = NULL;
}