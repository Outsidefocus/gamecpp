#include "Track.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <utility>

Track::Track(std::string name, const double length, const int difficulty)
    : name(std::move(name)), length(length), difficulty(difficulty) {
    generateTrack();
}

void Track::generateTrack() {
    segments.clear();
    obstacles.clear();
    powerUps.clear();
    
    // Generate track segments

    double segmentLength = length / 10;
    for (int i = 0; i < 10; i++) {
        const std::string segmentTypes[] = {"Straight", "Curve Left", "Curve Right",
            "Chicane", "Hill", "Tunnel"};
        segments.push_back(segmentTypes[rand() % 6]);
    }
    
    // Generate obstacles
    for (int i = 0; i < difficulty * 5; i++) {
        double pos = (rand() % static_cast<int>(length * 0.8)) + length * 0.1;
        int lane = rand() % 3;
        addObstacle(pos, lane);
    }
    
    // Generate power-ups
    for (int i = 0; i < 3; i++) {
        const double pos = (rand() % static_cast<int>(length * 0.8)) + length * 0.1;
        const int type = rand() % 3; // 0: Nitro, 1: Repair, 2: Speed Boost
        addPowerUp(pos, type);
    }
}

void Track::render(const Car& player, const std::vector<Opponent>& opponents) const {
    const double playerPos = player.getPosition();
    const double viewStart = std::max(0.0, playerPos - 100);
    const double viewEnd = playerPos + 100;
    
    std::cout << "\n";
    
    // Draw 20 lines of track
    for (int line = 0; line < 20; line++) {
        const double linePos = viewStart + (viewEnd - viewStart) * line / 20;
        
        // Draw lanes
        for (int lane = 0; lane < 3; lane++) {
            char laneChar = ' ';
            
            // Check if player is here
            if (lane == player.getLane() && 
                std::abs(linePos - playerPos) < 5) {
                laneChar = 'P';
            }
            else {
                // Check if opponent is here
                for (const auto& opponent : opponents) {
                    if (lane == opponent.getLane() && 
                        std::abs(linePos - opponent.getPosition()) < 5) {
                        laneChar = 'O';
                        break;
                    }
                }
                
                // Check for obstacle
                if (laneChar == ' ') {
                    for (const auto& obstacle : obstacles) {
                        if (lane == obstacle.second && 
                            std::abs(linePos - obstacle.first) < 5) {
                            laneChar = '#';
                            break;
                        }
                    }
                }
                
                // Check for power-up
                if (laneChar == ' ') {
                    for (const auto& powerUp : powerUps) {
                        if (lane == powerUp.second && 
                            std::abs(linePos - powerUp.first) < 5) {
                            laneChar = '*';
                            break;
                        }
                    }
                }
            }
            
            // Draw lane boundaries
            if (lane == 0) std::cout << "|";
            std::cout << laneChar;
            if (lane == 2) std::cout << "|";
            else std::cout << " ";
        }
        
        // Show position marker
        if (line == 10) {
            std::cout << " <-- You";
        }
        
        std::cout << std::endl;
    }
    
    // Show track info
    std::cout << "\nTrack: " << name << " | Progress: " 
              << std::setprecision(1) << std::fixed
              << (playerPos / length * 100) << "%" << std::endl;
}

bool Track::checkCollision(const int lane, const double position) const {
    for (const auto& obstacle : obstacles) {
        if (lane == obstacle.second && 
            std::abs(position - obstacle.first) < 20) {
            return true;
        }
    }
    return false;
}

void Track::addObstacle(double position, int lane) {
    obstacles.emplace_back(position, lane);
}

void Track::addPowerUp(double position, int type) {
    powerUps.emplace_back(position, type);
}