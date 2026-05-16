#ifndef OPPONENT_H
#define OPPONENT_H

#include "Car.h"
#include "Track.h"
#include <string>

class Opponent {
private:
    std::string name;
    Car car;
    double aggression; // 0.0 to 1.0
    double skill;      // 0.0 to 1.0
    
    // AI behavior
    bool isBlocking;
    double nextLaneChangeTime;
    double nextSpeedChangeTime;
    
public:
    explicit Opponent(std::string name = "AI Racer",
             int maxSpeed = 300, int acceleration = 35, 
             int handling = 75, int nitro = 3);
    
    std::string getName() const { return name; }
    double getPosition() const { return car.getPosition(); }
    int getLane() const { return car.getLane(); }
    
    void update(double deltaTime, const Track& track);
    void reset();
    
    // AI methods
    void decideAction(const Track& track, const Car* player = nullptr);
    void avoidObstacle(const Track& track);
    void overtakeIfPossible();
    
private:
    double getIdealSpeedForSegment(const std::string& segment) const;
};

#endif