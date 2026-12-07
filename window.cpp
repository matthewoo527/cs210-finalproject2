#include "game.h"
#include <raylib.h>

int main() {
    InitWindow(460, 550, "Space Invader");
    SetTargetFPS(60);
    Game game;
    double nextStep = GetTime();
    int move = 0;
    bool fire = false;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) move = -1;
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) move = 1;
        fire = fire || IsKeyPressed(KEY_SPACE);
        if (GetTime() >= nextStep) {
            if (!move) {
                move = int(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
                     - int(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));
            }
            game.step(move, fire || IsKeyDown(KEY_SPACE));
            nextStep = GetTime() + 0.18;
            move = 0;
            fire = false;
        }
        BeginDrawing();
        ClearBackground(Color{15, 24, 38, 255});
        DrawText("SPACE INVADER", 22, 14, 28, RAYWHITE);
        DrawText(TextFormat("Wave %i     Score %i     Health %i", game.wave(),
                            game.score(), game.health()), 22, 55, 20, SKYBLUE);
        auto board = game.board();
        for (int y = 0; y < Game::height; ++y) {
            for (int x = 0; x < Game::width; ++x) {
                int cx = 46 + x * 46, cy = 106 + y * 46;
                switch (board[y][x]) {
                    case 'A':
                        DrawTriangle({float(cx),float(cy-15)}, {float(cx-16),float(cy+12)},
                                     {float(cx+16),float(cy+12)}, SKYBLUE);
                        break;
                    case 'D':
                        DrawPoly({float(cx),float(cy)}, 6, 16, 0, ORANGE);
                        DrawCircle(cx, cy, 5, DARKGRAY);
                        break;
                    case '|': DrawRectangle(cx-2, cy-9, 4, 18, LIME); break;
                    default: DrawPixel(cx, cy, GRAY);
                }
            }
        }
        if (game.over()) DrawText("GAME OVER", 140, 250, 30, RED);
        DrawText("A/D or arrows: move    Space: fire    Esc: exit", 20, 517, 16, RAYWHITE);
        EndDrawing();
    }
    CloseWindow();
}
