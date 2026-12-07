#include "game.h"
#include <cstdlib>
#include <iostream>

void check(bool pass, const char* message) {
    if (!pass) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

void testShots() {
    ShotList shots;
    shots.removeSpent();
    shots.insertEnd({1, -1});
    shots.insertEnd({2, 4});
    shots.insertEnd({3, -1});
    shots.removeSpent();
    ShotList::Node* first = shots.first();
    check(first != nullptr && first->data.x == 2, "head and tail removed");
    check(first->next == first, "remaining node closes the circle");
    first->data.y = -1;
    shots.removeSpent();
    check(shots.first() == nullptr, "last node removed");
    shots.insertEnd({4, -1});
    shots.insertEnd({5, -1});
    shots.removeSpent();
    check(shots.first() == nullptr, "all nodes removed");
    std::cout << "PASS shot list\n";
}

void testQueue() {
    SpawnQueue q;
    Enemy e{};
    check(!q.pop_front(e), "empty pop");
    for (int i = 0; i < q.capacity; ++i) check(q.push_back({i,0,0}), "enqueue");
    check(!q.push_back({99,0,0}), "full queue");
    check(q.pop_front(e) && e.id == 0, "first out");
    check(q.push_back({8,0,0}), "wrap around");
    for (int i = 1; i <= 8; ++i) check(q.pop_front(e) && e.id == i, "FIFO order");
    check(q.empty(), "drained queue");
    std::cout << "PASS spawn queue\n";
}

void testTable() {
    EnemyTable table;
    for (int id : {1,6,11}) check(table.insert({id,3,0}), "insert colliding IDs");
    check(!table.insert({6,8,2}), "duplicate ID");
    check(table.remove(6) && !table.find(6), "remove middle of chain");
    check(table.find(1) && table.find(11), "other keys survive");
    check(!table.remove(6), "missing ID");
    check(table.remove(11) && table.remove(1), "remove head and tail");
    std::cout << "PASS enemy table\n";
}

void testGame() {
    Game idle;
    for (int i = 0; i < 9; ++i) idle.step(-1,false);
    check(idle.board().back().front() == 'A', "left boundary");
    for (int i = 0; i < 10; ++i) idle.step(1,false);
    check(idle.board().back().back() == 'A', "right boundary");
    for (int i = 0; i < 60; ++i) idle.step(0,false);
    check(idle.over() && idle.health() == 0 && idle.score() == 0, "missed drones end game");
    auto ended = idle.board();
    idle.step(-1,true);
    check(idle.board() == ended, "game over freezes board");

    Game defense;
    defense.step(0, true);
    check(defense.board()[0][4] == 'D' && defense.board()[7][4] == '|',
          "first spawn and first shot");
    for (int i = 0; i < 4; i++) defense.step(1, true);
    for (int i = 0; i < 10; i++) defense.step(0, false);
    check(defense.score() == 30 && defense.health() == 3 && defense.wave() == 2,
          "three hits clear wave and award 30 points");
    std::cout << "PASS gameplay\n";
}

int main() {
    testShots();
    testQueue();
    testTable();
    testGame();
}
