# Centipede

A C++20 recreation of the arcade game Centipede, developed for the ELEN3009
Software Development II course project.

## Team

- Msindisi Maphosa — 2378598
- Asanda Qwabe — 2820323

## Game overview

The player controls a Blaster in the lower part of the playfield. The goal is
to eliminate all Centipede segments while avoiding enemy contact.

A Centipede travels horizontally, reverses direction when it reaches an edge
or mushroom, and moves down one row. When a segment is shot, it becomes a
mushroom. Shooting an interior segment can split the remaining Centipede into
two independent Centipedes.

The game is won when no Centipede segments remain. The player loses when all
lives have been used.

## Features

- Four-direction Blaster movement constrained to the bottom play area.
- Laser shots with collision handling for Centipedes, mushrooms, Spiders, and
  DDT bombs.
- Centipede segment removal, splitting, obstacle turns, lower-screen
  containment, and poisonous-mushroom dives.
- Mushrooms that require four hits to destroy, with visible progressive damage.
- Spiders that move through the Blaster area and remove a life on contact.
- Scorpions that move above the Blaster area and poison mushrooms they touch.
- Poisoned mushrooms with a visible glow.
- Stationary DDT bombs that explode when shot and affect nearby enemies and
  mushrooms.
- Score, lives, pause, restart, win, and loss screens.
- Doxygen-generated API documentation.

## Controls

| Key | Action |
| --- | --- |
| Left / Right arrows | Move the Blaster horizontally |
| Up / Down arrows | Move the Blaster vertically within the lower play area |
| Space | Fire a laser shot |
| P | Pause or resume the game |
| R | Reset the Blaster to its starting position |
| Enter | Start the game or begin a new game after winning or losing |

## Build and run

The project uses CMake. Raylib, raylib-cpp, and doctest are fetched
automatically when they are not already available.

From the repository root in PowerShell:

```powershell
cmake -S . -B build
cmake --build build --target game
.\bin\game.exe

```

## Test

Build and execute the automated tests from the repository root:

```powershell
cmake --build build --target tests
.\bin\tests.exe
```

## Generate HTML documentation

Doxygen 1.17 or newer generates the API reference and renders `architecture.md`,
including the Mermaid diagrams:

```powershell
cmake --build build --target doxygen_docs
Start-Process .\doxygen\html\index.html
```

## Run from the `bin` directory

The resource loaders support execution from either the repository root or `bin`:

```powershell
Set-Location bin
.\game.exe
```