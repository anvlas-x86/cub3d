*This project has been created as part of the 42 curriculum by **adanilov**, **anvlasov***

## Description.

This project is inspired by the world-famous Wolfenstein 3D game, which is considered the first FPS ever created.
A philosophy of the project is mirroring a 3D rendering loop, which professionals calls **ray-casting**.
A project enable to change colors of the floor and ceiling, change textures to different coordinates and change a window size.

## Instructions

First, to do anything with the project, you need to download it.
Open your terminal and clone the repository:
```
git clone git@vogsphere.42warsaw.pl:vogsphere/intra-uuid-b3a59349-a9cd-4ee4-aae9-0748ec97e72b-7365580-adanilov cub3D-adav
```
It should create the **cub3D-adav** folder inside your directory.
After cloning, open it and type into the terminal:
```
make
```
It will download libft and minilibx libraries and create executable file.

To start magic happen, just type into the terminal executable file with random good map:
```
./cub3D maps/good/subject.cub
```
*good* and *bad* folders inside *map* just used for testing. Of course, for be able to play, open maps from *good* directory.

If you want to change a window size, you can do it just by change **WIN_W** and **WIN_H** variables inside *cub3d.h* header file:
```
/* Window size */
# define WIN_W 1024
# define WIN_H 728
```

## Resources
- A [Tutorial](https://www.youtube.com/watch?v=gYRrGTC7GtA) to understand raycasting.
