#ifndef GAME_H
#define GAME_H

#include "Car.h"
#include "Track.h"
#include "Opponent.h"
#include <vector>
#include <memory>

class Game {
private:
    Car playerCar;
    std::vector<Opponent> opponents;
    Track currentTrack;

    bool isRunning;
    bool isPaused;
    double gameTime;
    int score;
    int lap;
    int totalLaps;

    // Game states
    enum GameState { RACING, CRASHED, FINISHED, PAUSED };
    GameState currentState;

    // Game methods
    void processInput();
    void update(double deltaTime);
    void render();
    void checkCollisions();
    void handleCrash();
    void finishRace();

public:
    Game();

    void start();
    void pause();
    void restart();
    void exit();

    // Getters
    bool getIsRunning() const { return isRunning; }
    int getScore() const { return score; }
    int getLap() const { return lap; }

    // Game configuration
    void setCar(const Car& car) { playerCar = car; }
    void setTrack(const Track& track) { currentTrack = track; }
};

#endif