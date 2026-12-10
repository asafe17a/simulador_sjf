#ifndef SJF_H
#define SJF_H

#include "fila.h"

// Devolve os processos na ordem de execucao, com inicio e termino preenchidos
Fila executar_sjf(Fila *entrada);

// Mostra ordem, Gantt, tabela e metricas gerais
void imprimir_resultados(Fila *resultado);

#endif
