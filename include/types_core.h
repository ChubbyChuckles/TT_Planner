#ifndef TYPES_CORE_H
#define TYPES_CORE_H

#include "types_basic.h"

/**
 * @brief Constraint structure for scheduling rules
 */
typedef struct {
    int type;           /**< Constraint type identifier */
    void* parameters;   /**< Type-specific parameters */
    int priority;       /**< Constraint priority (higher = more important) */
} Constraint;

/**
 * @brief Match structure representing a scheduled game
 */
typedef struct {
    time_t date;        /**< Match date */
    int time;           /**< Match time in minutes since midnight */
    int home_team_id;   /**< ID of home team */
    int away_team_id;   /**< ID of away team */
    char* venue;        /**< Venue name */
} Match;

/**
 * @brief Team structure
 */
typedef struct {
    int id;             /**< Unique team identifier */
    char* name;         /**< Team name */
    int division_id;    /**< Division this team belongs to */
    int club_id;        /**< Club this team belongs to */
    Constraint* constraints; /**< Array of team-specific constraints */
    int num_constraints;     /**< Number of constraints */
} Team;

/**
 * @brief Division structure
 */
typedef struct {
    int id;             /**< Unique division identifier */
    char* name;         /**< Division name */
    Team** teams;       /**< Array of teams in this division */
    int num_teams;      /**< Number of teams */
    Constraint* rules;  /**< Division-specific rules */
    int num_rules;      /**< Number of rules */
} Division;

/**
 * @brief Preference structure for scheduling
 */
typedef struct {
    int team_id;        /**< Team this preference applies to */
    PreferenceLevel level; /**< Preference level */
    char* parameters;   /**< Additional parameters as string */
} Preference;

/**
 * @brief Club structure
 */
typedef struct {
    int id;             /**< Unique club identifier */
    char* name;         /**< Club name */
    char* contact;      /**< Contact information */
    char* venue;        /**< Default venue */
    Team** teams;       /**< Array of teams belonging to this club */
    int num_teams;      /**< Number of teams */
    PreferenceLevel* preferences; /**< Club scheduling preferences */
    int num_preferences;          /**< Number of preferences */
} Club;

/**
 * @brief Global data structure to hold all application data
 */
typedef struct {
    Club** clubs;       /**< Array of all clubs */
    int num_clubs;      /**< Number of clubs */
    Division** divisions; /**< Array of all divisions */
    int num_divisions;  /**< Number of divisions */
    Match** matches;    /**< Array of all scheduled matches */
    int num_matches;    /**< Number of matches */
    Preference** preferences; /**< Array of all preferences */
    int num_preferences;      /**< Number of preferences */
    Season* season;     /**< Season configuration */
    Node** nodes;       /**< Array of all rule nodes */
    int num_nodes;      /**< Number of nodes */
    Connection** connections; /**< Array of all connections */
    int num_connections;      /**< Number of connections */
} AppData;

#endif /* TYPES_CORE_H */