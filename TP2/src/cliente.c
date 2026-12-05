/* cliente.c - Operacoes sobre Cliente. */
#include "cliente.h"

#include <stdlib.h>

void cliente_liberar(Cliente *c) {
    free(c->nome);
    c->nome = NULL;
}
