#include "GridSystem.hpp"

void GridSystem::Initialize() {
    const float tileSize = GameConfig::Grid::TILE_SIZE;
    
    // Calculate offsets to center the grid perfectly at (0,0,0) world space
    const float offsetX = (GameConfig::Grid::COLS * tileSize) / 2.0f - (tileSize / 2.0f);
    const float offsetZ = (GameConfig::Grid::ROWS * tileSize) / 2.0f - (tileSize / 2.0f);

    for (int r = 0; r < GameConfig::Grid::ROWS; ++r) {
        for (int c = 0; c < GameConfig::Grid::COLS; ++c) {
            Vector3 position = {
                (c * tileSize) - offsetX,
                0.0f, // Ground level
                (r * tileSize) - offsetZ
            };
            
            m_tiles[r][c].Initialize(r, c, position, tileSize, GameConfig::Grid::TILE_THICKNESS);
        }
    }
}

Tile* GridSystem::GetTileFromMouse(Vector2 mousePos, const CameraController& camera) {
    Ray ray = camera.GetMouseRay(mousePos);

    for (auto& row : m_tiles) {
        for (auto& tile : row) {
            RayCollision collision = GetRayCollisionBox(ray, tile.GetBoundingBox());
            if (collision.hit) {
                return &tile;
            }
        }
    }
    return nullptr;
}