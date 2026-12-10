# Simulador de Escalonamento SJF (Shortest Job First) – Não Preemptivo

**Instituto Federal do Acre – Campus Rio Branco**
Curso Superior de Tecnologia em Sistemas para Internet
Disciplina: Estrutura de Dados (2º período) – Professor: Jonas Pontes
**Grupo 5:** Henri, Asafe e João Pedro Braga

Simulador, em linguagem C, do algoritmo de escalonamento de processos **SJF não preemptivo**. O programa recebe um conjunto de processos e mostra a ordem de execução, o diagrama de Gantt, uma tabela com as métricas de cada processo e as métricas gerais do algoritmo.

## Sumário

1. [Como compilar e executar](#1-como-compilar-e-executar)
2. [Organização do código (módulos)](#2-organização-do-código-módulos)
3. [Decisões de projeto](#3-decisões-de-projeto)
4. [Funcionamento do algoritmo](#4-funcionamento-do-algoritmo)
5. [Estruturas de dados e justificativa](#5-estruturas-de-dados-e-justificativa)
6. [Critérios de desempate](#6-critérios-de-desempate)
7. [Cálculo das métricas](#7-cálculo-das-métricas)
8. [Exemplos de execução](#8-exemplos-de-execução)
9. [Limitações conhecidas](#9-limitações-conhecidas)
10. [Atendimento aos requisitos do enunciado](#10-atendimento-aos-requisitos-do-enunciado)

---

## 1. Como compilar e executar

**Requisito:** compilador `gcc` (Linux, macOS, ou MinGW/MSYS2 no Windows).

```bash
gcc -Wall -Wextra -o sjf programa.c fila.c sjf.c
./sjf            # no Windows: sjf.exe
```

Menu do programa:

| Opção | O que faz |
|-------|-----------|
| 1 | Insere um processo (pede tempo de chegada e duração) |
| 2 | Carrega um exemplo pronto com 4 processos (apaga os processos já cadastrados) |
| 3 | Executa a simulação e mostra os resultados |
| 4 | Sai do programa |

Como a simulação não altera a lista de entrada, é possível executar a opção 3, inserir mais processos e executar de novo.

Exemplo de uso rápido (carrega o exemplo, simula e sai):

```bash
printf '2\n3\n4\n' | ./sjf
```

### Entrada e saída do programa

**Entrada (pelo menu):**

- inserir manualmente os processos, informando o **tempo de chegada** e a **duração** (burst time) de cada um;
- carregar um exemplo pronto;
- executar a simulação.

A *prioridade* (usada só em Priority Scheduling) e o *quantum* (usado só em Round Robin) não se aplicam ao SJF e, por isso, não são pedidos.

**Saída (ao executar a simulação):**

- a **ordem de execução** dos processos;
- o **diagrama de Gantt** em texto (com `X` nos intervalos de CPU ociosa);
- uma **tabela** com Completion Time, Turnaround Time, Waiting Time e Response Time de cada processo;
- as **métricas gerais**: tempo médio de espera, de retorno e de resposta, e a vazão (throughput).

---

## 2. Organização do código (módulos)

```
.
├── programa.c      # main, menu e leitura dos dados
├── fila.h / fila.c # struct Processo, lista encadeada e suas operações
├── sjf.h / sjf.c   # algoritmo SJF e impressão dos resultados
├── README.md
├── .gitignore
└── docs/
    ├── gantt_exemplo1.png
    └── gantt_exemplo2.png
```

| Arquivo | Responsabilidade |
|---------|------------------|
| `fila.h` / `fila.c` | Define `Processo`, `No` e `Fila`. Operações: `criar_fila`, `criar_processo`, `enfileirar`, `desenfileirar`, `inserir_por_chegada`, `inserir_por_duracao`, `limpar_fila` |
| `sjf.h` / `sjf.c` | `executar_sjf` (o algoritmo) e `imprimir_resultados` (ordem, Gantt em texto, tabela e métricas gerais) |
| `programa.c` | `main`, `menu`, `carregar_exemplo` e `processar` (trata a opção escolhida e valida a entrada) |

Dependências entre módulos: `programa.c` usa `fila` e `sjf`; `sjf` usa `fila`; `fila` não depende de ninguém. Assim, o algoritmo não depende de como os dados são lidos do usuário.

---

## 3. Decisões de projeto

- **Linguagem C com módulos separados:** fila, algoritmo e interface ficam em arquivos diferentes, cada um com uma responsabilidade.
- **Versão não preemptiva:** o processo escolhido executa até o fim. Cada processo entra na CPU uma única vez, e por isso `tempoRestante` não precisa ser decrementado.
- **Fila de prontos mantida ordenada na inserção:** em vez de procurar o menor processo a cada decisão, a fila já é ordenada por duração. Escolher o próximo processo é apenas remover o primeiro da fila.
- **Lista de entrada ordenada por chegada:** o usuário pode cadastrar os processos em qualquer ordem, e o simulador sempre sabe qual é o próximo a chegar.
- **Relógio com salto na CPU ociosa:** se não há processo pronto, o relógio avança direto para a próxima chegada, em vez de contar unidade por unidade.
- **Campos `inicio` e `termino` na struct:** além dos campos sugeridos no enunciado, guardam o primeiro instante na CPU (inicializado com `-1`) e o instante de término. Todas as métricas são calculadas a partir deles.
- **Campos `prioridade` e `tempoRestante`:** mantidos por exigência do enunciado, mas não são usados pelo SJF (`prioridade` é sempre 0; `tempoRestante` começa igual à duração e é zerado ao fim).
- **Validação da entrada:** chegada ≥ 0 e duração > 0.
- **Identificador automático:** o `id` do processo é a sequência 1, 2, 3… na ordem de cadastro.
- **Diagrama de Gantt:** o simulador desenha uma versão em texto no terminal (com `X` para CPU ociosa). As imagens em `docs/` são o exemplo gráfico pedido no enunciado.

A struct do processo segue a sugerida no enunciado, com dois campos a mais:

```c
typedef struct Processo{
    int id;
    int tempoChegada;   // arrival time
    int duracao;        // burst time
    int prioridade;     // não usada no SJF
    int tempoRestante;
    int inicio;         // primeira vez na CPU (-1 = ainda não executou)
    int termino;        // completion time
}Processo;
```

---

## 4. Funcionamento do algoritmo

O **SJF não preemptivo** escolhe, sempre que a CPU fica livre, o processo de **menor duração** entre os que **já chegaram**, e o executa **até o fim, sem interrupção**. Se um processo mais curto chegar enquanto outro executa, ele espera.

Passo a passo (função `executar_sjf`, em `sjf.c`):

1. O relógio `t` começa em 0.
2. Todo processo que já chegou (`tempoChegada <= t`) é movido da lista de entrada para a **fila de prontos** (função `mover_chegadas`, que usa `inserir_por_duracao`).
3. Se a fila de prontos está vazia, a CPU fica **ociosa**: `t` pula para a chegada do próximo processo e o laço recomeça.
4. Caso contrário, remove-se o primeiro da fila de prontos (o mais curto) e ele executa: `inicio = t`, `t = t + duracao`, `termino = t`.
5. O processo concluído é colocado na **fila de resultados**.
6. Repete-se até que não haja mais processos na entrada nem na fila de prontos.

Pseudocódigo:

```
t ← 0
enquanto há processos por chegar OU prontos não está vazia:
    mover para prontos todo processo com chegada <= t
    se prontos está vazia:
        t ← chegada do próximo processo
        continue
    p ← remover primeiro de prontos          // o mais curto
    p.inicio ← t
    t ← t + p.duracao
    p.termino ← t
    adicionar p ao final de resultado
```

Como o SJF não é preemptivo, a ordem em que os processos terminam é exatamente a **ordem de execução**.

---

## 5. Estruturas de dados e justificativa

Todas as filas são **listas encadeadas simples** com ponteiros para `inicio` e `fim` e um contador `tamanho` (struct `Fila`). O mesmo tipo é usado em três papéis:

| Fila | Ordenação | Para que serve |
|------|-----------|----------------|
| **Entrada** | por tempo de chegada (`inserir_por_chegada`) | Guarda os processos cadastrados. O simulador só precisa olhar o próximo nó para saber quem chega em seguida |
| **Prontos** | por duração (`inserir_por_duracao`) | Contém quem já chegou e ainda não executou. O mais curto fica sempre no início |
| **Resultado** | ordem de término (`enfileirar`) | Recebe os processos concluídos. Facilita imprimir a ordem, o Gantt e a tabela |

**Por que lista encadeada e não vetor?** O número de processos não é conhecido de antemão, e as operações principais (inserir de forma ordenada e remover do início) não exigem deslocar elementos nem realocar memória.

**Por que fila de prontos ordenada?** A ordenação acontece uma vez, na inserção. Depois, "escolher o menor job" custa O(1): remover o primeiro nó (`desenfileirar`), sem percorrer a lista a cada decisão.

**Alternativas consideradas:**

| Alternativa | Por que não foi escolhida |
|-------------|---------------------------|
| Vetor | Exigiria definir um tamanho máximo ou realocar, e inserir no meio obrigaria a deslocar elementos |
| Lista de prontos sem ordenação, buscando o menor a cada decisão | Cada decisão custaria O(n) para percorrer a lista; ordenando na inserção, a decisão custa O(1) |
| Fila circular | É a estrutura típica do Round Robin, em que os processos voltam ao fim da fila. No SJF não preemptivo ninguém retorna à fila, então não traz vantagem |
| Heap mínimo (fila de prioridade) | É a opção mais eficiente (O(log n)), mas a lista ordenada é mais simples de explicar e acompanhar |

**Complexidade** (n = número de processos):

| Operação | Custo |
|----------|-------|
| `enfileirar`, `desenfileirar` | O(1) |
| `inserir_por_chegada`, `inserir_por_duracao` | O(n) |
| Escolher o próximo processo | O(1) |
| Simulação completa | O(n²) no pior caso (n inserções ordenadas de custo O(n)) |

Uma possível melhoria seria trocar a fila de prontos por um **heap mínimo** (fila de prioridade), com inserção e remoção em O(log n) e custo total O(n log n). Mantivemos a lista encadeada pela simplicidade e porque a ordenação na inserção deixa o algoritmo fácil de acompanhar.

---

## 6. Critérios de desempate

O critério é implementado na função `mais_curto` (`fila.c`). Entre dois processos prontos, executa primeiro:

1. o de **menor duração**;
2. se a duração for igual, o de **menor tempo de chegada**;
3. se ainda empatar, o de **menor id** (cadastrado primeiro).

Na lista de entrada, processos com a mesma chegada mantêm a ordem em que foram cadastrados.

---

## 7. Cálculo das métricas

Por processo:

| Métrica | Fórmula |
|---------|---------|
| Completion Time | instante em que o processo termina (`termino`) |
| Turnaround Time | Completion Time − Arrival Time |
| Waiting Time | Turnaround Time − Burst Time |
| Response Time | Primeiro instante na CPU (`inicio`) − Arrival Time |

Gerais:

- **Tempo médio de espera, de retorno e de resposta:** soma da métrica de todos os processos dividida pelo número de processos.
- **Vazão (throughput):** número de processos concluídos ÷ tempo total, onde o tempo total é o instante em que o último processo termina (contado a partir de t = 0, incluindo eventuais períodos de CPU ociosa).

No SJF não preemptivo, o tempo de espera e o de resposta de cada processo são **iguais**, pois o processo recebe a CPU uma única vez e não é interrompido.

---

## 8. Exemplos de execução

### Exemplo 1 – opção 2 do menu

| Processo | Chegada | Duração |
|----------|---------|---------|
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

Saída do simulador:

```
Ordem de execucao: P1 -> P3 -> P2 -> P4

Diagrama de Gantt (X = CPU ociosa):
|  P1   |  P3   |  P2   |  P4   |
0      7      8      12     16

ID   Chegada  Duracao  Termino  Turnaround  Espera   Resposta
P1   0        7        7        7           0        0
P3   4        1        8        4           3        3
P2   2        4        12       10          6        6
P4   5        4        16       11          7        7

Media do waiting time:    4.00
Media do turnaround time: 8.00
Media do response time:   4.00
Vazao (throughput):       0.2500 processos/unidade de tempo
```

Diagrama de Gantt:

![Gantt do exemplo 1](docs/gantt_exemplo1.png)

**Explicação:** em t = 0 só P1 chegou, então ele executa até t = 7 sem ser interrompido, mesmo que P3 (mais curto) chegue em t = 4. Em t = 7, P2 (4), P3 (1) e P4 (4) estão prontos, e P3 é o mais curto. Depois, P2 e P4 empatam na duração (4), e P2 vai primeiro por ter chegado antes (critério de desempate).

### Exemplo 2 – CPU ociosa e desempate

Entrada manual pela opção 1 do menu:

| Processo | Chegada | Duração |
|----------|---------|---------|
| P1 | 0 | 3 |
| P2 | 10 | 2 |
| P3 | 10 | 2 |
| P4 | 11 | 1 |

Saída do simulador:

```
Ordem de execucao: P1 -> P2 -> P4 -> P3

Diagrama de Gantt (X = CPU ociosa):
|  P1   |   X   |  P2   |  P4   |  P3   |
0      3      10     12     13     15

ID   Chegada  Duracao  Termino  Turnaround  Espera   Resposta
P1   0        3        3        3           0        0
P2   10       2        12       2           0        0
P4   11       1        13       2           1        1
P3   10       2        15       5           3        3

Media do waiting time:    1.00
Media do turnaround time: 3.00
Media do response time:   1.00
Vazao (throughput):       0.2667 processos/unidade de tempo
```

Diagrama de Gantt:

![Gantt do exemplo 2](docs/gantt_exemplo2.png)

**Explicação:** P1 termina em t = 3 e não há ninguém pronto, então a CPU fica ociosa até t = 10 (o relógio salta direto para a próxima chegada). Em t = 10, P2 e P3 chegam com a mesma duração, e P2 vai primeiro pelo menor id. Em t = 12, P4 (duração 1, chegou em t = 11) já está pronto e passa na frente de P3 por ser mais curto.

---

## 9. Limitações conhecidas

- A leitura com `scanf` não trata entradas que não sejam números (por exemplo, letras no lugar da duração).
- O Gantt em texto alinha bem com instantes de um dígito; com números maiores as colunas podem desalinhar um pouco. As imagens em `docs/` são a referência gráfica.
- O `id` é gerado automaticamente em sequência; não é possível escolher o id de um processo.
- A fila de prontos usa inserção ordenada em lista encadeada (O(n) por inserção); para muitos processos um heap seria mais eficiente.

---

## 10. Atendimento aos requisitos do enunciado

**Entregáveis (item 6 do enunciado):**

| Requisito | Onde está |
|-----------|-----------|
| Código-fonte completo do simulador | `programa.c`, `fila.c`, `fila.h`, `sjf.c`, `sjf.h` |
| Organização em módulos e responsabilidade de cada arquivo | [Seção 2](#2-organização-do-código-módulos) |
| Como compilar e executar | [Seção 1](#1-como-compilar-e-executar) |
| Decisões de projeto | [Seção 3](#3-decisões-de-projeto) |
| Estruturas de dados e justificativa da escolha | [Seção 5](#5-estruturas-de-dados-e-justificativa) |
| Funcionamento do algoritmo | [Seção 4](#4-funcionamento-do-algoritmo) |
| Critérios de desempate | [Seção 6](#6-critérios-de-desempate) |
| Forma de cálculo das métricas | [Seção 7](#7-cálculo-das-métricas) |
| Exemplo de execução com processos, resultados e Gantt | [Seção 8](#8-exemplos-de-execução) e pasta `docs/` |

**Requisitos do simulador:**

| Requisito | Situação |
|-----------|----------|
| Struct `Processo` com `id`, `tempoChegada`, `duracao`, `prioridade`, `tempoRestante` | Atendido (`fila.h`), com `inicio` e `termino` a mais |
| `tempoRestante` inicializado com `duracao` | Atendido (`criar_processo`, em `fila.c`) |
| Entrada manual de processos, com chegada e duração | Atendido (opção 1 do menu) |
| Ordem de execução, tabela de métricas, métricas gerais e Gantt | Atendido (opção 3 do menu) |
| Completion, Turnaround, Waiting e Response Time por processo | Atendido ([Seção 7](#7-cálculo-das-métricas)) |
| Médias de espera, retorno e resposta, e vazão | Atendido ([Seção 7](#7-cálculo-das-métricas)) |
