# Centipede Architecture

![Centipede cover art](architecture-images/centipede-cover.png)

## Overview

Centipede is organised around a small game loop in `main.cpp`. The game loop
owns game state, entity collections, spawning timers, collision coordination,
score, and lives.

Gameplay classes store their own state and behaviour. `GameRenderer` coordinates
drawing without changing game state. doctest tests model behaviour without
opening a game window.

## Component diagram

```text
main.cpp (Game loop)
  ├── updates input ───────────────> Blaster
  ├── updates movement ────────────> Centipede
  ├── maintains obstacles ─────────> Mushroom
  ├── spawns and updates ──────────> Spider, Scorpion, DdtBomb
  ├── creates and updates ─────────> LaserShot
  ├── awards points / removes life ─> Score, Lives
  └── draws world and HUD ─────────> GameRenderer

Blaster, Centipede, Mushroom, Spider, Scorpion, DdtBomb, and LaserShot
all use Bounds for their movement limits, collision checks, hit checks,
or blast-radius checks.
```

## Domain model

The diagram below shows the ownership and rendering dependencies in the final game.
`GameLoop` represents the coordination code in `main.cpp`; it is not a separate C++ class.

```mermaid
classDiagram
    direction LR

    class GameLoop
    class GameRenderer
    class SpriteAssets
    class Blaster
    class Centipede
    class Mushroom
    class Spider
    class Scorpion
    class DdtBomb
    class LaserShot
    class Score
    class Lives
    class HighScores
    class Bounds

    GameLoop --> Blaster : updates
    GameLoop --> "0..*" Centipede : updates
    GameLoop --> "0..*" Mushroom : maintains
    GameLoop --> "0..*" LaserShot : creates
    GameLoop --> "0..*" DdtBomb : maintains
    GameLoop --> "0..1" Spider : spawns
    GameLoop --> "0..1" Scorpion : spawns
    GameLoop --> Score : updates
    GameLoop --> Lives : updates
    GameLoop --> HighScores : loads and saves
    GameLoop --> GameRenderer : calls

    GameRenderer *-- SpriteAssets : owns
    GameRenderer ..> Blaster : draws
    GameRenderer ..> Centipede : draws
    GameRenderer ..> Mushroom : draws
    GameRenderer ..> Spider : draws
    GameRenderer ..> Scorpion : draws
    GameRenderer ..> DdtBomb : draws
    GameRenderer ..> LaserShot : draws

    Blaster ..> Bounds : uses
    Centipede ..> Bounds : uses
    Mushroom ..> Bounds : uses
    Spider ..> Bounds : uses
    Scorpion ..> Bounds : uses
    DdtBomb ..> Bounds : uses
    LaserShot ..> Bounds : uses
```

## Core classes

### Game coordination

`main.cpp` owns the game state machine:

- `kStartScreen` displays the controls before play begins.
- `kPlaying` processes input, updates entities, resolves collisions, and checks
  win or loss conditions.
- `kPaused` stops updates while still drawing the current game world.
- `kWon` and `kLost` display the result and allow a restart.

The game loop maintains collections of Centipedes, mushrooms, laser shots, and
DDT bombs. It also owns optional Spider and Scorpion instances because those
enemies are spawned periodically.

### Player and projectiles

`Blaster` stores its current and starting positions, dimensions, and speed. It
moves in two dimensions but clamps its complete rectangle to the lower play
area.

`LaserShot` stores its bounds and active state. The game loop removes inactive
shots after collision handling.

### Enemies and obstacles

`Centipede` stores an ordered sequence of segments. It supports horizontal
movement, obstacle turns, upward returns from the bottom boundary, splitting after segment hits, poisonous-mushroom dives, and blast elimination.

`Mushroom` is a stationary obstacle. It tracks four damage stages, becomes
poisonous when touched by a Scorpion, and visually shows progressive damage.

`Spider` moves inside the Blaster area. `Scorpion` moves horizontally above
that area and poisons mushrooms it touches. `DdtBomb` is stationary until a
laser shot triggers its blast radius.

### Supporting value types

`Bounds` represents an axis-aligned rectangle. The shared `Overlaps` function
keeps collision logic consistent across player, enemy, projectile, mushroom,
and bomb interactions.

`Score` owns score accumulation and reset behaviour. `Lives` owns the number
of remaining lives and reset behaviour.

## Update and collision flow

During the playing state, the game loop:

1. Reads Blaster input and optionally creates a laser shot.
2. Updates shots, enemies, bombs, and Centipedes.
3. Resolves Blaster contact with Centipedes or the active Spider.
4. Resolves shot collisions with DDT bombs, Centipedes, mushrooms, and Spiders.
5. Removes inactive shots and destroyed objects.
6. Checks whether all Centipedes have been eliminated.
7. Asks `GameRenderer` to draw the world and HUD.

This order handles a life-loss collision before ordinary shot scoring for that
frame.

## Laser-hit sequence

The following interaction shows how the game coordinates a player shot that hits a Centipede segment.

```mermaid
sequenceDiagram
    participant Player
    participant GameLoop as main.cpp
    participant Shot as LaserShot
    participant Centipede
    participant Mushroom
    participant Score
    participant Renderer as GameRenderer

    Player->>GameLoop: presses Space
    GameLoop->>Shot: creates an active shot
    GameLoop->>Shot: updates shot position
    GameLoop->>Centipede: resolves shot collision

    alt shot hits a Centipede segment
        Centipede-->>GameLoop: reports removed segment and remaining chains
        GameLoop->>Mushroom: creates obstacle at hit position
        GameLoop->>Score: awards points
    end

    GameLoop->>Renderer: draws updated world and HUD
```

## Centipede movement decision flow

This flowchart summarizes the movement decision for a Centipede during gameplay. It focuses on turning, descent, and poison-dive behaviour rather than the entire game loop.

```mermaid
flowchart TD
    A[Update Centipede] --> B{Reached an edge or a mushroom?}

    B -- No --> C[Continue horizontal movement]
    B -- Yes --> D[Reverse horizontal direction]
    D --> E[Descend by one row]

    C --> F{Poisoned mushroom encountered?}
    E --> F

    F -- Yes --> G[Enter poison-dive movement]
    F -- No --> H[Continue normal movement]

    G --> I{Reached the lower playfield limit?}
    I -- Yes --> J[Resume normal movement]
    I -- No --> H

    J --> H
    H --> K[Continue with the next update]
```

## Testing strategy

Unit tests focus on deterministic model behaviour:

- `Bounds` overlap rules;
- Blaster movement and boundary clamping;
- Centipede turns, splitting, poison dives, containment, and blast removal;
- Mushroom damage, destruction, poisoning, and damage levels;
- Spider and Scorpion movement;
- DDT bomb state and blast-radius behaviour;
- score and lives state changes.

Rendering is verified through manual play-testing because drawing produces
visible output rather than a simple deterministic value.

## Design decisions

The project uses small classes with focused responsibilities rather than one
large game object. `GameRenderer` keeps repeated rendering sequences out of
`main.cpp`, while the game loop remains responsible for coordination. `Bounds`
avoids duplicated collision calculations and makes object interactions explicit.