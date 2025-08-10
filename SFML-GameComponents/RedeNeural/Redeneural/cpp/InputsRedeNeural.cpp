#include "InputsRedeNeural.hpp"
#include <algorithm>
#include <stdexcept>

std::vector<double> InputsRedeNeural::processarEntradas(const std::vector<double>& dadosEntrada) {
    std::vector<double> entradas;
    entradas.reserve(dadosEntrada.size());
    
    // Processa cada entrada (pode adicionar normalização ou outros pré-processamentos)
    for (const auto& dado : dadosEntrada) {
        entradas.push_back(dado);
    }
    
    return entradas;
}

double InputsRedeNeural::normalizar(double valor, double min, double max) {
    if (max == min) {
        return 0.0;
    }
    return ((valor - min) / (max - min)) * 2.0 - 1.0;
}

double InputsRedeNeural::desnormalizar(double valorNormalizado, double min, double max) {
    return ((valorNormalizado + 1.0) / 2.0) * (max - min) + min;
}

std::vector<double> InputsRedeNeural::processarEntradasFlappyBird(const DadosFlappyBird& dadosJogo) {
    std::vector<double> entradas;
    entradas.reserve(5);
    
    // Normalizar entradas (assumindo valores típicos para Flappy Bird)
    entradas.push_back(normalizar(dadosJogo.jogadorY, 0.0, 600.0));                      // Posição Y (0-600 pixels)
    entradas.push_back(normalizar(dadosJogo.jogadorVelocidadeY, -15.0, 15.0));           // Velocidade Y (-15 a +15)
    entradas.push_back(normalizar(dadosJogo.proximoCanoX, 0.0, 800.0));                  // Posição X do cano (0-800 pixels)
    entradas.push_back(normalizar(dadosJogo.proximoCanoAlturaAbertura, 0.0, 600.0));     // Altura da abertura (0-600 pixels)
    entradas.push_back(normalizar(dadosJogo.distanciaProximoCano, 0.0, 800.0));          // Distância até cano (0-800 pixels)
    
    return entradas;
}

std::vector<double> InputsRedeNeural::processarEntradasCorrida(const DadosCorrida& dadosJogo) {
    std::vector<double> entradas;
    entradas.reserve(5);
    
    entradas.push_back(normalizar(dadosJogo.jogadorX, 0.0, dadosJogo.larguraTela));
    entradas.push_back(normalizar(dadosJogo.jogadorY, 0.0, dadosJogo.alturaTela));
    entradas.push_back(normalizar(dadosJogo.obstaculoProximoX, 0.0, dadosJogo.larguraTela));
    entradas.push_back(normalizar(dadosJogo.obstaculoProximoY, 0.0, dadosJogo.alturaTela));
    entradas.push_back(normalizar(dadosJogo.velocidadeJogo, 0.0, 20.0));
    
    return entradas;
}

std::vector<double> InputsRedeNeural::processarEntradasGenericas(
    const std::vector<double>& dados, 
    const std::vector<RangeNormalizacao>& ranges) {
    
    if (dados.size() != ranges.size()) {
        throw std::invalid_argument("Quantidade de dados deve ser igual à quantidade de ranges");
    }
    
    std::vector<double> entradas;
    entradas.reserve(dados.size());
    
    for (size_t i = 0; i < dados.size(); ++i) {
        double valorNormalizado = normalizar(dados[i], ranges[i].min, ranges[i].max);
        entradas.push_back(valorNormalizado);
    }
    
    return entradas;
}

double InputsRedeNeural::clamp(double valor, double min, double max) {
    return std::min(std::max(valor, min), max);
}

double InputsRedeNeural::lerp(double a, double b, double t) {
    return a + (b - a) * clamp(t, 0.0, 1.0);
}