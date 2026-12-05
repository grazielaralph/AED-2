/* regras.h - Camada de regras de prioridade (separada da estrutura de dados). */
#ifndef REGRAS_H
#define REGRAS_H

#define PRIORIDADE_BASE 59  /* 0..59 anos: todos equivalentes */
#define IDADE_IDOSO     60  /* a partir daqui, quanto mais velho, maior */

/* prioridadeIdade: 0-59 -> 59 ; >=60 -> a propria idade. */
int prioridade_idade(int idade);

/* Prioridade efetiva com prioridades especiais (extensao bonus):
 * gestante/PCD e equiparado ao idoso de 60 anos (como na Lei 10.048/2000):
 * passa a frente de quem tem 0-59, mas idosos mais velhos continuam a frente. */
int prioridade_efetiva(int idade, int especial);

#endif
