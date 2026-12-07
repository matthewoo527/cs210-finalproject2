#include "game.h"
#include <iostream>
#include <string>

int main() {
    Game game;
    std::cout << "SPACE INVADER\nDefend Earth from waves of alien invaders.\n"
              << "A = ship, D = invader, | = shot\n"
              << "a/d move, f fire, Enter wait, q quit. Combine movement and fire with af or df.\n";
    std::string input;
    while (true) {
        std::cout << "\nWave " << game.wave() << "   Score " << game.score()
                  << "   Health " << game.health() << '\n';
        for (const auto& row : game.board()) {
            for (char cell : row) std::cout << cell << ' ';
            std::cout << '\n';
        }
        if (game.over()) {
            std::cout << "Game over. Final score: " << game.score() << '\n';
            break;
        }
        std::cout << "> ";
        if (!std::getline(std::cin, input) || input == "q") break;
        if (input != "" && input != "f" && input != "a" && input != "d"
            && input != "af" && input != "df") {
            std::cout << "Use a, d, f, af, df, Enter, or q.\n";
            continue;
        }
        int move = 0;
        if (input.find('a') != std::string::npos) move = -1;
        if (input.find('d') != std::string::npos) move = 1;
        game.step(move, input.find('f') != std::string::npos);
    }
}
