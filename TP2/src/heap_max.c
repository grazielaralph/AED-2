/* heap_max.c - Implementacao do heap de maxima. */
#include "heap_max.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void heap_iniciar(HeapMax *h) {
    h->dados = NULL;
    h->n = 0;
    h->capacidade = 0;
}

static void trocar(Cliente *a, Cliente *b) {
    Cliente t = *a;
    *a = *b;
    *b = t;
}

static void subir(HeapMax *h, size_t i) {
    while (i > 0) {
        size_t pai = (i - 1) / 2;
        if (!tem_maior_prioridade(&h->dados[i], &h->dados[pai])) break;
        trocar(&h->dados[i], &h->dados[pai]);
        i = pai;
    }
}

static void descer(HeapMax *h, size_t i) {
    for (;;) {
        size_t esq = 2 * i + 1, dir = 2 * i + 2, maior = i;
        if (esq < h->n && tem_maior_prioridade(&h->dados[esq], &h->dados[maior])) maior = esq;
        if (dir < h->n && tem_maior_prioridade(&h->dados[dir], &h->dados[maior])) maior = dir;
        if (maior == i) break;
        trocar(&h->dados[i], &h->dados[maior]);
        i = maior;
    }
}

int heap_inserir(HeapMax *h, Cliente c) {
    if (h->n == h->capacidade) {
        size_t nova;
        Cliente *novo;
        if (h->capacidade == 0) {
            nova = 8;
        } else {
            if (h->capacidade > SIZE_MAX / 2) return 0;
            nova = h->capacidade * 2;
        }
        if (nova > SIZE_MAX / sizeof(Cliente)) return 0;
        novo = realloc(h->dados, nova * sizeof(Cliente));
        if (novo == NULL) return 0;
        h->dados = novo;
        h->capacidade = nova;
    }
    h->dados[h->n] = c;
    h->n++;
    subir(h, h->n - 1);
    return 1;
}

int heap_remover_max(HeapMax *h, Cliente *saida) {
    if (h->n == 0) return 0;
    if (saida != NULL) *saida = h->dados[0];
    h->n--;
    if (h->n > 0) {
        h->dados[0] = h->dados[h->n];   /* ultimo vai para a raiz */
        descer(h, 0);
    }
    return 1;
}

const Cliente *heap_topo(const HeapMax *h) {
    return h->n > 0 ? &h->dados[0] : NULL;
}

int heap_copiar(const HeapMax *origem, HeapMax *destino) {
    heap_iniciar(destino);
    if (origem->n == 0) return 1;
    destino->dados = malloc(origem->n * sizeof(Cliente));
    if (destino->dados == NULL) return 0;
    memcpy(destino->dados, origem->dados, origem->n * sizeof(Cliente));
    destino->n = destino->capacidade = origem->n;
    return 1;
}

void heap_liberar(HeapMax *h) {
    free(h->dados);
    heap_iniciar(h);
}