# TT_Planner API Reference

## Overview

This document provides detailed API reference for TT_Planner's core modules.

## Modules

### Data Input Module (`data_input.h`)

#### Functions

##### `int load_club_data_csv(const char* filename)`
Loads club and team data from a CSV file.

**Parameters:**
- `filename`: Path to the CSV file

**Returns:**
- `0` on success
- `-1` on failure

**Example:**
```c
if (load_club_data_csv("clubs.csv") == 0) {
    printf("Data loaded successfully\n");
}
```

##### `int load_club_data_json(const char* filename)`
Loads club and team data from a JSON file.

**Parameters:**
- `filename`: Path to the JSON file

**Returns:**
- `0` on success
- `-1` on failure

##### `int validate_data(void)`
Validates loaded data for consistency.

**Returns:**
- `0` if data is valid
- `-1` if validation fails

##### `int export_schedule(const char* filename, const char* format)`
Exports the generated schedule to a file.

**Parameters:**
- `filename`: Output filename
- `format`: Export format ("csv", "json", "ical")

**Returns:**
- `0` on success
- `-1` on failure

### Scheduler Module (`scheduler.h`)

#### Functions

##### `int generate_schedule(int division_id)`
Generates a match schedule for the specified division.

**Parameters:**
- `division_id`: ID of the division to schedule

**Returns:**
- `0` on success
- `-1` on failure

##### `int apply_constraints(void* constraints, int num_constraints)`
Applies scheduling constraints to the algorithm.

**Parameters:**
- `constraints`: Array of constraint structures
- `num_constraints`: Number of constraints

**Returns:**
- `0` on success
- `-1` on failure

##### `int optimize_schedule(void* preferences, int num_preferences)`
Optimizes the schedule based on preferences.

**Parameters:**
- `preferences`: Array of preference structures
- `num_preferences`: Number of preferences

**Returns:**
- `0` on success
- `-1` on failure

##### `int validate_schedule(void)`
Validates the generated schedule for conflicts.

**Returns:**
- `0` if schedule is valid
- `-1` if conflicts found

##### `int get_schedule_stats(void* stats)`
Retrieves statistics about the generated schedule.

**Parameters:**
- `stats`: Pointer to statistics structure

**Returns:**
- `0` on success
- `-1` on failure

### GUI Module (`gui.h`)

#### Functions

##### `int init_gui(void)`
Initializes the GUI system.

**Returns:**
- `0` on success
- `-1` on failure

##### `SDL_Window* create_main_window(int width, int height)`
Creates the main application window.

**Parameters:**
- `width`: Window width in pixels
- `height`: Window height in pixels

**Returns:**
- Pointer to SDL_Window on success
- `NULL` on failure

##### `int init_node_editor(void)`
Initializes the node-based rule editor.

**Returns:**
- `0` on success
- `-1` on failure

##### `int render_schedule(SDL_Renderer* renderer)`
Renders the schedule visualization.

**Parameters:**
- `renderer`: SDL renderer to use

**Returns:**
- `0` on success
- `-1` on failure

##### `int handle_gui_event(SDL_Event* event)`
Processes GUI events.

**Parameters:**
- `event`: SDL event to process

**Returns:**
- `0` to continue
- `1` to quit

##### `void cleanup_gui(void)`
Cleans up GUI resources.

##### `int show_data_input_dialog(void)`
Displays the data input dialog.

**Returns:**
- `0` on success
- `-1` on failure

##### `int show_calendar_view(void)`
Displays the schedule in calendar view.

**Returns:**
- `0` on success
- `-1` on failure

### Utilities Module (`utils.h`)

#### Functions

##### `void print_usage(void)`
Prints usage information to stdout.

##### `void* safe_malloc(size_t size)`
Safe memory allocation with error checking.

**Parameters:**
- `size`: Size of memory to allocate

**Returns:**
- Pointer to allocated memory
- `NULL` on failure

##### `char* safe_strdup(const char* str)`
Safe string duplication.

**Parameters:**
- `str`: String to duplicate

**Returns:**
- Duplicated string
- `NULL` on failure

##### `void log_message(const char* level, const char* message)`
Logs a message with timestamp.

**Parameters:**
- `level`: Log level ("INFO", "WARN", "ERROR")
- `message`: Message to log

## Data Structures

### Club Structure
```c
typedef struct {
    int id;
    char* name;
    Team* teams;
    int num_teams;
    // ... other fields
} Club;
```

### Team Structure
```c
typedef struct {
    int id;
    char* name;
    int club_id;
    int division_id;
    // ... other fields
} Team;
```

### Match Structure
```c
typedef struct {
    int id;
    int home_team_id;
    int away_team_id;
    time_t date;
    char* venue;
    // ... other fields
} Match;
```

## Error Codes

- `0`: Success
- `-1`: General failure
- `-2`: File not found
- `-3`: Invalid data format
- `-4`: Memory allocation failure
- `-5`: GUI initialization failure

## Thread Safety

Most functions are not thread-safe. GUI functions should only be called from the main thread.

## Memory Management

- Use `safe_malloc()` and `safe_strdup()` for allocations
- Free allocated memory when no longer needed
- Check return values for allocation failures

---

*This API reference is for TT_Planner version 0.1.0*