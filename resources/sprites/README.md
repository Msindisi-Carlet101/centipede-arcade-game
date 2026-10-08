# Game sprites

This folder contains the original pixel-art sprites used by the game. They are
loaded with a working-directory fallback so that `bin/game.exe` can be launched
either from the project root or from the `bin` directory.

The collision system continues to use each entity's existing rectangular bounds;
the sprites affect drawing only.
