# Fabrica-em-Marte
Simulador de uma fábrica em Marte, em C++ (POO 2026/27, LEI-ISEC): máquinas, engenheiros e itens numa grelha, controlados por comandos de texto.

# Fábrica em Marte — Simulador em C++

Trabalho prático de **Programação Orientada a Objetos** (LEI, ISEC, 2026/27).

Simulador de uma fábrica em Marte, a funcionar em modo texto. A fábrica é uma grelha
com depósitos de minério, crateras e solo. O jogador compra máquinas, liga-as entre si
e faz o tempo avançar. As máquinas extraem matéria-prima, refinam-na, produzem kits de
habitat e lançam-nos para a Terra em troca de créditos.

## Funcionalidades

- **Seis tipos de máquina**:
  - **Perfuradora** — extrai matéria-prima do depósito onde está.
  - **Transportador** — leva um item de cada vez para a máquina seguinte.
  - **Refinaria** — transforma matéria-prima num produto refinado.
  - **Oficina** — junta ingredientes e produz kits de habitat.
  - **Silo** — guarda vários itens por ordem de chegada.
  - **Lançador** — envia itens para a Terra em troca de créditos.
- **Itens**: minério de ferro, silício bruto e gelo; placas de ferro, silício puro e água; kits de habitat.
- **Engenheiros**: são contratados, atribuídos a máquinas para encurtar a duração das operações, e recebem salário.
- **Melhorias** das máquinas: menos perdas ou produção mais rápida.
- **Gravar e recuperar** cópias do estado da fábrica.
- **Ecrã em texto** com moldura, régua de coordenadas e um painel com o resumo de cada instante.
- **Execução de comandos** a partir de um ficheiro.

## Conceitos de POO usados

- Herança e polimorfismo: a classe abstrata `Maquina` tem seis classes derivadas, e a classe abstrata `Comando` tem uma classe por comando.
- Funções virtuais puras (`atua`, `duplica`) e redefinição com `override`.
- Memória dinâmica gerida à mão (`new`/`delete`), com **arrays dinâmicos** de ponteiros em vez de coleções da biblioteca (sem `vector`, `list`, …).
- Construtor por cópia com cópia profunda da fábrica, usado no `grava`/`recupera`.
- Exceções (`invalid_argument`) para tratar comandos inválidos.

## Estrutura

| Ficheiro | Conteúdo |
|---|---|
| `Simulador` | Ciclo principal, leitura dos comandos e cópias gravadas |
| `Comandos` | Classe `Comando` e uma classe por cada um dos 17 comandos |
| `Fabrica` | Grelha, máquinas, engenheiros, créditos e avanço do tempo |
| `Maquina` | Classe base e as seis máquinas |
| `Item`, `Terreno`, `Engenheiro`, `Posicao` | Classes de apoio |
| `Ecra`, `Apresentacao` | Desenho da fábrica no ecrã |
| `Settings.h` | Custos, durações, probabilidades e valores (fornecido) |
| `mapa1.txt` | Mapa de exemplo para o comando `carrega` |

## Como compilar e correr

Requer um compilador com C++20 e CMake.

```bash
cmake -S . -B build
cmake --build build
cd build && ./trabalho_POO
```

O comando `carrega` procura o ficheiro do mapa na **pasta onde o programa está a correr**.
No CLion, define *Working directory* como `$ProjectFileDir$`, ou indica o caminho completo do ficheiro.

## Comandos

| Comando | Descrição |
|---|---|
| `fabrica <nl> <nc>` | Cria uma fábrica aleatória |
| `carrega <ficheiro>` | Cria a fábrica a partir de um mapa |
| `avanca [n]` | Avança 1 ou `n` instantes |
| `compra <tipo> <lc> <dir>` | Compra uma máquina (`p t r o s l`) virada para `c b e d` |
| `vende <lc>` / `roda <lc> <dir>` / `melhora <lc>` | Gere uma máquina |
| `contrata <nome>` / `atribui <id> <lc>` / `despede <id>` | Gere os engenheiros |
| `estado` / `lposicao <lc> [n]` | Mostra informação da fábrica ou de uma posição |
| `grava <nome>` / `recupera <nome>` | Guarda ou repõe uma cópia da fábrica |
| `executa <ficheiro>` | Executa os comandos de um ficheiro |
| `ajuda [comando]` / `fim` | Ajuda e saída |

As posições escrevem-se com duas letras, a linha e a coluna (ex.: `compra t ce d`).

### Exemplo

```text
carrega mapa1.txt
compra p bc d
compra t bd d
compra l be d
avanca 10
estado
```
