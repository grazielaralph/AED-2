/* main.c - Interface de texto (CLI) da fila virtual do restaurante.
 *
 * Uso:  ./fila [AAAA-MM-DD]
 *   Com a data como argumento, ela e a "data atual" (padroniza correcoes).
 *   Sem argumento, o programa pergunta UMA vez no inicio (ENTER = sistema). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "fila_prioridades.h"
#include "texto.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define ARQUIVO_PADRAO "fila.txt"

/* Mostra o rotulo e le uma linha (aceita espacos). NULL = fim da entrada.
 * A string devolvida deve ser liberada com free. */
static char *perguntar(const char *rotulo) {
    char *s;
    printf("%s", rotulo);
    fflush(stdout);
    s = ler_linha(stdin);
    if (s != NULL) texto_aparar(s);
    return s;
}

/* Le uma data valida, repetindo ate acertar. 0 = fim da entrada. */
static int perguntar_data(const char *rotulo, Data *d) {
    for (;;) {
        char *s = perguntar(rotulo);
        int ok;
        if (s == NULL) return 0;
        ok = ler_data(s, d);
        free(s);
        if (ok) return 1;
        printf("[ERRO] Data inválida. Use o formato AAAA-MM-DD com uma data existente "
               "(ex.: 1950-03-12).\n");
    }
}

/* Le resposta sim/nao (ENTER = nao). 0 = fim da entrada. */
static int perguntar_sim_nao(const char *rotulo, int *resultado) {
    for (;;) {
        char *resp = perguntar(rotulo);
        if (resp == NULL) return 0;
        if (resp[0] == '\0' || texto_igual_ci(resp, "n") ||
            texto_igual_ci(resp, "nao") || texto_igual_ci(resp, "não")) {
            *resultado = 0;
            free(resp);
            return 1;
        }
        if (texto_igual_ci(resp, "s") || texto_igual_ci(resp, "sim")) {
            *resultado = 1;
            free(resp);
            return 1;
        }
        free(resp);
        printf("[ERRO] Resposta inválida. Digite 's' ou 'n' (ENTER = não).\n");
    }
}

static void imprimir_prioridade(const Cliente *c) {
    printf("prio %d%s", c->prioridade, c->especial ? ", especial" : "");
}

static void imprimir_menu(void) {
    printf("\n===== Fila Virtual - Restaurante =====\n"
           "1) Incluir cliente\n"
           "2) Chamar próximo (remover de maior prioridade)\n"
           "3) Listar fila por prioridade\n"
           "4) Quantos estão à frente de <nome>\n"
           "5) Buscar cliente por parte do nome\n"
           "6) Salvar fila em arquivo\n"
           "7) Carregar fila de arquivo\n"
           "0) Sair\n");
}

/* ---------------- operacoes do menu (retornam 0 no fim da entrada) ------- */

static int op_incluir(FilaPrioridades *f) {
    char *nome;
    char hoje[11];
    Data nasc;
    Cliente c;
    int especial = 0;
    ResultadoFila r;

    if ((nome = perguntar("Nome: ")) == NULL) return 0;
    if (nome[0] == '\0') {
        printf("[ERRO] Nome não pode ser vazio.\n");
        free(nome);
        return 1;
    }
    for (;;) {
        if (!perguntar_data("Nascimento (AAAA-MM-DD): ", &nasc)) { free(nome); return 0; }
        if (comparar_datas(&nasc, &f->hoje) <= 0) break;
        formatar_data(&f->hoje, hoje);
        printf("[ERRO] Data de nascimento posterior à data atual (%s).\n", hoje);
    }
    if (!perguntar_sim_nao("Gestante ou PCD? (s/N): ", &especial)) { free(nome); return 0; }

    r = fila_incluir(f, nome, nasc, especial, &c);
    free(nome);   /* a fila guardou a sua propria copia */
    switch (r) {
    case FILA_OK:
        printf("[OK] %s (%d anos) incluído(a) com %s=%d | chegada nº %lu\n", c.nome,
               c.idade, c.especial ? "prioridade efetiva" : "prioridadeIdade",
               c.prioridade, c.ordem_chegada);
        break;
    case FILA_ERRO_DATA_FUTURA:
        formatar_data(&f->hoje, hoje);
        printf("[ERRO] Data de nascimento posterior à data atual (%s).\n", hoje);
        break;
    case FILA_ERRO_NOME_VAZIO:
        printf("[ERRO] Nome não pode ser vazio.\n");
        break;
    default:
        printf("[ERRO] Memória insuficiente.\n");
    }
    return 1;
}

static void op_chamar(FilaPrioridades *f) {
    Cliente c;
    if (!fila_chamar_proximo(f, &c)) {
        printf("[INFO] A fila está vazia.\n");
        return;
    }
    /* Quem sai e sempre o topo do heap, portanto ocupava a 1a posicao. */
    printf("Chamado: %s, %d anos (", c.nome, c.idade);
    imprimir_prioridade(&c);
    printf(") | posição anterior na fila: 1 | chegada nº %lu\n", c.ordem_chegada);
    printf("Restam %zu pessoa(s) na fila.\n", fila_tamanho(f));
    cliente_liberar(&c);
}

static void op_listar(const FilaPrioridades *f) {
    size_t n, i;
    char hoje[11], nasc[11];
    Cliente *ordem;
    if (fila_tamanho(f) == 0) {
        printf("[INFO] A fila está vazia.\n");
        return;
    }
    ordem = fila_listar(f, &n);
    if (ordem == NULL) {
        printf("[ERRO] Memória insuficiente.\n");
        return;
    }
    formatar_data(&f->hoje, hoje);
    printf("Fila em %s (%zu pessoa(s)):\n", hoje, n);
    for (i = 0; i < n; i++) {
        formatar_data(&ordem[i].nascimento, nasc);
        printf("%zu) %s | nasc. %s | %d anos | ", i + 1, ordem[i].nome,
               nasc, ordem[i].idade);
        imprimir_prioridade(&ordem[i]);
        printf("\n");
    }
    free(ordem);   /* so o vetor; os nomes pertencem a fila */
}

static int op_a_frente(const FilaPrioridades *f) {
    char *nome;
    long n;
    if (fila_tamanho(f) == 0) {
        printf("[INFO] A fila está vazia.\n");
        return 1;
    }
    nome = perguntar("Nome: ");
    if (nome == NULL) return 0;
    if (nome[0] == '\0') {
        printf("[ERRO] Nome não pode ser vazio.\n");
        free(nome);
        return 1;
    }
    n = fila_quantos_a_frente(f, nome);
    if (n < 0)
        printf("[INFO] Cliente '%s' não está na fila.\n", nome);
    else
        printf("Pessoas à frente: %ld (posição %ld na fila)\n", n, n + 1);
    free(nome);
    return 1;
}

static int op_buscar(const FilaPrioridades *f) {
    char *termo;
    Cliente *ordem;
    size_t n, i, achados, *pos;
    if (fila_tamanho(f) == 0) {
        printf("[INFO] A fila está vazia.\n");
        return 1;
    }
    termo = perguntar("Parte do nome: ");
    if (termo == NULL) return 0;
    if (termo[0] == '\0') {
        printf("[ERRO] Informe ao menos um caractere.\n");
        free(termo);
        return 1;
    }
    ordem = fila_listar(f, &n);
    if (ordem == NULL) {
        printf("[ERRO] Memória insuficiente.\n");
        free(termo);
        return 1;
    }
    pos = malloc(n * sizeof(size_t));
    if (pos == NULL) {
        printf("[ERRO] Memória insuficiente.\n");
        free(ordem);
        free(termo);
        return 1;
    }
    achados = fila_buscar_substring(ordem, n, termo, pos);
    if (achados == 0) printf("[INFO] Nenhum cliente encontrado.\n");
    for (i = 0; i < achados; i++) {
        const Cliente *c = &ordem[pos[i] - 1];
        printf("posição %zu) %s | %d anos | ", pos[i], c->nome, c->idade);
        imprimir_prioridade(c);
        printf(" | %zu à frente\n", pos[i] - 1);
    }
    free(pos);
    free(ordem);
    free(termo);
    return 1;
}

static int op_arquivo(FilaPrioridades *f, int salvar) {
    char *caminho = perguntar("Arquivo [ENTER = " ARQUIVO_PADRAO "]: ");
    const char *usar;
    if (caminho == NULL) return 0;
    usar = caminho[0] ? caminho : ARQUIVO_PADRAO;
    if (salvar) {
        if (fila_salvar(f, usar))
            printf("[OK] %zu cliente(s) salvos em %s\n", fila_tamanho(f), usar);
        else
            printf("[ERRO] Não foi possível gravar '%s'.\n", usar);
    } else {
        size_t ok, ruins;
        if (fila_carregar(f, usar, &ok, &ruins)) {
            printf("[OK] %zu cliente(s) carregados de %s", ok, usar);
            if (ruins > 0) printf(" (%zu linha(s) inválida(s) ignorada(s))", ruins);
            printf("\n");
        } else {
            printf("[ERRO] Não foi possível carregar '%s'.\n", usar);
        }
    }
    free(caminho);
    return 1;
}

int main(int argc, char *argv[]) {
    FilaPrioridades fila;
    Data hoje;
    char buf[11];
    int continuar = 1;
    size_t restantes;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc > 2) {
        fprintf(stderr, "Uso: %s [AAAA-MM-DD]\n", argv[0]);
        return 1;
    }
    if (argc == 2) {
        if (!ler_data(argv[1], &hoje)) {
            fprintf(stderr, "Data atual inválida: '%s' (use AAAA-MM-DD)\n", argv[1]);
            return 1;
        }
    } else {
        Data sistema = data_do_sistema();
        char rotulo[64];
        formatar_data(&sistema, buf);
        snprintf(rotulo, sizeof(rotulo), "Data atual (AAAA-MM-DD) [ENTER = %s]: ", buf);
        for (;;) {
            char *s = perguntar(rotulo);
            int ok;
            if (s == NULL) return 0;
            if (s[0] == '\0') { hoje = sistema; free(s); break; }
            ok = ler_data(s, &hoje);
            free(s);
            if (ok) break;
            printf("[ERRO] Data inválida. Use AAAA-MM-DD.\n");
        }
    }
    formatar_data(&hoje, buf);
    printf("Data atual considerada: %s\n", buf);

    fila_iniciar(&fila, hoje);
    while (continuar) {
        char *op;
        imprimir_menu();
        if ((op = perguntar("> ")) == NULL) break;      /* fim da entrada = sair */
        if (strcmp(op, "1") == 0)      continuar = op_incluir(&fila);
        else if (strcmp(op, "2") == 0) op_chamar(&fila);
        else if (strcmp(op, "3") == 0) op_listar(&fila);
        else if (strcmp(op, "4") == 0) continuar = op_a_frente(&fila);
        else if (strcmp(op, "5") == 0) continuar = op_buscar(&fila);
        else if (strcmp(op, "6") == 0) continuar = op_arquivo(&fila, 1);
        else if (strcmp(op, "7") == 0) continuar = op_arquivo(&fila, 0);
        else if (strcmp(op, "0") == 0) continuar = 0;
        else printf("[ERRO] Opção inválida.\n");
        free(op);
    }

    restantes = fila_tamanho(&fila);
    fila_liberar(&fila);   /* libera nomes e o vetor do heap */
    printf("\nEncerrando. Memória liberada (%zu cliente(s) removidos da fila). Até logo!\n",
           restantes);
    return 0;
}