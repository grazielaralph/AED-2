/* cliente.c - Operacoes sobre Cliente. */
#include "cliente.h"

#include <stdlib.h>

void cliente_liberar(Cliente *c) {
    if (c == NULL) return;
    free(c->nome);
    c->nome = NULL;
}