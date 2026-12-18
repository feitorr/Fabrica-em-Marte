#ifndef FABRICA_H
#define FABRICA_H

#include <string>
#include "Settings.h"
#include "Terreno.h"
#include "Maquina.h"
#include "Engenheiro.h"

// Classe principal que representa a fábrica e gere o seu funcionamento.
class Fabrica {
private:
    int numLinhas, numColunas;
    int creditos;
    int instante;

    // Grelha de terrenos e grelha de ponteiros para máquinas.
    Terreno grelha[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    Maquina* maquinas[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]{};
    int numMaquinas;

    // Engenheiros: array dinâmico de ponteiros com o tamanho exato.
    Engenheiro** engenheiros;
    int numEngenheiros;
    int proximoId;

    // Mensagens do último instante: array dinâmico de strings.
    std::string* resumo;
    int numResumo;

    // Quantos itens de cada tipo foram enviados para a Terra (pela ordem de TIPOS_ITENS).
    int enviados[7]{};

    int contaPosicoesSolo() const;
    void verificaDimensoes(int linhas, int colunas) const;
    void colocaTerrenosAleatorios(char tipo, int quantidade);
    int procuraEngenheiro(int id) const;
    void removeEngenheiro(int indice);

public:
    Fabrica(int linhas, int colunas);
    Fabrica(const std::string& nomeFicheiro);
    Fabrica(const Fabrica& outra);      // construtor por cópia (usado por grava e recupera)
    ~Fabrica();

    // A atribuição não é usada.
    Fabrica& operator=(const Fabrica&) = delete;

    // Consultas.
    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    int obtemCreditos() const;
    int obtemInstante() const;
    int obtemNumMaquinas() const;
    int obtemNumResumo() const;
    std::string obtemResumo(int i) const;
    int obtemNumEngenheiros() const;
    const Engenheiro* obtemEngenheiro(int i) const;
    int obtemEnviados(int i) const;
    int numeroAleatorio(int minimo, int maximo) const;

    bool posicaoValida(int linha, int coluna) const;
    const Terreno& obtemTerreno(int linha, int coluna) const;
    Maquina* obtemMaquina(int linha, int coluna) const;

    // Máquinas.
    void compra(char tipo, int linha, int coluna, char direcao);
    int vende(int linha, int coluna);
    void roda(int linha, int coluna, char direcao);
    void melhora(int linha, int coluna);

    // Engenheiros.
    int contrata(const std::string& nome);
    void atribui(int id, int linha, int coluna);
    void despede(int id);
    int numEngenheirosEm(const Maquina* maquina) const;

    // Créditos.
    void paga(int valor);
    void registaEnvio(const Item& item);

    // Tempo e extração.
    void avanca();
    char extrai(int linha, int coluna);
    void acrescentaResumo(const std::string& texto);
};

// Símbolos dos itens, pela ordem usada no array enviados.
const std::string TIPOS_ITENS = "fsgpiak";

#endif
