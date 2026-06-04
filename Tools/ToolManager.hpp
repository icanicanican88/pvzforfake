#pragma once
#include <memory>
#include "../Grid/Tile.hpp"
#include "../Core/Constants.hpp"

class Tool {
public:
    virtual ~Tool() = default;
    virtual void OnClick(Tile* hoveredTile, int& playerSun) = 0;
    virtual void DrawPreview(Tile* hoveredTile) const = 0;
    virtual bool IsFinished() const = 0;
};

class SeedTool : public Tool {
public:
    SeedTool(GameConfig::PlantType type, int cost);
    void OnClick(Tile* hoveredTile, int& playerSun) override;
    void DrawPreview(Tile* hoveredTile) const override;
    bool IsFinished() const override { return m_finished; }

private:
    GameConfig::PlantType m_type;
    int m_cost;
    bool m_finished{false};
};

class ToolManager {
public:
    void SetActiveTool(std::unique_ptr<Tool> tool);
    void Update(Tile* hoveredTile, int& playerSun);
    void DrawPreview(Tile* hoveredTile) const;
    void CancelTool();

private:
    std::unique_ptr<Tool> m_activeTool{nullptr};
};