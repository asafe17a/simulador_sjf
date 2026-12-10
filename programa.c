#include <stdio.h>
#include "fila.h"
#include "sjf.h"

void menu(){
    printf("-------------------------------------------\n");
    printf("Escalonamento SJF (nao preemptivo)\n");
    printf("1: Inserir processo\n");
    printf("2: Carregar exemplo pronto\n");
    printf("3: Executar simulacao\n");
    printf("4: Sair\n");
}

void carregar_exemplo(Fila *entrada){
    limpar_fila(entrada);
    inserir_por_chegada(entrada, criar_processo(1, 0, 7));
    inserir_por_chegada(entrada, criar_processo(2, 2, 4));
    inserir_por_chegada(entrada, criar_processo(3, 4, 1));
    inserir_por_chegada(entrada, criar_processo(4, 5, 4));
    printf("Exemplo carregado: P1(0,7) P2(2,4) P3(4,1) P4(5,4)  [chegada,duracao]\n");
}

void processar(int op, Fila *entrada){
    int chegada, duracao;
    switch(op){
        case 1:
            printf("Tempo de chegada: ");
            scanf("%d", &chegada);
            printf("Duracao (burst time): ");
            scanf("%d", &duracao);
            if(chegada < 0 || duracao <= 0){
                printf("Valores invalidos (chegada >= 0 e duracao > 0)\n");
            }else{
                // a lista fica ordenada por chegada: pode digitar em qualquer ordem
                inserir_por_chegada(entrada, criar_processo(entrada->tamanho + 1, chegada, duracao));
                printf("Processo P%d inserido\n", entrada->tamanho);
            }
            break;
        case 2:
            carregar_exemplo(entrada);
            break;
        case 3:
            if(entrada->tamanho == 0){
                printf("Insira ao menos um processo\n");
            }else{
                Fila resultado = executar_sjf(entrada);
                imprimir_resultados(&resultado);
                limpar_fila(&resultado);
            }
            break;
        default:
            printf("Voce escolheu uma opcao invalida\n");
            break;
    }
}

int main(){
    Fila entrada = criar_fila();
    int opcao;

    menu();
    while(scanf("%d", &opcao) == 1 && opcao != 4){
        processar(opcao, &entrada);
        menu();
    }
    limpar_fila(&entrada);

    return 0;
}
