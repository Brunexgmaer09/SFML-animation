#pragma once
#include "AdvancedRoundedRectangleShape.hpp"

/*
=== GUIA DE ESTILOS DE BORDAS ===

Baseado nas imagens de referência, aqui estão os 6 estilos disponíveis:

1. CornerStyle::Regular
   - Borda arredondada padrão
   - Uso: Elementos gerais, botões básicos
   - Exemplo: RoundedRectangleShape original

2. CornerStyle::SuperRounded  
   - Muito mais arredondado (como progress bars coloridas)
   - Uso: Progress bars, elementos modernos
   - Referência: Imagem dos progress bars 22%, 90%, 52%

3. CornerStyle::Pill
   - Totalmente arredondado nas pontas (cápsula)
   - Uso: Progress bars completas, botões pill
   - Referência: Progress bar 100% branca

4. CornerStyle::Squircle
   - Forma entre quadrado e círculo (estilo iOS)
   - Uso: Ícones de app, elementos premium
   - Referência: Retângulo branco mais suave

5. CornerStyle::Chamfered
   - Cantos cortados em ângulo (não arredondados)
   - Uso: Design industrial, elementos técnicos
   - Referência: Para criar variações geométricas

6. CornerStyle::SoftSquare
   - Suave mas não exagerado
   - Uso: Cards, painéis, elementos sutis
   - Referência: Elementos com bordas mais discretas

=== EXEMPLOS DE CÓDIGO ===

// Progress bar estilo moderno
AdvancedRoundedRectangleShape progressBg({200, 20}, 10, CornerStyle::SuperRounded);
progressBg.setFillColor(sf::Color(40, 40, 40));

// Progress bar pill (100%)
AdvancedRoundedRectangleShape progressFull({200, 20}, 10, CornerStyle::Pill);
progressFull.setFillColor(sf::Color::White);

// Card iOS style
AdvancedRoundedRectangleShape iosCard({150, 100}, 25, CornerStyle::Squircle);
iosCard.setFillColor(sf::Color(240, 240, 240));

// Painel de informações suave
AdvancedRoundedRectangleShape infoPanel({200, 180}, 8, CornerStyle::SoftSquare);
infoPanel.setFillColor(sf::Color(50, 50, 50, 220));

// Elemento técnico
AdvancedRoundedRectangleShape techElement({100, 60}, 12, CornerStyle::Chamfered);
techElement.setFillColor(sf::Color(80, 120, 160));

*/

namespace BorderExamples {
    // Criar progress bar moderno
    inline AdvancedRoundedRectangleShape createModernProgressBar(
        const sf::Vector2f& size, 
        const sf::Color& color = sf::Color::Green
    ) {
        AdvancedRoundedRectangleShape shape(size, size.y * 0.5f, CornerStyle::SuperRounded);
        shape.setFillColor(color);
        return shape;
    }

    // Criar botão pill
    inline AdvancedRoundedRectangleShape createPillButton(
        const sf::Vector2f& size,
        const sf::Color& color = sf::Color::White
    ) {
        AdvancedRoundedRectangleShape shape(size, size.y * 0.5f, CornerStyle::Pill);
        shape.setFillColor(color);
        return shape;
    }

    // Criar card iOS style
    inline AdvancedRoundedRectangleShape createIOSCard(
        const sf::Vector2f& size,
        float cornerRadius = 20.0f,
        const sf::Color& color = sf::Color(240, 240, 240)
    ) {
        AdvancedRoundedRectangleShape shape(size, cornerRadius, CornerStyle::Squircle);
        shape.setFillColor(color);
        return shape;
    }

    // Criar painel suave
    inline AdvancedRoundedRectangleShape createSoftPanel(
        const sf::Vector2f& size,
        float cornerRadius = 8.0f,
        const sf::Color& color = sf::Color(50, 50, 50, 200)
    ) {
        AdvancedRoundedRectangleShape shape(size, cornerRadius, CornerStyle::SoftSquare);
        shape.setFillColor(color);
        return shape;
    }
}