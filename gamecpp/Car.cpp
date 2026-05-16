//
// Created by Drilldrop on 01/02/2026.
//

#include "Car.h"
#include <iostream>
#include <algorithm>
#include <utility>

Car::Car(std::string name, std::string model, const int maxSpeed,
         const int acceleration, const int handling, const int nitro)
    : name(std::move(name)), model(std::move(model)), maxSpeed(maxSpeed),
      acceleration(acceleration), handling(handling),
      nitroCapacity(nitro), currentSpeed(0), position(0),
      currentLane(1), nitroRemaining(nitro), damaged(false),
      damageLevel(0) {}

// Getters
std::string Car::getName() const { return name; }
std::string Car::getModel() const { return model; }
int Car::getMaxSpeed() const { return maxSpeed; }
double Car::getCurrentSpeed() const { return currentSpeed; }
double Car::getPosition() const { return position; }
int Car::getLane() const { return currentLane; }
int Car::getNitroRemaining() const { return nitroRemaining; }
bool Car::isDamaged() const { return damaged; }

// Car control methods
void Car::accelerate() {
    if (damaged) {
        currentSpeed = std::min(currentSpeed + acceleration * 0.3,
                               static_cast<double>(maxSpeed * (1.0 - damageLevel)));
    } else {
        currentSpeed = std::min(currentSpeed + acceleration * 0.5,
                               static_cast<double>(maxSpeed));
    }
}

void Car::brake() {
    currentSpeed = std::max(currentSpeed - acceleration * 0.8, 0.0);
}

void Car::coast() {
    if (currentSpeed > 0) {
        currentSpeed *= 0.98; // Natural deceleration
    }
}

void Car::useNitro() {
    if (nitroRemaining > 0) {
        currentSpeed = std::min(currentSpeed + 80.0,
                               static_cast<double>(maxSpeed * 1.5));
        nitroRemaining--;
    }
}

void Car::changeLane(int direction) {
    int newLane = currentLane + direction;
    if (newLane >= 0 && newLane <= 2) {
        currentLane = newLane;
        // Slight speed reduction during lane change
        currentSpeed *= 0.95;
    }
}

void Car::updatePosition(double deltaTime) {
    position += currentSpeed * deltaTime * 0.1;
}

void Car::applyDamage(double amount) {
    damageLevel += amount;
    if (damageLevel > 0.3) {
        damaged = true;
    }
    currentSpeed *= (1.0 - amount * 0.5);
}

void Car::repair() {
    damageLevel = 0;
    damaged = false;
}

void Car::reset() {
    currentSpeed = 0;
    position = 0;
    currentLane = 1;
    nitroRemaining = nitroCapacity;
    damaged = false;
    damageLevel = 0;
}

void Car::displayStats() const {
    std::cout << "\n=== CAR STATS ===\n";
    std::cout << "Model: " << name << " - " << model << "\n";
    std::cout << "Speed: " << static_cast<int>(currentSpeed) << " km/h";
    std::cout << " / Max: " << maxSpeed << " km/h\n";
    std::cout << "Lane: " << (currentLane == 0 ? "Left" :
                             currentLane == 1 ? "Middle" : "Right") << "\n";
    std::cout << "Nitro: " << nitroRemaining << " / " << nitroCapacity << "\n";
    if (damaged) {
        std::cout << "DAMAGE: " << static_cast<int>(damageLevel * 100) << "%\n";
    }
    std::cout << "================\n";
}