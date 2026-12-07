#pragma once
#include "structures.h"
#include <algorithm>
#include <array>

class Game {
public:
    static constexpr int width = 9, height = 9;
    using Board = std::array<std::array<char, width>, height>;
private:
    ShotList shots;
    SpawnQueue waiting;
    EnemyTable enemies;
    // The grid stores IDs for collision detection. The table owns enemy records.
    std::array<std::array<int, width>, height> grid{};
    int player = width / 2, points = 0, shields = 3, waveNumber = 0;
    int tick = 0, active = 0, nextId = 1;

    void startWave() {
        ++waveNumber;
        tick = 0;
        int count = std::min(2 + waveNumber, SpawnQueue::capacity);
        for (int i = 0; i < count; ++i)
            waiting.push_back({nextId++, (4 + i * 2 + waveNumber - 1) % width, 0});
    }

    void descend() {
        // Bottom first so each drone moves exactly one row.
        for (int y = height - 2; y >= 0; --y) {
            for (int x = 0; x < width; ++x) {
                int id = grid[y][x];
                if (!id) continue;
                Enemy* enemy = enemies.find(id);
                grid[y][x] = 0;
                if (++enemy->y == height - 1) {
                    enemies.remove(id);
                    --active;
                    shields = std::max(0, shields - 1);
                } else {
                    grid[y + 1][x] = id;
                }
            }
        }
    }
    void checkShots(bool moveUp) {
        ShotList::Node* first = shots.first();
        if (first == nullptr) return;

        ShotList::Node* current = first;
        do {
            Shot& shot = current->data;
            if (moveUp) shot.y--;
            if (shot.y >= 0 && hit(shot)) shot.y = -1;
            current = current->next;
        } while (current != first);

        shots.removeSpent();
    }

    bool hit(Shot shot) {
        int& id = grid[shot.y][shot.x];
        if (!id || !enemies.remove(id)) return false;
        id = 0;
        --active;
        points += 10;
        return true;
    }
public:
    Game() { startWave(); }
    int score() const { return points; }
    int health() const { return shields; }
    int wave() const { return waveNumber; }
    bool over() const { return shields == 0; }

    void step(int direction, bool fire) {
        if (over()) return;
        if (direction < 0 && player > 0) player--;
        if (direction > 0 && player < width - 1) player++;
        if (fire) shots.insertEnd({player, height - 1});
        if (tick % 3 == 0) {
            Enemy e{};
            if (waiting.pop_front(e)) {
                enemies.insert(e);
                grid[e.y][e.x] = e.id;
                ++active;
            }
        }
        // Resolve shots entering occupied cells, then drones entering shot cells.
        checkShots(true);
        if (++tick % 4 == 0) {
            descend();
            checkShots(false);
        }
        if (!over() && waiting.empty() && active == 0) startWave();
    }

    Board board() const {
        Board cells{};
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                cells[y][x] = grid[y][x] ? 'D' : '.';
        const ShotList::Node* first = shots.first();
        if (first != nullptr) {
            const ShotList::Node* current = first;
            do {
                Shot shot = current->data;
                cells[shot.y][shot.x] = '|';
                current = current->next;
            } while (current != first);
        }
        cells[height - 1][player] = 'A';
        return cells;
    }
};
