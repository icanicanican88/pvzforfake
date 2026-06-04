#pragma once
#include "Plant.hpp"
#include "../../Core/Constants.hpp"

class Peashooter : public Plant {
public:
    Peashooter(int row, int col, Vector3 pos) 
        : Plant(row, col, pos, GameConfig::Balance::PEASHOOTER_HP) {}

    void Update(float deltaTime) override {
        m_animTime += deltaTime;
    }

    GameConfig::PlantType GetType() const override { 
        return GameConfig::PlantType::PEASHOOTER; 
    }
};