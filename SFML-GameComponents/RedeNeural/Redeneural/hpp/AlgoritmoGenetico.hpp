#ifndef ALGORITMOGENETICO_HPP
#define ALGORITMOGENETICO_HPP

#include "RedeNeural.hpp"
#include <vector>
#include <memory>
#include <functional>
#include <random>

struct Individuo {
    std::unique_ptr<RedeNeural> rede;
    double fitness;
    double novidade;
    
    Individuo() : fitness(0.0), novidade(0.0) {}
    
    Individuo(const Individuo& other) 
        : fitness(other.fitness), novidade(other.novidade) {
        if (other.rede) {
            rede = std::make_unique<RedeNeural>(*other.rede);
        }
    }
    
    Individuo& operator=(const Individuo& other) {
        if (this != &other) {
            fitness = other.fitness;
            novidade = other.novidade;
            if (other.rede) {
                rede = std::make_unique<RedeNeural>(*other.rede);
            } else {
                rede.reset();
            }
        }
        return *this;
    }
    
    Individuo(Individuo&& other) noexcept
        : rede(std::move(other.rede)), fitness(other.fitness), novidade(other.novidade) {}
    
    Individuo& operator=(Individuo&& other) noexcept {
        if (this != &other) {
            rede = std::move(other.rede);
            fitness = other.fitness;
            novidade = other.novidade;
        }
        return *this;
    }
};

class AlgoritmoGenetico {
public:
    static constexpr double TAXA_MUTACAO_PADRAO = 0.3;
    static constexpr double INTENSIDADE_MUTACAO_PADRAO = 0.3;
    static constexpr double TAXA_CROSSOVER_PADRAO = 0.7;
    static constexpr int NUM_ELITISMO = 100;
    static constexpr double TAXA_NOVOS_INDIVIDUOS = 0.1;
    static constexpr double TAXA_CONVERGENCIA = 0.9;
    static constexpr double TAXA_MUTACAO_SUAVE = 0.1;
    static constexpr double INTENSIDADE_MUTACAO_SUAVE = 0.1;

private:
    std::vector<Individuo> populacao;
    int tamanhoPopulacao;
    int numCamadasEscondidas;
    int numEntradas;
    int numNeuroniosEscondidos;
    int numSaidas;
    int geracoesSemMelhoria;
    double melhorFitnessAnterior;
    double TAXA_MUTACAO;
    double INTENSIDADE_MUTACAO;
    double TAXA_CROSSOVER;
    
    static std::mt19937 rng;
    static std::normal_distribution<double> normalDist;

public:
    AlgoritmoGenetico(int tamPopulacao, int numCamadasEscondidas, 
                     int numEntradas, int numNeuroniosEscondidos, int numSaidas);
    
    void inicializarPopulacao();
    void avaliarPopulacao(const std::function<double(const RedeNeural&)>& funcaoAvaliacao);
    void evoluir();
    
    double getMelhorFitness() const;
    double getMediaFitness() const;
    
    Individuo& getIndividuo(int index) { return populacao[index]; }
    const Individuo& getIndividuo(int index) const { return populacao[index]; }
    void setIndividuoFitness(int index, double fitness) { populacao[index].fitness = fitness; }
    int getTamanhoPopulacao() const { return static_cast<int>(populacao.size()); }
    
    double getTaxaMutacao() const { return TAXA_MUTACAO; }
    double getIntensidadeMutacao() const { return INTENSIDADE_MUTACAO; }
    double getTaxaCrossover() const { return TAXA_CROSSOVER; }
    int getGeracoesSemMelhoria() const { return geracoesSemMelhoria; }

private:
    Individuo criarIndividuo();
    void ajustarParametros();
    void calcularNovidade();
    std::vector<Individuo> selecionarElite();
    Individuo selecaoTorneio();
    
    static double normalRandom(double mean = 0.0, double stdDev = 1.0);
    void mutacao(std::vector<double>& pesos);
    void mutacaoSuave(std::vector<double>& pesos);
    void mutacaoMinima(std::vector<double>& pesos);
    std::pair<std::vector<double>, std::vector<double>> crossover(
        const std::vector<double>& pesos1, const std::vector<double>& pesos2);
};

#endif // ALGORITMOGENETICO_HPP