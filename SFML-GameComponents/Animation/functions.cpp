#include "functions.hpp"
#include <cstdint>
#include <cmath>

static float simplePow(float x, uint32_t p) {
    float res = 1.0f;
    for (uint32_t i(p); i--;) res *= x;
    return res;
}

float linear(float t) { return t; }

float easeInOutExponential(float t) {
    if (t < 0.5f) return std::pow(2.0f, 20.0f * t - 10.0f) * 0.5f;
    return (2.0f - std::pow(2.0f, -20.0f * t + 10.0f)) * 0.5f;
}

float easeOutBack(float t) {
    constexpr float c1 = 1.70158f;
    constexpr float c3 = c1 + 1.0f;
    return 1.0f + c3 * simplePow(t - 1.0f, 3) + c1 * simplePow(t - 1.0f, 2);
}

float easeInBack(float t) {
    constexpr float c1 = 1.70158f;
    constexpr float c3 = c1 + 1.0f;
    return c3 * t * t * t - c1 * t * t;
}

float easeOutElastic(float t) {
    constexpr float two_pi = 2.0f * 3.14159265359f;
    constexpr float c4 = two_pi / 3.0f;
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;
    return std::pow(2.0f, -10.0f * t) * std::sin((t * 10.0f - 0.75f) * c4) + 1.0f;
}

// Novas animações suaves
float easeInOut(float t) {
    // Suave aceleração e desaceleração
    return t * t * (3.0f - 2.0f * t);
}

float easeInOutSine(float t) {
    // Muito suave, baseado em seno
    return -(std::cos(3.14159f * t) - 1.0f) / 2.0f;
}

float easeInOutQuart(float t) {
    // Curva quártica suave
    return t < 0.5f ? 8.0f * t * t * t * t : 1.0f - simplePow(-2.0f * t + 2.0f, 4) / 2.0f;
}

float easeOutBounce(float t) {
    // Efeito bounce suave no final
    constexpr float n1 = 7.5625f;
    constexpr float d1 = 2.75f;
    
    if (t < 1.0f / d1) {
        return n1 * t * t;
    } else if (t < 2.0f / d1) {
        t -= 1.5f / d1;
        return n1 * t * t + 0.75f;
    } else if (t < 2.5f / d1) {
        t -= 2.25f / d1;
        return n1 * t * t + 0.9375f;
    } else {
        t -= 2.625f / d1;
        return n1 * t * t + 0.984375f;
    }
}

float easeInOutCirc(float t) {
    // Circular, muito suave
    return t < 0.5f
        ? (1.0f - std::sqrt(1.0f - simplePow(2.0f * t, 2))) / 2.0f
        : (std::sqrt(1.0f - simplePow(-2.0f * t + 2.0f, 2)) + 1.0f) / 2.0f;
}

float easeOutQuint(float t) {
    // Quinta potência, desaceleração suave
    return 1.0f - simplePow(1.0f - t, 5);
}

float smoothStep(float t) {
    // Função smoothstep clássica (3t² - 2t³)
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    return t * t * (3.0f - 2.0f * t);
}

float smootherStep(float t) {
    // Função smootherstep (6t⁵ - 15t⁴ + 10t³)
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float getRatio(float t, TransitionFunction transition) {
    switch (transition) {
        default: return t;
        case TransitionFunction::None: return 1.0f;
        case TransitionFunction::Linear: return t;
        case TransitionFunction::EaseInOutExponential: return easeInOutExponential(t);
        case TransitionFunction::EaseOutBack: return easeOutBack(t);
        case TransitionFunction::EaseInBack: return easeInBack(t);
        case TransitionFunction::EaseOutElastic: return easeOutElastic(t);
        
        // Novas animações suaves
        case TransitionFunction::EaseInOut: return easeInOut(t);
        case TransitionFunction::EaseInOutSine: return easeInOutSine(t);
        case TransitionFunction::EaseInOutQuart: return easeInOutQuart(t);
        case TransitionFunction::EaseOutBounce: return easeOutBounce(t);
        case TransitionFunction::EaseInOutCirc: return easeInOutCirc(t);
        case TransitionFunction::EaseOutQuint: return easeOutQuint(t);
        case TransitionFunction::SmoothStep: return smoothStep(t);
        case TransitionFunction::SmootherStep: return smootherStep(t);
    }
}
