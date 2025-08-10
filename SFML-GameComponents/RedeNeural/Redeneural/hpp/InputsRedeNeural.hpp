#ifndef INPUTSREDENEURAL_HPP
#define INPUTSREDENEURAL_HPP

#include <vector>

struct DadosFlappyBird {
    double jogadorY;
    double jogadorVelocidadeY;
    double proximoCanoX;
    double proximoCanoAlturaAbertura;
    double distanciaProximoCano;
};

struct DadosCorrida {
    double jogadorX;
    double jogadorY;
    double obstaculoProximoX;
    double obstaculoProximoY;
    double velocidadeJogo;
    double larguraTela = 800.0;
    double alturaTela = 600.0;
};

struct RangeNormalizacao {
    double min;
    double max;
    
    RangeNormalizacao(double minVal, double maxVal) : min(minVal), max(maxVal) {}
};

class InputsRedeNeural {
public:
    static std::vector<double> processarEntradas(const std::vector<double>& dadosEntrada);
    
    static double normalizar(double valor, double min, double max);
    static double desnormalizar(double valorNormalizado, double min, double max);
    
    static std::vector<double> processarEntradasFlappyBird(const DadosFlappyBird& dadosJogo);
    static std::vector<double> processarEntradasCorrida(const DadosCorrida& dadosJogo);
    
    static std::vector<double> processarEntradasGenericas(
        const std::vector<double>& dados, 
        const std::vector<RangeNormalizacao>& ranges
    );
    
    static double clamp(double valor, double min, double max);
    static double lerp(double a, double b, double t);
};

#endif // INPUTSREDENEURAL_HPP