/* texto.c - Implementacao dos utilitarios de texto. */
#include "texto.h"

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

char *ler_linha(FILE *f) {
    size_t cap = 64, n = 0;
    int c;
    char *buf;
    if (f == NULL) return NULL;
    buf = malloc(cap);
    if (buf == NULL) return NULL;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (n + 1 >= cap) {
            char *novo;
            if (cap > SIZE_MAX / 2) { free(buf); return NULL; }
            novo = realloc(buf, cap * 2);
            if (novo == NULL) { free(buf); return NULL; }
            buf = novo;
            cap *= 2;
        }
        buf[n++] = (char)c;
    }
    if (ferror(f) || (c == EOF && n == 0)) { free(buf); return NULL; }
    if (n > 0 && buf[n - 1] == '\r') n--;         /* arquivos do Windows */
    buf[n] = '\0';
    return buf;
}

char *texto_duplicar(const char *s) {
    size_t t;
    char *c;
    if (s == NULL) return NULL;
    t = strlen(s) + 1;
    c = malloc(t);
    if (c != NULL) memcpy(c, s, t);
    return c;
}

char *texto_aparar(char *s) {
    size_t ini = 0, fim;
    if (s == NULL) return NULL;
    fim = strlen(s);
    while (ini < fim && isspace((unsigned char)s[ini])) ini++;
    while (fim > ini && isspace((unsigned char)s[fim - 1])) fim--;
    memmove(s, s + ini, fim - ini);
    s[fim - ini] = '\0';
    return s;
}

/* Le o proximo caractere (ASCII ou Latin-1 em UTF-8) em minusculo e avanca *p. */
static unsigned int proxima_letra_lower(const char **p) {
    unsigned char b0 = (unsigned char)(*p)[0];
    if (b0 == 0xC3 && (*p)[1] != '\0') {
        unsigned char b1 = (unsigned char)(*p)[1];
        if (b1 >= 0x80 && b1 <= 0x9E && b1 != 0x97) b1 = (unsigned char)(b1 + 0x20);
        *p += 2;
        return ((unsigned int)b0 << 8) | b1;
    }
    (*p)++;
    return (unsigned int)tolower(b0);
}

int texto_igual_ci(const char *a, const char *b) {
    if (a == NULL || b == NULL) return 0;
    while (*a != '\0' && *b != '\0') {
        if (proxima_letra_lower(&a) != proxima_letra_lower(&b)) return 0;
    }
    return *a == *b;
}

int texto_contem_ci(const char *texto, const char *termo) {
    if (texto == NULL || termo == NULL) return 0;
    if (*termo == '\0') return 1;
    while (*texto != '\0') {
        const char *p = texto;
        const char *q = termo;
        int igual = 1;
        while (*q != '\0') {
            if (*p == '\0' || proxima_letra_lower(&p) != proxima_letra_lower(&q)) {
                igual = 0;
                break;
            }
        }
        if (igual) return 1;
        proxima_letra_lower(&texto);
    }
    return 0;
}