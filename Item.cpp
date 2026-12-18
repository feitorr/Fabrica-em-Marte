#include "Item.h"
#include "Settings.h"
using namespace std;


Item::Item(char simbolo, int instante) : simbolo(simbolo), valor(0), instante(instante) {
    if (simbolo == 'f')      { nome = "minerio de ferro"; valor = Settings::valor_minerio_ferro; }
    else if (simbolo == 's') { nome = "silicio bruto";    valor = Settings::valor_silicio_bruto; }
    else if (simbolo == 'g') { nome = "gelo";             valor = Settings::valor_gelo; }
    else if (simbolo == 'p') { nome = "placa de ferro";   valor = Settings::valor_placa_ferro; }
    else if (simbolo == 'i') { nome = "silicio puro";     valor = Settings::valor_silicio_puro; }
    else if (simbolo == 'a') { nome = "agua";             valor = Settings::valor_agua; }
    else if (simbolo == 'k') { nome = "kit de habitat";   valor = Settings::valor_kit_habitat; }
}

char Item::obtemSimbolo() const {
    return simbolo;
}
string Item::obtemNome() const {
    return nome;
}
int Item::obtemValor() const {
    return valor;
}
int Item::obtemInstante() const {
    return instante;
}
void Item::defineInstante(int novoInstante) {
    instante = novoInstante;
}

// Só o minério de ferro, o silício bruto e o gelo são matérias-primas.
bool Item::eMateriaPrima() const {
    return simbolo == 'f' || simbolo == 's' || simbolo == 'g';
}

// Devolve o símbolo do produto refinado  Se não for matéria-prima devolve ' '.
char Item::transformaEm() const {
    if (simbolo == 'f') return 'p';
    if (simbolo == 's') return 'i';
    if (simbolo == 'g') return 'a';
    return ' ';
}
