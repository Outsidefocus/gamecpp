//
// Created by Drilldrop on 01/02/2026.
//
#ifndef TRACK_H
#define TRACK_H

#include "Car.h"
#include "Opponent.h"
#include <vector>
#include <string>

class Track {
private:
    std::string name;
    double length; // in meters
    int difficulty;
    std::vector<std::string> segments;

    // Track features
    std::vector<std::pair<double, int>> obstacles; // position, lane
    std::vector<std::pair<double, int>> powerUps;  // position, type

public:
    explicit Track(std::string name = "Default Track", double length = 5000, int difficulty = 1);

    std::string getName() const { return name; }
    double getLength() const { return length; }

    void generateTrack();
    void render(const Car& player, const std::vector<Opponent>& opponents) const;
    bool checkCollision(int lane, double position) const;

    // Add features
    void addObstacle(double position, int lane);
    void addPowerUp(double position, int type);

private:
    void drawTrackSection(double startPos, double endPos,
                         const Car& player,
                         const std::vector<Opponent>& opponents) const;
};

#endif