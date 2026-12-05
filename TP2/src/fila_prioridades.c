/* fila_prioridades.c - Implementacao da fila de prioridades. */
#include "fila_prioridades.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "regras.h"
#include "texto.h"

void fila_iniciar(FilaPrioridades *f, Data hoje) {
    heap_iniciar(&f->heap);
    f->hoje = hoje;
    f->proxima_chegada = 0;
}

size_t fila_tamanho(const FilaPrioridades *f) {
    return f != NULL ? f->heap.n : 0;
}

/* Monta o cliente (copiando o nome ja aparado) e insere no heap. */
static ResultadoFila inserir_cliente(FilaPrioridades *f, const char *nome, Data nasc,
                                     int especial, unsigned long ordem, Cliente *saida) {
    Cliente c;
    char *copia;
    if (f == NULL || nome == NULL) return FILA_ERRO_NOME_VAZIO;
    copia = texto_duplicar(nome);
    if (copia == NULL) return FILA_ERRO_MEMORIA;
    texto_aparar(copia);
    if (copia[0] == '\0') { free(copia); return FILA_ERRO_NOME_VAZIO; }
    if (comparar_datas(&nasc, &f->hoje) > 0) { free(copia); return FILA_ERRO_DATA_FUTURA; }

    c.nome = copia;
    c.nascimento = nasc;
    c.idade = calcular_idade(&nasc, &f->hoje);
    c.especial = especial ? 1 : 0;
    c.prioridade = prioridade_efetiva(c.idade, c.especial);
    c.ordem_chegada = ordem;
    if (!heap_inserir(&f->heap, c)) { free(copia); return FILA_ERRO_MEMORIA; }
    if (saida != NULL) *saida = c;
    return FILA_OK;
}

ResultadoFila fila_incluir(FilaPrioridades *f, const char *nome, Data nascimento,
                           int especial, Cliente *incluido) {
    ResultadoFila r = inserir_cliente(f, nome, nascimento, especial,
                                      f->proxima_chegada, incluido);
    if (r == FILA_OK) f->proxima_chegada++;
    return r;
}

int fila_chamar_proximo(FilaPrioridades *f, Cliente *chamado) {
    if (f == NULL) return 0;
    return heap_remover_max(&f->heap, chamado);
}

Cliente *fila_listar(const FilaPrioridades *f, size_t *n) {
    HeapMax copia;
    Cliente *ordem;
    size_t i = 0;
    if (n != NULL) *n = 0;
    if (f == NULL || f->heap.n == 0) return NULL;
    ordem = malloc(f->heap.n * sizeof(Cliente));
    if (ordem == NULL) return NULL;
    if (!heap_copiar(&f->heap, &copia)) { free(ordem); return NULL; }
    while (heap_remover_max(&copia, &ordem[i])) i++;   /* a fila original fica intacta */
    heap_liberar(&copia);
    if (n != NULL) *n = i;
    return ordem;
}

long fila_quantos_a_frente(const FilaPrioridades *f, const char *nome) {
    const Cliente *escolhido = NULL;
    char *alvo;
    size_t i;
    long frente = 0;
    if (f == NULL || nome == NULL) return -1;
    alvo = texto_duplicar(nome);
    if (alvo == NULL) return -1;
    texto_aparar(alvo);
    if (alvo[0] == '\0') { free(alvo); return -1; }
    /* 1a varredura: entre os homonimos, o "primeiro na fila" e o de maior
     * prioridade segundo o mesmo comparador do heap. */
    for (i = 0; i < f->heap.n; i++) {
        const Cliente *c = &f->heap.dados[i];
        if (texto_igual_ci(c->nome, alvo) &&
            (escolhido == NULL || tem_maior_prioridade(c, escolhido))) {
            escolhido = c;
        }
    }
    free(alvo);
    if (escolhido == NULL) return -1;
    /* 2a varredura: conta quem tem prioridade estritamente maior. */
    for (i = 0; i < f->heap.n; i++)
        if (tem_maior_prioridade(&f->heap.dados[i], escolhido)) frente++;
    return frente;
}

size_t fila_buscar_substring(const Cliente *ordem, size_t n, const char *termo,
                             size_t *posicoes) {
    size_t i, achados = 0;
    if (ordem == NULL || termo == NULL || posicoes == NULL) return 0;
    for (i = 0; i < n; i++)
        if (texto_contem_ci(ordem[i].nome, termo)) posicoes[achados++] = i + 1;
    return achados;
}

/* Formato do arquivo (texto, uma pessoa por linha; o nome fica por ultimo
 * para poder conter qualquer caractere, inclusive ';'):
 *   # TP2 fila de prioridades v1
 *   ordem_chegada;AAAA-MM-DD;especial(0/1);nome                          */
int fila_salvar(const FilaPrioridades *f, const char *caminho) {
    FILE *arq;
    size_t i;
    char data[11];
    int ok;
    if (f == NULL || caminho == NULL) return 0;
    arq = fopen(caminho, "w");
    if (arq == NULL) return 0;
    fprintf(arq, "# TP2 fila de prioridades v1\n");
    for (i = 0; i < f->heap.n; i++) {
        const Cliente *c = &f->heap.dados[i];
        formatar_data(&c->nascimento, data);
        fprintf(arq, "%lu;%s;%d;%s\n", c->ordem_chegada, data, c->especial, c->nome);
    }
    ok = !ferror(arq);
    if (fclose(arq) != 0) ok = 0;
    return ok;
}

/* Garante unicidade da ordem_chegada ao carregar arquivos editados externamente. */
static int ordem_ja_existe(const FilaPrioridades *f, unsigned long ordem) {
    size_t i;
    for (i = 0; i < f->heap.n; i++) {
        if (f->heap.dados[i].ordem_chegada == ordem) return 1;
    }
    return 0;
}

/* Interpreta uma linha do arquivo. Retorna 1 se valida. 'linha' e alterada. */
static int interpretar_linha(char *linha, unsigned long *ordem, Data *nasc,
                             int *especial, char **nome) {
    char *p1 = strchr(linha, ';'), *p2, *p3, *fim;
    unsigned long val;
    if (p1 == NULL || (p2 = strchr(p1 + 1, ';')) == NULL ||
        (p3 = strchr(p2 + 1, ';')) == NULL) return 0;
    *p1 = *p2 = *p3 = '\0';
    if (linha[0] == '\0' || strspn(linha, "0123456789") != strlen(linha)) return 0;
    errno = 0;
    val = strtoul(linha, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || val == ULONG_MAX) return 0;
    if (!ler_data(p1 + 1, nasc)) return 0;
    if (strcmp(p2 + 1, "0") != 0 && strcmp(p2 + 1, "1") != 0) return 0;
    *ordem = val;
    *especial = (p2[1] == '1');
    *nome = p3 + 1;
    return 1;
}

int fila_carregar(FilaPrioridades *f, const char *caminho, size_t *carregados,
                  size_t *ignoradas) {
    FILE *arq;
    FilaPrioridades nova;
    char *linha;
    unsigned long maior = 0;
    size_t ok = 0, ign = 0;

    if (carregados != NULL) *carregados = 0;
    if (ignoradas != NULL) *ignoradas = 0;
    if (f == NULL || caminho == NULL) return 0;

    arq = fopen(caminho, "r");
    if (arq == NULL) return 0;

    fila_iniciar(&nova, f->hoje);
    while ((linha = ler_linha(arq)) != NULL) {
        unsigned long ordem;
        Data nasc;
        int especial;
        char *nome;
        texto_aparar(linha);
        if (linha[0] != '\0' && linha[0] != '#') {
            if (interpretar_linha(linha, &ordem, &nasc, &especial, &nome) &&
                !ordem_ja_existe(&nova, ordem)) {
                ResultadoFila res = inserir_cliente(&nova, nome, nasc, especial, ordem, NULL);
                if (res == FILA_OK) {
                    if (ordem > maior) maior = ordem;
                    ok++;
                } else if (res == FILA_ERRO_MEMORIA) {
                    free(linha);
                    fila_liberar(&nova);
                    fclose(arq);
                    return 0;
                } else {
                    ign++;
                }
            } else {
                ign++;
            }
        }
        free(linha);
    }
    /* Se nao chegou ao EOF ou houve erro de leitura, aborta sem destruir a fila atual. */
    if (ferror(arq) || !feof(arq)) {
        fila_liberar(&nova);
        fclose(arq);
        return 0;
    }
    fclose(arq);

    nova.proxima_chegada = ok > 0 ? maior + 1 : 0;
    fila_liberar(f);
    *f = nova;
    if (carregados != NULL) *carregados = ok;
    if (ignoradas != NULL) *ignoradas = ign;
    return 1;
}

void fila_liberar(FilaPrioridades *f) {
    size_t i;
    if (f == NULL) return;
    for (i = 0; i < f->heap.n; i++) cliente_liberar(&f->heap.dados[i]);
    heap_liberar(&f->heap);
}