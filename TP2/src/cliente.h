/* cliente.h - Registro de um cliente na fila e o comparador do heap. */
#ifndef CLIENTE_H
#define CLIENTE_H

#include "data.h"

typedef struct {
    char *nome;                  /* alocado dinamicamente (aceita espacos) */
    Data nascimento;
    int idade;                   /* anos completos na "data atual" */
    int especial;                /* extensao: 1 = gestante/PCD */
    /* ---- chave composta do heap: (prioridade, -ordem_chegada) ---- */
    int prioridade;              /* prioridadeIdade (ou efetiva, se especial) */
    unsigned long ordem_chegada; /* contador crescente 0,1,2,... */
} Cliente;

/* Comparador do heap de MAXIMA: 1 se 'a' deve ficar acima de 'b'.
 * Compara (prioridade, -ordem_chegada) lexicograficamente:
 *   1) maior prioridade vence;
 *   2) empate -> menor ordem_chegada (chegou antes) vence = ESTABILIDADE.
 * Como ordem_chegada e unica, nunca ha empate total. */
static inline int tem_maior_prioridade(const Cliente *a, const Cliente *b) {
    if (a->prioridade != b->prioridade) return a->prioridade > b->prioridade;
    return a->ordem_chegada < b->ordem_chegada;
}

/* Libera o nome do cliente. */
void cliente_liberar(Cliente *c);

#endif
