#ifndef ITEM_H
#define ITEM_H

#include <string>

// Os itens são criados com new e passam de máquina em máquina através de ponteiros.
class Item {
private:
    char simbolo;       // f, s, g, p, i, a ou k
    std::string nome;
    int valor;          // valor em créditos
    int instante;       // instante em que entrou na máquina onde está

public:
    Item(char simbolo, int instante);

    char obtemSimbolo() const;
    std::string obtemNome() const;
    int obtemValor() const;
    int obtemInstante() const;
    void defineInstante(int novoInstante);

    bool eMateriaPrima() const;
    char transformaEm() const;
};

#endif
