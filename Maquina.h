#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>
#include "Item.h"

class Fabrica;

// Classe base de todas as máquinas
class Maquina {
protected:
    std::string nome;
    char simbolo;
    int custo;
    int linha, coluna;
    char direcao;       // 'c', 'b', 'e' ou 'd'

    // Tenta passar o item à máquina vizinha na direção de saída.
    // Se conseguir, o item passa a pertencer à outra máquina.
    bool entrega(Fabrica& fabrica, Item* item);

    // Duração de uma operação
    int duracao(const Fabrica& fabrica, int base) const;

public:
    Maquina(const std::string& nome, char simbolo, int custo, int linha, int coluna, char direcao);
    virtual ~Maquina() {}

    // As máquinas não são copiadas
    Maquina(const Maquina&) = delete;
    Maquina& operator=(const Maquina&) = delete;

    std::string obtemNome() const;
    int obtemCusto() const;
    char obtemDirecao() const;
    int obtemLinha() const;
    int obtemColuna() const;
    void roda(char novaDirecao);

    virtual char obtemSimbolo() const;
    virtual std::string obtemConteudo() const;
    virtual bool recebe(Item* item);
    virtual void melhora(Fabrica& fabrica);
    virtual void atua(Fabrica& fabrica) = 0;

    // Cria uma máquina nova igual a esta, com cópias dos seus itens.
    virtual Maquina* duplica() const = 0;
};

class Perfuradora : public Maquina {
private:
    Item* item;         // nullptr se não tiver nada para entregar
    int contador;
    int probPerda;
public:
    Perfuradora(int linha, int coluna, char direcao);
    ~Perfuradora() override;
    std::string obtemConteudo() const override;
    void melhora(Fabrica& fabrica) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

class Transportador : public Maquina {
private:
    Item* item;
public:
    Transportador(int linha, int coluna, char direcao);
    ~Transportador() override;
    char obtemSimbolo() const override;
    std::string obtemConteudo() const override;
    bool recebe(Item* novo) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

class Refinaria : public Maquina {
private:
    Item* item;
    bool refinado;
    int tempo;
public:
    Refinaria(int linha, int coluna, char direcao);
    ~Refinaria() override;
    std::string obtemConteudo() const override;
    bool recebe(Item* novo) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

class Oficina : public Maquina {
private:
    int placas, silicio, agua;  // ingredientes já recebidos
    Item* kit;
    int tempo;
    int ultimaChegada;          // instante em que chegou o último ingrediente
    int melhorias;
    bool temTudo() const;
public:
    Oficina(int linha, int coluna, char direcao);
    ~Oficina() override;
    std::string obtemConteudo() const override;
    bool recebe(Item* novo) override;
    void melhora(Fabrica& fabrica) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

class Silo : public Maquina {
private:
    Item** itens;       // array dinâmico de ponteiros, com o tamanho exato (itens[0] é o mais antigo)
    int numItens;
    int probPerda;
    Item* retiraPrimeiro();
public:
    Silo(int linha, int coluna, char direcao);
    ~Silo() override;
    std::string obtemConteudo() const override;
    bool recebe(Item* novo) override;
    void melhora(Fabrica& fabrica) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

class Lancador : public Maquina {
private:
    Item* item;
    int espera;         // instantes desde o último lançamento
    int probPerda;
public:
    Lancador(int linha, int coluna, char direcao);
    ~Lancador() override;
    std::string obtemConteudo() const override;
    bool recebe(Item* novo) override;
    void melhora(Fabrica& fabrica) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
};

#endif
