# Cube 3d
Try compiling it in linux by running make command,
And than run it ./raycaster

## Cube 3d is a 3d game based on raycasting.



This is good tutorial, to understand raycasting, I would recommend this one.
//------------------------YouTube-3DSage----------------------------------------
//Full video: https://www.youtube.com/watch?v=gYRrGTC7GtA



//------------------------My-implementation-----------------------------------
Here is the complete workflow , broken down by which function is called, where it originates, and in what order:

### 1. Initialization and Parsing (`main.c`)
The program begins at the `main()` function, which coordinates the setup phase.
1. **Validation**: It checks if the command-line argument has a `.cub` extension using `get_file_extension()`.
2. **`init_texture_data()`**: Initializes the texture strings and colors to default values so they can be safely parsed.
3. **`parsing()`** (`src/parsing/parsing.c`): Reads the `.cub` file line-by-line, storing the texture paths, floor/ceiling colors, and the 2D grid map into the `t_data` structure.
4. **`data_validation()`** (`src/parsing/validation.c`): Verifies that the parsed map is valid (enclosed by walls) and that texture files exist. If it fails, the program frees memory and exits.

### 2. Player and Graphics Setup (`main.c`)
If the file is valid, `main()` sets up the core components.
1. **`init_player()`** (`src/raycaster/raycaster_3d.c`): Scans the 2D map for the character `N`, `S`, `E`, or `W`. It converts this grid location to absolute pixel coordinates (`px`, `py`) and sets the initial looking angle (`pa`).
2. **`mlx_init()`**: Starts the MiniLibX connection.
3. **`mlx_get_screen_size()`** & **`debug_log()`**: Grabs the monitor resolution, adjusts it if it exceeds a maximum threshold, and prints the result via our custom `debug_log`.
4. **`mlx_new_window()`** & **`mlx_new_image()`**: Creates the window and the main off-screen buffer (`img`) where all the drawing will happen.

### 3. Event Hooks Registration (`main.c`)
Before giving control to the infinite loop, `main()` tells MiniLibX which functions to trigger when events happen. These handlers are all located in `raycaster_3d.c`.
1. **`handle_keydown`**: Triggers when a key is pressed. If it's W, A, S, D, Left, or Right, it toggles a flag to `1`. If it's `ESC`, it exits the program.
2. **`handle_keyup`**: Triggers when a key is released, resetting the corresponding flag to `0`.
3. **`handle_close`**: Triggers when the user clicks the window's red X button.
4. **`mlx_loop_hook(..., render_frame, ...)`**: Registers the `render_frame` function to be called constantly, as fast as possible.
5. **`mlx_loop()`**: Enters an infinite loop, handing control over to MiniLibX.

### 4. The Render Loop (`raycaster_3d.c`)
Once `mlx_loop` starts, `render_frame()` is called repeatedly. This is the heart of the engine and executes in this strict order:
1. **`update_player()`**: Checks the key flags (W, A, S, D, etc.). If a key is active, it modifies the player's angle (`pa`) or X/Y coordinates (`px`, `py`), updating the movement deltas (`pdx`, `pdy`).
2. **`fill_rect()`**: Wipes the previous frame by painting the entire image buffer dark grey.
3. **`calculate_rays()`**:
   - Loops 120 times to cast rays across the player's Field of View.
   - For each ray, it calls **`check_vertical_lines()`** and **`check_horizontal_lines()`** to step through the map grid and find the exact distance to the closest wall.
4. **`draw_3d_scene()`**:
   - **`draw_sky_and_floor()`**: Paints the top half of the screen ceiling color and the bottom half floor color.
   - Takes the distances calculated in `calculate_rays`, determines the height of the wall slice, and calls **`draw_strip()`** to paint vertical columns on the screen (simulating 3D perspective).
5. **`draw_map_2d()`**, **`draw_rays_2d()`**, **`draw_player_2d()`**: Overlays a 2D minimap on top of the 3D view.
6. **`mlx_put_image_to_window()`**: Finally, takes the fully constructed image buffer and pushes it to the actual application window so the user sees it.

This process repeats indefinitely, creating smooth movement and a real-time 3D rendering loop!


valgrind --leak-check=full --show-leak-kinds=all ./cub3d maps/1.cub