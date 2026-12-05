/* data.c - Implementacao das funcoes de data. */
#include "data.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int ano_bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int dias_no_mes(int mes, int ano) {
    static const int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes < 1 || mes > 12) return 0;
    if (mes == 2 && ano_bissexto(ano)) return 29;
    return dias[mes - 1];
}

/* Converte 'qtd' digitos a partir de s em inteiro (ja validados). */
static int digitos_para_int(const char *s, int qtd) {
    int v = 0, i;
    for (i = 0; i < qtd; i++) v = v * 10 + (s[i] - '0');
    return v;
}

int ler_data(const char *texto, Data *saida) {
    int i;
    Data d;
    if (texto == NULL || saida == NULL || strlen(texto) != 10) return 0;
    if (texto[4] != '-' || texto[7] != '-') return 0;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)texto[i])) return 0;
    }
    d.ano = digitos_para_int(texto, 4);
    d.mes = digitos_para_int(texto + 5, 2);
    d.dia = digitos_para_int(texto + 8, 2);
    if (d.ano < 1) return 0;
    if (d.mes < 1 || d.mes > 12) return 0;
    if (d.dia < 1 || d.dia > dias_no_mes(d.mes, d.ano)) return 0;
    *saida = d;
    return 1;
}

void formatar_data(const Data *d, char *buf) {
    if (d == NULL || buf == NULL) return;
    snprintf(buf, 11, "%04d-%02d-%02d", d->ano, d->mes, d->dia);
}

int comparar_datas(const Data *a, const Data *b) {
    if (a->ano != b->ano) return a->ano - b->ano;
    if (a->mes != b->mes) return a->mes - b->mes;
    return a->dia - b->dia;
}

int calcular_idade(const Data *nascimento, const Data *referencia) {
    int idade = referencia->ano - nascimento->ano;
    /* Se o aniversario ainda nao ocorreu no ano de referencia, desconta 1. */
    if (referencia->mes < nascimento->mes ||
        (referencia->mes == nascimento->mes && referencia->dia < nascimento->dia)) {
        idade--;
    }
    return idade;
}

Data data_do_sistema(void) {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    Data d = {1970, 1, 1};
    if (t != NULL) {
        d.ano = t->tm_year + 1900;
        d.mes = t->tm_mon + 1;
        d.dia = t->tm_mday;
    }
    return d;
}