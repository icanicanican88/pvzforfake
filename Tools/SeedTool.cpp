#include "ToolManager.hpp"
#include "../Rendering/ProceduralRenderer.hpp"
#include "../Entities/Plants/Peashooter.hpp"
#include "../Entities/Plants/Sunflower.hpp"

SeedTool::SeedTool(GameConfig::PlantType type, int cost) 
    : m_type(type), m_cost(cost), m_finished(false) {}

void SeedTool::OnClick(Tile* hoveredTile, int& playerSun) {
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        m_finished = true;
        return;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && hoveredTile && !hoveredTile->IsOccupied()) {
        if (playerSun >= m_cost) {
            playerSun -= m_cost;
            
            std::unique_ptr<Plant> newPlant = nullptr;
            if (m_type == GameConfig::PlantType::PEASHOOTER) {
                newPlant = std::make_unique<Peashooter>(hoveredTile->GetRow(), hoveredTile->GetCol(), hoveredTile->GetWorldPosition());
            } else if (m_type == GameConfig::PlantType::SUNFLOWER) {
                newPlant = std::make_unique<Sunflower>(hoveredTile->GetRow(), hoveredTile->GetCol(), hoveredTile->GetWorldPosition());
            }
            
            if (newPlant) {
                // FIX: Changed SetPlant to PlacePlant to match the Tile class method
                hoveredTile->PlacePlant(std::move(newPlant));
            }
            m_finished = true;
        }
    }
}

void SeedTool::DrawPreview(Tile* hoveredTile) const {
    if (hoveredTile && !hoveredTile->IsOccupied()) {
        ProceduralRenderer::DrawPlantGhost(m_type, hoveredTile->GetWorldPosition());
    }
}