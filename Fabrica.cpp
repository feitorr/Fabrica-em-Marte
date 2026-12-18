#include "Fabrica.h"
#include "Posicao.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <random>
using namespace std;

// Construtor que cria uma fábrica com dimensões indicadas pelo utilizador.
// Inicializa os créditos e o instante e coloca crateras e depósitos aleatórios.
Fabrica::Fabrica(int linhas, int colunas)
    : numLinhas(linhas), numColunas(colunas),
      creditos(Settings::fabrica_creditos_iniciais), instante(0), numMaquinas(0),
      engenheiros(nullptr), numEngenheiros(0), proximoId(1), resumo(nullptr), numResumo(0) {

    verificaDimensoes(linhas, colunas);

    colocaTerrenosAleatorios('#', Settings::fabrica_num_crateras);
    colocaTerrenosAleatorios('%', Settings::fabrica_num_depositos_ferro);
    colocaTerrenosAleatorios('$', Settings::fabrica_num_depositos_silicio);
    colocaTerrenosAleatorios('~', Settings::fabrica_num_depositos_gelo);
}

// Construtor que cria uma fábrica a partir de um ficheiro.
// Lê as dimensões e o conteúdo do mapa, verificando se o formato está correto.
Fabrica::Fabrica(const string& nomeFicheiro)
    : numLinhas(0), numColunas(0), creditos(Settings::fabrica_creditos_iniciais), instante(0), numMaquinas(0),
      engenheiros(nullptr), numEngenheiros(0), proximoId(1), resumo(nullptr), numResumo(0) {
    ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open())
        throw invalid_argument("nao foi possivel abrir o ficheiro " + nomeFicheiro);

    // Lê a primeira linha, que contém o número de linhas e colunas.
    string texto;
    getline(ficheiro, texto);
    istringstream primeiraLinha(texto);
    int linhasLidas = 0, colunasLidas = 0;
    if (!(primeiraLinha >> linhasLidas >> colunasLidas))
        throw invalid_argument("a primeira linha deve ter o numero de linhas e de colunas");

    verificaDimensoes(linhasLidas, colunasLidas);
    numLinhas = linhasLidas;
    numColunas = colunasLidas;

    // Lê cada linha do mapa e verifica se tem o número correto de colunas.
    for (int i = 0; i < numLinhas; i++) {
        if (!getline(ficheiro, texto))
            throw invalid_argument("o mapa tem menos linhas do que o indicado");

        // Remove o carácter '\r' que pode existir em ficheiros Windows.
        if (!texto.empty() && texto[texto.size() - 1] == '\r')
            texto.erase(texto.size() - 1);

        int tamanho = texto.size();
        if (tamanho != numColunas)
            throw invalid_argument("a linha " + to_string(i + 2) + " do ficheiro nao tem o numero de colunas indicado");

        // Converte os caracteres do ficheiro em objetos Terreno.
        for (int j = 0; j < numColunas; j++) {
            char caracter = texto[j];
            if (caracter == '.' || caracter == '#')
                grelha[i][j] = Terreno(caracter, 0);
            else if (caracter == '%' || caracter == '$' || caracter == '~')
                grelha[i][j] = Terreno(caracter, numeroAleatorio(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max));
            else
                throw invalid_argument("caracter invalido na linha " + to_string(i + 2) + " do ficheiro");
        }
    }
}

// Construtor por cópia: cria novas máquinas e novos engenheiros iguais aos da outra fábrica.
// Os engenheiros ficam livres, porque a associação às máquinas não é copiada.
Fabrica::Fabrica(const Fabrica& outra)
    : numLinhas(outra.numLinhas), numColunas(outra.numColunas), creditos(outra.creditos),
      instante(outra.instante), numMaquinas(outra.numMaquinas),
      numEngenheiros(outra.numEngenheiros), proximoId(outra.proximoId), numResumo(outra.numResumo) {

    for (int i = 0; i < numLinhas; i++)
        for (int j = 0; j < numColunas; j++) {
            grelha[i][j] = outra.grelha[i][j];
            if (outra.maquinas[i][j] != nullptr)
                maquinas[i][j] = outra.maquinas[i][j]->duplica();
        }

    engenheiros = new Engenheiro*[numEngenheiros];
    for (int i = 0; i < numEngenheiros; i++)
        engenheiros[i] = new Engenheiro(outra.engenheiros[i]->obtemId(), outra.engenheiros[i]->obtemNome());

    resumo = new string[numResumo];
    for (int i = 0; i < numResumo; i++)
        resumo[i] = outra.resumo[i];

    for (int i = 0; i < 7; i++)
        enviados[i] = outra.enviados[i];
}

Fabrica::~Fabrica() {
    for (int i = 0; i < numLinhas; i++)
        for (int j = 0; j < numColunas; j++)
            delete maquinas[i][j];

    for (int i = 0; i < numEngenheiros; i++)
        delete engenheiros[i];
    delete[] engenheiros;

    delete[] resumo;
}

// Gera um número aleatório entre o mínimo e o máximo código tirada da net
int Fabrica::numeroAleatorio(int minimo, int maximo) const {
    static random_device semente;
    static mt19937 gerador(semente());
    uniform_int_distribution<int> distribuicao(minimo, maximo);
    return distribuicao(gerador);
}

// Conta quantas posições livres para colocar terrenos.
int Fabrica::contaPosicoesSolo() const {
    int total = 0;
    for (int i = 0; i < numLinhas; i++)
        for (int j = 0; j < numColunas; j++)
            if (grelha[i][j].eSolo())
                total++;
    return total;
}

// Verifica se as dimensões da fábrica estão dentro dos limites definidos em Settings.
void Fabrica::verificaDimensoes(int linhas, int colunas) const {
    if (linhas < 1 || linhas > Settings::fabrica_max_linhas || colunas < 1 || colunas > Settings::fabrica_max_colunas)
        throw invalid_argument("dimensoes invalidas (maximo " + to_string(Settings::fabrica_max_linhas) + "x" + to_string(Settings::fabrica_max_colunas) + ")");
}

// Coloca uma determinada quantidade de terrenos de um tipo em posições aleatórias.
// Só utiliza posições que ainda sejam solo, evitando substituir outros terrenos.
void Fabrica::colocaTerrenosAleatorios(char tipo, int quantidade) {
    for (int n = 0; n < quantidade; n++) {
        if (contaPosicoesSolo() == 0)
            return;

        int linha, coluna;
        do {
            linha = numeroAleatorio(0, numLinhas - 1);
            coluna = numeroAleatorio(0, numColunas - 1);
        } while (!grelha[linha][coluna].eSolo());

        int quantidadeMaterial = 0;
        if (tipo != '#')
            quantidadeMaterial = numeroAleatorio(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);

        grelha[linha][coluna] = Terreno(tipo, quantidadeMaterial);
    }
}

int Fabrica::obtemNumLinhas() const { return numLinhas; }
int Fabrica::obtemNumColunas() const { return numColunas; }
int Fabrica::obtemCreditos() const { return creditos; }
int Fabrica::obtemInstante() const { return instante; }
int Fabrica::obtemNumMaquinas() const { return numMaquinas; }
int Fabrica::obtemNumResumo() const { return numResumo; }
string Fabrica::obtemResumo(int i) const { return resumo[i]; }
int Fabrica::obtemNumEngenheiros() const { return numEngenheiros; }
const Engenheiro* Fabrica::obtemEngenheiro(int i) const { return engenheiros[i]; }
int Fabrica::obtemEnviados(int i) const { return enviados[i]; }

bool Fabrica::posicaoValida(int linha, int coluna) const {
    return linha >= 0 && linha < numLinhas && coluna >= 0 && coluna < numColunas;
}

const Terreno& Fabrica::obtemTerreno(int linha, int coluna) const {
    return grelha[linha][coluna];
}

Maquina* Fabrica::obtemMaquina(int linha, int coluna) const {
    return maquinas[linha][coluna];
}

// MÁQUINAS

// Compra uma máquina do tipo indicado e coloca-a na posição pretendida.
// Verifica se a posição é válida, se não é uma cratera e se existem créditos suficientes.
void Fabrica::compra(char tipo, int linha, int coluna, char direcao) {
    if (grelha[linha][coluna].eCratera())
        throw invalid_argument("nao se pode por maquinas em crateras");
    if (maquinas[linha][coluna] != nullptr)
        throw invalid_argument("posicao ocupada");

    Maquina* nova;

    // Cria o objeto correspondente ao tipo de máquina escolhido.
    if (tipo == 'p')
        nova = new Perfuradora(linha, coluna, direcao);
    else if (tipo == 't')
        nova = new Transportador(linha, coluna, direcao);
    else if (tipo == 's')
        nova = new Silo(linha, coluna, direcao);
    else if (tipo == 'r')
        nova = new Refinaria(linha, coluna, direcao);
    else if (tipo == 'o')
        nova = new Oficina(linha, coluna, direcao);
    else
        nova = new Lancador(linha, coluna, direcao);

    // Se não existirem créditos suficientes, elimina a máquina criada e apresenta um erro.
    if (nova->obtemCusto() > creditos) {
        delete nova;
        throw invalid_argument("creditos insuficientes");
    }

    paga(nova->obtemCusto());
    maquinas[linha][coluna] = nova;
    numMaquinas++;
}

// Vende uma máquina, devolvendo a percentagem do custo
// Liberta a memória da máquina  e atualiza o número de máquinas.
int Fabrica::vende(int linha, int coluna) {
    if (maquinas[linha][coluna] == nullptr)
        throw invalid_argument("nao ha nenhuma maquina nessa posicao");

    // Os engenheiros que lá estavam ficam livres.
    for (int i = 0; i < numEngenheiros; i++)
        if (engenheiros[i]->obtemMaquina() == maquinas[linha][coluna])
            engenheiros[i]->atribui(nullptr);

    int valor = maquinas[linha][coluna]->obtemCusto() * Settings::maquina_percentagem_venda / 100;
    creditos += valor;
    delete maquinas[linha][coluna];
    maquinas[linha][coluna] = nullptr;
    numMaquinas--;
    return valor;
}

// Altera a direção de uma máquina numa determinada posição.
void Fabrica::roda(int linha, int coluna, char direcao) {
    if (maquinas[linha][coluna] == nullptr)
        throw invalid_argument("nao ha nenhuma maquina nessa posicao");
    maquinas[linha][coluna]->roda(direcao);
}

// Melhora a máquina numa posição.
void Fabrica::melhora(int linha, int coluna) {
    if (maquinas[linha][coluna] == nullptr)
        throw invalid_argument("nao ha nenhuma maquina nessa posicao");
    maquinas[linha][coluna]->melhora(*this);
}

//  ENGENHEIROS

// Contrata um engenheiro: paga, aumenta o array uma posição e cria o engenheiro.
// Devolve o número (id) do novo engenheiro.
int Fabrica::contrata(const string& nome) {
    paga(Settings::engenheiro_custo_contratacao);

    Engenheiro** maior = new Engenheiro*[numEngenheiros + 1];
    for (int i = 0; i < numEngenheiros; i++)
        maior[i] = engenheiros[i];
    maior[numEngenheiros] = new Engenheiro(proximoId, nome);

    delete[] engenheiros;
    engenheiros = maior;
    numEngenheiros++;
    return proximoId++;
}

// Devolve a posição no array do engenheiro com esse id, ou -1 se não existir.
int Fabrica::procuraEngenheiro(int id) const {
    for (int i = 0; i < numEngenheiros; i++)
        if (engenheiros[i]->obtemId() == id)
            return i;
    return -1;
}

// Liberta o engenheiro nessa posição e diminui o array uma posição.
void Fabrica::removeEngenheiro(int indice) {
    delete engenheiros[indice];

    Engenheiro** menor = nullptr;
    if (numEngenheiros > 1) {
        menor = new Engenheiro*[numEngenheiros - 1];
        int k = 0;
        for (int i = 0; i < numEngenheiros; i++)
            if (i != indice)
                menor[k++] = engenheiros[i];
    }

    delete[] engenheiros;
    engenheiros = menor;
    numEngenheiros--;
}

// Associa o engenheiro à máquina da posição
void Fabrica::atribui(int id, int linha, int coluna) {
    int i = procuraEngenheiro(id);
    if (i == -1)
        throw invalid_argument("nao existe o engenheiro " + to_string(id));
    if (maquinas[linha][coluna] == nullptr)
        throw invalid_argument("nao ha nenhuma maquina nessa posicao");
    engenheiros[i]->atribui(maquinas[linha][coluna]);
}

void Fabrica::despede(int id) {
    int i = procuraEngenheiro(id);
    if (i == -1)
        throw invalid_argument("nao existe o engenheiro " + to_string(id));
    removeEngenheiro(i);
}

// Conta os engenheiros associados a uma máquina.
int Fabrica::numEngenheirosEm(const Maquina* maquina) const {
    int total = 0;
    for (int i = 0; i < numEngenheiros; i++)
        if (engenheiros[i]->obtemMaquina() == maquina)
            total++;
    return total;
}

//  CRÉDITOS

// Desconta o valor aos créditos. Falha se não houver créditos suficientes.
void Fabrica::paga(int valor) {
    if (valor > creditos)
        throw invalid_argument("creditos insuficientes");
    creditos -= valor;
}

// Um item foi lançado para a Terra: soma o valor e conta-o.
void Fabrica::registaEnvio(const Item& item) {
    creditos += item.obtemValor();
    int i = TIPOS_ITENS.find(item.obtemSimbolo());
    enviados[i]++;
    acrescentaResumo(string("enviado ") + item.obtemSimbolo() + " (+" + to_string(item.obtemValor()) + " creditos)");
}

// TEMPO

// Avança a simulação um instante.
// Limpa o resumo anterior, faz as máquinas atuarem e paga os salários.
void Fabrica::avanca() {
    instante++;
    delete[] resumo;
    resumo = nullptr;
    numResumo = 0;

    for (int i = 0; i < numLinhas; i++)
        for (int j = 0; j < numColunas; j++)
            if (maquinas[i][j] != nullptr)
                maquinas[i][j]->atua(*this);

    // Salários
    creditos -= numEngenheiros * Settings::engenheiro_salario;

    // Sem créditos, todos os engenheiros abandonam a fábrica
    if (creditos <= 0 && numEngenheiros > 0) {
        while (numEngenheiros > 0)
            removeEngenheiro(0);
        acrescentaResumo("os engenheiros abandonaram a fabrica");
    }
}

// Extrai um item de um depósito.
// Se o depósito ficar vazio, acrescenta essa informação ao resumo
char Fabrica::extrai(int linha, int coluna) {
    char item = grelha[linha][coluna].extrai();
    if (item != ' ' && grelha[linha][coluna].eSolo())
        acrescentaResumo("deposito esgotado em " + Posicao(linha, coluna).obtemTexto());
    return item;
}

// Adiciona uma mensagem ao resumo do último instante
void Fabrica::acrescentaResumo(const string& texto) {
    string* maior = new string[numResumo + 1];
    for (int i = 0; i < numResumo; i++)
        maior[i] = resumo[i];
    maior[numResumo] = texto;

    delete[] resumo;
    resumo = maior;
    numResumo++;
}