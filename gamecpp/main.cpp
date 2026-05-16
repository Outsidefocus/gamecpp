//
// Created by Drilldrop on 01/02/2026.
//

#include "Game.h"
#include <iostream>

int main() {
    std::cout << "=== NEED FOR SPEED: CONSOLE EDITION ===\n";
    std::cout << "1. Start Race\n";
    std::cout << "2. Car Selection\n";
    std::cout << "3. Instructions\n";
    std::cout << "4. Exit\n";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        Game game;
        game.start();
    }
    else if (choice == 2) {
        std::cout << "\nAvailable Cars:\n";
        std::cout << "1. Muscle Car (High speed, poor handling)\n";
        std::cout << "2. Sports Car (Balanced)\n";
        std::cout << "3. Hyper Car (Extreme speed, excellent handling)\n";
    }
    else if (choice == 3) {
        std::cout << "\n=== CONTROLS ===\n";
        std::cout << "W - Accelerate\n";
        std::cout << "S - Brake\n";
        std::cout << "A/D - Change Lane\n";
        std::cout << "N - Nitro Boost\n";
        std::cout << "ESC - Quit\n";
    }

    std::cout << "\nThanks for playing!\n";
    return 0;
}