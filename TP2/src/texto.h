/* texto.h - Utilitarios de strings e leitura de linhas. */
#ifndef TEXTO_H
#define TEXTO_H

#include <stdio.h>

/* Le uma linha inteira de 'f' (qualquer tamanho, aceita espacos), sem o '\n'
 * e sem '\r' final. Devolve string alocada com malloc (liberar com free) ou
 * NULL no fim da entrada / falta de memoria. */
char *ler_linha(FILE *f);

/* Copia s para uma nova area alocada (liberar com free). NULL se sem memoria. */
char *texto_duplicar(const char *s);

/* Remove espacos/tabs nas pontas, no proprio buffer. Devolve s. */
char *texto_aparar(char *s);

/* Comparacoes sem diferenciar maiusculas/minusculas (ASCII). */
int texto_igual_ci(const char *a, const char *b);
int texto_contem_ci(const char *texto, const char *termo);

#endif
