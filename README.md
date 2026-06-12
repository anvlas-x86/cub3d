*This project has been created as part of the 42 curriculum by **adanilov**, **anvlasov***

## Description.
This project is inspired by the world-famous Wolfenstein 3D, which is widely considered the first first-person shooter (FPS) ever created.

The core philosophy of the project is implementing a pseudo-3D rendering loop utilizing a technique known as raycasting. The application allows users to change floor and ceiling colors, apply custom textures based on wall orientation (North, South, East, West), and modify the window dimensions.

## Instructions

### 1. Clone the Repository

First, to do anything with the project, you need to download it.
Open your terminal and clone the repository:
```
git clone git@vogsphere.42warsaw.pl:vogsphere/intra-uuid-b3a59349-a9cd-4ee4-aae9-0748ec97e72b-7365580-adanilov cub3D-adav
```
It should create the **cub3D-adav** folder inside your directory.

### 2. Compilation
Navigate into the project folder:
```
cd cub3D-adav
```
and compile the executable
```
make
```
The Makefile will automatically download the required libft and minilibx libraries and generate the cub3D executable.

### 3. Running the game

>Game runs on Linux.

To start magic happen, just type into the terminal executable file with random good map:
```
./cub3D maps/good/subject.cub
```
> Note: The maps/ directory is split into good/ and bad/ folders for testing purposes. To properly test and play the game, make sure to load maps from the good/ directory.

### 4. Customizing Window Size
If you want to change a window size, you can do it just by change **WIN_W** and **WIN_H** variables inside *cub3d.h* header file:
```
/* Window size */
# define WIN_W 1024
# define WIN_H 728
```

## Resources
- A [Video tutorial](https://www.youtube.com/watch?v=gYRrGTC7GtA) to understand the principles of raycasting.
- A documentation about raycasting from [42 docs](https://harm-smits.github.io/42docs/projects/cub3d)
- [Gemini](https://gemini.google.com/app) and [Anti Gravity](https://antigravity.google/) were used for:
    - Assisting with the mathematical logic and implementation details of the raycasting engine.
    - Helping to create the automated tester script.
	- Helping to build the RGB converter and input checker.
	- Exploring different algorithms and solutions for validating map walls.
	- Generating custom textures.
	- Debugging and optimizing performance-critical sections of the code.