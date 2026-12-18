#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>

class Maquina;

// Representa um engenheiro da fábrica.
// Se maquina for nullptr o engenheiro está livre.
class Engenheiro {
private:
    int id;
    std::string nome;
    Maquina* maquina;   // não é dono da máquina: só aponta para ela

public:
    Engenheiro(int id, const std::string& nome);

    int obtemId() const;
    std::string obtemNome() const;
    Maquina* obtemMaquina() const;
    void atribui(Maquina* nova);    // nullptr para ficar livre
};

#endif
