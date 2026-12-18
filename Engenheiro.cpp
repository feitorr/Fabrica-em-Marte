#include "Engenheiro.h"
using namespace std;

// o engenheiro começa livre.
Engenheiro::Engenheiro(int id, const string& nome) : id(id), nome(nome), maquina(nullptr) {}

int Engenheiro::obtemId() const {
    return id;
}
string Engenheiro::obtemNome() const {
    return nome;
}
Maquina* Engenheiro::obtemMaquina() const {
    return maquina;
}
void Engenheiro::atribui(Maquina* nova) {
    maquina = nova;
}
