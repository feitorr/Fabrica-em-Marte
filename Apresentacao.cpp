#include "Apresentacao.h"
#include "Ecra.h"
#include <string>
using namespace std;

void Apresentacao::mostraFabrica(const Fabrica& fabrica) const {
    int linhasFabrica = fabrica.obtemNumLinhas();
    int colunasFabrica = fabrica.obtemNumColunas();
    int alturaMoldura = linhasFabrica + 3;      // moldura + régua das colunas + linhas + moldura
    int larguraMoldura = colunasFabrica + 3;    // moldura + régua das linhas + colunas + moldura
    int colunaPainel = larguraMoldura + 1;
    int alturaPainel = 14;
    int larguraPainel = 40;

    int alturaEcra = alturaMoldura;
    if (alturaPainel > alturaEcra)
        alturaEcra = alturaPainel;
    Ecra ecra(alturaEcra, colunaPainel + larguraPainel);


    ecra.desenhaMoldura(0, 0, alturaMoldura, larguraMoldura);

    for (int j = 0; j < colunasFabrica; j++) {          // régua das colunas
        char letra = 'A' + j;
        ecra.escreveCaracter(1, 2 + j, letra);
    }

    for (int i = 0; i < linhasFabrica; i++) {
        char letra = 'A' + i;
        ecra.escreveCaracter(2 + i, 1, letra);        // régua das linhas
        for (int j = 0; j < colunasFabrica; j++) {
            Maquina* maquina = fabrica.obtemMaquina(i, j);
            if (maquina != nullptr)
                ecra.escreveCaracter(2 + i, 2 + j, maquina->obtemSimbolo());
            else
                ecra.escreveCaracter(2 + i, 2 + j, fabrica.obtemTerreno(i, j).obtemSimbolo());
        }
    }

    // Painel de estado
    ecra.desenhaMoldura(0, colunaPainel, alturaPainel, larguraPainel);
    int coluna = colunaPainel + 2;
    ecra.escreveTexto(1, coluna, "Instante: " + to_string(fabrica.obtemInstante()));
    ecra.escreveTexto(2, coluna, "Creditos: " + to_string(fabrica.obtemCreditos()));
    ecra.escreveTexto(3, coluna, "Maquinas: " + to_string(fabrica.obtemNumMaquinas()));
    ecra.escreveTexto(4, coluna, "Engenheiros: " + to_string(fabrica.obtemNumEngenheiros()));
    ecra.escreveTexto(6, coluna, "No ultimo instante:");

    for (int k = 0; k < fabrica.obtemNumResumo() && 7 + k < alturaPainel - 1; k++)
        ecra.escreveTexto(7 + k, coluna + 1, fabrica.obtemResumo(k));

    ecra.mostraNaConsola();
}