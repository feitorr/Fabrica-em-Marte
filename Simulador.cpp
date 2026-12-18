#include "Simulador.h"
#include "Apresentacao.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;

// Construtor: inicializa o simulador sem fábrica e regista todos os comandos disponíveis.
Simulador::Simulador() : fabrica(nullptr), sair(false), copias(nullptr), nomes(nullptr), numCopias(0) {
    numComandos = 17;
    comandos = new Comando*[numComandos];
    comandos[0] = new CmdFabrica();
    comandos[1] = new CmdCarrega();
    comandos[2] = new CmdAvanca();
    comandos[3] = new CmdCompra();
    comandos[4] = new CmdVende();
    comandos[5] = new CmdRoda();
    comandos[6] = new CmdMelhora();
    comandos[7] = new CmdContrata();
    comandos[8] = new CmdAtribui();
    comandos[9] = new CmdDespede();
    comandos[10] = new CmdEstado();
    comandos[11] = new CmdLposicao();
    comandos[12] = new CmdGrava();
    comandos[13] = new CmdRecupera();
    comandos[14] = new CmdExecuta();
    comandos[15] = new CmdAjuda();
    comandos[16] = new CmdFim();
}

// Destrutor: liberta a memória da fábrica, das cópias gravadas e dos comandos criados com new.
Simulador::~Simulador() {
    delete fabrica;

    for (int i = 0; i < numCopias; i++)
        delete copias[i];
    delete[] copias;
    delete[] nomes;

    for (int i = 0; i < numComandos; i++)
        delete comandos[i];
    delete[] comandos;
}


void Simulador::corre() {
    string linha;
    while (!sair) {
        cout << "\nComando: ";
        if (!getline(cin, linha))
            break;
        processaLinha(linha);
    }
}

// Interpreta uma linha de texto, identifica o comando e separa os seus parâmetros.
// Se o comando existir, executa-o; caso contrário, apresenta uma mensagem de erro.
void Simulador::processaLinha(const string& linha) {
    istringstream iss(linha);
    string nome, palavra;

    if (!(iss >> nome))
        return;

    Comando* comando = procuraComando(nome);
    if (comando == nullptr) {
        cout << "Comando desconhecido: " << nome << "\n";
        return;
    }

    //  conta os parâmetros.
    int n = 0;
    while (iss >> palavra)
        n++;

    // cria o array com o tamanho certo e guarda os parâmetros.
    string* parametros = new string[n];
    istringstream iss2(linha);
    iss2 >> nome;
    for (int i = 0; i < n; i++)
        iss2 >> parametros[i];

    // Captura erros de validação lançados pelos comandos.
    try {
        comando->executa(*this, parametros, n);
    }
    catch (invalid_argument& e) {
        cout << "Erro: " << e.what() << "\n";
    }

    delete[] parametros;
}

// Devolve o ponteiro para a fábrica atual.
Fabrica* Simulador::obtemFabrica() const { return fabrica; }

// Define a fábrica atual, libertando primeiro a memória da anterior.
void Simulador::defineFabrica(Fabrica* nova) {
    delete fabrica;
    fabrica = nova;
}

void Simulador::mostra() const {
    Apresentacao apresentacao;
    apresentacao.mostraFabrica(*fabrica);
}


int Simulador::obtemNumComandos() const { return numComandos; }
Comando* Simulador::obtemComando(int i) const { return comandos[i]; }

// Procura um comando pelo nome e devolve o respetivo ponteiro.
// Se não existir, devolve nullptr.
Comando* Simulador::procuraComando(const string& nome) const {
    for (int i = 0; i < numComandos; i++)
        if (comandos[i]->obtemNome() == nome)
            return comandos[i];
    return nullptr;
}

// CÓPIAS DA FÁBRICA

// Devolve a posição no array da cópia com esse nome, ou -1 se não existir.
int Simulador::procuraCopia(const string& nome) const {
    for (int i = 0; i < numCopias; i++)
        if (nomes[i] == nome)
            return i;
    return -1;
}

// Guarda uma cópia da fábrica atual.
void Simulador::grava(const string& nome) {
    int i = procuraCopia(nome);

    // Já existe uma cópia com esse nome: é substituída.
    if (i != -1) {
        delete copias[i];
        copias[i] = new Fabrica(*fabrica);
        return;
    }

    // Não existe: os dois arrays aumentam uma posição.
    Fabrica** maisCopias = new Fabrica*[numCopias + 1];
    string* maisNomes = new string[numCopias + 1];
    for (int k = 0; k < numCopias; k++) {
        maisCopias[k] = copias[k];
        maisNomes[k] = nomes[k];
    }
    maisCopias[numCopias] = new Fabrica(*fabrica);
    maisNomes[numCopias] = nome;

    delete[] copias;
    delete[] nomes;
    copias = maisCopias;
    nomes = maisNomes;
    numCopias++;
}

// Substitui a fábrica atual por uma cópia da que foi gravada.
// A gravada não é eliminada, por isso pode ser recuperada outra vez.
void Simulador::recupera(const string& nome) {
    int i = procuraCopia(nome);
    if (i == -1)
        throw invalid_argument("nao existe a copia " + nome);
    defineFabrica(new Fabrica(*copias[i]));
}

void Simulador::termina() {
    sair = true;
}


bool Simulador::terminou() const {
    return sair;
}