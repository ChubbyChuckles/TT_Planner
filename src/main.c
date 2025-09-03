#include <stdio.h>
#include <stdlib.h>
#include "data_input.h"
#include "scheduler.h"
// #include "gui.h"  // Temporarily commented out for core build
#include "utils.h"

/**
 * @brief Main entry point for TT_Planner application
 *
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @return int Exit status
 */
int main(int argc, char *argv[]) {
    printf("TT_Planner - Table Tennis Federation Match Scheduler\n");
    printf("Version 0.1.0\n");
    printf("=====================================\n\n");

    // Parse command line arguments
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
                print_usage();
                return 0;
            }
            if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-v") == 0) {
                printf("TT_Planner v0.1.0\n");
                return 0;
            }
        }
    }

    // Initialize application
    printf("Initializing TT_Planner...\n");

    // TODO: Initialize data structures
    // TODO: Load configuration
    // TODO: Initialize GUI
    // TODO: Start main application loop

    printf("Application initialized successfully.\n");
    printf("GUI not yet implemented - this is a placeholder.\n");

    // Placeholder for main application loop
    // In the future, this will start the SDL GUI

    printf("\nTT_Planner execution completed.\n");
    return EXIT_SUCCESS;
}

/**
 * @brief Print usage information
 */
void print_usage(void) {
    printf("Usage: tt_planner [OPTIONS]\n\n");
    printf("Options:\n");
    printf("  -h, --help     Show this help message\n");
    printf("  -v, --version  Show version information\n");
    printf("  --config FILE  Specify configuration file\n");
    printf("  --input FILE   Load club/team data from file\n");
    printf("  --output FILE  Export schedule to file\n\n");
    printf("For more information, see README.md\n");
}