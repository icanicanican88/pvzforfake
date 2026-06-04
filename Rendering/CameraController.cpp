#include "CameraController.hpp"

void CameraController::Initialize() {
    m_camera.position = Vector3{ 0.0f, 12.0f, 14.0f };
    m_camera.target = Vector3{ 0.0f, 0.0f, 0.0f };
    m_camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    m_camera.fovy = 45.0f;
    m_camera.projection = CAMERA_PERSPECTIVE;
}

void CameraController::Begin3D() const {
    BeginMode3D(m_camera);
}

void CameraController::End3D() const {
    EndMode3D();
}

Ray CameraController::GetMouseRay(Vector2 mousePosition) const {
    // Explicitly using the standard Raylib C structural payload 
    // to bypass any macro expansion ambiguities
    Camera3D activeCam = m_camera;
    return ::GetMouseRay(mousePosition, activeCam);
}