#ifndef REDENEURAL_HPP
#define REDENEURAL_HPP

#include <vector>
#include <memory>
#include <random>
#include <stdexcept>
#include <cmath>

class Neuronio {
private:
    std::vector<double> pesos;
    double erro;
    double saida;

public:
    explicit Neuronio(int quantidadeLigacoes);
    
    double getSaida() const { return saida; }
    void setSaida(double valor) { saida = valor; }
    
    double getErro() const { return erro; }
    void setErro(double valor) { erro = valor; }
    
    double getPeso(int index) const { return pesos[index]; }
    void setPeso(int index, double valor) { pesos[index] = valor; }
    
    int getQuantidadeLigacoes() const { return static_cast<int>(pesos.size()); }
    const std::vector<double>& getPesos() const { return pesos; }
};

class Camada {
private:
    std::vector<std::unique_ptr<Neuronio>> neuronios;

public:
    Camada(int quantidadeNeuronios, int quantidadeLigacoes);
    
    Neuronio& getNeuronio(int index) const { return *neuronios[index]; }
    int getQuantidadeNeuronios() const { return static_cast<int>(neuronios.size()); }
};

class RedeNeural {
public:
    static constexpr double TAXA_APRENDIZADO = 0.1;
    static constexpr double TAXA_PESO_INICIAL = 1.0;
    static constexpr int BIAS = 1;

private:
    friend class Neuronio; // permite que Neuronio acesse RNG estático
    std::unique_ptr<Camada> camadaEntrada;
    std::unique_ptr<Camada> camadaSaida;
    std::vector<std::unique_ptr<Camada>> camadasEscondidas;
    
    static std::mt19937 rng;

public:
    RedeNeural(int quantidadeEscondidas, int qtdNeuroniosEntrada, 
               int qtdNeuroniosEscondida, int qtdNeuroniosSaida);
    
    ~RedeNeural() = default;
    RedeNeural(const RedeNeural& other);
    RedeNeural& operator=(const RedeNeural& other);
    RedeNeural(RedeNeural&& other) noexcept = default;
    RedeNeural& operator=(RedeNeural&& other) noexcept = default;
    
    void calcularSaida();
    void copiarParaEntrada(const std::vector<double>& vetorEntrada);
    std::vector<double> copiarDaSaida() const;
    
    static double sigmoid(double x);
    static double relu(double x);
    static double derivadaTanh(double x);
    static double derivadaSigmoid(double x);
    
    int getQuantidadePesos() const;
    void copiarVetorParaCamadas(const std::vector<double>& vetor);
    std::vector<double> copiarCamadasParaVetor() const;
    
    struct DadosRede {
        int quantidadeEscondidas;
        int qtdNeuroniosEntrada;
        int qtdNeuroniosEscondida;
        int qtdNeuroniosSaida;
        std::vector<double> pesos;
    };
    
    DadosRede salvarRede() const;
    static std::unique_ptr<RedeNeural> carregarRede(const DadosRede& dados);
    
    void treinar(const std::vector<double>& entrada, const std::vector<double>& saidaEsperada);
    void calcularErro(const std::vector<double>& saidaEsperada);
    void backpropagation();
    double calcularErroQuadratico(const std::vector<double>& saidaEsperada);
    
    const std::vector<std::unique_ptr<Camada>>& getCamadasEscondidas() const { return camadasEscondidas; }
    const Camada& getCamadaSaida() const { return *camadaSaida; }
    const Camada& getCamadaEntrada() const { return *camadaEntrada; }
};

#endif // REDENEURAL_HPP