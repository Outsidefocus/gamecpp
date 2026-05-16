#ifndef CAR_H
#define CAR_H

#include <string>

class Car {
private:
    std::string name;
    std::string model;
    int maxSpeed;
    int acceleration;
    int handling;
    int nitroCapacity;
    
    // Current state
    double currentSpeed;
    double position;
    int currentLane; // 0: left, 1: middle, 2: right
    int nitroRemaining;
    bool damaged;
    double damageLevel;
    
public:
    explicit Car(std::string name = "Default", std::string model = "Generic",
         int maxSpeed = 200, int acceleration = 30, 
         int handling = 50, int nitro = 3);
    
    // Getters
    std::string getName() const;
    std::string getModel() const;
    int getMaxSpeed() const;
    double getCurrentSpeed() const;
    double getPosition() const;
    int getLane() const;
    int getNitroRemaining() const;
    bool isDamaged() const;
    
    // Car control
    void accelerate();
    void brake();
    void coast();
    void useNitro();
    void changeLane(int direction); // -1: left, 1: right
    void updatePosition(double deltaTime);
    
    // Damage system
    void applyDamage(double amount);
    void repair();
    
    // Reset for new race
    void reset();
    
    // Display info
    void displayStats() const;
};

#endif