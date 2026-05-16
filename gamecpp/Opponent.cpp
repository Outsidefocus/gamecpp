#include "Opponent.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

Opponent::Opponent(std::string name, int maxSpeed, int acceleration, 
                   int handling, int nitro)
    : name(name), car(name, "AI", maxSpeed, acceleration, handling, nitro),
      aggression(0.3 + (rand() % 70) / 100.0),
      skill(0.4 + (rand() % 60) / 100.0),
      isBlocking(false), nextLaneChangeTime(0), nextSpeedChangeTime(0) {}

void Opponent::update(double deltaTime, const Track& track) {
    // AI decision-making
    decideAction(track);
    
    // Update car physics
    car.coast();
    car.accelerate(); // AI always accelerates unless decided otherwise
    car.updatePosition(deltaTime);
    
    // Update timers
    nextLaneChangeTime -= deltaTime;
    nextSpeedChangeTime -= deltaTime;
}

void Opponent::reset() {
    car.reset();
    isBlocking = false;
    nextLaneChangeTime = 0;
    nextSpeedChangeTime = 0;
}

void Opponent::decideAction(const Track& track, const Car* player) {
    // Simple AI logic
    const double randomFactor = (rand() % 100) / 100.0;
    
    // Lane change decision
    if (nextLaneChangeTime <= 0 && randomFactor < 0.1 * aggression) {
        const int direction = (rand() % 2 == 0) ? -1 : 1;
        car.changeLane(direction);
        nextLaneChangeTime = 2.0 + (rand() % 3); // 2-5 seconds until next change
    }
    
    // Speed variation
    if (nextSpeedChangeTime <= 0 && randomFactor < 0.15) {
        // Sometimes brake randomly
        if (randomFactor < 0.05) {
            car.brake();
        }
        // Sometimes use nitro
        else if (randomFactor < 0.1 && car.getNitroRemaining() > 0) {
            car.useNitro();
        }
        nextSpeedChangeTime = 1.0 + (rand() % 4); // 1-5 seconds
    }
    
    // Avoid obstacles
    avoidObstacle(track);
    
    // Overtake if player is in front and slow
    if (player && car.getPosition() < player->getPosition() + 30 &&
        car.getPosition() > player->getPosition() - 30) {
        if (player->getCurrentSpeed() < car.getCurrentSpeed() * 0.9) {
            overtakeIfPossible();
        }
    }
}

void Opponent::avoidObstacle(const Track& track) {
    // Simple obstacle avoidance - would check track obstacles here
    // This is a placeholder for actual obstacle detection
    if (rand() % 100 < 5) { // 5% chance to "detect" obstacle
        const int direction = (rand() % 2 == 0) ? -1 : 1;
        car.changeLane(direction);
    }
}

void Opponent::overtakeIfPossible() {
    if (rand() % 100 < 70 * aggression) { // Aggressive drivers overtake more
        int direction = (rand() % 2 == 0) ? -1 : 1;
        car.changeLane(direction);
        car.accelerate();
    }
}

double Opponent::getIdealSpeedForSegment(const std::string& segment) const {
    if (segment == "Straight") return car.getMaxSpeed() * 0.9;
    if (segment == "Curve Left" || segment == "Curve Right") 
        return car.getMaxSpeed() * 0.6;
    if (segment == "Chicane") return car.getMaxSpeed() * 0.5;
    if (segment == "Hill") return car.getMaxSpeed() * 0.8;
    if (segment == "Tunnel") return car.getMaxSpeed() * 0.7;
    return car.getMaxSpeed() * 0.8;
}