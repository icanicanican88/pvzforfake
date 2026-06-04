#include "Game.hpp"
#include "../Rendering/ProceduralRenderer.hpp"
#include <raylib.h>

void Game::Initialize() {
    m_camera.Initialize();
    m_grid.Initialize();
}

void Game::Update(float deltaTime) {
    (void)deltaTime; // Unused for now

    // 1. Get Mouse Input
    Vector2 mousePos = GetMousePosition();

    // 2. Perform Mathematical Raycast
    m_hoveredTile = m_grid.GetTileFromMouse(mousePos, m_camera);
}

void Game::Draw() {
    // ----------------------------------------------------
    // 3D WORLD PASS
    // ----------------------------------------------------
    m_camera.Begin3D();
    
    ProceduralRenderer::DrawLawn(m_grid, m_hoveredTile);

    m_camera.End3D();

    // ----------------------------------------------------
    // 2D UI PASS
    // ----------------------------------------------------
    DrawText("Plants vs Zombies Fusion - Math Rendering Matrix Online", 20, 20, 20, RAYWHITE);
    
    if (m_hoveredTile) {
        DrawText(TextFormat("Hovering Tile: [Row: %d, Col: %d]", 
                 m_hoveredTile->GetRow(), m_hoveredTile->GetCol()), 
                 20, 50, 20, YELLOW);
    }
}

void Game::Shutdown() {
    // Cleanup logic
}