#ifndef FUNCOESAUXILIARES_HPP
#define FUNCOESAUXILIARES_HPP

#include <vector>
#include <random>

class FuncoesAuxiliares {
private:
    static std::mt19937 rng;
    static std::uniform_real_distribution<double> realDist;

public:
    static double getRandomValue();
    static double calcularMelhorFitness(const std::vector<double>& resultados);
    static double calcularMediaFitness(const std::vector<double>& resultados);
};

#endif // FUNCOESAUXILIARES_HPP