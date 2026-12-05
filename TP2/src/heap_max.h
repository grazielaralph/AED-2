/* heap_max.h - Heap binario de MAXIMA de Clientes, implementado do zero
 * sobre um vetor dinamico (malloc/realloc/free) que dobra de capacidade.
 *
 * Indices (base 0):  pai(i) = (i-1)/2   esq(i) = 2i+1   dir(i) = 2i+2
 *
 * O heap guarda os Clientes por valor. Ele NAO libera os nomes: quem
 * e dono dos nomes e a fila (fila_prioridades.c). */
#ifndef HEAP_MAX_H
#define HEAP_MAX_H

#include <stddef.h>
#include "cliente.h"

typedef struct {
    Cliente *dados;
    size_t n;
    size_t capacidade;
} HeapMax;

void heap_iniciar(HeapMax *h);

/* Insere (sift-up). O(log n) amortizado. Retorna 0 se faltar memoria. */
int heap_inserir(HeapMax *h, Cliente c);

/* Remove o maximo em *saida (sift-down). O(log n). Retorna 0 se vazio. */
int heap_remover_max(HeapMax *h, Cliente *saida);

/* Topo sem remover. O(1). NULL se vazio. */
const Cliente *heap_topo(const HeapMax *h);

/* Copia o VETOR do heap para 'destino' (copia rasa: os nomes sao
 * compartilhados). Usada para listar sem destruir. Retorna 0 sem memoria. */
int heap_copiar(const HeapMax *origem, HeapMax *destino);

/* Libera o vetor do heap (nao os nomes) e zera a estrutura. */
void heap_liberar(HeapMax *h);

#endif
