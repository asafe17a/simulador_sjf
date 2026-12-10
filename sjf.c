#include <stdio.h>
#include "sjf.h"

// Move para a fila de prontos quem ja chegou ate o instante t.
// Devolve o proximo processo que ainda nao chegou.
static No *mover_chegadas(No *proximo, Fila *prontos, int t){
    while(proximo != NULL && proximo->processo.tempoChegada <= t){
        inserir_por_duracao(prontos, proximo->processo);
        proximo = proximo->prox;
    }
    return proximo;
}

/* SJF nao preemptivo: quando a CPU fica livre, escolhe o processo de menor
   duracao entre os que ja chegaram e executa ate o fim.
   A fila de prontos e ordenada por duracao, entao o menor e sempre o primeiro. */
Fila executar_sjf(Fila *entrada){
    Fila prontos = criar_fila();
    Fila resultado = criar_fila();
    No *proximo = entrada->inicio;
    Processo p;
    int t = 0;

    while(proximo != NULL || prontos.tamanho > 0){
        proximo = mover_chegadas(proximo, &prontos, t);

        if(prontos.tamanho == 0){ // CPU ociosa ate a proxima chegada
            t = proximo->processo.tempoChegada;
            continue;
        }

        desenfileirar(&prontos, &p);
        p.inicio = t;
        t += p.duracao;
        p.tempoRestante = 0;
        p.termino = t;
        enfileirar(&resultado, p);
    }

    return resultado;
}

static void imprimir_gantt(Fila *f){
    No *aux;
    int atual = 0;

    printf("\nDiagrama de Gantt (X = CPU ociosa):\n");

    for(aux = f->inicio; aux != NULL; aux = aux->prox){
        if(aux->processo.inicio > atual) printf("|   X   ");
        printf("|  P%-3d ", aux->processo.id);
        atual = aux->processo.termino;
    }
    printf("|\n");

    atual = 0;
    for(aux = f->inicio; aux != NULL; aux = aux->prox){
        if(aux->processo.inicio > atual) printf("%-7d", atual);
        printf("%-7d", aux->processo.inicio);
        atual = aux->processo.termino;
    }
    printf("%d\n", atual);
}

void imprimir_resultados(Fila *f){
    No *aux;
    double soma_espera = 0, soma_turnaround = 0, soma_resposta = 0;

    printf("\nOrdem de execucao: ");
    for(aux = f->inicio; aux != NULL; aux = aux->prox){
        printf("P%d", aux->processo.id);
        if(aux->prox != NULL) printf(" -> ");
    }
    printf("\n");

    imprimir_gantt(f);

    printf("\n%-4s %-8s %-8s %-8s %-11s %-8s %-8s\n", "ID", "Chegada", "Duracao",
           "Termino", "Turnaround", "Espera", "Resposta");

    for(aux = f->inicio; aux != NULL; aux = aux->prox){
        Processo p = aux->processo;
        int turnaround = p.termino - p.tempoChegada;
        int espera = turnaround - p.duracao;
        int resposta = p.inicio - p.tempoChegada;

        printf("P%-3d %-8d %-8d %-8d %-11d %-8d %-8d\n", p.id, p.tempoChegada,
               p.duracao, p.termino, turnaround, espera, resposta);

        soma_espera += espera;
        soma_turnaround += turnaround;
        soma_resposta += resposta;
    }

    // o ultimo da fila e o que terminou por ultimo
    int tempo_total = f->fim->processo.termino;

    printf("\nMedia do waiting time:    %.2f\n", soma_espera / f->tamanho);
    printf("Media do turnaround time: %.2f\n", soma_turnaround / f->tamanho);
    printf("Media do response time:   %.2f\n", soma_resposta / f->tamanho);
    printf("Vazao (throughput):       %.4f processos/unidade de tempo\n",
           (double) f->tamanho / tempo_total);
}
