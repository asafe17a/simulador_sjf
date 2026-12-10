#include <stdlib.h>
#include "fila.h"

Fila criar_fila(){
    Fila f;
    f.inicio = NULL;
    f.fim = NULL;
    f.tamanho = 0;
    return f;
}

Processo criar_processo(int id, int chegada, int duracao){
    Processo p;
    p.id = id;
    p.tempoChegada = chegada;
    p.duracao = duracao;
    p.prioridade = 0;
    p.tempoRestante = duracao;
    p.inicio = -1;
    p.termino = 0;
    return p;
}

// Insere no fim da fila
void enfileirar(Fila *f, Processo p){
    No *novo = malloc(sizeof(No));
    novo->processo = p;
    novo->prox = NULL;

    if(f->inicio == NULL) f->inicio = novo;
    else f->fim->prox = novo;

    f->fim = novo;
    f->tamanho++;
}

// Remove do inicio. Retorna 0 se a fila estava vazia.
int desenfileirar(Fila *f, Processo *saida){
    if(f->inicio == NULL) return 0;

    No *temp = f->inicio;
    *saida = temp->processo;
    f->inicio = f->inicio->prox;
    if(f->inicio == NULL) f->fim = NULL;
    f->tamanho--;
    free(temp);

    return 1;
}

// Retorna 1 se a deve executar antes de b no SJF
static int mais_curto(Processo a, Processo b){
    if(a.duracao != b.duracao) return a.duracao < b.duracao;
    if(a.tempoChegada != b.tempoChegada) return a.tempoChegada < b.tempoChegada;
    return a.id < b.id;
}

// Insere ordenado por tempo de chegada (empate: fica depois dos que ja estao)
void inserir_por_chegada(Fila *f, Processo p){
    No *novo = malloc(sizeof(No));
    novo->processo = p;

    // vai no inicio se a lista esta vazia ou se chega antes do primeiro
    if(f->inicio == NULL || p.tempoChegada < f->inicio->processo.tempoChegada){
        novo->prox = f->inicio;
        f->inicio = novo;
        if(f->fim == NULL) f->fim = novo;
    }else{
        // anda ate o ultimo no que deve ficar antes do novo
        No *aux = f->inicio;
        while(aux->prox != NULL && aux->prox->processo.tempoChegada <= p.tempoChegada){
            aux = aux->prox;
        }
        novo->prox = aux->prox;
        aux->prox = novo;
        if(novo->prox == NULL) f->fim = novo;
    }
    f->tamanho++;
}

/* Insere ordenado por duracao (SJF): o primeiro da lista e sempre o mais curto.
   Desempate: menor chegada e depois menor id. */
void inserir_por_duracao(Fila *f, Processo p){
    No *novo = malloc(sizeof(No));
    novo->processo = p;

    if(f->inicio == NULL || mais_curto(p, f->inicio->processo)){
        novo->prox = f->inicio;
        f->inicio = novo;
        if(f->fim == NULL) f->fim = novo;
    }else{
        No *aux = f->inicio;
        while(aux->prox != NULL && !mais_curto(p, aux->prox->processo)){
            aux = aux->prox;
        }
        novo->prox = aux->prox;
        aux->prox = novo;
        if(novo->prox == NULL) f->fim = novo;
    }
    f->tamanho++;
}

void limpar_fila(Fila *f){
    Processo p;
    while(desenfileirar(f, &p));
}
