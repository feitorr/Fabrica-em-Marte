#include "Terreno.h"
#include <sstream>
using namespace std;

// Construtor: inicializa o tipo de terreno e a quantidade de material.
Terreno::Terreno(char tipoTerreno, int quantidadeInicial)
    : tipo(tipoTerreno), quantidade(quantidadeInicial) {}

// Verifica se a posição corresponde a solo normal.
bool Terreno::eSolo() const {
    return tipo == '.';
}

// Devolve o símbolo que representa o terreno no ecrã.
// O solo normal é representado por um espaço vazio.
char Terreno::obtemSimbolo() const {
    if (tipo == '.')
        return ' ';
    return tipo;
}

// Devolve uma descrição textual do terreno e da quantidade de material.
string Terreno::obtemDescricao() const {
    ostringstream oss;

    if (tipo == '.') {
        oss << "Solo";
    }
    else if (tipo == '#') {
        oss << "Cratera";
    }
    else {
        if (tipo == '%')
            oss << "Deposito de ferro";
        else if (tipo == '$')
            oss << "Deposito de silicio";
        else
            oss << "Deposito de gelo";

        oss << " (" << quantidade << " unidades)";
    }

    return oss.str();
}

// Verifica se o terreno é uma cratera.
bool Terreno::eCratera() const {
    return tipo == '#';
}

// Extrai uma unidade de material do depósito.
// Devolve o símbolo correspondente ao material.
// Quando a quantidade chega a zero, o terreno passa a ser solo.
char Terreno::extrai() {
    char item = ' ';

    if (tipo == '%')
        item = 'f';
    else if (tipo == '$')
        item = 's';
    else if (tipo == '~')
        item = 'g';
    else
        return ' ';

    quantidade--;

    if (quantidade <= 0)
        tipo = '.';

    return item;
}