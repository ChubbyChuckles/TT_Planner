#ifndef TYPES_NODES_H
#define TYPES_NODES_H

#include "types_basic.h"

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
 * @brief Data structure for ConditionalNode
 */
typedef struct {
    ConditionalOperator operator;   /**< Type of conditional operation */
    int condition_node_id;          /**< ID of node representing the condition */
    int consequence_node_id;        /**< ID of node representing the consequence */
    PreferenceLevel level;          /**< Preference level for this conditional */
} ConditionalNodeData;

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

#endif /* TYPES_NODES_H */