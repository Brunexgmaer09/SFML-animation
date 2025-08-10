#include "FuncoesAuxiliares.hpp"
#include <algorithm>
#include <numeric>

std::mt19937 FuncoesAuxiliares::rng(std::random_device{}());
std::uniform_real_distribution<double> FuncoesAuxiliares::realDist(-1.0, 1.0);

double FuncoesAuxiliares::getRandomValue() {
    return realDist(rng);
}

double FuncoesAuxiliares::calcularMelhorFitness(const std::vector<double>& resultados) {
    if (resultados.empty()) {
        return 0.0;
    }
    
    return *std::max_element(resultados.begin(), resultados.end());
}

double FuncoesAuxiliares::calcularMediaFitness(const std::vector<double>& resultados) {
    if (resultados.empty()) {
        return 0.0;
    }
    
    double soma = std::accumulate(resultados.begin(), resultados.end(), 0.0);
    return soma / resultados.size();
}