#include "Variaveis.hpp"

// Inicialização das variáveis estáticas
int Variaveis::GeracaoCompleta = 0;
std::vector<double> Variaveis::BestFitnessPopulacao;
std::vector<double> Variaveis::MediaFitnessPopulacao;
std::vector<double> Variaveis::MediaFitnessFilhos;
std::unique_ptr<Variaveis::MelhorRedeInfo> Variaveis::MelhorRede = nullptr;

void Variaveis::resetarEstatisticas() {
    GeracaoCompleta = 0;
    BestFitnessPopulacao.clear();
    MediaFitnessPopulacao.clear();
    MediaFitnessFilhos.clear();
    MelhorRede.reset();
}

void Variaveis::adicionarEstatistica(double melhorFitness, double mediaFitness, double mediaFilhos) {
    BestFitnessPopulacao.push_back(melhorFitness);
    MediaFitnessPopulacao.push_back(mediaFitness);
    MediaFitnessFilhos.push_back(mediaFilhos);
    ++GeracaoCompleta;
}

Variaveis::Estatisticas Variaveis::obterEstatisticas() {
    Estatisticas stats;
    stats.geracao = GeracaoCompleta;
    stats.melhorFitness = BestFitnessPopulacao;
    stats.mediaFitness = MediaFitnessPopulacao;
    stats.mediaFilhos = MediaFitnessFilhos;
    stats.temMelhorRede = (MelhorRede != nullptr);
    stats.melhorFitnessAtual = MelhorRede ? MelhorRede->fitness : 0.0;
    
    return stats;
}

void Variaveis::definirMelhorRede(const RedeNeural& rede, double fitness) {
    if (!MelhorRede) {
        MelhorRede = std::make_unique<MelhorRedeInfo>();
    }
    
    // Salva uma cópia dos dados da rede para evitar referências
    MelhorRede->dados = rede.salvarRede();
    MelhorRede->fitness = fitness;
}

std::unique_ptr<RedeNeural> Variaveis::carregarMelhorRede() {
    if (MelhorRede) {
        return RedeNeural::carregarRede(MelhorRede->dados);
    }
    return nullptr;
}