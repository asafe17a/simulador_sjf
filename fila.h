#ifndef FILA_H
#define FILA_H

typedef struct Processo{
    int id;
    int tempoChegada;   // arrival time
    int duracao;        // burst time
    int prioridade;     // nao usada no SJF
    int tempoRestante;
    int inicio;         // primeira vez na CPU (-1 = ainda nao executou)
    int termino;        // completion time
}Processo;

typedef struct No{
    Processo processo;
    struct No *prox;
}No;

typedef struct Fila{
    No *inicio;
    No *fim;
    int tamanho;
}Fila;

Fila criar_fila();
Processo criar_processo(int id, int chegada, int duracao);
void enfileirar(Fila *f, Processo p);
int desenfileirar(Fila *f, Processo *saida);
void inserir_por_chegada(Fila *f, Processo p);
void inserir_por_duracao(Fila *f, Processo p);
void limpar_fila(Fila *f);

#endif
