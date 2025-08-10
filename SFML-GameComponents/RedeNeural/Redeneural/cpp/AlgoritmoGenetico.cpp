#include "AlgoritmoGenetico.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

std::mt19937 AlgoritmoGenetico::rng(std::random_device{}());
std::normal_distribution<double> AlgoritmoGenetico::normalDist(0.0, 1.0);

AlgoritmoGenetico::AlgoritmoGenetico(int tamPopulacao, int numCamadasEscondidas, 
                                   int numEntradas, int numNeuroniosEscondidos, int numSaidas)
    : tamanhoPopulacao(tamPopulacao), numCamadasEscondidas(numCamadasEscondidas),
      numEntradas(numEntradas), numNeuroniosEscondidos(numNeuroniosEscondidos),
      numSaidas(numSaidas), geracoesSemMelhoria(0), melhorFitnessAnterior(0.0),
      TAXA_MUTACAO(TAXA_MUTACAO_PADRAO), INTENSIDADE_MUTACAO(INTENSIDADE_MUTACAO_PADRAO),
      TAXA_CROSSOVER(TAXA_CROSSOVER_PADRAO) {
    
    populacao.reserve(tamPopulacao);
}

Individuo AlgoritmoGenetico::criarIndividuo() {
    Individuo individuo;
    individuo.rede = std::make_unique<RedeNeural>(
        numCamadasEscondidas, numEntradas, numNeuroniosEscondidos, numSaidas
    );
    individuo.fitness = 0.0;
    individuo.novidade = 0.0;
    return individuo;
}

void AlgoritmoGenetico::inicializarPopulacao() {
    populacao.clear();
    populacao.reserve(tamanhoPopulacao);
    
    for (int i = 0; i < tamanhoPopulacao; ++i) {
        populacao.emplace_back(criarIndividuo());
    }
}

void AlgoritmoGenetico::avaliarPopulacao(const std::function<double(const RedeNeural&)>& funcaoAvaliacao) {
    for (auto& individuo : populacao) {
        if (individuo.rede) {
            individuo.fitness = funcaoAvaliacao(*individuo.rede);
        }
    }
    calcularNovidade();
}

void AlgoritmoGenetico::evoluir() {
    // Verifica se houve melhoria
    double melhorFitnessAtual = getMelhorFitness();
    if (melhorFitnessAtual <= melhorFitnessAnterior) {
        ++geracoesSemMelhoria;
    } else {
        geracoesSemMelhoria = 0;
        melhorFitnessAnterior = melhorFitnessAtual;
    }
    
    // Ajusta parâmetros baseado no progresso
    ajustarParametros();
    
    std::vector<Individuo> novaPopulacao;
    novaPopulacao.reserve(tamanhoPopulacao);
    
    // NOVA ESTRATÉGIA: 90% CONVERGÊNCIA + 10% EXPLORAÇÃO
    
    // 1. CONVERGÊNCIA (90% da população)
    int numConvergencia = static_cast<int>(tamanhoPopulacao * TAXA_CONVERGENCIA);
    
    // Selecionar elite para base da convergência
    auto elite = selecionarElite();
    
    // Criar 90% da população baseada na elite (convergência forte)
    std::uniform_int_distribution<int> eliteDist(0, static_cast<int>(elite.size()) - 1);
    std::uniform_real_distribution<double> realDist(0.0, 1.0);
    
    for (int i = 0; i < numConvergencia; ++i) {
        // Selecionar um elitista aleatório como base
        const auto& elitistBase = elite[eliteDist(rng)];
        auto genes = elitistBase.rede->copiarCamadasParaVetor();
        
        // Aplicar diferentes níveis de mutação baseado na posição
        double intensidadeVariacao = static_cast<double>(i) / numConvergencia; // 0.0 a 1.0
        
        if (intensidadeVariacao < 0.3) {
            // 30% primeiros: cópia quase exata (convergência máxima)
            mutacaoMinima(genes);
        } else if (intensidadeVariacao < 0.6) {
            // 30% seguintes: mutação suave
            mutacaoSuave(genes);
        } else {
            // 40% restantes: mutação moderada entre elitistas
            const auto& elitist2 = elite[eliteDist(rng)];
            auto genes2 = elitist2.rede->copiarCamadasParaVetor();
            auto resultado = crossover(genes, genes2);
            genes = std::move(resultado.first); // Usar o primeiro filho do crossover
            mutacao(genes);
        }
        
        auto novoInd = criarIndividuo();
        novoInd.rede->copiarVetorParaCamadas(genes);
        novaPopulacao.emplace_back(std::move(novoInd));
    }
    
    // 2. EXPLORAÇÃO (10% da população)
    int numExploracao = tamanhoPopulacao - numConvergencia;
    for (int i = 0; i < numExploracao; ++i) {
        // Indivíduos completamente novos para exploração
        novaPopulacao.emplace_back(criarIndividuo());
    }
    
    populacao = std::move(novaPopulacao);
}

void AlgoritmoGenetico::mutacaoMinima(std::vector<double>& pesos) {
    std::uniform_real_distribution<double> chanceDist(0.0, 1.0);
    
    for (double& peso : pesos) {
        if (chanceDist(rng) < 0.05) { // Apenas 5% de chance
            peso += normalRandom(0.0, 0.01); // Mutação muito pequena
        }
    }
}

double AlgoritmoGenetico::getMelhorFitness() const {
    double melhor = -std::numeric_limits<double>::max();
    for (const auto& ind : populacao) {
        melhor = std::max(melhor, ind.fitness);
    }
    return melhor;
}

double AlgoritmoGenetico::getMediaFitness() const {
    if (populacao.empty()) return 0.0;
    
    double soma = 0.0;
    for (const auto& ind : populacao) {
        soma += ind.fitness;
    }
    return soma / populacao.size();
}

void AlgoritmoGenetico::ajustarParametros() {
    // Aumenta a taxa e intensidade de mutação se ficar estagnado
    if (geracoesSemMelhoria > 5) {
        TAXA_MUTACAO = std::min(0.8, TAXA_MUTACAO * 1.5);
        INTENSIDADE_MUTACAO = std::min(0.8, INTENSIDADE_MUTACAO * 1.5);
    } else {
        TAXA_MUTACAO = TAXA_MUTACAO_PADRAO;
        INTENSIDADE_MUTACAO = INTENSIDADE_MUTACAO_PADRAO;
    }
}

void AlgoritmoGenetico::calcularNovidade() {
    for (auto& ind1 : populacao) {
        if (!ind1.rede) continue;
        
        double somaDistancias = 0.0;
        auto genes1 = ind1.rede->copiarCamadasParaVetor();
        
        for (const auto& ind2 : populacao) {
            if (&ind1 != &ind2 && ind2.rede) {
                auto genes2 = ind2.rede->copiarCamadasParaVetor();
                
                // Calcula distância euclidiana entre os genes
                double distancia = 0.0;
                size_t minSize = std::min(genes1.size(), genes2.size());
                for (size_t i = 0; i < minSize; ++i) {
                    double diff = genes1[i] - genes2[i];
                    distancia += diff * diff;
                }
                somaDistancias += std::sqrt(distancia);
            }
        }
        ind1.novidade = somaDistancias / (populacao.size() - 1);
    }
}

std::vector<Individuo> AlgoritmoGenetico::selecionarElite() {
    std::vector<Individuo> elite;
    std::vector<std::reference_wrapper<const Individuo>> candidatos;
    
    // Cria referências para ordenação sem cópia
    for (const auto& ind : populacao) {
        candidatos.emplace_back(std::cref(ind));
    }
    
    // Ordena por fitness e novidade
    std::sort(candidatos.begin(), candidatos.end(),
        [](const std::reference_wrapper<const Individuo>& a,
           const std::reference_wrapper<const Individuo>& b) {
            double scoreA = a.get().fitness * 0.7 + a.get().novidade * 0.3;
            double scoreB = b.get().fitness * 0.7 + b.get().novidade * 0.3;
            return scoreB < scoreA; // Ordem decrescente
        });
    
    // Seleciona os melhores
    int numElite = std::min(NUM_ELITISMO, static_cast<int>(candidatos.size()));
    elite.reserve(numElite);
    
    for (int i = 0; i < numElite; ++i) {
        const auto& original = candidatos[i].get();
        Individuo copia;
        copia.rede = std::make_unique<RedeNeural>(*original.rede);
        copia.fitness = original.fitness;
        copia.novidade = original.novidade;
        elite.emplace_back(std::move(copia));
    }
    
    return elite;
}

Individuo AlgoritmoGenetico::selecaoTorneio() {
    constexpr int TAMANHO_TORNEIO = 5;
    std::vector<const Individuo*> torneio;
    torneio.reserve(TAMANHO_TORNEIO);
    
    std::uniform_int_distribution<int> dist(0, static_cast<int>(populacao.size()) - 1);
    
    // Seleciona indivíduos aleatórios para o torneio
    for (int i = 0; i < TAMANHO_TORNEIO; ++i) {
        int idx = dist(rng);
        torneio.push_back(&populacao[idx]);
    }
    
    // Encontra o melhor do torneio considerando fitness e novidade
    const Individuo* melhor = torneio[0];
    double melhorScore = melhor->fitness * 0.7 + melhor->novidade * 0.3;
    
    for (size_t i = 1; i < torneio.size(); ++i) {
        double score = torneio[i]->fitness * 0.7 + torneio[i]->novidade * 0.3;
        if (score > melhorScore) {
            melhor = torneio[i];
            melhorScore = score;
        }
    }
    
    // Cria uma cópia do melhor indivíduo
    Individuo copia;
    copia.rede = std::make_unique<RedeNeural>(*melhor->rede);
    copia.fitness = melhor->fitness;
    copia.novidade = melhor->novidade;
    
    return copia;
}

double AlgoritmoGenetico::normalRandom(double mean, double stdDev) {
    return normalDist(rng) * stdDev + mean;
}

void AlgoritmoGenetico::mutacao(std::vector<double>& pesos) {
    std::uniform_real_distribution<double> chanceDist(0.0, 1.0);
    
    for (double& peso : pesos) {
        if (chanceDist(rng) < TAXA_MUTACAO) {
            peso += normalRandom(0.0, INTENSIDADE_MUTACAO);
        }
    }
}

void AlgoritmoGenetico::mutacaoSuave(std::vector<double>& pesos) {
    std::uniform_real_distribution<double> chanceDist(0.0, 1.0);
    
    for (double& peso : pesos) {
        if (chanceDist(rng) < TAXA_MUTACAO_SUAVE) {
            peso += normalRandom(0.0, INTENSIDADE_MUTACAO_SUAVE);
        }
    }
}

std::pair<std::vector<double>, std::vector<double>> AlgoritmoGenetico::crossover(
    const std::vector<double>& pesos1, const std::vector<double>& pesos2) {
    
    std::vector<double> filho1 = pesos1;
    std::vector<double> filho2 = pesos2;
    
    std::uniform_real_distribution<double> chanceDist(0.0, 1.0);
    size_t minSize = std::min(pesos1.size(), pesos2.size());
    
    for (size_t i = 0; i < minSize; ++i) {
        if (chanceDist(rng) < 0.5) {
            filho1[i] = pesos2[i];
            if (i < filho2.size()) {
                filho2[i] = pesos1[i];
            }
        }
    }
    
    return std::make_pair(std::move(filho1), std::move(filho2));
}