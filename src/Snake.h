#pragma once
#include <deque>
#include "Types.h"

// Blueprint for the Snake class (what it can do, not the full recipe)
class Snake {
public:
    Snake(int startX = 10, int startY = 10, Direction startDir = Direction::Right);

    void reset(int startX, int startY, Direction startDir); // Put snake back to start
    void queueDirection(Direction newDir);                  // Save next turn (no U-turn)
    void step(bool grow);                                   // Move 1 square; keep tail if growing
    bool hitsWall(int gridW, int gridH) const;              // True if outside the board
    bool hitsSelf() const;                                  // True if head touches body
    bool occupies(Vec2i pos) const;                         // True if snake covers this square

    Vec2i head() const { return segments_.front(); }
    const std::deque<Vec2i>& segments() const { return segments_; }
    Direction direction() const { return dir_; }

private:
    std::deque<Vec2i> segments_;          // Front = head, back = tail
    Direction dir_;                       // Current moving direction
    Direction pendingDir_;                // Direction waiting for the next step
    bool dirLocked_ = false;              // Allows only 1 turn per movement step

    static bool isOpposite(Direction a, Direction b); // Checks for 180-degree turns
};