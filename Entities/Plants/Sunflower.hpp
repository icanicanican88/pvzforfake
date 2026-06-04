#pragma once
#include "Plant.hpp"
#include "../../Core/Constants.hpp"

class Sunflower : public Plant {
public:
    Sunflower(int row, int col, Vector3 pos) 
        : Plant(row, col, pos, GameConfig::Balance::SUNFLOWER_HP) {}

    void Update(float deltaTime) override {
        m_animTime += deltaTime;
        m_produceTimer += deltaTime;
        if (m_produceTimer >= GameConfig::Balance::SUNFLOWER_PRODUCE_RATE) {
            m_produceTimer = 0.0f;
        }
    }

    GameConfig::PlantType GetType() const override { 
        return GameConfig::PlantType::SUNFLOWER; 
    }

private:
    float m_produceTimer{0.0f};
};