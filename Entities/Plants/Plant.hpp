#pragma once
#include <raylib.h>
#include "../../Core/Constants.hpp"

class Plant {
public:
    Plant(int row, int col, Vector3 worldPos, int health) 
        : m_row(row), m_col(col), m_worldPos(worldPos), m_health(health) {}
    
    virtual ~Plant() = default;

    virtual void Update(float deltaTime) = 0;
    virtual GameConfig::PlantType GetType() const = 0;
    
    [[nodiscard]] Vector3 GetWorldPosition() const { return m_worldPos; }
    [[nodiscard]] float GetAnimTime() const { return m_animTime; }

protected:
    int m_row, m_col;
    Vector3 m_worldPos;
    int m_health;
    float m_animTime{0.0f};
};