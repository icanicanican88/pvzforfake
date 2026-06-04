#pragma once
#include <string_view>

namespace GameConfig {
    // Moved inside the primary GameConfig block
    enum class PlantType { NONE, PEASHOOTER, SUNFLOWER };

    namespace Screen {
        constexpr int WIDTH = 1280;
        constexpr int HEIGHT = 720;
        constexpr std::string_view TITLE = "Plants vs Zombies Fusion 2.5D";
    }

    namespace Grid {
        constexpr int ROWS = 5;
        constexpr int COLS = 9;
        constexpr float TILE_SIZE = 2.0f;
        constexpr float TILE_THICKNESS = 0.2f;
    }

    namespace Balance {
        constexpr int STARTING_SUN = 50;
        constexpr int SUN_DROP_VALUE = 25;
        constexpr float SUN_SPAWN_INTERVAL = 8.0f;
        
        constexpr int PEASHOOTER_COST = 100;
        constexpr float PEASHOOTER_COOLDOWN = 7.5f;
        constexpr int PEASHOOTER_HP = 300;
        
        constexpr int SUNFLOWER_COST = 50;
        constexpr float SUNFLOWER_COOLDOWN = 7.5f;
        constexpr int SUNFLOWER_HP = 300;
        constexpr float SUNFLOWER_PRODUCE_RATE = 24.0f;
    }
}