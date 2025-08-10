#pragma once

float linear(float t);
float easeInOutExponential(float t);
float easeOutBack(float t);
float easeInBack(float t);
float easeOutElastic(float t);

// Novas animações suaves
float easeInOut(float t);
float easeInOutSine(float t);
float easeInOutQuart(float t);
float easeOutBounce(float t);
float easeInOutCirc(float t);
float easeOutQuint(float t);
float smoothStep(float t);
float smootherStep(float t);

enum class TransitionFunction {
    None,
    Linear,
    EaseInOutExponential,
    EaseOutBack,
    EaseInBack,
    EaseOutElastic,
    
    // Novas animações suaves
    EaseInOut,
    EaseInOutSine,
    EaseInOutQuart,
    EaseOutBounce,
    EaseInOutCirc,
    EaseOutQuint,
    SmoothStep,
    SmootherStep,
};

float getRatio(float t, TransitionFunction transition);
