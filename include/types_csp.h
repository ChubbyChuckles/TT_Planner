#ifndef TYPES_CSP_H
#define TYPES_CSP_H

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

#endif /* TYPES_CSP_H */