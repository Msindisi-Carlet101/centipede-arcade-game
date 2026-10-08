# Changelog

All notable changes to this project are documented in this file.

## [4.0.0] - Unreleased

### Added

- Pixel-art rendering for the Blaster, laser shots, enemies, and mushrooms.
- Direction-aware Centipede and Spider sprites.
- An illustrated start screen and Silkscreen arcade font across the interface.
- A deterministic galaxy starfield behind every game state.
- Persistent top-five high scores with initials entry after a win or loss.
- Doxygen architecture diagrams for the domain model, laser-hit sequence, and
  Centipede movement decisions.

### Changed

- Gameplay entity sizes were scaled to improve visibility.
- Centipedes now climb upward after reaching the bottom boundary.
- The HUD presents score and lives in dedicated panels.
- Resource loading supports launching the executable from the repository root
  or the `bin` directory.

### Fixed

- Mushroom layout loading when the game is launched from `bin`.

## [3.0.0] - 2026-09-24

### Added

- Laser shots, segment collision handling, and Centipede splitting.
- Train-style Centipede movement with obstacle-based turns.
- Mushroom obstacles loaded from a fixed layout, including four-hit destruction.
- Score and lives tracking, win/loss screens, and restart support.
- A moving Spider enemy that can be hit by laser shots.
- Unit coverage for Centipede and Spider movement and collision behaviour.

### Changed

- The game loop now coordinates Centipedes, shots, mushrooms, score, lives,
and the Spider during gameplay.