#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstddef>

enum class CornerStyle {
    Regular,        // Borda arredondada normal
    SuperRounded,   // Muito mais arredondado (como progress bar)
    Pill,          // Totalmente arredondado nas pontas (como progress bar 100%)
    Squircle,      // Forma entre quadrado e círculo (iOS style)
    Chamfered,     // Cantos cortados em ângulo
    SoftSquare     // Suave mas não muito arredondado
};

// Advanced rounded rectangle shape com diferentes estilos
class AdvancedRoundedRectangleShape : public sf::Shape {
public:
    AdvancedRoundedRectangleShape(
        const sf::Vector2f& size = {0.f, 0.f},
        float cornerRadius = 0.f,
        CornerStyle style = CornerStyle::Regular,
        std::size_t cornerPointCount = 16
    ) : m_size(size), m_radius(cornerRadius), m_style(style), 
        m_cornerPointCount(std::max<std::size_t>(cornerPointCount, 2)) {
        update();
    }

    void setSize(const sf::Vector2f& size) {
        m_size = size;
        update();
    }

    const sf::Vector2f& getSize() const { return m_size; }

    void setCornersRadius(float radius) {
        m_radius = std::max(0.f, radius);
        update();
    }

    float getCornersRadius() const { return m_radius; }

    void setCornerStyle(CornerStyle style) {
        m_style = style;
        update();
    }

    CornerStyle getCornerStyle() const { return m_style; }

    void setCornerPointCount(std::size_t count) {
        m_cornerPointCount = std::max<std::size_t>(count, 2);
        update();
    }

    std::size_t getCornerPointCount() const { return m_cornerPointCount; }

    virtual std::size_t getPointCount() const override;
    virtual sf::Vector2f getPoint(std::size_t index) const override;

private:
    sf::Vector2f getRegularCornerPoint(std::size_t corner, std::size_t i) const;
    sf::Vector2f getSuperRoundedCornerPoint(std::size_t corner, std::size_t i) const;
    sf::Vector2f getPillCornerPoint(std::size_t corner, std::size_t i) const;
    sf::Vector2f getSquircleCornerPoint(std::size_t corner, std::size_t i) const;
    sf::Vector2f getChamferedCornerPoint(std::size_t corner, std::size_t i) const;
    sf::Vector2f getSoftSquareCornerPoint(std::size_t corner, std::size_t i) const;

    float easeInOutCubic(float t) const;
    float squircleCurve(float t) const;

    sf::Vector2f m_size;
    float m_radius;
    CornerStyle m_style;
    std::size_t m_cornerPointCount;

    static constexpr float PI = 3.14159265358979323846f;
};