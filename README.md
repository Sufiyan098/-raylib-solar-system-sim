# Solar System Simulation Project

## Overview

This project implements a realistic solar system simulation in C using SDL2 for graphics. It models the motion of planets around the Sun based on real astronomical data and physics principles.

## Physics and Math Concepts

- **Gravitational Force**: Planets orbit due to gravitational attraction from the Sun.
- **Orbital Motion**: Circular orbits with speeds proportional to 1/√distance.
- **Kepler's Laws**: Incorporated through realistic orbital periods and distances.
- **Trigonometry**: Position calculations using sine and cosine.

## Features

- Real astronomical data for 8 planets
- Continuous animation with time scaling
- Visual representation with different colors and sizes
- Smooth 60 FPS animation

## Requirements

- GCC compiler
- SDL2 library
- Windows OS

## Installation

1. Install Chocolatey (if not already installed):
   ```
   Set-ExecutionPolicy Bypass -Scope Process -Force; [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072; iex ((New-Object System.Net.WebClient).DownloadString('https://chocolatey.org/install.ps1'))
   ```

2. Install SDL2:
   ```
   choco install sdl2
   ```

## Building

Use the provided Makefile:

```
make
```

Or compile manually:

```
gcc -Wall -Wextra -o solar.exe main.c -lSDL2 -lSDL2main -lm
```

## Running

```
./solar.exe
```

Close the window to exit.

## Data Sources

Planetary data sourced from NASA planetary fact sheets.

## Educational Value

Demonstrates application of physics, mathematics, and programming to simulate real-world phenomena.