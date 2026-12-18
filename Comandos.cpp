#include "Comandos.h"
#include "Simulador.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

// Inicializa o nome, a sintaxe e a descrição de cada comando.
Comando::Comando(const string& nome, const string& sintaxe, const string& ajuda)
    : nome(nome), sintaxe(sintaxe), ajuda(ajuda) {}

// Funções que devolvem as informações do comando.
string Comando::obtemNome() const {
    return nome;
}
string Comando::obtemSintaxe() const {
    return sintaxe;
}
string Comando::obtemAjuda() const {
    return ajuda;
}

// Verifica se o número de parâmetros recebidos está dentro dos limites.
// Caso contrário, lança uma exceção com a sintaxe correta.
void Comando::verificaParametros(int n, int minimo, int maximo) const {
    if (n < minimo || n > maximo)
        throw invalid_argument("parametros errados. Sintaxe: " + sintaxe);
}

// Converte um texto para inteiro
int Comando::leInteiro(const string& texto) const {
    istringstream iss(texto);
    int valor;
    char resto;

    if (!(iss >> valor) || (iss >> resto))
        throw invalid_argument("'" + texto + "' nao e um inteiro");

    return valor;
}

// Converte um texto numa posição e verifica se essa posição existe na fábrica.
Posicao Comando::lePosicao(const string& texto, const Fabrica& fabrica) const {
    Posicao p;
    if (!p.defineDeTexto(texto) || !fabrica.posicaoValida(p.getLinha(), p.getColuna()))
        throw invalid_argument("posicao invalida: " + texto);
    return p;
}

// Verifica se a direção indicada é válida.
char Comando::leDirecao(const string& texto) const {
    if (texto != "c" && texto != "b" && texto != "e" && texto != "d")
        throw invalid_argument("direcao invalida: " + texto + " (use c, b, e ou d)");
    return texto[0];
}

// Devolve a fábrica atual.
// Se ainda não existir fábrica, lança um erro.
Fabrica& Comando::obtemFabrica(Simulador& sim) const {
    if (sim.obtemFabrica() == nullptr)
        throw invalid_argument("primeiro tem de criar a fabrica");
    return *sim.obtemFabrica();
}

// COMANDOS

// Cria uma fábrica com as dimensões indicadas.
void CmdFabrica::executa(Simulador& sim, const string* p, int n) {
    verificaParametros(n, 2, 2);
    int linhas = leInteiro(p[0]);
    int colunas = leInteiro(p[1]);

    if (sim.obtemFabrica() != nullptr)
        throw invalid_argument("a fabrica ja existe");

    sim.defineFabrica(new Fabrica(linhas, colunas));
    sim.mostra();
}

// Cria uma fábrica a partir de um ficheiro de mapa.
void CmdCarrega::executa(Simulador& sim, const string* p, int n) {
    verificaParametros(n, 1, 1);

    if (sim.obtemFabrica() != nullptr)
        throw invalid_argument("a fabrica ja existe");

    sim.defineFabrica(new Fabrica(p[0]));
    sim.mostra();
}

// Avança a simulação o número de instantes indicado.
// Se não for indicado nenhum número, avança apenas um instante.
void CmdAvanca::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 0, 1);

    int instantes = 1;
    if (n == 1)
        instantes = leInteiro(p[0]);

    if (instantes <= 0)
        throw invalid_argument("n tem de ser positivo");

    for (int i = 0; i < instantes; i++) {
        fabrica.avanca();
        sim.mostra();
    }
}

// Compra uma máquina do tipo, posição e direção indicados.
void CmdCompra::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 3, 3);

    if (p[0] != "p" && p[0] != "t" && p[0] != "r" && p[0] != "o" && p[0] != "s" && p[0] != "l")
        throw invalid_argument("tipo invalido: " + p[0] + " (use p, t, r, o, s ou l)");

    Posicao pos = lePosicao(p[1], fabrica);
    char dir = leDirecao(p[2]);

    fabrica.compra(p[0][0], pos.getLinha(), pos.getColuna(), dir);
    sim.mostra();
}

// Vende a máquina que está na posição indicada e apresenta o valor recebido.
void CmdVende::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 1, 1);

    Posicao pos = lePosicao(p[0], fabrica);
    int valor = fabrica.vende(pos.getLinha(), pos.getColuna());

    sim.mostra();
    cout << "Vendida por " << valor << " creditos\n";
}

// Altera a direção de saída da máquina indicada.
void CmdRoda::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 2, 2);

    Posicao pos = lePosicao(p[0], fabrica);
    char dir = leDirecao(p[1]);

    fabrica.roda(pos.getLinha(), pos.getColuna(), dir);
    sim.mostra();
}

// Melhora a máquina indicada
void CmdMelhora::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 1, 1);
    Posicao pos = lePosicao(p[0], fabrica);

    fabrica.melhora(pos.getLinha(), pos.getColuna());
    sim.mostra();
    cout << "Maquina melhorada\n";
}

// Contrata um engenheiro com o nome indicado.
void CmdContrata::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 1, 1);

    int id = fabrica.contrata(p[0]);
    sim.mostra();
    cout << "Contratado o engenheiro " << id << " (" << p[0] << ")\n";
}

// Atribui um engenheiro à máquina da posição indicada.
void CmdAtribui::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 2, 2);
    int id = leInteiro(p[0]);
    Posicao pos = lePosicao(p[1], fabrica);

    fabrica.atribui(id, pos.getLinha(), pos.getColuna());
    sim.mostra();
}

// Despede o engenheiro com o número indicado.
void CmdDespede::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 1, 1);
    int id = leInteiro(p[0]);

    fabrica.despede(id);
    sim.mostra();
}

// Mostra informações sobre a fábrica e percorre a grelha para apresentar as máquinas.
void CmdEstado::executa(Simulador& sim, const string*, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 0, 0);

    cout << "Instante: " << fabrica.obtemInstante() << "\n";
    cout << "Creditos: " << fabrica.obtemCreditos() << "\n";
    cout << "Maquinas:\n";

    for (int i = 0; i < fabrica.obtemNumLinhas(); i++)
        for (int j = 0; j < fabrica.obtemNumColunas(); j++) {
            Maquina* m = fabrica.obtemMaquina(i, j);
            if (m != nullptr)
                cout << "  " << m->obtemNome() << " em " << Posicao(i, j).obtemTexto()
                     << ", direcao " << m->obtemDirecao()
                     << ", engenheiros: " << fabrica.numEngenheirosEm(m)
                     << ", " << m->obtemConteudo() << "\n";
        }

    cout << "Engenheiros:\n";
    for (int i = 0; i < fabrica.obtemNumEngenheiros(); i++) {
        const Engenheiro* e = fabrica.obtemEngenheiro(i);
        cout << "  " << e->obtemId() << " " << e->obtemNome() << ": ";
        Maquina* m = e->obtemMaquina();
        if (m == nullptr)
            cout << "livre\n";
        else
            cout << m->obtemNome() << " em " << Posicao(m->obtemLinha(), m->obtemColuna()).obtemTexto() << "\n";
    }

    cout << "Itens enviados para a Terra:\n";
    for (int i = 0; i < (int)TIPOS_ITENS.size(); i++)
        if (fabrica.obtemEnviados(i) > 0)
            cout << "  " << Item(TIPOS_ITENS[i], 0).obtemNome() << ": " << fabrica.obtemEnviados(i) << "\n";
}

// Mostra informações sobre uma posição específica.
// Se for indicado um raio, apresenta também as posições à sua volta.
void CmdLposicao::executa(Simulador& sim, const string* p, int n) {
    Fabrica& fabrica = obtemFabrica(sim);
    verificaParametros(n, 1, 2);

    Posicao centro = lePosicao(p[0], fabrica);
    int raio = 0;

    if (n == 2)
        raio = leInteiro(p[1]);

    if (raio < 0)
        throw invalid_argument("o raio nao pode ser negativo");

    for (int l = centro.getLinha() - raio; l <= centro.getLinha() + raio; l++)
        for (int c = centro.getColuna() - raio; c <= centro.getColuna() + raio; c++) {
            if (!fabrica.posicaoValida(l, c))
                continue;

            cout << Posicao(l, c).obtemTexto() << ": "
                 << fabrica.obtemTerreno(l, c).obtemDescricao();

            Maquina* m = fabrica.obtemMaquina(l, c);

            if (m != nullptr)
                cout << " | " << m->obtemNome() << ", direcao " << m->obtemDirecao()
                     << ", engenheiros: " << fabrica.numEngenheirosEm(m)
                     << ", " << m->obtemConteudo();

            cout << "\n";
        }
}

// Guarda uma cópia da fábrica com o nome indicado.
void CmdGrava::executa(Simulador& sim, const string* p, int n) {
    obtemFabrica(sim);
    verificaParametros(n, 1, 1);

    sim.grava(p[0]);
    cout << "Copia " << p[0] << " gravada\n";
}

// A fábrica volta a ser como era na cópia com o nome indicado.
void CmdRecupera::executa(Simulador& sim, const string* p, int n) {
    obtemFabrica(sim);
    verificaParametros(n, 1, 1);

    sim.recupera(p[0]);
    sim.mostra();
    cout << "Copia " << p[0] << " recuperada\n";
}

// Lê um ficheiro e executa os comandos que estão escritos nas suas linhas.
// Reutiliza processaLinha para tratar os comandos da mesma forma que os introduzidos pelo utilizador.
void CmdExecuta::executa(Simulador& sim, const string* p, int n) {
    verificaParametros(n, 1, 1);

    ifstream ficheiro(p[0]);
    if (!ficheiro.is_open())
        throw invalid_argument("nao foi possivel abrir " + p[0]);

    string linha;
    while (!sim.terminou() && getline(ficheiro, linha)) {
        cout << "> " << linha << "\n";
        sim.processaLinha(linha);
    }
}

// Mostra todos os comandos disponíveis ou a ajuda de um comando específico.
void CmdAjuda::executa(Simulador& sim, const string* p, int n) {
    verificaParametros(n, 0, 1);

    if (n == 0) {
        for (int i = 0; i < sim.obtemNumComandos(); i++)
            cout << sim.obtemComando(i)->obtemSintaxe() << "\n";
        return;
    }

    Comando* c = sim.procuraComando(p[0]);

    if (c == nullptr)
        throw invalid_argument("comando desconhecido: " + p[0]);

    cout << c->obtemSintaxe() << "\n" << c->obtemAjuda() << "\n";
}

// Termina a execução do simulador.
void CmdFim::executa(Simulador& sim, const string*, int n) {
    verificaParametros(n, 0, 0);
    sim.termina();
}