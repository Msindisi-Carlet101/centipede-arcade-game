#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Blaster.h"

TEST_CASE("Blaster moves left when given a direction of -1")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(-1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 194);
}

TEST_CASE("Blaster moves right when given a direction of +1")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 206);
}

TEST_CASE("Blaster's position remains unchanged when given a direction of 0")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(0, screen_width);

    // Assert
    CHECK(blaster.GetX() == 200);
}

TEST_CASE("Blaster's position remains unchanged when trying to move beyond the left edge of the screen")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(0, 700, 50, 25, 6); // place blaster at the left edge of the screen

    // Act
    blaster.Move(-1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 0);
}

TEST_CASE("Blaster's position remains unchanged when trying to move beyond the right edge of the screen")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(screen_width - 50, 700, 50, 25, 6); // place blaster at the right edge of the screen

    // Act
    blaster.Move(1, screen_width);

    // Assert
    CHECK(blaster.GetX() == screen_width - 50);
}

TEST_CASE("Reset restores the blaster to its starting position after it has moved")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);
    blaster.Move(-1, screen_width);
    blaster.Move(-1, screen_width);

    // Act
    blaster.Reset();

    // Assert
    CHECK(blaster.GetX() == 200);
    CHECK(blaster.GetY() == 700);
}
