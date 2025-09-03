#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "../include/data_input.h"
#include "../include/data_structures.h"
#include "../include/rule_engine.h"

// Global data storage
static AppData app_data = {0};

/**
 * @brief Trim whitespace from string
 */
static char* trim(char* str) {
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
static time_t parse_date(const char* date_str) {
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
static PreferenceLevel string_to_preference_level(const char* str) {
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
static char** parse_csv_line(char* line, int* num_fields) {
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

/**
 * @brief Find or create division by ID
 */
static Division* find_or_create_division(int division_id) {
    // Check if division already exists
    for (int i = 0; i < app_data.num_divisions; i++) {
        if (app_data.divisions[i]->id == division_id) {
            return app_data.divisions[i];
        }
    }

    // Create new division
    Division* division = malloc(sizeof(Division));
    if (!division) return NULL;

    division->id = division_id;
    char name[32];
    sprintf(name, "Division %d", division_id);
    division->name = malloc(strlen(name) + 1);
    strcpy(division->name, name);
    division->num_teams = 0;
    division->teams = NULL;
    division->num_rules = 0;
    division->rules = NULL;

    // Add to app_data
    app_data.divisions = realloc(app_data.divisions, (app_data.num_divisions + 1) * sizeof(Division*));
    if (!app_data.divisions) {
        free(division->name);
        free(division);
        return NULL;
    }
    app_data.divisions[app_data.num_divisions] = division;
    app_data.num_divisions++;

    return division;
}

/**
 * @brief Load club, team, and preference data from CSV file
 * CSV format:
 * For clubs: club,id,name,contact,venue
 * For teams: team,id,name,division_id,club_id
 * For preferences: preference,team_id,preference_level,parameters
 */
int load_club_data_csv(const char* filename) {
    if (!filename) return -1;

    FILE* file = fopen(filename, "r");
    if (!file) return -1;

    char line[1024];
    int line_num = 0;

    // Skip header line if present
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return -1;
    }
    line_num++;

    while (fgets(line, sizeof(line), file)) {
        line_num++;
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        int num_fields;
        char** fields = parse_csv_line(line, &num_fields);

        if (!fields || num_fields < 2) {
            // Invalid line, skip
            free(fields);
            continue;
        }

        char* type = fields[0];

        if (strcmp(type, "club") == 0 && num_fields >= 5) {
            // Parse club: type,id,name,contact,venue
            Club* club = malloc(sizeof(Club));
            if (!club) {
                free(fields);
                fclose(file);
                return -1;
            }

            club->id = atoi(fields[1]);
            club->name = malloc(strlen(fields[2]) + 1);
            strcpy(club->name, fields[2]);
            club->contact = malloc(strlen(fields[3]) + 1);
            strcpy(club->contact, fields[3]);
            club->venue = malloc(strlen(fields[4]) + 1);
            strcpy(club->venue, fields[4]);
            club->num_teams = 0;
            club->teams = NULL;
            club->num_preferences = 0;
            club->preferences = NULL;

            // Add to app_data
            app_data.clubs = realloc(app_data.clubs, (app_data.num_clubs + 1) * sizeof(Club*));
            if (!app_data.clubs) {
                free(club->name);
                free(club->contact);
                free(club->venue);
                free(club);
                free(fields);
                fclose(file);
                return -1;
            }
            app_data.clubs[app_data.num_clubs] = club;
            app_data.num_clubs++;

        } else if (strcmp(type, "team") == 0 && num_fields >= 5) {
            // Parse team: type,id,name,division_id,club_id
            Team* team = malloc(sizeof(Team));
            if (!team) {
                free(fields);
                fclose(file);
                return -1;
            }

            team->id = atoi(fields[1]);
            team->name = malloc(strlen(fields[2]) + 1);
            strcpy(team->name, fields[2]);
            team->division_id = atoi(fields[3]);
            team->club_id = atoi(fields[4]);
            team->num_constraints = 0;
            team->constraints = NULL;

            // Find club and add team
            Club* club = NULL;
            for (int i = 0; i < app_data.num_clubs; i++) {
                if (app_data.clubs[i]->id == team->club_id) {
                    club = app_data.clubs[i];
                    break;
                }
            }
            if (club) {
                club->teams = realloc(club->teams, (club->num_teams + 1) * sizeof(Team*));
                if (!club->teams) {
                    free(team->name);
                    free(team);
                    free(fields);
                    fclose(file);
                    return -1;
                }
                club->teams[club->num_teams] = team;
                club->num_teams++;
            } else {
                // Club not found, skip or error
                free(team->name);
                free(team);
            }

            // Find or create division and add team
            Division* division = find_or_create_division(team->division_id);
            if (division) {
                division->teams = realloc(division->teams, (division->num_teams + 1) * sizeof(Team*));
                if (!division->teams) {
                    // Already added to club, but division failed
                } else {
                    division->teams[division->num_teams] = team;
                    division->num_teams++;
                }
            }

        } else if (strcmp(type, "preference") == 0 && num_fields >= 4) {
            // Parse preference: type,team_id,preference_level,parameters
            Preference* pref = malloc(sizeof(Preference));
            if (!pref) {
                free(fields);
                fclose(file);
                return -1;
            }

            pref->team_id = atoi(fields[1]);
            pref->level = string_to_preference_level(fields[2]);
            pref->parameters = malloc(strlen(fields[3]) + 1);
            strcpy(pref->parameters, fields[3]);

            // Add to app_data
            app_data.preferences = realloc(app_data.preferences, (app_data.num_preferences + 1) * sizeof(Preference*));
            if (!app_data.preferences) {
                free(pref->parameters);
                free(pref);
                free(fields);
                fclose(file);
                return -1;
            }
            app_data.preferences[app_data.num_preferences] = pref;
            app_data.num_preferences++;
        }

        free(fields);
    }

    fclose(file);
    return 0;
}

/**
 * @brief Load club data from JSON file (placeholder - requires cJSON library)
 */
int load_club_data_json(const char* filename) {
    (void)filename; // Suppress unused parameter warning
    // TODO: Implement JSON parsing with cJSON library
    // Supports nested preference structures and conditional constraints
    return -1;
}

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