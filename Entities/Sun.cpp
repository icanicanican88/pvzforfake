#include "Sun.hpp"
#include "../Rendering/AnimationMath.hpp"
#include "../Core/Constants.hpp"
#include <raymath.h>
Sun::Sun(Vector3 startPos, float targetY) : m_pos3D(startPos), m_targetY(targetY) {}

void Sun::Update(float deltaTime, const Camera3D& camera, int& playerSunBalance) {
    m_animTime += deltaTime;

    if (m_state == State::FALLING) {
        m_pos3D.y -= 2.0f * deltaTime;
        if (m_pos3D.y <= m_targetY) {
            m_pos3D.y = m_targetY;
            m_state = State::GROUNDED;
        }
    }

    if (m_state == State::FALLING || m_state == State::GROUNDED) {
        // Raycast click detection for 3D sphere
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Ray ray = GetMouseRay(GetMousePosition(), camera);
            RayCollision col = GetRayCollisionSphere(ray, m_pos3D, RADIUS * 1.5f);
            if (col.hit) {
                // Lock current 3D position to 2D screen space for the transition
                m_pos2D = GetWorldToScreen(m_pos3D, camera);
                m_state = State::COLLECTING;
            }
        }
    } else if (m_state == State::COLLECTING) {
        // Fast UI Lerp
        m_pos2D.x = AnimationMath::Lerp(m_pos2D.x, UI_TARGET_POS.x, 8.0f * deltaTime);
        m_pos2D.y = AnimationMath::Lerp(m_pos2D.y, UI_TARGET_POS.y, 8.0f * deltaTime);

        // Arrived at UI box
        if (Vector2Distance(m_pos2D, UI_TARGET_POS) < 10.0f) {
            playerSunBalance += GameConfig::Balance::SUN_DROP_VALUE;
            m_state = State::FINISHED;
        }
    }
}

void Sun::Draw3D() const {
    if (m_state == State::FALLING || m_state == State::GROUNDED) {
        float pulse = 1.0f + AnimationMath::SineWave(m_animTime, 5.0f, 0.1f);
        DrawSphere(m_pos3D, RADIUS * pulse, YELLOW);
        DrawSphereWires(m_pos3D, RADIUS * 1.1f * pulse, 8, 8, ORANGE);
    }
}

void Sun::Draw2D() const {
    if (m_state == State::COLLECTING) {
        DrawCircleV(m_pos2D, 20.0f, YELLOW);
        DrawCircleLines((int)m_pos2D.x, (int)m_pos2D.y, 22.0f, ORANGE);
    }
}