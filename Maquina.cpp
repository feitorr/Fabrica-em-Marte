#include "Maquina.h"
#include "Fabrica.h"
#include "Settings.h"
#include <stdexcept>
using namespace std;

// MÁQUINA

Maquina::Maquina(const string& nome, char simbolo, int custo, int linha, int coluna, char direcao)
    : nome(nome), simbolo(simbolo), custo(custo), linha(linha), coluna(coluna), direcao(direcao) {}

string Maquina::obtemNome() const { return nome; }
int Maquina::obtemCusto() const { return custo; }
char Maquina::obtemDirecao() const { return direcao; }
int Maquina::obtemLinha() const { return linha; }
int Maquina::obtemColuna() const { return coluna; }
void Maquina::roda(char novaDirecao) { direcao = novaDirecao; }
char Maquina::obtemSimbolo() const { return simbolo; }

// Comportamento por omissão.
string Maquina::obtemConteudo() const { return "vazia"; }
bool Maquina::recebe(Item*) { return false; }
void Maquina::melhora(Fabrica&) {
    throw invalid_argument("esta maquina nao pode ser melhorada");
}

// Tenta entregar o item à máquina que está na posição seguinte.
bool Maquina::entrega(Fabrica& fabrica, Item* item) {
    // Um item só avança uma posição por instante.
    if (item->obtemInstante() == fabrica.obtemInstante())
        return false;

    // Calcula a posição seguinte conforme a direção.
    int l = linha, c = coluna;
    if (direcao == 'c') l--;
    else if (direcao == 'b') l++;
    else if (direcao == 'e') c--;
    else c++;

    if (!fabrica.posicaoValida(l, c) || fabrica.obtemMaquina(l, c) == nullptr)
        return false;

    // Marca o item com o instante atual e oferece-o à máquina seguinte.
    // Se ela não aceitar, o item fica aqui e tenta-se de novo no próximo instante.
    item->defineInstante(fabrica.obtemInstante());
    return fabrica.obtemMaquina(l, c)->recebe(item);
}

// Cada engenheiro associado tira instantes à duração, sem passar do mínimo.
int Maquina::duracao(const Fabrica& fabrica, int base) const {
    int d = base - fabrica.numEngenheirosEm(this) * Settings::engenheiro_reducao_duracao;
    if (d < Settings::maquina_duracao_minima)
        d = Settings::maquina_duracao_minima;
    return d;
}

// PERFURADORA

Perfuradora::Perfuradora(int linha, int coluna, char direcao)
    : Maquina("Perfuradora", 'P', Settings::perfuradora_custo, linha, coluna, direcao),
      item(nullptr), contador(0), probPerda(Settings::perfuradora_prob_perda) {}

Perfuradora::~Perfuradora() { delete item; }

string Perfuradora::obtemConteudo() const {
    string texto = "nada por entregar";
    if (item != nullptr)
        texto = string("por entregar: ") + item->obtemSimbolo();
    return texto + ", perda " + to_string(probPerda) + "%";
}

// Baixa a probabilidade de perda, pagando a melhoria.
void Perfuradora::melhora(Fabrica& fabrica) {
    if (probPerda <= 0)
        throw invalid_argument("a probabilidade de perda ja esta a 0%");
    fabrica.paga(Settings::perfuradora_melhoria_custo);
    probPerda -= Settings::perfuradora_melhoria_reducao_prob;
    if (probPerda < 0)
        probPerda = 0;
}

void Perfuradora::atua(Fabrica& fabrica) {
    // Se tiver um item só tenta entregá-lo.
    if (item != nullptr) {
        if (entrega(fabrica, item))
            item = nullptr;
        return;
    }

    // Só extrai de N em N instantes.
    contador++;
    if (contador < duracao(fabrica, Settings::perfuradora_periodo))
        return;
    contador = 0;

    char extraido = fabrica.extrai(linha, coluna);
    if (extraido == ' ')
        return;

    if (fabrica.numeroAleatorio(1, 100) <= probPerda) {
        fabrica.acrescentaResumo(string("perdeu-se ") + extraido);
        return;
    }

    item = new Item(extraido, fabrica.obtemInstante());
    fabrica.acrescentaResumo(string("extraido ") + extraido);
}

Maquina* Perfuradora::duplica() const {
    Perfuradora* nova = new Perfuradora(linha, coluna, direcao);
    nova->contador = contador;
    nova->probPerda = probPerda;
    if (item != nullptr)
        nova->item = new Item(*item);
    return nova;
}

// TRANSPORTADOR

Transportador::Transportador(int linha, int coluna, char direcao)
    : Maquina("Transportador", '>', Settings::transportador_custo, linha, coluna, direcao),
      item(nullptr) {}

Transportador::~Transportador() { delete item; }

// Mostra o item que leva; se estiver vazio mostra a seta da direção.
char Transportador::obtemSimbolo() const {
    if (item != nullptr) return item->obtemSimbolo();
    if (direcao == 'c') return '^';
    if (direcao == 'b') return 'v';
    if (direcao == 'e') return '<';
    return '>';
}

string Transportador::obtemConteudo() const {
    if (item == nullptr)
        return "vazio";
    return string("leva ") + item->obtemSimbolo();
}

// Aceita qualquer item, desde que esteja vazio.
bool Transportador::recebe(Item* novo) {
    if (item != nullptr)
        return false;
    item = novo;
    return true;
}

void Transportador::atua(Fabrica& fabrica) {
    if (item != nullptr && entrega(fabrica, item))
        item = nullptr;
}

Maquina* Transportador::duplica() const {
    Transportador* novo = new Transportador(linha, coluna, direcao);
    if (item != nullptr)
        novo->item = new Item(*item);
    return novo;
}

// REFINARIA

Refinaria::Refinaria(int linha, int coluna, char direcao)
    : Maquina("Refinaria", 'R', Settings::refinaria_custo, linha, coluna, direcao),
      item(nullptr), refinado(false), tempo(0) {}

Refinaria::~Refinaria() {
    delete item;
}

string Refinaria::obtemConteudo() const {
    if (item == nullptr)
        return "vazia";
    if (refinado)
        return string("pronto: ") + item->obtemSimbolo();
    return string("a refinar ") + item->obtemSimbolo() + " (" + to_string(tempo) + " instantes)";
}

// Só aceita matérias-primas, uma de cada vez, e só se estiver vazia.
bool Refinaria::recebe(Item* novo) {
    if (item != nullptr || !novo->eMateriaPrima())
        return false;
    item = novo;
    refinado = false;
    tempo = 0;
    return true;
}

void Refinaria::atua(Fabrica& fabrica) {
    if (item == nullptr)
        return;

    if (!refinado) {
        // A contagem começa no instante a seguir ao da chegada.
        if (item->obtemInstante() == fabrica.obtemInstante())
            return;
        tempo++;
        if (tempo < duracao(fabrica, Settings::refinaria_duracao))
            return;

        // Troca a matéria-prima pelo produto refinado.
        char produto = item->transformaEm();
        delete item;
        item = new Item(produto, fabrica.obtemInstante());
        refinado = true;
        fabrica.acrescentaResumo(string("refinaria produziu ") + produto);
        return;
    }

    if (entrega(fabrica, item))
        item = nullptr;
}

Maquina* Refinaria::duplica() const {
    Refinaria* nova = new Refinaria(linha, coluna, direcao);
    nova->refinado = refinado;
    nova->tempo = tempo;
    if (item != nullptr)
        nova->item = new Item(*item);
    return nova;
}

// OFICIA

Oficina::Oficina(int linha, int coluna, char direcao)
    : Maquina("Oficina", 'O', Settings::oficina_custo, linha, coluna, direcao),
      placas(0), silicio(0), agua(0), kit(nullptr), tempo(0), ultimaChegada(0), melhorias(0) {}

Oficina::~Oficina() { delete kit; }

bool Oficina::temTudo() const {
    return placas == Settings::oficina_receita_placas_ferro
        && silicio == Settings::oficina_receita_silicio_puro
        && agua == Settings::oficina_receita_agua;
}

string Oficina::obtemConteudo() const {
    if (kit != nullptr)
        return "kit pronto para entregar";
    return "placas " + to_string(placas) + "/" + to_string(Settings::oficina_receita_placas_ferro)
         + ", silicio " + to_string(silicio) + "/" + to_string(Settings::oficina_receita_silicio_puro)
         + ", agua " + to_string(agua) + "/" + to_string(Settings::oficina_receita_agua)
         + ", producao " + to_string(tempo) + " instantes"
         + ", melhorias " + to_string(melhorias);
}

// Aceita só os ingredientes da receita que ainda faltam.
bool Oficina::recebe(Item* novo) {
    if (kit != nullptr)
        return false;

    char s = novo->obtemSimbolo();
    if (s == 'p' && placas < Settings::oficina_receita_placas_ferro)
        placas++;
    else if (s == 'i' && silicio < Settings::oficina_receita_silicio_puro)
        silicio++;
    else if (s == 'a' && agua < Settings::oficina_receita_agua)
        agua++;
    else
        return false;

    ultimaChegada = novo->obtemInstante();
    delete novo;
    return true;
}

// Tira instantes à produção
void Oficina::melhora(Fabrica& fabrica) {
    if (melhorias >= Settings::oficina_melhoria_max)
        throw invalid_argument("a oficina ja foi melhorada");
    fabrica.paga(Settings::oficina_melhoria_custo);
    melhorias++;
}

void Oficina::atua(Fabrica& fabrica) {
    if (kit != nullptr) {
        if (entrega(fabrica, kit))
            kit = nullptr;
        return;
    }

    if (!temTudo() || ultimaChegada == fabrica.obtemInstante())
        return;

    tempo++;
    int base = Settings::oficina_duracao - melhorias * Settings::oficina_melhoria_reducao_duracao;
    if (tempo < duracao(fabrica, base))
        return;

    kit = new Item('k', fabrica.obtemInstante());
    placas = silicio = agua = 0;
    tempo = 0;
    fabrica.acrescentaResumo("oficina produziu k");
}

Maquina* Oficina::duplica() const {
    Oficina* nova = new Oficina(linha, coluna, direcao);
    nova->placas = placas;
    nova->silicio = silicio;
    nova->agua = agua;
    nova->tempo = tempo;
    nova->ultimaChegada = ultimaChegada;
    nova->melhorias = melhorias;
    if (kit != nullptr)
        nova->kit = new Item(*kit);
    return nova;
}

// SILO

Silo::Silo(int linha, int coluna, char direcao)
    : Maquina("Silo", 'S', Settings::silo_custo, linha, coluna, direcao),
      itens(nullptr), numItens(0), probPerda(Settings::silo_prob_perda) {}

// Liberta cada item e depois o array de ponteiros.
Silo::~Silo() {
    for (int i = 0; i < numItens; i++)
        delete itens[i];
    delete[] itens;
}

string Silo::obtemConteudo() const {
    string texto;
    for (int i = 0; i < numItens; i++)
        texto += itens[i]->obtemSimbolo();
    if (numItens == 0)
        texto = "vazio";
    return texto + ", perda " + to_string(probPerda) + "%";
}

// Aceita sempre: cria um array com mais uma posição e copia os ponteiros.
bool Silo::recebe(Item* novo) {
    Item** maior = new Item*[numItens + 1];
    for (int i = 0; i < numItens; i++)
        maior[i] = itens[i];
    maior[numItens] = novo;

    delete[] itens;
    itens = maior;
    numItens++;
    return true;
}

// Tira o item mais antigo do array (que fica com menos uma posição) e devolve-o.
// Quem chama fica dono do item.
Item* Silo::retiraPrimeiro() {
    Item* primeiro = itens[0];
    Item** menor = nullptr;
    if (numItens > 1) {
        menor = new Item*[numItens - 1];
        for (int i = 1; i < numItens; i++)
            menor[i - 1] = itens[i];
    }

    delete[] itens;
    itens = menor;
    numItens--;
    return primeiro;
}

void Silo::melhora(Fabrica& fabrica) {
    if (probPerda <= 0)
        throw invalid_argument("a probabilidade de perda ja esta a 0%");
    fabrica.paga(Settings::silo_melhoria_custo);
    probPerda -= Settings::silo_melhoria_reducao_prob;
    if (probPerda < 0)
        probPerda = 0;
}

void Silo::atua(Fabrica& fabrica) {
    if (numItens == 0)
        return;

    // Pode perder o item mais antigo.
    if (fabrica.numeroAleatorio(1, 100) <= probPerda) {
        fabrica.acrescentaResumo(string("silo perdeu ") + itens[0]->obtemSimbolo());
        delete retiraPrimeiro();
        if (numItens == 0)
            return;
    }

    // Tenta entregar o mais antigo. Se a entrega correr bem, já não é dono dele.
    if (entrega(fabrica, itens[0]))
        retiraPrimeiro();
}

Maquina* Silo::duplica() const {
    Silo* novo = new Silo(linha, coluna, direcao);
    novo->probPerda = probPerda;
    novo->numItens = numItens;
    novo->itens = new Item*[numItens];
    for (int i = 0; i < numItens; i++)
        novo->itens[i] = new Item(*itens[i]);
    return novo;
}

//  LANÇADOR

Lancador::Lancador(int linha, int coluna, char direcao)
    : Maquina("Lancador", 'L', Settings::lancador_custo, linha, coluna, direcao),
      item(nullptr), espera(Settings::lancador_recarga), probPerda(Settings::lancador_prob_perda) {}

Lancador::~Lancador() { delete item; }

string Lancador::obtemConteudo() const {
    string texto = "vazio";
    if (item != nullptr)
        texto = string("por lancar: ") + item->obtemSimbolo();
    return texto + ", perda " + to_string(probPerda) + "%";
}

// Aceita qualquer item, mas só um de cada vez.
bool Lancador::recebe(Item* novo) {
    if (item != nullptr)
        return false;
    item = novo;
    return true;
}

void Lancador::melhora(Fabrica& fabrica) {
    if (probPerda <= 0)
        throw invalid_argument("a probabilidade de perda ja esta a 0%");
    fabrica.paga(Settings::lancador_melhoria_custo);
    probPerda -= Settings::lancador_melhoria_reducao_prob;
    if (probPerda < 0)
        probPerda = 0;
}

void Lancador::atua(Fabrica& fabrica) {
    espera++;
    if (item == nullptr || item->obtemInstante() == fabrica.obtemInstante())
        return;
    if (espera < duracao(fabrica, Settings::lancador_recarga))
        return;

    espera = 0;
    if (fabrica.numeroAleatorio(1, 100) <= probPerda)
        fabrica.acrescentaResumo(string("perdeu-se ") + item->obtemSimbolo() + " no lancamento");
    else
        fabrica.registaEnvio(*item);

    delete item;
    item = nullptr;
}

Maquina* Lancador::duplica() const {
    Lancador* novo = new Lancador(linha, coluna, direcao);
    novo->espera = espera;
    novo->probPerda = probPerda;
    if (item != nullptr)
        novo->item = new Item(*item);
    return novo;
}
