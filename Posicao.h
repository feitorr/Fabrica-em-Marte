#ifndef POSICAO_H
#define POSICAO_H

#include <string>


class Posicao {
private:
    int linha, coluna;

public:
    Posicao(int l = 0, int c = 0);

    int getLinha() const;
    int getColuna() const;


    bool defineDeTexto(const std::string& texto);


    std::string obtemTexto() const;
};

#endif