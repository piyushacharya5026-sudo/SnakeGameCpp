#include "raylib.h"
#include <string>
#include <vector>
#include "Types.h"
#include "Snake.h"
#include "PlayerManager.h"

namespace {
// Board and gameplay constants
constexpr int GRID_W = 20;
constexpr int GRID_H = 20;
constexpr int CELL = 28;
constexpr int BOARD_W = GRID_W * CELL;
constexpr int PANEL_W = 300;
constexpr int TARGET_SCORE = 100;
constexpr int FOOD_POINTS = 10;

// Seconds between snake steps for each difficulty
float getMoveInterval(Difficulty d) {
    if (d == Difficulty::Easy) return 0.18f;
    if (d == Difficulty::Hard) return 0.08f;
    return 0.12f; // Medium
}

// Collect every empty square on the board so food never spawns under the snake
Vec2i spawnFood(const Snake& snake) {
    std::vector<Vec2i> freeCells;
    for (int y = 0; y < GRID_H; ++y) {
        for (int x = 0; x < GRID_W; ++x) {
            Vec2i pos{x, y};
            if (!snake.occupies(pos)) {
                freeCells.push_back(pos);
            }
        }
    }

    if (freeCells.empty()) return {0, 0}; // Board is completely filled
    int idx = GetRandomValue(0, static_cast<int>(freeCells.size()) - 1);
    return freeCells[idx];
}
} // namespace

int main() {
    InitWindow(BOARD_W + PANEL_W, GRID_H * CELL, "Snake Game - C++ & raylib");
    SetTargetFPS(60);

    PlayerManager players("data/players.dat");
    int activePlayerId = players.players().empty() ? -1 : players.players().front().id;

    GameMode mode = GameMode::Target;
    Difficulty diff = Difficulty::Medium;
    GameState state = GameState::Menu;

    Snake snake(GRID_W / 2, GRID_H / 2, Direction::Right);
    Vec2i food = spawnFood(snake);
    int score = 0;
    int pendingGrowth = 0; // Extra segments to keep on upcoming steps
    float moveTimer = 0.0f;
    bool resultSaved = false; // Prevents saving the same match twice
    std::string statusMsg = "Press ENTER to Start";

    // State for renaming the currently selected player
    bool renamingPlayer = false;
    std::string renameBuffer;

    // Restart board state while keeping mode, difficulty, and active player
    auto resetMatch = [&]() {
        snake.reset(GRID_W / 2, GRID_H / 2, Direction::Right);
        food = spawnFood(snake);
        score = 0;
        pendingGrowth = 0;
        moveTimer = 0.0f;
        resultSaved = false;
    };

    while (!WindowShouldClose()) {
        // --- Player rename typing mode ---
        if (renamingPlayer) {
            int ch = GetCharPressed();
            while (ch > 0) {
                if (ch >= 32 && ch <= 126 && renameBuffer.size() < 30) {
                    renameBuffer.push_back(static_cast<char>(ch));
                }
                ch = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && !renameBuffer.empty()) {
                renameBuffer.pop_back();
            }

            if (IsKeyPressed(KEY_ESCAPE)) {
                renamingPlayer = false;
                renameBuffer.clear();
                statusMsg = "Rename cancelled";
            }

            if (IsKeyPressed(KEY_ENTER)) {
                std::string err;
                if (players.renamePlayer(activePlayerId, renameBuffer, err)) {
                    statusMsg = "Renamed to " + renameBuffer;
                } else {
                    statusMsg = err;
                }
                renamingPlayer = false;
                renameBuffer.clear();
            }
        } else {
            // --- Global controls ---
            if (IsKeyPressed(KEY_M)) {
                mode = (mode == GameMode::Classic) ? GameMode::Target : GameMode::Classic;
            }
            if (IsKeyPressed(KEY_F)) { // F = speed/difficulty (avoids clash with D = Right)
                if (diff == Difficulty::Easy) diff = Difficulty::Medium;
                else if (diff == Difficulty::Medium) diff = Difficulty::Hard;
                else diff = Difficulty::Easy;
            }
            if (IsKeyPressed(KEY_P)) {
                if (state == GameState::Playing) state = GameState::Paused;
                else if (state == GameState::Paused) state = GameState::Playing;
            }
            if (IsKeyPressed(KEY_R)) {
                resetMatch();
                state = GameState::Playing;
            }
            if (IsKeyPressed(KEY_ENTER) && state != GameState::Playing) {
                resetMatch();
                state = GameState::Playing;
            }

            // --- Simple player record shortcuts ---
            if (IsKeyPressed(KEY_N)) {
                std::string err;
                std::string name = "Player_" + std::to_string(players.players().size() + 1);
                if (players.addPlayer(name, err)) {
                    activePlayerId = players.players().back().id;
                    statusMsg = "Added " + name;
                } else {
                    statusMsg = err;
                }
            }
            if (IsKeyPressed(KEY_U) && activePlayerId != -1) {
                const PlayerRecord* current = players.findById(activePlayerId);
                if (current != nullptr) {
                    renamingPlayer = true;
                    renameBuffer = current->name;
                    statusMsg = "Type new name, ENTER to save";
                }
            }
            if (IsKeyPressed(KEY_TAB) && !players.players().empty()) {
                const auto& list = players.players();
                int idx = 0;
                for (int i = 0; i < static_cast<int>(list.size()); ++i) {
                    if (list[i].id == activePlayerId) {
                        idx = (i + 1) % static_cast<int>(list.size());
                        break;
                    }
                }
                activePlayerId = list[idx].id;
                statusMsg = "Selected " + list[idx].name;
            }
            if (IsKeyPressed(KEY_DELETE) && activePlayerId != -1) {
                if (players.deletePlayer(activePlayerId)) {
                    activePlayerId = players.players().empty() ? -1 : players.players().front().id;
                    statusMsg = "Deleted player";
                }
            }

            // --- Gameplay & fixed-step movement ---
            if (state == GameState::Playing) {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) snake.queueDirection(Direction::Up);
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) snake.queueDirection(Direction::Down);
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) snake.queueDirection(Direction::Left);
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) snake.queueDirection(Direction::Right);

                moveTimer += GetFrameTime();
                float interval = getMoveInterval(diff);

                if (moveTimer >= interval) {
                    moveTimer = 0.0f;

                    // Apply the queued turn and move first so collision uses the real head
                    bool growThisStep = (pendingGrowth > 0);
                    snake.step(growThisStep);
                    if (growThisStep) pendingGrowth -= 1;

                    if (snake.hitsWall(GRID_W, GRID_H) || snake.hitsSelf()) {
                        state = GameState::GameOver;
                    } else if (snake.head() == food) {
                        score += FOOD_POINTS;
                        pendingGrowth += 1;

                        // Target Mode: immediate victory as soon as score reaches 100
                        if (mode == GameMode::Target && score >= TARGET_SCORE) {
                            state = GameState::Victory;
                        } else {
                            food = spawnFood(snake);
                        }
                    }
                }
            }
        }

        // Save score/wins once when the round ends
        if ((state == GameState::Victory || state == GameState::GameOver) && !resultSaved) {
            if (activePlayerId != -1) {
                players.recordMatchResult(activePlayerId, score, state == GameState::Victory);
                statusMsg = "Saved to players.dat";
            }
            resultSaved = true;
        }

        // --- Drawing ---
        BeginDrawing();
        ClearBackground(DARKGRAY);

        // Checkerboard grid
        for (int y = 0; y < GRID_H; ++y) {
            for (int x = 0; x < GRID_W; ++x) {
                Color c = ((x + y) % 2 == 0) ? Color{28, 36, 54, 255} : Color{34, 44, 66, 255};
                DrawRectangle(x * CELL, y * CELL, CELL - 1, CELL - 1, c);
            }
        }

        // Food
        DrawRectangle(food.x * CELL + 4, food.y * CELL + 4, CELL - 8, CELL - 8, RED);

        // Snake (head in lime, body in green)
        const auto& segs = snake.segments();
        for (size_t i = 0; i < segs.size(); ++i) {
            Color c = (i == 0) ? LIME : GREEN;
            DrawRectangle(segs[i].x * CELL + 2, segs[i].y * CELL + 2, CELL - 4, CELL - 4, c);
        }

        // Side panel: score, mode, difficulty, and player records
        int px = BOARD_W + 16;
        DrawRectangle(BOARD_W, 0, PANEL_W, GRID_H * CELL, Color{24, 27, 34, 255});
        DrawText(TextFormat("SCORE: %d", score), px, 20, 28, RAYWHITE);
        DrawText(mode == GameMode::Target ? "MODE: Target (100)" : "MODE: Classic", px, 58, 20, SKYBLUE);

        const char* diffText = (diff == Difficulty::Easy) ? "Easy" : (diff == Difficulty::Hard) ? "Hard" : "Medium";
        DrawText(TextFormat("DIFF: %s", diffText), px, 86, 20, GOLD);

        DrawText("PLAYER RECORDS", px, 130, 20, YELLOW);
        int yPos = 160;
        for (const auto& p : players.players()) {
            if (yPos > GRID_H * CELL - 160) break;
            Color rowColor = (p.id == activePlayerId) ? LIME : LIGHTGRAY;
            DrawText(TextFormat("%d. %s | Best:%d W:%d", p.id, p.name.c_str(), p.highScore, p.wins),
                     px, yPos, 16, rowColor);
            yPos += 24;
        }

        if (renamingPlayer) {
            DrawText(TextFormat("Rename: %s_", renameBuffer.c_str()), px, GRID_H * CELL - 132, 16, YELLOW);
        }

        DrawText("ENTER: Start | P: Pause | R: Reset", px, GRID_H * CELL - 105, 15, GRAY);
        DrawText("M: Mode | F: Diff | N: Add | U: Rename", px, GRID_H * CELL - 82, 15, GRAY);
        DrawText("TAB: Switch | DEL: Remove Player", px, GRID_H * CELL - 59, 15, GRAY);
        DrawText(statusMsg.c_str(), px, GRID_H * CELL - 30, 15, RAYWHITE);

        // End/pause overlays
        if (state == GameState::Paused) DrawText("PAUSED", BOARD_W / 2 - 70, BOARD_W / 2 - 20, 40, YELLOW);
        if (state == GameState::Victory) DrawText("VICTORY (100 PTS!)", BOARD_W / 2 - 190, BOARD_W / 2 - 20, 40, LIME);
        if (state == GameState::GameOver) DrawText("GAME OVER", BOARD_W / 2 - 120, BOARD_W / 2 - 20, 40, RED);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}