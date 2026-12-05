/* fila_prioridades.h - Fila virtual do restaurante (TAD sobre o HeapMax).
 * Concentra as regras do negocio: chave composta, ordem de chegada,
 * listagem nao destrutiva, consulta "quantos a frente" e persistencia. */
#ifndef FILA_PRIORIDADES_H
#define FILA_PRIORIDADES_H

#include <stddef.h>
#include "cliente.h"
#include "data.h"
#include "heap_max.h"

typedef struct {
    HeapMax heap;
    Data hoje;                     /* "data atual" usada no calculo da idade */
    unsigned long proxima_chegada; /* contador de ordem de chegada */
} FilaPrioridades;

typedef enum {
    FILA_OK = 0,
    FILA_ERRO_NOME_VAZIO,
    FILA_ERRO_DATA_FUTURA,
    FILA_ERRO_MEMORIA
} ResultadoFila;

void fila_iniciar(FilaPrioridades *f, Data hoje);
size_t fila_tamanho(const FilaPrioridades *f);

/* Inclui cliente: copia o nome, calcula idade e prioridade e atribui a
 * ordem de chegada. Em *incluido devolve uma copia (o nome pertence a fila,
 * nao libere). O(log n) */
ResultadoFila fila_incluir(FilaPrioridades *f, const char *nome, Data nascimento,
                           int especial, Cliente *incluido);

/* Remove o cliente de maior prioridade. Retorna 0 se a fila estiver vazia.
 * O chamador passa a ser dono do nome: use cliente_liberar(). O(log n) */
int fila_chamar_proximo(FilaPrioridades *f, Cliente *chamado);

/* Fila em ordem de prioridade (maior -> menor) SEM alterar a fila: extrai de
 * uma COPIA do vetor do heap. Devolve vetor alocado (liberar so com free; os
 * nomes continuam pertencendo a fila) e o tamanho em *n. O(n log n) */
Cliente *fila_listar(const FilaPrioridades *f, size_t *n);

/* Quantas pessoas estao a frente de 'nome' (sem diferenciar maiusculas/
 * minusculas). Com nomes repetidos, considera o primeiro encontrado NA FILA
 * (o de maior prioridade). Retorna -1 se nao houver. O(n) */
long fila_quantos_a_frente(const FilaPrioridades *f, const char *nome);

/* Extensao: busca por parte do nome. Preenche posicoes[] (1..n, ordem da
 * fila) e devolve quantos achou. 'ordem' vem de fila_listar. */
size_t fila_buscar_substring(const Cliente *ordem, size_t n, const char *termo,
                             size_t *posicoes);

/* Extensao: persistencia em arquivo texto. Retornam 1 se ok, 0 se falhar.
 * Carregar substitui a fila atual; idades sao recalculadas para 'hoje' e
 * linhas invalidas sao ignoradas e contadas. */
int fila_salvar(const FilaPrioridades *f, const char *caminho);
int fila_carregar(FilaPrioridades *f, const char *caminho, size_t *carregados,
                  size_t *ignoradas);

/* Esvazia a fila liberando TODA a memoria (nomes + vetor do heap). */
void fila_liberar(FilaPrioridades *f);

#endif
