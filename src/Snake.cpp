#include "Snake.h"

Snake::Snake(int startX, int startY, Direction startDir) {
    reset(startX, startY, startDir);
}

void Snake::reset(int startX, int startY, Direction startDir) {
    segments_.clear();
    // Create a 3-block snake going left from the head
    segments_.push_back({startX, startY});
    segments_.push_back({startX - 1, startY});
    segments_.push_back({startX - 2, startY});
    dir_ = startDir;
    pendingDir_ = startDir;
    dirLocked_ = false;
}

bool Snake::isOpposite(Direction a, Direction b) {
    return (a == Direction::Up && b == Direction::Down) ||
           (a == Direction::Down && b == Direction::Up) ||
           (a == Direction::Left && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left);
}

void Snake::queueDirection(Direction newDir) {
    if (dirLocked_) return; // Ignore extra taps until the snake moves once
    Direction base = (pendingDir_ != dir_) ? pendingDir_ : dir_;
    if (!isOpposite(base, newDir)) {
        pendingDir_ = newDir;
        dirLocked_ = true;
    }
}

void Snake::step(bool grow) {
    dir_ = pendingDir_;
    Vec2i next = head();

    // Compute the next head square
    switch (dir_) {
        case Direction::Up:    next.y -= 1; break;
        case Direction::Down:  next.y += 1; break;
        case Direction::Left:  next.x -= 1; break;
        case Direction::Right: next.x += 1; break;
    }

    segments_.push_front(next);         // Add new head
    if (!grow) segments_.pop_back();    // Remove tail unless food was eaten
    dirLocked_ = false;                 // Unlock turning for the next step
}

bool Snake::hitsWall(int gridW, int gridH) const {
    Vec2i h = head();
    return h.x < 0 || h.y < 0 || h.x >= gridW || h.y >= gridH;
}

bool Snake::hitsSelf() const {
    Vec2i h = head();
    for (size_t i = 1; i < segments_.size(); ++i) {
        if (segments_[i] == h) return true;
    }
    return false;
}

bool Snake::occupies(Vec2i pos) const {
    for (const auto& s : segments_) {
        if (s == pos) return true;
    }
    return false;
}