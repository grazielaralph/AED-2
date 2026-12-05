/* texto.c - Implementacao dos utilitarios de texto. */
#include "texto.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char *ler_linha(FILE *f) {
    size_t cap = 64, n = 0;
    int c;
    char *buf = malloc(cap);
    if (buf == NULL) return NULL;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (n + 1 >= cap) {                       /* dobra o buffer */
            char *novo = realloc(buf, cap * 2);
            if (novo == NULL) { free(buf); return NULL; }
            buf = novo;
            cap *= 2;
        }
        buf[n++] = (char)c;
    }
    if (c == EOF && n == 0) { free(buf); return NULL; }
    if (n > 0 && buf[n - 1] == '\r') n--;         /* arquivos do Windows */
    buf[n] = '\0';
    return buf;
}

char *texto_duplicar(const char *s) {
    size_t t = strlen(s) + 1;
    char *c = malloc(t);
    if (c != NULL) memcpy(c, s, t);
    return c;
}

char *texto_aparar(char *s) {
    size_t ini = 0, fim = strlen(s);
    while (s[ini] == ' ' || s[ini] == '\t') ini++;
    while (fim > ini && (s[fim - 1] == ' ' || s[fim - 1] == '\t')) fim--;
    memmove(s, s + ini, fim - ini);
    s[fim - ini] = '\0';
    return s;
}

int texto_igual_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}

int texto_contem_ci(const char *texto, const char *termo) {
    size_t i, j, nt = strlen(texto), nm = strlen(termo);
    if (nm == 0) return 1;
    for (i = 0; i + nm <= nt; i++) {
        for (j = 0; j < nm; j++)
            if (tolower((unsigned char)texto[i + j]) != tolower((unsigned char)termo[j])) break;
        if (j == nm) return 1;
    }
    return 0;
}
