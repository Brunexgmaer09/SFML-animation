# 🎬 Sistema de Animação Interpolada para SFML

Um sistema avançado de interpolação para criar animações suaves em jogos SFML.

## ✨ Funcionalidades

- **8 Funções de Easing**: Diferentes curvas de animação para efeitos únicos
- **Interpolação Suave**: Transições naturais entre valores
- **Fácil Integração**: Compatível com qualquer projeto SFML
- **Performance Otimizada**: Sistema leve e eficiente

## 📁 Arquivos

- `interpolated.hpp` - Classe template principal para interpolação
- `functions.hpp` - Funções de easing e utilitários
- `functions.cpp` - Implementação das funções

## 🚀 Como Usar

### Exemplo Básico

```cpp
#include "interpolated.hpp"
#include "functions.hpp"

// Criar animação de posição
Interpolated<sf::Vector2f> position{sf::Vector2f(0, 0)};

// Configurar animação
position.setDuration(2.0f); // 2 segundos
position.transition = TransitionFunction::EaseOutElastic;
position = sf::Vector2f(100, 100); // Animar para nova posição

// No loop do jogo
position.update(deltaTime);
sprite.setPosition(position.getValue());
```

### Funções de Easing Disponíveis

1. **EaseOutElastic** - Efeito de mola elástica
2. **EaseInOutSine** - Suave entrada e saída
3. **SmootherStep** - Transição muito suave
4. **EaseInOutQuart** - Aceleração/desaceleração forte
5. **SmoothStep** - Transição padrão suave
6. **EaseOutBounce** - Efeito de quique
7. **EaseInOutCirc** - Movimento circular
8. **EaseOutQuint** - Desaceleração suave

### Exemplo Avançado - Animação de Neurônio

```cpp
// Sistema de visualização de rede neural
struct Neuron {
    sf::Vector2f position;
    Interpolated<float> scale{1.0f};
    Interpolated<float> brightness{0.3f};
    Interpolated<float> activation{0.0f};
};

// Animar neurônio baseado na ativação
void animateNeuron(Neuron& neuron, float newActivation) {
    // Escala suave baseada na ativação
    float targetScale = 1.0f + (newActivation * 0.5f);
    neuron.scale.setDuration(1.2f);
    neuron.scale.transition = TransitionFunction::SmootherStep;
    neuron.scale = targetScale;
    
    // Brilho animado
    float targetBrightness = 0.3f + (newActivation * 0.7f);
    neuron.brightness.setDuration(0.8f);
    neuron.brightness.transition = TransitionFunction::EaseInOutCirc;
    neuron.brightness = targetBrightness;
}
```

## 🔧 Integração

1. Copie os arquivos para seu projeto
2. Inclua `interpolated.hpp` nos headers necessários
3. Compile `functions.cpp` junto com seu projeto
4. Use a classe `Interpolated<T>` para animar qualquer valor

## 📊 Casos de Uso

- **Animação de UI** - Botões, painéis, transições de tela
- **Movimento de Personagens** - Posições suaves, rotações
- **Efeitos Visuais** - Partículas, feedback visual
- **Visualização de Dados** - Gráficos animados, redes neurais
- **Feedback do Jogador** - Colisões, power-ups, feedback tátil

## ⚡ Performance

- Interpolação otimizada com caching
- Suporte a qualquer tipo numérico (float, Vector2f, Color, etc.)
- Controle fino do deltaTime para animações consistentes
- Sistema de transições configurável

## 🎯 Compatibilidade

- **SFML 2.5+**
- **C++17 ou superior**
- **Windows/Linux/macOS**