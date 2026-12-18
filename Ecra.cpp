#include "Ecra.h"
#include <iostream>
#include <sstream>
using namespace std;

// Construtor: inicializa as dimensões do ecrã e o cursor.
// Limita as dimensões aos valores máximos definidos em Settings
// e limpa o buffer.
Ecra::Ecra(int linhas, int colunas): numLinhas(linhas), numColunas(colunas), cursorLinha(0), cursorColuna(0) {
    if (numLinhas < 1)
        numLinhas = 1;
    if (numLinhas > Settings::ecra_max_linhas)
        numLinhas = Settings::ecra_max_linhas;
    if (numColunas < 1)
        numColunas = 1;
    if (numColunas > Settings::ecra_max_colunas)
        numColunas = Settings::ecra_max_colunas;
    limpa();
}

// Única função que escreve diretamente no buffer.
void Ecra::guardaCaracter(int linha, int coluna, char caracter) {
    if (linha >= 0 && linha < numLinhas && coluna >= 0 && coluna < numColunas)
        buffer[linha][coluna] = caracter;
}


void Ecra::limpa() {
    for (int i = 0; i < numLinhas; i++)
        for (int j = 0; j < numColunas; j++)
            buffer[i][j] = ' ';
    cursorLinha = 0;
    cursorColuna = 0;
}

// Altera a posição atual do cursor.
void Ecra::posicionaCursor(int linha, int coluna) {
    cursorLinha = linha;
    cursorColuna = coluna;
}

// Posiciona o cursor e escreve um carácter no buffer.
void Ecra::escreveCaracter(int linha, int coluna, char caracter) {
    posicionaCursor(linha, coluna);
    guardaCaracter(cursorLinha, cursorColuna, caracter);
    cursorColuna++;
}

// Escreve um texto no buffer, carácter a carácter,
// começando na posição indicada.
void Ecra::escreveTexto(int linha, int coluna, const string& texto) {
    posicionaCursor(linha, coluna);

    for (char caracter : texto) {
        guardaCaracter(cursorLinha, cursorColuna, caracter);
        cursorColuna++;
    }
}

// Desenha uma moldura retangular utilizando '-', '|' e '+'.
void Ecra::desenhaMoldura(int linha, int coluna, int altura, int largura) {
    if (altura < 2 || largura < 2)
        return;

    // Lados superior e inferior.
    for (int j = 1; j < largura - 1; j++) {
        guardaCaracter(linha, coluna + j, '-');
        guardaCaracter(linha + altura - 1, coluna + j, '-');
    }

    // Lados esquerdo e direito.
    for (int i = 1; i < altura - 1; i++) {
        guardaCaracter(linha + i, coluna, '|');
        guardaCaracter(linha + i, coluna + largura - 1, '|');
    }

    // Desenha os quatro cantos.
    guardaCaracter(linha, coluna, '+');
    guardaCaracter(linha, coluna + largura - 1, '+');
    guardaCaracter(linha + altura - 1, coluna, '+');
    guardaCaracter(linha + altura - 1, coluna + largura - 1, '+');
}

// Constrói uma cadeia de caracteres com todo o conteudo do buffer
// e apresenta-a na consola de uma só vez.
void Ecra::mostraNaConsola() const {
    ostringstream oss;
    for (int i = 0; i < numLinhas; i++) {
        for (int j = 0; j < numColunas; j++)
            oss << buffer[i][j];
        oss << '\n';
    }
    cout << oss.str();
}