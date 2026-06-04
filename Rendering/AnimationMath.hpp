#pragma once
#include <cmath>

namespace AnimationMath {
    // Generates a smooth back-and-forth wave between -1.0 and 1.0 based on time
    [[nodiscard]] float SineWave(float time, float speed, float amplitude = 1.0f);

    // Standard linear interpolation
    [[nodiscard]] float Lerp(float start, float end, float amount);
}