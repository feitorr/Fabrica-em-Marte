#ifndef TERRENO_H
#define TERRENO_H

#include <string>

// Representa os diferentes tipos de terreno existentes na fábrica.
class Terreno {
private:
    char tipo;
    int quantidade;

public:
    Terreno(char tipoTerreno = '.', int quantidadeInicial = 0);

    bool eSolo() const;
    char obtemSimbolo() const;
    std::string obtemDescricao() const;
    bool eCratera() const;

    // Extrai uma unidade de material e devolve o respetivo símbolo.
    char extrai();
};

#endif