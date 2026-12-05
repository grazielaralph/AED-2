/* testes.c - Testes automaticos (sem bibliotecas externas).
 * Compilar e rodar:  make test */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "fila_prioridades.h"
#include "regras.h"

static int falhas = 0, total = 0;

#define VERIFICA(cond)                                                     \
    do {                                                                   \
        total++;                                                           \
        if (!(cond)) {                                                     \
            falhas++;                                                      \
            printf("  FALHOU (linha %d): %s\n", __LINE__, #cond);          \
        }                                                                  \
    } while (0)

static Data D(const char *s) {
    Data d;
    if (!ler_data(s, &d)) { printf("data de teste invalida: %s\n", s); exit(2); }
    return d;
}

static void teste_datas(void) {
    Data d, hoje = D("2025-10-28");
    printf("[datas]\n");
    VERIFICA(ler_data("1950-03-12", &d) && d.ano == 1950 && d.mes == 3 && d.dia == 12);
    VERIFICA(ler_data("2024-02-29", &d));         /* bissexto */
    VERIFICA(!ler_data("2023-02-29", &d));        /* nao bissexto */
    VERIFICA(!ler_data("1900-02-29", &d));        /* seculo nao bissexto */
    VERIFICA(ler_data("2000-02-29", &d));         /* divisivel por 400 */
    VERIFICA(!ler_data("2024-13-01", &d));
    VERIFICA(!ler_data("2024-04-31", &d));
    VERIFICA(!ler_data("2024-00-10", &d));
    VERIFICA(!ler_data("24-01-01", &d));
    VERIFICA(!ler_data("2024/01/01", &d));
    VERIFICA(!ler_data("2024-1-01", &d));
    VERIFICA(!ler_data("2024-01-01x", &d));
    VERIFICA(!ler_data("abcd-ef-gh", &d));
    VERIFICA(!ler_data("", &d));
    /* idade em anos completos */
    d = D("1950-03-12"); VERIFICA(calcular_idade(&d, &hoje) == 75);
    d = D("1992-07-01"); VERIFICA(calcular_idade(&d, &hoje) == 33);
    d = D("1965-10-28"); VERIFICA(calcular_idade(&d, &hoje) == 60); /* faz anos hoje */
    d = D("1965-10-29"); VERIFICA(calcular_idade(&d, &hoje) == 59); /* faz amanha */
    d = D("2025-10-28"); VERIFICA(calcular_idade(&d, &hoje) == 0);
}

static void teste_regras(void) {
    printf("[regras]\n");
    VERIFICA(prioridade_idade(0) == 59);
    VERIFICA(prioridade_idade(59) == 59);
    VERIFICA(prioridade_idade(60) == 60);
    VERIFICA(prioridade_idade(91) == 91);
    VERIFICA(prioridade_efetiva(30, 1) == 60);
    VERIFICA(prioridade_efetiva(75, 1) == 75);
    VERIFICA(prioridade_efetiva(30, 0) == 59);
}

static void teste_exemplo_enunciado(void) {
    FilaPrioridades f;
    Cliente c, *ordem;
    size_t n;
    printf("[exemplo do enunciado]\n");
    fila_iniciar(&f, D("2025-10-28"));
    VERIFICA(fila_incluir(&f, "Maria Silva", D("1950-03-12"), 0, &c) == FILA_OK);
    VERIFICA(c.idade == 75 && c.prioridade == 75);
    VERIFICA(fila_incluir(&f, "João Souza", D("1992-07-01"), 0, &c) == FILA_OK);
    VERIFICA(c.idade == 33 && c.prioridade == 59);
    ordem = fila_listar(&f, &n);
    VERIFICA(n == 2 && strcmp(ordem[0].nome, "Maria Silva") == 0);
    free(ordem);
    VERIFICA(fila_quantos_a_frente(&f, "João Souza") == 1);
    VERIFICA(fila_quantos_a_frente(&f, "  maria silva ") == 0);
    VERIFICA(fila_quantos_a_frente(&f, "Ninguém") == -1);
    VERIFICA(fila_chamar_proximo(&f, &c) && strcmp(c.nome, "Maria Silva") == 0);
    cliente_liberar(&c);
    VERIFICA(fila_tamanho(&f) == 1);
    fila_liberar(&f);
}

static void teste_estabilidade_e_ordem(void) {
    FilaPrioridades f;
    Cliente c;
    const char *esperado[] = {"Idoso 90", "Idoso 70 A", "Idoso 70 B", "Idoso 60",
                              "Jovem 1", "Adulto 2", "Bebe 3", "Jovem 4"};
    size_t i;
    printf("[estabilidade e ordem de chamada]\n");
    fila_iniciar(&f, D("2025-10-28"));
    fila_incluir(&f, "Jovem 1", D("2000-01-01"), 0, NULL);
    fila_incluir(&f, "Idoso 70 A", D("1955-01-01"), 0, NULL);
    fila_incluir(&f, "Adulto 2", D("1970-05-05"), 0, NULL);
    fila_incluir(&f, "Idoso 60", D("1965-01-01"), 0, NULL);
    fila_incluir(&f, "Bebe 3", D("2025-01-01"), 0, NULL);
    fila_incluir(&f, "Idoso 90", D("1935-01-01"), 0, NULL);
    fila_incluir(&f, "Idoso 70 B", D("1955-06-01"), 0, NULL);
    fila_incluir(&f, "Jovem 4", D("2001-01-01"), 0, NULL);
    VERIFICA(fila_quantos_a_frente(&f, "Bebe 3") == 6);
    VERIFICA(fila_quantos_a_frente(&f, "Idoso 70 B") == 2);
    for (i = 0; i < 8; i++) {
        VERIFICA(fila_chamar_proximo(&f, &c));
        VERIFICA(strcmp(c.nome, esperado[i]) == 0);
        cliente_liberar(&c);
    }
    VERIFICA(!fila_chamar_proximo(&f, &c));
    fila_liberar(&f);
}

static void teste_listagem_nao_destrutiva(void) {
    FilaPrioridades f;
    Cliente *a, *b;
    size_t na, nb, i;
    printf("[listagem nao destrutiva]\n");
    fila_iniciar(&f, D("2025-10-28"));
    fila_incluir(&f, "A", D("1990-01-01"), 0, NULL);
    fila_incluir(&f, "B", D("1940-01-01"), 0, NULL);
    fila_incluir(&f, "C", D("1960-01-01"), 0, NULL);
    a = fila_listar(&f, &na);
    b = fila_listar(&f, &nb);
    VERIFICA(na == 3 && nb == 3 && fila_tamanho(&f) == 3);
    for (i = 0; i < na; i++) VERIFICA(strcmp(a[i].nome, b[i].nome) == 0);
    VERIFICA(strcmp(a[0].nome, "B") == 0 && strcmp(a[1].nome, "C") == 0 &&
             strcmp(a[2].nome, "A") == 0);
    free(a);
    free(b);
    fila_liberar(&f);
}

static void teste_homonimos_e_erros(void) {
    FilaPrioridades f;
    printf("[homonimos e erros]\n");
    fila_iniciar(&f, D("2025-10-28"));
    fila_incluir(&f, "Ana", D("1990-01-01"), 0, NULL);   /* chegou 1o, prio 59 */
    fila_incluir(&f, "Beto", D("1950-01-01"), 0, NULL);  /* prio 75 */
    fila_incluir(&f, "Ana", D("1945-01-01"), 0, NULL);   /* homonima, prio 80 */
    /* primeira "Ana" na fila e a de 80 anos -> ninguem a frente */
    VERIFICA(fila_quantos_a_frente(&f, "Ana") == 0);
    VERIFICA(fila_incluir(&f, "   ", D("1990-01-01"), 0, NULL) == FILA_ERRO_NOME_VAZIO);
    VERIFICA(fila_incluir(&f, "Futuro", D("2030-01-01"), 0, NULL) == FILA_ERRO_DATA_FUTURA);
    VERIFICA(fila_tamanho(&f) == 3);
    fila_liberar(&f);
}

static void teste_especial(void) {
    FilaPrioridades f;
    Cliente c;
    printf("[prioridade especial gestante/PCD]\n");
    fila_iniciar(&f, D("2025-10-28"));
    fila_incluir(&f, "Jovem", D("2000-01-01"), 0, NULL);
    fila_incluir(&f, "Idosa 61", D("1964-01-01"), 0, NULL);
    fila_incluir(&f, "Gestante", D("1995-01-01"), 1, NULL);
    fila_chamar_proximo(&f, &c); VERIFICA(strcmp(c.nome, "Idosa 61") == 0); cliente_liberar(&c);
    fila_chamar_proximo(&f, &c); VERIFICA(strcmp(c.nome, "Gestante") == 0); cliente_liberar(&c);
    fila_chamar_proximo(&f, &c); VERIFICA(strcmp(c.nome, "Jovem") == 0); cliente_liberar(&c);
    fila_liberar(&f);
}

static void teste_persistencia(void) {
    FilaPrioridades f, g;
    Cliente *a, *b, c;
    size_t na, nb, ok, ruins, i;
    const char *arq = "teste_fila_tmp.txt";
    FILE *extra;
    printf("[persistencia]\n");
    fila_iniciar(&f, D("2025-10-28"));
    fila_incluir(&f, "Maria; com ponto e virgula", D("1950-03-12"), 0, NULL);
    fila_incluir(&f, "João Souza", D("1992-07-01"), 0, NULL);
    fila_incluir(&f, "Ana PCD", D("1999-09-09"), 1, NULL);
    VERIFICA(fila_salvar(&f, arq));
    extra = fopen(arq, "a");
    fprintf(extra, "linha quebrada\n9;2023-02-29;0;Data invalida\n");
    fclose(extra);

    fila_iniciar(&g, D("2025-10-28"));
    VERIFICA(fila_carregar(&g, arq, &ok, &ruins));
    VERIFICA(ok == 3 && ruins == 2);
    a = fila_listar(&f, &na);
    b = fila_listar(&g, &nb);
    VERIFICA(na == nb);
    for (i = 0; i < na && i < nb; i++) {
        VERIFICA(strcmp(a[i].nome, b[i].nome) == 0);
        VERIFICA(a[i].ordem_chegada == b[i].ordem_chegada);
    }
    free(a);
    free(b);
    /* contador de chegada continua apos o maior carregado */
    VERIFICA(fila_incluir(&g, "Novo", D("1990-01-01"), 0, &c) == FILA_OK);
    VERIFICA(c.ordem_chegada == 3);
    VERIFICA(!fila_carregar(&g, "arquivo_que_nao_existe.txt", &ok, &ruins));
    remove(arq);
    fila_liberar(&f);
    fila_liberar(&g);
}

static void teste_volume(void) {
    /* 100 mil inserções aleatorias: a sequencia de remocao deve sair
     * ordenada por (prioridade desc, chegada asc). */
    FilaPrioridades f;
    Cliente ant, c;
    long i, n = 100000, ordem_ok = 1;
    char nome[32];
    printf("[volume: %ld clientes]\n", n);
    srand(42);
    fila_iniciar(&f, D("2025-10-28"));
    for (i = 0; i < n; i++) {
        Data d;
        d.ano = 1920 + rand() % 105;
        d.mes = 1 + rand() % 12;
        d.dia = 1 + rand() % 28;
        sprintf(nome, "C%ld", i);
        fila_incluir(&f, nome, d, rand() % 20 == 0, NULL);
    }
    VERIFICA(fila_tamanho(&f) == (size_t)n);
    fila_chamar_proximo(&f, &ant);
    while (fila_chamar_proximo(&f, &c)) {
        if (tem_maior_prioridade(&c, &ant)) ordem_ok = 0;
        cliente_liberar(&ant);
        ant = c;
    }
    cliente_liberar(&ant);
    VERIFICA(ordem_ok);
    fila_liberar(&f);
}

int main(void) {
    teste_datas();
    teste_regras();
    teste_exemplo_enunciado();
    teste_estabilidade_e_ordem();
    teste_listagem_nao_destrutiva();
    teste_homonimos_e_erros();
    teste_especial();
    teste_persistencia();
    teste_volume();
    printf("\n%d/%d verificacoes passaram.\n", total - falhas, total);
    return falhas == 0 ? 0 : 1;
}
