/* regras.c - Implementacao das regras de prioridade. */
#include "regras.h"

int prioridade_idade(int idade) {
    return idade >= IDADE_IDOSO ? idade : PRIORIDADE_BASE;
}

int prioridade_efetiva(int idade, int especial) {
    int p = prioridade_idade(idade);
    if (especial && p < IDADE_IDOSO) p = IDADE_IDOSO;
    return p;
}
