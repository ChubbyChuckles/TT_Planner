#ifndef GUI_H
#define GUI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

/**
 * @brief Initialize the GUI system
 *
 * @return int 0 on success, -1 on failure
 */
int init_gui(void);

/**
 * @brief Create main application window
 *
 * @param width Window width
 * @param height Window height
 * @return SDL_Window* Pointer to created window or NULL on failure
 */
SDL_Window* create_main_window(int width, int height);

/**
 * @brief Initialize node-based rule editor
 *
 * @return int 0 on success, -1 on failure
 */
int init_node_editor(void);

/**
 * @brief Render schedule visualization
 *
 * @param renderer SDL renderer
 * @return int 0 on success, -1 on failure
 */
int render_schedule(SDL_Renderer* renderer);

/**
 * @brief Handle GUI events
 *
 * @param event SDL event to process
 * @return int 0 to continue, 1 to quit
 */
int handle_gui_event(SDL_Event* event);

/**
 * @brief Cleanup GUI resources
 */
void cleanup_gui(void);

/**
 * @brief Show data input dialog
 *
 * @return int 0 on success, -1 on failure
 */
int show_data_input_dialog(void);

/**
 * @brief Display schedule in calendar view
 *
 * @return int 0 on success, -1 on failure
 */
int show_calendar_view(void);

#endif /* GUI_H */