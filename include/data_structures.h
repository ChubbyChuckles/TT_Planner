#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * @brief Preference levels for scheduling constraints
 */
typedef enum {
    PREFERENCE_REQUIRED,   /**< Must be satisfied */
    PREFERENCE_PREFERRED,  /**< Should be satisfied if possible */
    PREFERENCE_ACCEPTABLE, /**< Acceptable but not preferred */
    PREFERENCE_AVOID,      /**< Should be avoided if possible */
    PREFERENCE_FORBIDDEN   /**< Must not be satisfied */
} PreferenceLevel;

/**
 * @brief Time slot structure for scheduling
 */
typedef struct {
    int day_of_week;    /**< 0=Monday, 6=Sunday */
    int start_time;     /**< Minutes since midnight */
    int end_time;       /**< Minutes since midnight */
} TimeSlot;

/**
 * @brief Season configuration structure
 */
typedef struct {
    time_t start_date;              /**< Season start date */
    time_t end_date;                /**< Season end date */
    TimeSlot* available_slots;      /**< Array of available time slots */
    int num_slots;                  /**< Number of available time slots */
    time_t* blackout_dates;         /**< Array of blackout dates */
    int num_blackout_dates;         /**< Number of blackout dates */
} Season;

/**
 * @brief Node types for rule definition system
 */
typedef enum {
    NODE_TYPE_TEAM,         /**< Represents a team */
    NODE_TYPE_CONSTRAINT,   /**< Represents a constraint */
    NODE_TYPE_CONDITION,    /**< Represents a conditional rule */
    NODE_TYPE_PREFERENCE,   /**< Represents a preference */
    NODE_TYPE_TIME_CONSTRAINT, /**< Represents time-based constraints */
    NODE_TYPE_VENUE_CONSTRAINT,  /**< Represents venue-based constraints */
    NODE_TYPE_DATE_RANGE,   /**< Represents date range constraints */
    NODE_TYPE_FREQUENCY     /**< Represents frequency constraints */
} NodeType;

/**
 * @brief Connection between nodes
 */
typedef struct {
    int from_node_id;       /**< ID of source node */
    int to_node_id;         /**< ID of target node */
    char* label;            /**< Connection label/description */
} Connection;

/**
 * @brief Team selection criteria
 */
typedef enum {
    TEAM_SELECT_ALL,        /**< Select all teams */
    TEAM_SELECT_SPECIFIC,   /**< Select specific team by ID */
    TEAM_SELECT_DIVISION,   /**< Select all teams in a division */
    TEAM_SELECT_CLUB        /**< Select all teams in a club */
} TeamSelectionType;

/**
 * @brief Data structure for TeamNode
 */
typedef struct {
    TeamSelectionType selection_type; /**< How teams are selected */
    int* team_ids;         /**< Array of specific team IDs (for SPECIFIC) */
    int num_team_ids;      /**< Number of team IDs */
    int division_id;       /**< Division ID (for DIVISION) */
    int club_id;           /**< Club ID (for CLUB) */
} TeamNodeData;

/**
 * @brief Data structure for TimeConstraintNode
 */
typedef struct {
    int* preferred_days;       /**< Array of preferred days (0=Monday, 6=Sunday) */
    int num_preferred_days;    /**< Number of preferred days */
    TimeSlot* preferred_slots; /**< Array of preferred time slots */
    int num_preferred_slots;   /**< Number of preferred time slots */
    int* blackout_days;        /**< Array of blackout days */
    int num_blackout_days;     /**< Number of blackout days */
    PreferenceLevel level;     /**< Preference level for this constraint */
} TimeConstraintNodeData;

/**
 * @brief Venue preference types
 */
typedef enum {
    VENUE_HOME,      /**< Prefer home venue */
    VENUE_AWAY,      /**< Prefer away venue */
    VENUE_NEUTRAL,   /**< No preference */
    VENUE_SPECIFIC   /**< Specific venue preference */
} VenuePreferenceType;

/**
 * @brief Data structure for VenueConstraintNode
 */
typedef struct {
    int team_id;                    /**< Team this constraint applies to */
    VenuePreferenceType pref_type;  /**< Type of venue preference */
    char** preferred_venues;        /**< Array of preferred venue names */
    int num_preferred_venues;       /**< Number of preferred venues */
    char** forbidden_venues;        /**< Array of forbidden venue names */
    int num_forbidden_venues;       /**< Number of forbidden venues */
    PreferenceLevel level;          /**< Preference level for this constraint */
} VenueConstraintNodeData;

/**
 * @brief Conditional operator types
 */
typedef enum {
    CONDITION_IF,       /**< If condition is true */
    CONDITION_IF_NOT    /**< If condition is false */
} ConditionalOperator;

/**
 * @brief Data structure for ConditionalNode
 */
typedef struct {
    ConditionalOperator operator;   /**< Type of conditional operation */
    int condition_node_id;          /**< ID of node representing the condition */
    int consequence_node_id;        /**< ID of node representing the consequence */
    PreferenceLevel level;          /**< Preference level for this conditional */
} ConditionalNodeData;

/**
 * @brief Date range constraint types
 */
typedef enum {
    DATE_RANGE_AVAILABLE,   /**< Dates when matches can be scheduled */
    DATE_RANGE_BLACKOUT,    /**< Dates when matches cannot be scheduled */
    DATE_RANGE_PREFERRED    /**< Preferred date ranges */
} DateRangeType;

/**
 * @brief Data structure for DateRangeNode
 */
typedef struct {
    DateRangeType range_type;       /**< Type of date range constraint */
    time_t start_date;              /**< Start date of the range */
    time_t end_date;                /**< End date of the range */
    int is_recurring;               /**< Whether this is a recurring range */
    int recurring_interval;         /**< Recurring interval in days (0 = one-time) */
    PreferenceLevel level;          /**< Preference level for this constraint */
} DateRangeNodeData;

/**
 * @brief Frequency constraint types
 */
typedef enum {
    FREQUENCY_MAX_PER_PERIOD,   /**< Maximum matches per time period */
    FREQUENCY_MIN_DAYS_BETWEEN, /**< Minimum days between matches */
    FREQUENCY_DISTRIBUTION      /**< Preferred match distribution pattern */
} FrequencyType;

/**
 * @brief Data structure for FrequencyNode
 */
typedef struct {
    FrequencyType freq_type;        /**< Type of frequency constraint */
    int team_id;                    /**< Team this constraint applies to (0 = all teams) */
    int max_matches;                /**< Maximum matches per period */
    int period_days;                /**< Period length in days */
    int min_days_between;           /**< Minimum days between matches */
    int* preferred_distribution;    /**< Array of preferred match counts per period */
    int num_distribution_periods;   /**< Number of distribution periods */
    PreferenceLevel level;          /**< Preference level for this constraint */
} FrequencyNodeData;

/**
 * @brief Constraint node types
 */
typedef enum {
    CONSTRAINT_TYPE_GENERIC,    /**< Generic constraint */
    CONSTRAINT_TYPE_TEAM,       /**< Team-specific constraint */
    CONSTRAINT_TYPE_VENUE,      /**< Venue-specific constraint */
    CONSTRAINT_TYPE_TIME,       /**< Time-specific constraint */
    CONSTRAINT_TYPE_DATE,       /**< Date-specific constraint */
    CONSTRAINT_TYPE_FREQUENCY   /**< Frequency-specific constraint */
} ConstraintNodeType;

/**
 * @brief Data structure for ConstraintNode
 */
typedef struct {
    ConstraintNodeType constraint_type; /**< Type of constraint */
    int target_id;                  /**< Target ID (team, venue, etc.) */
    char* description;              /**< Human-readable description */
    void* parameters;               /**< Type-specific parameters */
    int priority;                   /**< Constraint priority */
    PreferenceLevel level;          /**< Preference level for this constraint */
} ConstraintNodeData;

/**
 * @brief Preference node types
 */
typedef enum {
    PREFERENCE_TYPE_SOFT_CONSTRAINT, /**< Soft constraint with scoring */
    PREFERENCE_TYPE_OPTIMIZATION,    /**< Optimization goal */
    PREFERENCE_TYPE_SCORING          /**< Scoring-based preference */
} PreferenceNodeType;

/**
 * @brief Data structure for PreferenceNode
 */
typedef struct {
    PreferenceNodeType pref_type;   /**< Type of preference */
    int target_id;                  /**< Target ID this preference applies to */
    char* description;              /**< Human-readable description */
    float weight;                   /**< Weight/score for this preference */
    void* parameters;               /**< Type-specific parameters */
    PreferenceLevel level;          /**< Preference level for this preference */
} PreferenceNodeData;

/**
 * @brief CSP Variable representing a scheduling decision
 */
typedef struct {
    int id;                         /**< Variable ID */
    char* name;                     /**< Variable name/description */
    int* domain;                    /**< Array of possible values */
    int domain_size;                /**< Size of domain */
    int assigned_value;             /**< Currently assigned value (-1 if unassigned) */
} CSPVariable;

/**
 * @brief CSP Constraint representing a relationship between variables
 */
typedef struct {
    int id;                         /**< Constraint ID */
    char* name;                     /**< Constraint name/description */
    int* variables;                 /**< Array of variable IDs involved */
    int num_variables;              /**< Number of variables */
    int priority;                   /**< Constraint priority */
    PreferenceLevel level;          /**< Preference level */
    void* parameters;               /**< Constraint-specific parameters */
} CSPConstraint;

/**
 * @brief Constraint Satisfaction Problem representation
 */
typedef struct {
    CSPVariable* variables;         /**< Array of variables */
    int num_variables;              /**< Number of variables */
    CSPConstraint* constraints;     /**< Array of constraints */
    int num_constraints;            /**< Number of constraints */
    int** adjacency_matrix;         /**< Variable adjacency matrix for dependencies */
} CSPProblem;

/**
 * @brief Rule translation result
 */
typedef struct {
    CSPProblem* csp;                /**< Generated CSP problem */
    int* node_mapping;              /**< Mapping from node IDs to CSP elements */
    int num_mappings;               /**< Number of mappings */
    char* error_message;            /**< Error message if translation failed */
} RuleTranslationResult;

/**
 * @brief Base node structure for rule definition system
 */
typedef struct {
    int id;                 /**< Unique node identifier */
    NodeType type;          /**< Type of node */
    float x, y;             /**< Position in node editor */
    char* title;            /**< Node title/label */
    void* data;             /**< Type-specific data */
    Connection* inputs;     /**< Input connections */
    int num_inputs;         /**< Number of input connections */
    Connection* outputs;    /**< Output connections */
    int num_outputs;        /**< Number of output connections */
} Node;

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

#endif /* DATA_STRUCTURES_H */