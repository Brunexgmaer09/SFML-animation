#include "RedeNeural.hpp"
#include <random>
#include <algorithm>

std::mt19937 RedeNeural::rng(std::random_device{}());

Neuronio::Neuronio(int quantidadeLigacoes) : erro(0.0), saida(0.0) {
    if (quantidadeLigacoes < 0) {
        throw std::invalid_argument("Quantidade de ligações deve ser não-negativa");
    }
    
    pesos.resize(quantidadeLigacoes);
    
    // Inicialização Xavier
    if (quantidadeLigacoes > 0) {
        std::uniform_real_distribution<double> dis(-1.0, 1.0);
        double fator = std::sqrt(2.0 / quantidadeLigacoes);
        
        for (double& peso : pesos) {
            peso = dis(RedeNeural::rng) * fator;
        }
    }
}

Camada::Camada(int quantidadeNeuronios, int quantidadeLigacoes) {
    if (quantidadeNeuronios <= 0) {
        throw std::invalid_argument("Quantidade de neurônios deve ser positiva");
    }
    
    neuronios.reserve(quantidadeNeuronios);
    for (int i = 0; i < quantidadeNeuronios; ++i) {
        neuronios.emplace_back(std::make_unique<Neuronio>(quantidadeLigacoes));
    }
}

RedeNeural::RedeNeural(int quantidadeEscondidas, int qtdNeuroniosEntrada, 
                       int qtdNeuroniosEscondida, int qtdNeuroniosSaida) {
    if (quantidadeEscondidas <= 0 || qtdNeuroniosEntrada <= 0 || 
        qtdNeuroniosEscondida <= 0 || qtdNeuroniosSaida <= 0) {
        throw std::invalid_argument("Quantidade de neurônios deve ser positiva");
    }
    
    camadaEntrada = std::make_unique<Camada>(qtdNeuroniosEntrada, 0);
    camadaSaida = std::make_unique<Camada>(qtdNeuroniosSaida, qtdNeuroniosEscondida);
    
    camadasEscondidas.reserve(quantidadeEscondidas);
    for (int i = 0; i < quantidadeEscondidas; ++i) {
        int entradasCamada = (i == 0) ? qtdNeuroniosEntrada : qtdNeuroniosEscondida;
        camadasEscondidas.emplace_back(
            std::make_unique<Camada>(qtdNeuroniosEscondida, entradasCamada)
        );
    }
}

RedeNeural::RedeNeural(const RedeNeural& other) {
    // Copia camada de entrada
    camadaEntrada = std::make_unique<Camada>(
        other.camadaEntrada->getQuantidadeNeuronios(), 0
    );
    
    // Copia camada de saída
    int qtdEscondida = other.camadasEscondidas.empty() ? 0 : 
                      other.camadasEscondidas.back()->getQuantidadeNeuronios();
    camadaSaida = std::make_unique<Camada>(
        other.camadaSaida->getQuantidadeNeuronios(), qtdEscondida
    );
    
    // Copia camadas escondidas
    camadasEscondidas.reserve(other.camadasEscondidas.size());
    for (size_t i = 0; i < other.camadasEscondidas.size(); ++i) {
        int entradasCamada = (i == 0) ? other.camadaEntrada->getQuantidadeNeuronios() : 
                            other.camadasEscondidas[i-1]->getQuantidadeNeuronios();
        camadasEscondidas.emplace_back(std::make_unique<Camada>(
            other.camadasEscondidas[i]->getQuantidadeNeuronios(), entradasCamada
        ));
    }
    
    // Copia os pesos
    auto pesos = other.copiarCamadasParaVetor();
    copiarVetorParaCamadas(pesos);
}

RedeNeural& RedeNeural::operator=(const RedeNeural& other) {
    if (this != &other) {
        RedeNeural temp(other);
        *this = std::move(temp);
    }
    return *this;
}

void RedeNeural::calcularSaida() {
    if (camadasEscondidas.empty()) {
        throw std::runtime_error("Rede neural deve ter pelo menos uma camada escondida");
    }
    
    // Propaga valores da entrada para primeira camada escondida
    for (int i = 0; i < camadasEscondidas[0]->getQuantidadeNeuronios(); ++i) {
        double soma = 0.0;
        for (int j = 0; j < camadaEntrada->getQuantidadeNeuronios(); ++j) {
            soma += camadaEntrada->getNeuronio(j).getSaida() * 
                    camadasEscondidas[0]->getNeuronio(i).getPeso(j);
        }
        camadasEscondidas[0]->getNeuronio(i).setSaida(std::tanh(soma));
    }
    
    // Propaga entre camadas escondidas
    for (size_t c = 1; c < camadasEscondidas.size(); ++c) {
        for (int i = 0; i < camadasEscondidas[c]->getQuantidadeNeuronios(); ++i) {
            double soma = 0.0;
            for (int j = 0; j < camadasEscondidas[c-1]->getQuantidadeNeuronios(); ++j) {
                soma += camadasEscondidas[c-1]->getNeuronio(j).getSaida() * 
                        camadasEscondidas[c]->getNeuronio(i).getPeso(j);
            }
            camadasEscondidas[c]->getNeuronio(i).setSaida(std::tanh(soma));
        }
    }
    
    // Propaga para camada de saída
    auto& ultimaCamadaEscondida = *camadasEscondidas.back();
    for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
        double soma = 0.0;
        for (int j = 0; j < ultimaCamadaEscondida.getQuantidadeNeuronios(); ++j) {
            soma += ultimaCamadaEscondida.getNeuronio(j).getSaida() * 
                    camadaSaida->getNeuronio(i).getPeso(j);
        }
        camadaSaida->getNeuronio(i).setSaida(sigmoid(soma));
    }
}

void RedeNeural::copiarParaEntrada(const std::vector<double>& vetorEntrada) {
    int tamanho = std::min(static_cast<int>(vetorEntrada.size()), 
                          camadaEntrada->getQuantidadeNeuronios());
    
    for (int i = 0; i < tamanho; ++i) {
        camadaEntrada->getNeuronio(i).setSaida(vetorEntrada[i]);
    }
}

std::vector<double> RedeNeural::copiarDaSaida() const {
    std::vector<double> vetorSaida;
    vetorSaida.reserve(camadaSaida->getQuantidadeNeuronios());
    
    for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
        vetorSaida.push_back(camadaSaida->getNeuronio(i).getSaida());
    }
    
    return vetorSaida;
}

double RedeNeural::sigmoid(double x) {
    return 1.0 / (1.0 + std::exp(-x));
}

double RedeNeural::relu(double x) {
    return x > 0.0 ? x : x * 0.01; // Leaky ReLU
}

double RedeNeural::derivadaTanh(double x) {
    return 1.0 - (x * x);
}

double RedeNeural::derivadaSigmoid(double x) {
    return x * (1.0 - x);
}

int RedeNeural::getQuantidadePesos() const {
    int total = 0;
    
    // Pesos da primeira camada escondida
    if (!camadasEscondidas.empty()) {
        total += camadasEscondidas[0]->getQuantidadeNeuronios() * 
                 camadaEntrada->getQuantidadeNeuronios();
    }
    
    // Pesos entre camadas escondidas
    for (size_t i = 1; i < camadasEscondidas.size(); ++i) {
        total += camadasEscondidas[i]->getQuantidadeNeuronios() * 
                 camadasEscondidas[i-1]->getQuantidadeNeuronios();
    }
    
    // Pesos da camada de saída
    if (!camadasEscondidas.empty()) {
        total += camadaSaida->getQuantidadeNeuronios() * 
                 camadasEscondidas.back()->getQuantidadeNeuronios();
    }
    
    return total;
}

void RedeNeural::copiarVetorParaCamadas(const std::vector<double>& vetor) {
    size_t pos = 0;
    
    // Copia para primeira camada escondida
    if (!camadasEscondidas.empty()) {
        for (int i = 0; i < camadasEscondidas[0]->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadaEntrada->getQuantidadeNeuronios(); ++j) {
                if (pos < vetor.size()) {
                    camadasEscondidas[0]->getNeuronio(i).setPeso(j, vetor[pos++]);
                }
            }
        }
    }
    
    // Copia entre camadas escondidas
    for (size_t c = 1; c < camadasEscondidas.size(); ++c) {
        for (int i = 0; i < camadasEscondidas[c]->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadasEscondidas[c-1]->getQuantidadeNeuronios(); ++j) {
                if (pos < vetor.size()) {
                    camadasEscondidas[c]->getNeuronio(i).setPeso(j, vetor[pos++]);
                }
            }
        }
    }
    
    // Copia para camada de saída
    if (!camadasEscondidas.empty()) {
        for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadasEscondidas.back()->getQuantidadeNeuronios(); ++j) {
                if (pos < vetor.size()) {
                    camadaSaida->getNeuronio(i).setPeso(j, vetor[pos++]);
                }
            }
        }
    }
}

std::vector<double> RedeNeural::copiarCamadasParaVetor() const {
    std::vector<double> vetor;
    
    // Copia da primeira camada escondida
    if (!camadasEscondidas.empty()) {
        for (int i = 0; i < camadasEscondidas[0]->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadaEntrada->getQuantidadeNeuronios(); ++j) {
                vetor.push_back(camadasEscondidas[0]->getNeuronio(i).getPeso(j));
            }
        }
    }
    
    // Copia entre camadas escondidas
    for (size_t c = 1; c < camadasEscondidas.size(); ++c) {
        for (int i = 0; i < camadasEscondidas[c]->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadasEscondidas[c-1]->getQuantidadeNeuronios(); ++j) {
                vetor.push_back(camadasEscondidas[c]->getNeuronio(i).getPeso(j));
            }
        }
    }
    
    // Copia da camada de saída
    if (!camadasEscondidas.empty()) {
        for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadasEscondidas.back()->getQuantidadeNeuronios(); ++j) {
                vetor.push_back(camadaSaida->getNeuronio(i).getPeso(j));
            }
        }
    }
    
    return vetor;
}

RedeNeural::DadosRede RedeNeural::salvarRede() const {
    DadosRede dados;
    dados.quantidadeEscondidas = static_cast<int>(camadasEscondidas.size());
    dados.qtdNeuroniosEntrada = camadaEntrada->getQuantidadeNeuronios();
    dados.qtdNeuroniosEscondida = camadasEscondidas.empty() ? 0 : 
                                 camadasEscondidas[0]->getQuantidadeNeuronios();
    dados.qtdNeuroniosSaida = camadaSaida->getQuantidadeNeuronios();
    dados.pesos = copiarCamadasParaVetor();
    
    return dados;
}

std::unique_ptr<RedeNeural> RedeNeural::carregarRede(const DadosRede& dados) {
    auto rede = std::make_unique<RedeNeural>(
        dados.quantidadeEscondidas,
        dados.qtdNeuroniosEntrada,
        dados.qtdNeuroniosEscondida,
        dados.qtdNeuroniosSaida
    );
    
    rede->copiarVetorParaCamadas(dados.pesos);
    return rede;
}

void RedeNeural::treinar(const std::vector<double>& entrada, 
                        const std::vector<double>& saidaEsperada) {
    copiarParaEntrada(entrada);
    calcularSaida();
    calcularErro(saidaEsperada);
    backpropagation();
}

void RedeNeural::calcularErro(const std::vector<double>& saidaEsperada) {
    if (saidaEsperada.size() != static_cast<size_t>(camadaSaida->getQuantidadeNeuronios())) {
        throw std::invalid_argument("Tamanho da saída esperada não coincide com saída da rede");
    }
    
    // Calcular erro na camada de saída
    for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
        double saida = camadaSaida->getNeuronio(i).getSaida();
        double erro = saidaEsperada[i] - saida;
        camadaSaida->getNeuronio(i).setErro(erro * derivadaSigmoid(saida));
    }
}

void RedeNeural::backpropagation() {
    if (camadasEscondidas.empty()) return;
    
    // Propagação do erro da camada de saída para a última camada escondida
    auto& ultimaCamadaEscondida = *camadasEscondidas.back();
    for (int i = 0; i < ultimaCamadaEscondida.getQuantidadeNeuronios(); ++i) {
        double erro = 0.0;
        for (int j = 0; j < camadaSaida->getQuantidadeNeuronios(); ++j) {
            erro += camadaSaida->getNeuronio(j).getErro() * 
                    camadaSaida->getNeuronio(j).getPeso(i);
        }
        double saida = ultimaCamadaEscondida.getNeuronio(i).getSaida();
        ultimaCamadaEscondida.getNeuronio(i).setErro(erro * derivadaTanh(saida));
    }
    
    // Propagação do erro entre camadas escondidas
    for (int c = static_cast<int>(camadasEscondidas.size()) - 2; c >= 0; --c) {
        for (int i = 0; i < camadasEscondidas[c]->getQuantidadeNeuronios(); ++i) {
            double erro = 0.0;
            for (int j = 0; j < camadasEscondidas[c+1]->getQuantidadeNeuronios(); ++j) {
                erro += camadasEscondidas[c+1]->getNeuronio(j).getErro() * 
                        camadasEscondidas[c+1]->getNeuronio(j).getPeso(i);
            }
            double saida = camadasEscondidas[c]->getNeuronio(i).getSaida();
            camadasEscondidas[c]->getNeuronio(i).setErro(erro * derivadaTanh(saida));
        }
    }
    
    // Atualização dos pesos da camada de saída
    for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
        for (int j = 0; j < ultimaCamadaEscondida.getQuantidadeNeuronios(); ++j) {
            double deltaPeso = TAXA_APRENDIZADO * 
                              camadaSaida->getNeuronio(i).getErro() * 
                              ultimaCamadaEscondida.getNeuronio(j).getSaida();
            double novoPeso = camadaSaida->getNeuronio(i).getPeso(j) + deltaPeso;
            camadaSaida->getNeuronio(i).setPeso(j, novoPeso);
        }
    }
    
    // Atualização dos pesos entre camadas escondidas
    for (size_t c = 1; c < camadasEscondidas.size(); ++c) {
        for (int i = 0; i < camadasEscondidas[c]->getQuantidadeNeuronios(); ++i) {
            for (int j = 0; j < camadasEscondidas[c-1]->getQuantidadeNeuronios(); ++j) {
                double deltaPeso = TAXA_APRENDIZADO * 
                                  camadasEscondidas[c]->getNeuronio(i).getErro() * 
                                  camadasEscondidas[c-1]->getNeuronio(j).getSaida();
                double novoPeso = camadasEscondidas[c]->getNeuronio(i).getPeso(j) + deltaPeso;
                camadasEscondidas[c]->getNeuronio(i).setPeso(j, novoPeso);
            }
        }
    }
    
    // Atualização dos pesos da primeira camada escondida
    for (int i = 0; i < camadasEscondidas[0]->getQuantidadeNeuronios(); ++i) {
        for (int j = 0; j < camadaEntrada->getQuantidadeNeuronios(); ++j) {
            double deltaPeso = TAXA_APRENDIZADO * 
                              camadasEscondidas[0]->getNeuronio(i).getErro() * 
                              camadaEntrada->getNeuronio(j).getSaida();
            double novoPeso = camadasEscondidas[0]->getNeuronio(i).getPeso(j) + deltaPeso;
            camadasEscondidas[0]->getNeuronio(i).setPeso(j, novoPeso);
        }
    }
}

double RedeNeural::calcularErroQuadratico(const std::vector<double>& saidaEsperada) {
    if (saidaEsperada.size() != static_cast<size_t>(camadaSaida->getQuantidadeNeuronios())) {
        throw std::invalid_argument("Tamanho da saída esperada não coincide com saída da rede");
    }
    
    double erroTotal = 0.0;
    for (int i = 0; i < camadaSaida->getQuantidadeNeuronios(); ++i) {
        double diferenca = saidaEsperada[i] - camadaSaida->getNeuronio(i).getSaida();
        erroTotal += diferenca * diferenca;
    }
    return erroTotal / 2.0;
}