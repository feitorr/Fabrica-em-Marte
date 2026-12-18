#ifndef COMANDOS_H
#define COMANDOS_H

#include <string>
#include "Posicao.h"

class Simulador;
class Fabrica;

// Classe base de todos os comandos.
// Guarda o nome, a sintaxe e a descrição e define uma função virtual executa.
class Comando {
private:
    std::string nome, sintaxe, ajuda;

protected:
    // Funções auxiliares de validação utilizadas pelos comandos derivados.
    void verificaParametros(int n, int minimo, int maximo) const;
    int leInteiro(const std::string& texto) const;
    Posicao lePosicao(const std::string& texto, const Fabrica& fabrica) const;
    char leDirecao(const std::string& texto) const;
    Fabrica& obtemFabrica(Simulador& sim) const;

public:
    Comando(const std::string& nome, const std::string& sintaxe, const std::string& ajuda);
    virtual ~Comando() {}

    std::string obtemNome() const;
    std::string obtemSintaxe() const;
    std::string obtemAjuda() const;

    // Cada comando derivado implementa a sua própria execução.
    // p é o array dinâmico com os parâmetros e n é o número de parâmetros.
    virtual void executa(Simulador& sim, const std::string* p, int n) = 0;
};

// Cada uma destas classes representa um comando específico.
// Herda da classe Comando e redefine a função executa.

class CmdFabrica : public Comando {
public:
    CmdFabrica() : Comando("fabrica", "fabrica <nl> <nc>",
        "Cria a fabrica com nl linhas e nc colunas (maximo 26), com crateras e depositos\n"
        "aleatorios. Falha se a fabrica ja existir. Exemplo: fabrica 12 20") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdCarrega : public Comando {
public:
    CmdCarrega() : Comando("carrega", "carrega <nome-do-ficheiro>",
        "Cria a fabrica a partir do mapa do ficheiro. Falha se a fabrica ja existir ou se o\n"
        "ficheiro nao existir ou estiver mal feito. Exemplo: carrega mapa1.txt") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdAvanca : public Comando {
public:
    CmdAvanca() : Comando("avanca", "avanca [n]",
        "Avanca n instantes (inteiro positivo, por omissao 1). Em cada instante as maquinas\n"
        "atuam e o ecra e mostrado. Exemplo: avanca 10") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdCompra : public Comando {
public:
    CmdCompra() : Comando("compra", "compra <tipo> <lc> <dir>",
        "tipo: p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador\n"
        "lc: posicao; dir: c, b, e, d. Falha se a posicao estiver ocupada, for cratera ou\n"
        "nao houver creditos. Exemplo: compra t ce d") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdVende : public Comando {
public:
    CmdVende() : Comando("vende", "vende <lc>",
        "Vende a maquina na posicao lc (recebe 50% do custo, os itens perdem-se).\n"
        "Falha se nao houver maquina. Exemplo: vende ce") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdRoda : public Comando {
public:
    CmdRoda() : Comando("roda", "roda <lc> <dir>",
        "Muda a direcao de saida da maquina em lc para dir (c, b, e, d).\n"
        "Falha se nao houver maquina. Exemplo: roda ce b") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdMelhora : public Comando {
public:
    CmdMelhora() : Comando("melhora", "melhora <lc>",
        "Melhora a maquina em lc, pagando o custo. Falha se nao houver maquina, se nao\n"
        "houver creditos ou se a maquina ja nao puder ser melhorada.\n"
        "Exemplo: melhora hi") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdContrata : public Comando {
public:
    CmdContrata() : Comando("contrata", "contrata <nome>",
        "Contrata um engenheiro com esse nome. Falha se nao houver creditos.\n"
        "Exemplo: contrata joaquim") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdAtribui : public Comando {
public:
    CmdAtribui() : Comando("atribui", "atribui <id> <lc>",
        "Atribui o engenheiro id a maquina em lc. Falha se nao existirem.\n"
        "Exemplo: atribui 2 hr") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdDespede : public Comando {
public:
    CmdDespede() : Comando("despede", "despede <id>",
        "Despede o engenheiro id. Falha se nao existir. Exemplo: despede 2") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdEstado : public Comando {
public:
    CmdEstado() : Comando("estado", "estado",
        "Mostra instante, creditos, maquinas, engenheiros e itens enviados.\n"
        "Exemplo: estado") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdLposicao : public Comando {
public:
    CmdLposicao() : Comando("lposicao", "lposicao <lc> [n]",
        "Mostra o terreno e a maquina da posicao lc. Com n, mostra o quadrado de raio n.\n"
        "Falha se a posicao for invalida. Exemplo: lposicao df 2") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdGrava : public Comando {
public:
    CmdGrava() : Comando("grava", "grava <nome>",
        "Guarda em memoria uma copia da fabrica com esse nome. Se ja existir uma copia com\n"
        "o mesmo nome, e substituida. Os engenheiros ficam livres na copia.\n"
        "Exemplo: grava antes") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdRecupera : public Comando {
public:
    CmdRecupera() : Comando("recupera", "recupera <nome>",
        "A fabrica volta a ser como era quando a copia foi gravada. A copia nao e eliminada.\n"
        "Falha se nao existir uma copia com esse nome.\n"
        "Exemplo: recupera antes") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdExecuta : public Comando {
public:
    CmdExecuta() : Comando("executa", "executa <nome-do-ficheiro>",
        "Executa os comandos do ficheiro (um por linha). Falha se o ficheiro nao existir.\n"
        "Exemplo: executa teste1.txt") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdAjuda : public Comando {
public:
    CmdAjuda() : Comando("ajuda", "ajuda [comando]",
        "Sem parametro mostra todos os comandos; com um comando mostra a sua ajuda.\n"
        "Exemplo: ajuda compra") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

class CmdFim : public Comando {
public:
    CmdFim() : Comando("fim", "fim", "Termina o programa. Exemplo: fim") {}
    void executa(Simulador& sim, const std::string* p, int n) override;
};

#endif