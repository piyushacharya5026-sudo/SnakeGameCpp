#pragma once
#include <string>

// One square (column, row) on the game board
struct Vec2i {
    int x = 0;
    int y = 0;
    bool operator==(const Vec2i& o) const { return x == o.x && y == o.y; }
};

// Movement and game settings
enum class Direction { Up, Down, Left, Right };
enum class GameMode { Classic, Target };       // Target = win immediately at 100 pts
enum class Difficulty { Easy, Medium, Hard };  // Controls how fast the snake moves
enum class GameState { Menu, Playing, Paused, Victory, GameOver };

// Saved info for one player
struct PlayerRecord {
    int id = 0;
    std::string name;
    int highScore = 0;
    int wins = 0;
    int gamesPlayed = 0;
};