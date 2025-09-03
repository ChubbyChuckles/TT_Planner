#ifndef TYPES_BASIC_H
#define TYPES_BASIC_H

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
 * @brief Team selection criteria
 */
typedef enum {
    TEAM_SELECT_ALL,        /**< Select all teams */
    TEAM_SELECT_SPECIFIC,   /**< Select specific team by ID */
    TEAM_SELECT_DIVISION,   /**< Select all teams in a division */
    TEAM_SELECT_CLUB        /**< Select all teams in a club */
} TeamSelectionType;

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
 * @brief Conditional operator types
 */
typedef enum {
    CONDITION_IF,       /**< If condition is true */
    CONDITION_IF_NOT    /**< If condition is false */
} ConditionalOperator;

/**
 * @brief Date range constraint types
 */
typedef enum {
    DATE_RANGE_AVAILABLE,   /**< Dates when matches can be scheduled */
    DATE_RANGE_BLACKOUT,    /**< Dates when matches cannot be scheduled */
    DATE_RANGE_PREFERRED    /**< Preferred date ranges */
} DateRangeType;

/**
 * @brief Frequency constraint types
 */
typedef enum {
    FREQUENCY_MAX_PER_PERIOD,   /**< Maximum matches per time period */
    FREQUENCY_MIN_DAYS_BETWEEN, /**< Minimum days between matches */
    FREQUENCY_DISTRIBUTION      /**< Preferred match distribution pattern */
} FrequencyType;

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
 * @brief Preference node types
 */
typedef enum {
    PREFERENCE_TYPE_SOFT_CONSTRAINT, /**< Soft constraint with scoring */
    PREFERENCE_TYPE_OPTIMIZATION,    /**< Optimization goal */
    PREFERENCE_TYPE_SCORING          /**< Scoring-based preference */
} PreferenceNodeType;

#endif /* TYPES_BASIC_H */