### Escape Game - Using C language

#### 

#### 

#### Overview



This is a maze game written in C. This game have walls, traps, water, and a goal. When the player touch trap, start water spreading. The goal is this game is reach goal(G) before without touching water



#### File structure



|- main.c : Contains the main game loop, handles user input, and controls win and loss



|- map.c/map.h : Read the map, printing the map with colors, and freeing allocated memory



|- PlayerMove.c/PlayerMove.h : Handles player movement in four directions.



|- FloodFill.c/FloodFill.h : This implements water spreading when player touch the trap. I used brute force method for water spreading



|- linkedlist.c/linkedlist.h : This implements undo feature.(If user want come back)



|- terminal.c/terminal.h : This implements give inputs without press enter



|- color.c/color.h : Adds background colors to elements of the map



#### Features



* Dynamic 2D character map using memory allocation.
* Player movement using keyboard input.
* ASCII-based game interface with terminal background colors.
* Trap activation and trapdoor removal.
* Four-directional water spreading using a flood-fill algorithm.
* Undo functionality implemented using a generic linked list.
* File-based map initialization.
* Memory management and C89 compatibility.



Compile the program using the Makefile: make

Run the game by providing a map text file: ./escape map.txt



#### Game Controls



**Key**           **Action**

w             Move up

s             Move down

a             Move left

d             Move right

u             Undo the previous move



#### Technologies Used

* C (C89)
* Unix/Linux Terminal
* Makefile
* Dynamic Memory Allocation
* File I/O
* Generic Linked Lists
* Flood-Fill Algorithm

