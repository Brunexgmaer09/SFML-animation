# 🎨 Retângulos Avançados com Bordas Arredondadas para SFML

Sistema completo de formas geométricas com 6 estilos diferentes de bordas arredondadas.

## ✨ Funcionalidades

- **6 Estilos de Bordas**: Do sutil ao extremamente arredondado
- **Compatível com SFML**: Herda de sf::Shape para total compatibilidade
- **Customização Total**: Cores, bordas, transparência
- **Performance Otimizada**: Vértices calculados eficientemente

## 📁 Arquivos

- `AdvancedRoundedRectangleShape.hpp` - Classe principal
- `AdvancedRoundedRectangleShape.cpp` - Implementação
- `BorderStyleExamples.hpp` - Exemplos e guia de uso

## 🎯 Estilos Disponíveis

### 1. **Regular** - Padrão Clássico
```cpp
CornerStyle::Regular
```
Borda arredondada tradicional, ideal para elementos gerais.

### 2. **SuperRounded** - Extra Arredondado
```cpp
CornerStyle::SuperRounded
```
Muito mais arredondado, perfeito para progress bars modernas.

### 3. **Pill** - Cápsula Total
```cpp
CornerStyle::Pill
```
Totalmente arredondado nas pontas, estilo pílula/cápsula.

### 4. **Squircle** - Estilo iOS
```cpp
CornerStyle::Squircle
```
Forma entre quadrado e círculo, usado em ícones do iOS.

### 5. **Chamfered** - Cantos Cortados
```cpp
CornerStyle::Chamfered
```
Cantos cortados em ângulo, design industrial/técnico.

### 6. **SoftSquare** - Suavemente Arredondado
```cpp
CornerStyle::SoftSquare
```
Sutilmente arredondado, ideal para cards e painéis.

## 🚀 Como Usar

### Exemplo Básico
```cpp
#include "AdvancedRoundedRectangleShape.hpp"

// Criar retângulo com bordas arredondadas
AdvancedRoundedRectangleShape shape(
    sf::Vector2f(200, 100),  // tamanho
    15.0f,                   // raio dos cantos
    CornerStyle::SoftSquare  // estilo
);

// Configurar aparência
shape.setPosition(100, 50);
shape.setFillColor(sf::Color(80, 80, 80, 180));
shape.setOutlineThickness(2.0f);
shape.setOutlineColor(sf::Color::Red);

// Renderizar
window.draw(shape);
```

### Progress Bar Moderna
```cpp
#include "BorderStyleExamples.hpp"

// Background da progress bar
auto progressBg = BorderExamples::createModernProgressBar(
    sf::Vector2f(300, 20), 
    sf::Color(40, 40, 40)
);

// Progress bar preenchida
auto progressFill = BorderExamples::createPillButton(
    sf::Vector2f(240, 20), // 80% preenchida
    sf::Color::Green
);
```

### Card iOS Style
```cpp
auto iosCard = BorderExamples::createIOSCard(
    sf::Vector2f(200, 150),
    25.0f,  // raio
    sf::Color(240, 240, 240)
);
```

### Painel Semi-Transparente
```cpp
auto panel = BorderExamples::createSoftPanel(
    sf::Vector2f(250, 200),
    12.0f,  // raio
    sf::Color(50, 50, 50, 200)  // cinza semi-transparente
);
```

## 🎨 Casos de Uso

### Interface de Usuário
- **Painéis de Informação** - SoftSquare com transparência
- **Botões Modernos** - Pill ou SuperRounded
- **Cards** - Squircle para estilo premium
- **Progress Bars** - SuperRounded/Pill com cores vibrantes

### Elementos de Jogo
- **HUD** - SoftSquare para sutileza
- **Notificações** - SuperRounded para destaque
- **Menus** - Regular ou SoftSquare
- **Elementos Técnicos** - Chamfered para design industrial

## 🔧 Integração

1. Copie os 3 arquivos para seu projeto
2. Inclua `AdvancedRoundedRectangleShape.hpp`
3. Compile o arquivo .cpp junto com seu projeto
4. Opcionalmente use `BorderStyleExamples.hpp` para exemplos prontos

## 📊 Customização Avançada

### Gradientes e Efeitos
```cpp
// Painel com borda colorida
AdvancedRoundedRectangleShape panel({300, 200}, 15, CornerStyle::SoftSquare);
panel.setFillColor(sf::Color(60, 60, 60, 200));
panel.setOutlineThickness(3.0f);
panel.setOutlineColor(sf::Color(220, 60, 60)); // borda vermelha

// Progress bar com efeito
AdvancedRoundedRectangleShape progress({250, 25}, 12, CornerStyle::Pill);
progress.setFillColor(sf::Color(0, 200, 100)); // verde vibrante
```

### Animação com Sistema de Interpolação
```cpp
// Combine com o sistema de animação
Interpolated<sf::Vector2f> panelSize{sf::Vector2f(200, 150)};
panelSize.setDuration(1.0f);
panelSize.transition = TransitionFunction::EaseOutElastic;
panelSize = sf::Vector2f(300, 200); // animar crescimento

// No loop do jogo
panel.setSize(panelSize.getValue());
```

## ⚡ Performance

- **Vértices Otimizados**: Calculados eficientemente
- **Cache Inteligente**: Recalcula apenas quando necessário
- **Memória Mínima**: Herda diretamente de sf::Shape
- **Renderização Rápida**: Compatible com batching do SFML

## 🎯 Compatibilidade

- **SFML 2.5+**
- **C++17 ou superior**  
- **Windows/Linux/macOS**
- **OpenGL 3.0+**