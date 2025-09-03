#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_input.h"
#include "../include/data_structures.h"

// Global data storage (declared extern in header)
extern AppData app_data;

/**
 * @brief Validate loaded data
 */
int validate_data(void) {
    // Validate club IDs are unique
    for (int i = 0; i < app_data.num_clubs; i++) {
        for (int j = i + 1; j < app_data.num_clubs; j++) {
            if (app_data.clubs[i]->id == app_data.clubs[j]->id) {
                return -1; // Duplicate club ID
            }
        }
    }

    // Validate division IDs are unique
    for (int i = 0; i < app_data.num_divisions; i++) {
        for (int j = i + 1; j < app_data.num_divisions; j++) {
            if (app_data.divisions[i]->id == app_data.divisions[j]->id) {
                return -1; // Duplicate division ID
            }
        }
    }

    // Validate team IDs are unique across all teams
    int total_teams = 0;
    for (int i = 0; i < app_data.num_clubs; i++) {
        total_teams += app_data.clubs[i]->num_teams;
    }
    if (total_teams > 0) {
        Team** all_teams = malloc(total_teams * sizeof(Team*));
        if (!all_teams) return -1;
        int idx = 0;
        for (int i = 0; i < app_data.num_clubs; i++) {
            for (int j = 0; j < app_data.clubs[i]->num_teams; j++) {
                all_teams[idx++] = app_data.clubs[i]->teams[j];
            }
        }
        for (int i = 0; i < total_teams; i++) {
            for (int j = i + 1; j < total_teams; j++) {
                if (all_teams[i]->id == all_teams[j]->id) {
                    free(all_teams);
                    return -1; // Duplicate team ID
                }
            }
        }
        free(all_teams);
    }

    // Check division assignments are consistent
    for (int i = 0; i < app_data.num_clubs; i++) {
        for (int j = 0; j < app_data.clubs[i]->num_teams; j++) {
            Team* team = app_data.clubs[i]->teams[j];
            // Check if division exists
            int division_found = 0;
            for (int k = 0; k < app_data.num_divisions; k++) {
                if (app_data.divisions[k]->id == team->division_id) {
                    division_found = 1;
                    // Check if team is in division's team list
                    int team_in_division = 0;
                    for (int l = 0; l < app_data.divisions[k]->num_teams; l++) {
                        if (app_data.divisions[k]->teams[l]->id == team->id) {
                            team_in_division = 1;
                            break;
                        }
                    }
                    if (!team_in_division) {
                        return -1; // Team not in division's list
                    }
                    break;
                }
            }
            if (!division_found) {
                return -1; // Division not found
            }
        }
    }

    // Validate preference references
    for (int i = 0; i < app_data.num_preferences; i++) {
        Preference* pref = app_data.preferences[i];
        int team_found = 0;
        for (int j = 0; j < app_data.num_clubs; j++) {
            for (int k = 0; k < app_data.clubs[j]->num_teams; k++) {
                if (app_data.clubs[j]->teams[k]->id == pref->team_id) {
                    team_found = 1;
                    break;
                }
            }
            if (team_found) break;
        }
        if (!team_found) {
            return -1; // Preference references non-existent team
        }
    }

    return 0;
}