#include "AdvancedRoundedRectangleShape.hpp"
#include <algorithm>

std::size_t AdvancedRoundedRectangleShape::getPointCount() const {
    switch (m_style) {
        case CornerStyle::Chamfered:
            return 8; // 4 cantos cortados = 8 pontos
        case CornerStyle::Pill:
            return m_cornerPointCount * 2; // Apenas 2 semicírculos
        default:
            return m_cornerPointCount * 4; // 4 cantos normais
    }
}

sf::Vector2f AdvancedRoundedRectangleShape::getPoint(std::size_t index) const {
    switch (m_style) {
        case CornerStyle::SuperRounded:
            return getSuperRoundedCornerPoint(index / m_cornerPointCount, index % m_cornerPointCount);
        case CornerStyle::Pill:
            return getPillCornerPoint(index / m_cornerPointCount, index % m_cornerPointCount);
        case CornerStyle::Squircle:
            return getSquircleCornerPoint(index / m_cornerPointCount, index % m_cornerPointCount);
        case CornerStyle::Chamfered:
            return getChamferedCornerPoint(index / 2, index % 2);
        case CornerStyle::SoftSquare:
            return getSoftSquareCornerPoint(index / m_cornerPointCount, index % m_cornerPointCount);
        default:
            return getRegularCornerPoint(index / m_cornerPointCount, index % m_cornerPointCount);
    }
}

sf::Vector2f AdvancedRoundedRectangleShape::getRegularCornerPoint(std::size_t corner, std::size_t i) const {
    float angle = static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1) * 90.f;
    float rad = angle * PI / 180.f;

    const float x = m_size.x;
    const float y = m_size.y;
    sf::Vector2f center;
    float baseAngle = 0.f;

    switch (corner) {
        case 0: center = {m_radius, m_radius}; baseAngle = 180.f; break;
        case 1: center = {x - m_radius, m_radius}; baseAngle = 270.f; break;
        case 2: center = {x - m_radius, y - m_radius}; baseAngle = 0.f; break;
        default: center = {m_radius, y - m_radius}; baseAngle = 90.f; break;
    }

    float finalRad = (baseAngle + angle) * PI / 180.f;
    return {center.x + std::cos(finalRad) * m_radius, center.y + std::sin(finalRad) * m_radius};
}

sf::Vector2f AdvancedRoundedRectangleShape::getSuperRoundedCornerPoint(std::size_t corner, std::size_t i) const {
    // Usa uma curva mais suave para bordas muito arredondadas
    float t = static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1);
    float smoothT = easeInOutCubic(t);
    float angle = smoothT * 90.f;
    float rad = angle * PI / 180.f;

    const float x = m_size.x;
    const float y = m_size.y;
    float effectiveRadius = m_radius * 1.2f; // Raio maior para mais arredondamento
    sf::Vector2f center;
    float baseAngle = 0.f;

    switch (corner) {
        case 0: center = {effectiveRadius, effectiveRadius}; baseAngle = 180.f; break;
        case 1: center = {x - effectiveRadius, effectiveRadius}; baseAngle = 270.f; break;
        case 2: center = {x - effectiveRadius, y - effectiveRadius}; baseAngle = 0.f; break;
        default: center = {effectiveRadius, y - effectiveRadius}; baseAngle = 90.f; break;
    }

    float finalRad = (baseAngle + angle) * PI / 180.f;
    return {center.x + std::cos(finalRad) * effectiveRadius, center.y + std::sin(finalRad) * effectiveRadius};
}

sf::Vector2f AdvancedRoundedRectangleShape::getPillCornerPoint(std::size_t corner, std::size_t i) const {
    // Forma de pílula - semicírculos nas pontas
    float radius = std::min(m_size.y * 0.5f, m_radius);
    
    if (corner == 0) {
        // Semicírculo esquerdo
        float angle = 90.f + static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1) * 180.f;
        float rad = angle * PI / 180.f;
        sf::Vector2f center = {radius, m_size.y * 0.5f};
        return {center.x + std::cos(rad) * radius, center.y + std::sin(rad) * radius};
    } else {
        // Semicírculo direito
        float angle = 270.f + static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1) * 180.f;
        float rad = angle * PI / 180.f;
        sf::Vector2f center = {m_size.x - radius, m_size.y * 0.5f};
        return {center.x + std::cos(rad) * radius, center.y + std::sin(rad) * radius};
    }
}

sf::Vector2f AdvancedRoundedRectangleShape::getSquircleCornerPoint(std::size_t corner, std::size_t i) const {
    // Squircle: forma entre quadrado e círculo (estilo iOS)
    float t = static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1);
    float curveT = squircleCurve(t);
    
    const float x = m_size.x;
    const float y = m_size.y;
    sf::Vector2f point;

    switch (corner) {
        case 0: // top-left
            point.x = m_radius - m_radius * curveT;
            point.y = m_radius - m_radius * (1.0f - t);
            break;
        case 1: // top-right
            point.x = x - m_radius + m_radius * (1.0f - t);
            point.y = m_radius - m_radius * curveT;
            break;
        case 2: // bottom-right
            point.x = x - m_radius + m_radius * curveT;
            point.y = y - m_radius + m_radius * (1.0f - t);
            break;
        default: // bottom-left
            point.x = m_radius - m_radius * (1.0f - t);
            point.y = y - m_radius + m_radius * curveT;
            break;
    }

    return point;
}

sf::Vector2f AdvancedRoundedRectangleShape::getChamferedCornerPoint(std::size_t corner, std::size_t i) const {
    // Cantos cortados em ângulo
    const float x = m_size.x;
    const float y = m_size.y;
    
    switch (corner * 2 + i) {
        case 0: return {m_radius, 0}; // top-left, ponto 1
        case 1: return {0, m_radius}; // top-left, ponto 2
        case 2: return {x - m_radius, 0}; // top-right, ponto 1
        case 3: return {x, m_radius}; // top-right, ponto 2
        case 4: return {x, y - m_radius}; // bottom-right, ponto 1
        case 5: return {x - m_radius, y}; // bottom-right, ponto 2
        case 6: return {m_radius, y}; // bottom-left, ponto 1
        default: return {0, y - m_radius}; // bottom-left, ponto 2
    }
}

sf::Vector2f AdvancedRoundedRectangleShape::getSoftSquareCornerPoint(std::size_t corner, std::size_t i) const {
    // Arredondamento suave mas não exagerado
    float t = static_cast<float>(i) / static_cast<float>(m_cornerPointCount - 1);
    float softT = t * t * (3.0f - 2.0f * t); // smoothstep
    float angle = softT * 90.f;
    float rad = angle * PI / 180.f;

    const float x = m_size.x;
    const float y = m_size.y;
    float effectiveRadius = m_radius * 0.8f; // Raio menor para suavidade
    sf::Vector2f center;
    float baseAngle = 0.f;

    switch (corner) {
        case 0: center = {effectiveRadius, effectiveRadius}; baseAngle = 180.f; break;
        case 1: center = {x - effectiveRadius, effectiveRadius}; baseAngle = 270.f; break;
        case 2: center = {x - effectiveRadius, y - effectiveRadius}; baseAngle = 0.f; break;
        default: center = {effectiveRadius, y - effectiveRadius}; baseAngle = 90.f; break;
    }

    float finalRad = (baseAngle + angle) * PI / 180.f;
    return {center.x + std::cos(finalRad) * effectiveRadius, center.y + std::sin(finalRad) * effectiveRadius};
}

float AdvancedRoundedRectangleShape::easeInOutCubic(float t) const {
    return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3) / 2.0f;
}

float AdvancedRoundedRectangleShape::squircleCurve(float t) const {
    // Curva squircle usando aproximação de Bézier
    return t * t * (3.0f - 2.0f * t * t);
}