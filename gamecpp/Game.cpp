#include "Game.h"
#include "InputHandler.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN system("cls")
#else
#include <unistd.h>
#define CLEAR_SCREEN system("clear")
#define Sleep(x) usleep(x * 1000)
#endif

Game::Game()
    : playerCar("Lamborghini", "Aventador", 350, 45, 90, 5),
      currentTrack("City Circuit", 5000, 3),
      isRunning(false), isPaused(false), gameTime(0),
      score(0), lap(1), totalLaps(3),
      currentState(RACING) {

    // Create opponents
    opponents.emplace_back("Ferrari", 320, 40, 85, 3);
    opponents.emplace_back("Porsche", 310, 42, 88, 4);
    opponents.emplace_back("McLaren", 340, 45, 92, 3);
    opponents.emplace_back("Audi", 300, 38, 82, 5);
    opponents.emplace_back("BMW", 290, 35, 80, 4);
}

void Game::start() {
    isRunning = true;
    currentState = RACING;

    playerCar.reset();

    auto lastTime = std::chrono::high_resolution_clock::now();

    while (isRunning) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        const auto deltaTime = std::chrono::duration<double>(currentTime - lastTime).count();
        lastTime = currentTime;

        // Process input
        processInput();

        if (!isPaused && currentState == RACING) {
            // Update game state
            update(deltaTime);

            // Check collisions
            checkCollisions();

            // Check if race finished
            if (playerCar.getPosition() >= currentTrack.getLength()) {
                lap++;
                if (lap > totalLaps) {
                    finishRace();
                } else {
                    playerCar.reset();
                    // Reset position but keep lap progress
                    playerCar.getPosition() = 0;
                    score += 1000;
                }
            }
        }

        // Render
        render();

        // Frame rate control
        Sleep(50); // ~20 FPS
    }
}

void Game::processInput() {
    if (InputHandler::isKeyPressed('W') || InputHandler::isKeyPressed('w')) {
        playerCar.accelerate();
    }
    if (InputHandler::isKeyPressed('S') || InputHandler::isKeyPressed('s')) {
        playerCar.brake();
    }
    if (InputHandler::isKeyPressed('A') || InputHandler::isKeyPressed('a')) {
        playerCar.changeLane(-1);
    }
    if (InputHandler::isKeyPressed('D') || InputHandler::isKeyPressed('d')) {
        playerCar.changeLane(1);
    }
    if (InputHandler::isKeyPressed('N') || InputHandler::isKeyPressed('n')) {
        playerCar.useNitro();
    }
    if (InputHandler::isKeyPressed('P') || InputHandler::isKeyPressed('p')) {
        pause();
    }
    if (InputHandler::isKeyPressed(27)) { // ESC
        exit();
    }
}

void Game::update(double deltaTime) {
    gameTime += deltaTime;

    // Update player
    playerCar.coast();
    playerCar.updatePosition(deltaTime);

    // Update opponents
    for (auto& opponent : opponents) {
        opponent.update(deltaTime, currentTrack);
    }

    // Update score based on speed
    score += static_cast<int>(playerCar.getCurrentSpeed() * deltaTime * 0.1);
}

void Game::render() {
    CLEAR_SCREEN;

    // Display race info
    std::cout << "=== NEED FOR SPEED ===" << std::endl;
    std::cout << "Lap: " << lap << "/" << totalLaps << " | ";
    std::cout << "Time: " << std::fixed << std::setprecision(1) << gameTime << "s | ";
    std::cout << "Score: " << score << std::endl;
    std::cout << "======================" << std::endl;

    // Display track
    currentTrack.render(playerCar, opponents);

    // Display car stats
    playerCar.displayStats();

    // Display controls
    std::cout << "\nCONTROLS: W-加速 S-刹车 A/D-变道 N-氮气 P-暂停 ESC-退出" << std::endl;

    if (isPaused) {
        std::cout << "\n=== GAME PAUSED ===" << std::endl;
        std::cout << "Press P to resume" << std::endl;
    }

    if (currentState == CRASHED) {
        std::cout << "\n!!! CRASH !!!" << std::endl;
        std::cout << "Your car is damaged!" << std::endl;
    }

    if (currentState == FINISHED) {
        std::cout << "\n=== RACE FINISHED ===" << std::endl;
        std::cout << "Final Score: " << score << std::endl;
        std::cout << "Total Time: " << gameTime << " seconds" << std::endl;
        std::cout << "=====================" << std::endl;
    }
}

void Game::checkCollisions() {
    // Check collision with opponents
    for (auto& opponent : opponents) {
        double distance = std::abs(playerCar.getPosition() - opponent.getPosition());
        if (distance < 50 && playerCar.getLane() == opponent.getLane()) {
            handleCrash();
            break;
        }
    }

    // Check collision with track boundaries
    if (currentTrack.checkCollision(playerCar.getLane(), playerCar.getPosition())) {
        handleCrash();
    }
}

void Game::handleCrash() {
    currentState = CRASHED;
    playerCar.applyDamage(0.3);
    playerCar.brake();
    score -= 500;

    // Brief pause for crash effect
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    currentState = RACING;
}

void Game::finishRace() {
    currentState = FINISHED;
    isRunning = false;
    score += 5000; // Finish bonus
}

void Game::pause() {
    isPaused = !isPaused;
}

void Game::restart() {
    playerCar.reset();
    gameTime = 0;
    score = 0;
    lap = 1;
    currentState = RACING;

    for (auto& opponent : opponents) {
        opponent.reset();
    }
}

void Game::exit() {
    isRunning = false;
}