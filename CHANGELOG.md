# Changelog

All notable changes to this project are documented in this file.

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