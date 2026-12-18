#ifndef ECRA_H
#define ECRA_H

#include <string>
#include "Settings.h"

// Classe responsável por gerir o ecrã onde a fábrica é apresentada.
class Ecra {
private:
    // Buffer bidimensional que guarda os caracteres apresentados.
    char buffer[Settings::ecra_max_linhas][Settings::ecra_max_colunas];

    // Dimensões atuais do ecrã e posição do cursor.
    int numLinhas, numColunas;
    int cursorLinha, cursorColuna;

    // Escreve um carácter no buffer, verificando os limites.
    void guardaCaracter(int linha, int coluna, char caracter);

public:
    Ecra(int linhas, int colunas);

    void limpa();
    void posicionaCursor(int linha, int coluna);
    void escreveCaracter(int linha, int coluna, char caracter);
    void escreveTexto(int linha, int coluna, const std::string& texto);
    void desenhaMoldura(int linha, int coluna, int altura, int largura);
    void mostraNaConsola() const;
};

#endif