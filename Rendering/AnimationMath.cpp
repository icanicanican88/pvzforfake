#include "AnimationMath.hpp"
#include <numbers>

namespace AnimationMath {
    float SineWave(float time, float speed, float amplitude) {
        return std::sin(time * speed) * amplitude;
    }

    float Lerp(float start, float end, float amount) {
        return start + amount * (end - start);
    }
}