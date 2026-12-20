#pragma once

#include "Utils.h"

class Food {
private:
    Vec2 position;
    float energy;
    float radius;
    bool alive = true;
    
public:
    Food(Vec2 position, float energy, float radius);
        
    Vec2 getPosition() const { return position; }
    void setPosition(Vec2 newPosition) { position = newPosition; }
    
    float getEnergy() const { return energy; }
    void setEnergy(float newEnergy) { energy = newEnergy; }

    float getRadius() const { return radius; }
    
    bool isAlive() const { return alive; }
    void die() { alive = false; }
};
