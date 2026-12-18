#ifndef SIMULADOR_H
#define SIMULADOR_H

#include <string>
#include "Fabrica.h"
#include "Comandos.h"

class Simulador {
private:
    Fabrica* fabrica;               // nullptr enquanto não for criada
    Comando** comandos;             // array dinâmico de ponteiros para os comandos
    int numComandos;
    bool sair;

    // Cópias gravadas: a cópia copias[i] tem o nome nomes[i].
    Fabrica** copias;
    std::string* nomes;
    int numCopias;
    int procuraCopia(const std::string& nome) const;

public:
    Simulador();
    ~Simulador();
    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;

    void corre();                                   // lê comandos do teclado
    void processaLinha(const std::string& linha);

    Fabrica* obtemFabrica() const;
    void defineFabrica(Fabrica* nova);
    void mostra() const;

    int obtemNumComandos() const;
    Comando* obtemComando(int i) const;
    Comando* procuraComando(const std::string& nome) const;

    void grava(const std::string& nome);
    void recupera(const std::string& nome);

    void termina();
    bool terminou() const;
};
#endif
