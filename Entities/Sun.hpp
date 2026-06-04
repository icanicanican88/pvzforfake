#pragma once
#include <raylib.h>

class Sun {
public:
    enum class State { FALLING, GROUNDED, COLLECTING, FINISHED };

    Sun(Vector3 startPos, float targetY);

    void Update(float deltaTime, const Camera3D& camera, int& playerSunBalance);
    void Draw3D() const;
    void Draw2D() const;

    [[nodiscard]] State GetState() const { return m_state; }

private:
    State m_state{State::FALLING};
    Vector3 m_pos3D;
    Vector2 m_pos2D;
    float m_targetY;
    float m_animTime{0.0f};
    
    const float RADIUS = 0.5f;
    const Vector2 UI_TARGET_POS = { 40.0f, 40.0f }; // Top left UI box
};