/* data.h - Manipulacao de datas (AAAA-MM-DD) e calculo de idade. */
#ifndef DATA_H
#define DATA_H

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

/* 1 se o ano for bissexto (regra gregoriana), 0 caso contrario. */
int ano_bissexto(int ano);

/* Dias do mes (fevereiro considera ano bissexto). 0 se mes invalido. */
int dias_no_mes(int mes, int ano);

/* Converte "AAAA-MM-DD" em Data. Aceita SOMENTE esse formato (10 caracteres,
 * digitos e hifens nas posicoes 4 e 7) e datas que existem no calendario
 * (rejeita 2023-02-29, 2024-13-01, 2024-04-31...). Retorna 1 se ok, 0 se invalida. */
int ler_data(const char *texto, Data *saida);

/* Escreve "AAAA-MM-DD" em buf (precisa de pelo menos 11 bytes). */
void formatar_data(const Data *d, char *buf);

/* <0 se a<b, 0 se iguais, >0 se a>b. */
int comparar_datas(const Data *a, const Data *b);

/* Idade em anos completos na data de referencia (aniversario ja ocorrido).
 * Pre-condicao: nascimento <= referencia. */
int calcular_idade(const Data *nascimento, const Data *referencia);

/* Data atual do relogio do sistema. */
Data data_do_sistema(void);

#endif
