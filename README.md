# Enchanted Labyrinth

A maze exploration game built with C++ and SFML.

## Description

Navigate through a dynamically generated maze, collect items, battle enemies, and find your way to the exit. The game features:
- Procedurally generated mazes using recursive backtracking
- AVL tree-based item and enemy management
- Inventory system with consumable items
- Real-time combat mechanics
- Shortest path visualization using BFS

## Requirements

- C++ compiler (C++11 or higher)
- SFML 2.5 or higher

## Prerequisites

Install the required packages on Ubuntu/Debian:

```bash
sudo apt-get install g++
sudo apt-get install libsfml-dev
```

## Building

### Using Makefile (recommended):

```bash
make
```

To clean build artifacts:
```bash
make clean
```

To rebuild from scratch:
```bash
make rebuild
```

### Manual compilation:

Compile all `.cpp` files together with SFML libraries:

```bash
g++ -std=c++11 Source.cpp Player.cpp Enemy.cpp Maze.cpp item.cpp inventory.cpp HP.cpp -o enchanted_labyrinth -lsfml-graphics -lsfml-window -lsfml-system
```

### Alternative: Step-by-step compilation:

To compile the main source file:
```bash
g++ -c Source.cpp
```

To link with SFML library:
```bash
g++ Source.o -o sfml-app -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## Running

Using the Makefile build:
```bash
./enchanted_labyrinth
```

Or if you used step-by-step compilation:
```bash
./sfml-app
```

## Controls

- **Arrow Keys**: Move player (Up/Down/Left/Right)
- **I**: Open/Close inventory
- **1-9, 0, P**: Use items from inventory slots

## Game Elements

- **Items**: Health potions, power potions, spells, weapons, and armor
- **Enemies**: Iron golems, reapers, shadows, cyclops, and wraiths
- **Health System**: Track and manage player health during combat
