#ifndef VARIAVEIS_HPP
#define VARIAVEIS_HPP

#include "RedeNeural.hpp"
#include <vector>
#include <memory>

class Variaveis {
public:
    // Constantes para a rede neural
    static constexpr int POPULACAO_MAX = 1000;
    static constexpr int POPULACAO_TAMANHO = 100;
    
    // Parâmetros da rede neural padrão (para jogos como Flappy Bird)
    static constexpr int BIRD_BRAIN_QTD_LAYERS = 1;    // Quantidade de camadas escondidas
    static constexpr int BIRD_BRAIN_QTD_INPUT = 5;     // Quantidade de neurônios na entrada
    static constexpr int BIRD_BRAIN_QTD_HIDE = 4;      // Quantidade de neurônios na camada escondida
    static constexpr int BIRD_BRAIN_QTD_OUTPUT = 2;    // Quantidade de neurônios na saída

private:
    // Variáveis para controle de gerações
    static int GeracaoCompleta;
    static std::vector<double> BestFitnessPopulacao;
    static std::vector<double> MediaFitnessPopulacao;
    static std::vector<double> MediaFitnessFilhos;
    
    // Estrutura para armazenar dados da melhor rede
    struct MelhorRedeInfo {
        RedeNeural::DadosRede dados;
        double fitness;
        
        MelhorRedeInfo() : fitness(0.0) {}
    };
    
    static std::unique_ptr<MelhorRedeInfo> MelhorRede;

public:
    struct Estatisticas {
        int geracao;
        std::vector<double> melhorFitness;
        std::vector<double> mediaFitness;
        std::vector<double> mediaFilhos;
        bool temMelhorRede;
        double melhorFitnessAtual;
    };
    
    // Métodos para manipular as variáveis
    static void resetarEstatisticas();
    static void adicionarEstatistica(double melhorFitness, double mediaFitness, double mediaFilhos = 0.0);
    static Estatisticas obterEstatisticas();
    static void definirMelhorRede(const RedeNeural& rede, double fitness);
    static std::unique_ptr<RedeNeural> carregarMelhorRede();
    
    // Getters
    static int getGeracaoCompleta() { return GeracaoCompleta; }
    static const std::vector<double>& getBestFitnessPopulacao() { return BestFitnessPopulacao; }
    static const std::vector<double>& getMediaFitnessPopulacao() { return MediaFitnessPopulacao; }
    static const std::vector<double>& getMediaFitnessFilhos() { return MediaFitnessFilhos; }
    static bool temMelhorRedeSalva() { return MelhorRede != nullptr; }
    static double getMelhorFitness() { return MelhorRede ? MelhorRede->fitness : 0.0; }
};

#endif // VARIAVEIS_HPP