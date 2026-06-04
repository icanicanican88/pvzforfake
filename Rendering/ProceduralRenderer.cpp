#include "ProceduralRenderer.hpp"
#include "AnimationMath.hpp"
#include "../Entities/Plants/Plant.hpp" // Included to read live plant types/animation clocks
#include <raylib.h>

namespace ProceduralRenderer {

    void DrawLawn(const GridSystem& grid, const Tile* hoveredTile) {
        const float tileSize = GameConfig::Grid::TILE_SIZE;
        const float thickness = GameConfig::Grid::TILE_THICKNESS;

        Color colorDarkGreen = Color{ 34, 139, 34, 255 };
        Color colorLightGreen = Color{ 50, 205, 50, 255 };
        Color highlightColor = Color{ 255, 255, 255, 80 }; // Semi-transparent overlay

        for (const auto& row : grid.GetTiles()) {
            for (const auto& tile : row) {
                Vector3 pos = tile.GetWorldPosition();
                
                // Shift down slightly so the top surface sits exactly at Y=0
                Vector3 drawPos = { pos.x, pos.y - (thickness / 2.0f), pos.z };

                // 1. Draw the Checkerboard Tile Base
                bool isEven = ((tile.GetRow() + tile.GetCol()) % 2 == 0);
                Color tileColor = isEven ? colorDarkGreen : colorLightGreen;

                DrawCube(drawPos, tileSize, thickness, tileSize, tileColor);
                DrawCubeWires(drawPos, tileSize, thickness, tileSize, Color{ 0, 50, 0, 100 });

                // 2. Draw Live Plant Entities sitting on this tile
                if (tile.IsOccupied() && tile.GetPlant() != nullptr) {
                    Plant* plant = tile.GetPlant();
                    if (plant->GetType() == GameConfig::PlantType::PEASHOOTER) {
                        DrawPeashooter(pos, plant->GetAnimTime(), false);
                    } else if (plant->GetType() == GameConfig::PlantType::SUNFLOWER) {
                        DrawSunflower(pos, plant->GetAnimTime(), false);
                    }
                }

                // 3. Draw Hover Selection Highlight Overlay
                if (hoveredTile != nullptr && hoveredTile == &tile) {
                    Vector3 highlightPos = { pos.x, pos.y + 0.05f, pos.z };
                    DrawCube(highlightPos, tileSize, 0.1f, tileSize, highlightColor);
                }
            }
        }
    }

    void DrawPeashooter(Vector3 pos, float animTime, bool isGhost) {
        Color base = isGhost ? Color{0, 255, 0, 100} : Color{34, 139, 34, 255};
        Color head = isGhost ? Color{50, 205, 50, 100} : Color{50, 205, 50, 255};
        
        // Organic idle bobbing via our trigonometric helper
        float bob = AnimationMath::SineWave(animTime, 4.0f, 0.1f);
        Vector3 headPos = { pos.x, pos.y + 0.8f + bob, pos.z };
        Vector3 snoutPos = { pos.x - 0.4f, pos.y + 0.8f + bob, pos.z }; // Pointing left down the lane

        DrawCylinder(pos, 0.2f, 0.2f, 0.8f, 10, base);             // Stem
        DrawSphere(headPos, 0.4f, head);                           // Head
        DrawCylinderEx(headPos, snoutPos, 0.15f, 0.15f, 10, head); // Pea Snout
    }

    void DrawSunflower(Vector3 pos, float animTime, bool isGhost) {
        Color stem = isGhost ? Color{0, 255, 0, 100} : Color{34, 139, 34, 255};
        Color face = isGhost ? Color{139, 69, 19, 100} : Color{139, 69, 19, 255};
        Color petal = isGhost ? Color{255, 255, 0, 100} : Color{255, 255, 0, 255};

        // Rhythmic side-to-side sway matching classic PVZ energy
        float sway = AnimationMath::SineWave(animTime, 3.0f, 0.15f);
        Vector3 headPos = { pos.x + sway, pos.y + 0.8f, pos.z };

        DrawCylinder(pos, 0.15f, 0.15f, 0.8f, 10, stem);                  // Stem
        DrawSphere(headPos, 0.4f, petal);                                 // Flower Back Petals
        DrawSphere({headPos.x, headPos.y, headPos.z + 0.1f}, 0.3f, face); // Brown Seed Face
    }

    void DrawPlantGhost(GameConfig::PlantType type, Vector3 pos) {
        if (type == GameConfig::PlantType::PEASHOOTER) DrawPeashooter(pos, 0.0f, true);
        else if (type == GameConfig::PlantType::SUNFLOWER) DrawSunflower(pos, 0.0f, true);
    }
}