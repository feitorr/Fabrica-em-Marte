#include "Posicao.h"
using namespace std;

// Inicializa uma posição com uma linha e uma coluna.
Posicao::Posicao(int l, int c) : linha(l), coluna(c) {}

int Posicao::getLinha() const { return linha; }
int Posicao::getColuna() const { return coluna; }

// Converte um texto com duas letras numa posição da fábrica.
// Por exemplo, "ce" corresponde à linha 2 e à coluna 4.
// Devolve false se o texto não tiver exatamente duas letras minúsculas.
bool Posicao::defineDeTexto(const string& texto) {
    if (texto.size() != 2)
        return false;
    if (texto[0] < 'a' || texto[0] > 'z')
        return false;
    if (texto[1] < 'a' || texto[1] > 'z')
        return false;

    linha = texto[0] - 'a';
    coluna = texto[1] - 'a';
    return true;
}

// transforma os números da posição em duas letras.
string Posicao::obtemTexto() const {
    string texto;
    texto += (char)('a' + linha);
    texto += (char)('a' + coluna);
    return texto;
}