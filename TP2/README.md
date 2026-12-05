# TP2 – Fila de Prioridades com Heap de Máxima (C)

Fila virtual de um restaurante: idosos (≥ 60 anos) têm prioridade crescente com a
idade; quem tem de 0 a 59 anos tem a mesma prioridade; empates são resolvidos pela
ordem de chegada. A fila é um **heap binário de máxima implementado do zero**
(sem `qsort` nem bibliotecas de estruturas), com inserção e remoção em **O(log n)**.

## Como compilar e executar

Requisitos: um compilador C99 (gcc, clang ou MinGW no Windows) e, opcionalmente, `make`.

```bash
make            # gera ./fila (programa) e ./testes (testes automáticos)
make test       # compila e roda os testes
./fila          # pergunta a data atual uma vez (ENTER = data do sistema)
./fila 2025-10-28   # usa 2025-10-28 como "data atual" (padroniza a correção)
make clean
```

Sem `make` (ex.: Windows/MinGW):

```bash
gcc -std=c99 -Wall -Wextra -o fila src/data.c src/texto.c src/cliente.c src/regras.c src/heap_max.c src/fila_prioridades.c src/main.c
gcc -std=c99 -Wall -Wextra -Isrc -o testes src/data.c src/texto.c src/cliente.c src/regras.c src/heap_max.c src/fila_prioridades.c tests/testes.c
```

No Windows o programa ajusta o console para UTF-8, para os acentos aparecerem corretamente.

## Formato de entrada

O programa é um menu em modo texto. Cada resposta é uma linha:

| Campo | Formato | Observações |
|---|---|---|
| Data atual | `AAAA-MM-DD` | informada uma única vez no início (ou como argumento); ENTER usa a data do sistema |
| Nome | texto livre | aceita espaços; não pode ser vazio |
| Nascimento | `AAAA-MM-DD` | precisa existir no calendário (bissextos tratados) e não pode ser posterior à data atual; se inválida, é pedida de novo |
| Gestante ou PCD? | `s` / `n` | ENTER = não (extensão bônus) |

Menu:

```
1) Incluir cliente
2) Chamar próximo (remover de maior prioridade)
3) Listar fila por prioridade
4) Quantos estão à frente de <nome>
5) Buscar cliente por parte do nome      (bônus)
6) Salvar fila em arquivo                (bônus)
7) Carregar fila de arquivo              (bônus)
0) Sair
```

Exemplo (mesmo cenário do enunciado, data atual 2025-10-28):

```
> 1
Nome: Maria Silva
Nascimento (AAAA-MM-DD): 1950-03-12
Gestante ou PCD? (s/N):
[OK] Maria Silva (75 anos) incluído(a) com prioridadeIdade=75 | chegada nº 0
> 1
Nome: João Souza
Nascimento (AAAA-MM-DD): 1992-07-01
Gestante ou PCD? (s/N):
[OK] João Souza (33 anos) incluído(a) com prioridadeIdade=59 | chegada nº 1
> 3
1) Maria Silva | nasc. 1950-03-12 | 75 anos | prio 75
2) João Souza | nasc. 1992-07-01 | 33 anos | prio 59
> 4
Nome: João Souza
Pessoas à frente: 1 (posição 2 na fila)
> 2
Chamado: Maria Silva, 75 anos (prio 75) | posição anterior na fila: 1 | chegada nº 0
```

## Estrutura do código

```
src/
  data.h/.c              validação de datas AAAA-MM-DD, idade em anos completos
  texto.h/.c             leitura de linha de tamanho livre, aparar, comparação sem caixa
  cliente.h/.c           struct Cliente + comparador do heap (tem_maior_prioridade)
  regras.h/.c            regra de prioridade (prioridadeIdade e prioridades especiais)
  heap_max.h/.c          heap de máxima genérico sobre vetor dinâmico (sift-up/sift-down)
  fila_prioridades.h/.c  TAD da fila: incluir, chamar, listar, "à frente", busca, arquivo
  main.c                 menu (CLI)
tests/
  testes.c               82 verificações automáticas
Makefile
```

## Decisões de projeto

**Chave composta.** Cada cliente tem `prioridade` e `ordem_chegada` (contador 0, 1, 2…).
`prioridadeIdade` vale 59 para 0–59 anos e a própria idade para ≥ 60. O comparador
`tem_maior_prioridade(a, b)` compara `(prioridade, -ordem_chegada)` lexicograficamente:
primeiro a maior prioridade; no empate, quem chegou antes (menor `ordem_chegada`) sobe.
Como `ordem_chegada` nunca se repete, não existe empate total, e isso garante a
estabilidade mesmo o heap não sendo um algoritmo estável por natureza.

**Heap.** Vetor dinâmico com `realloc` que dobra de capacidade (O(1) amortizado).
Pai de `i` = `(i-1)/2`, filhos = `2i+1` e `2i+2`. Inserção coloca no fim e faz
*sift-up*; remoção leva o último para a raiz e faz *sift-down*: ambos O(log n).

**Idade.** Anos completos: `ano_atual - ano_nasc`, menos 1 se o aniversário ainda não
ocorreu no ano. A "data atual" é lida uma vez no início (opção (b) do enunciado) ou do
sistema, e a idade é calculada na inclusão.

**Listagem sem destruir a fila.** É feita uma cópia do vetor do heap e são feitas
remoções sucessivas **da cópia**: O(n log n), e a fila principal não é alterada.

**Quantos à frente — O(n).** Uma varredura acha, entre os clientes com aquele nome
(sem diferenciar maiúsculas/minúsculas), o primeiro na fila, isto é, o de maior
prioridade. Uma segunda varredura conta quantos têm prioridade maior que ele. Não é
preciso ordenar.

**Remoção (“posição anterior”).** Quem é chamado é sempre o topo do heap, logo
ocupava a posição 1 da fila. O programa mostra isso e também o número de chegada.

**Memória.** Cada nome é alocado com `malloc` (a fila é dona dos nomes). A listagem
devolve um vetor que o chamador libera com `free`, e quem chama `fila_chamar_proximo`
libera o nome com `cliente_liberar`. Ao sair (opção 0 ou fim da entrada),
`fila_liberar` libera todos os nomes e o vetor do heap. Verificado com Valgrind:
`0 bytes in use at exit`, `0 errors`.

**Entradas inválidas.** Datas fora do formato ou inexistentes (ex.: `2023-02-29`,
`2024-04-31`) são rejeitadas e pedidas de novo. Nascimento no futuro, nome vazio e
opção de menu inválida geram mensagem de erro sem encerrar o programa.

## Extensões (bônus)

- **Persistência (opções 6 e 7).** Arquivo texto, uma linha por cliente:
  `ordem_chegada;AAAA-MM-DD;especial(0/1);nome`. O nome fica por último, então pode conter
  `;`. Ao carregar, a fila atual é substituída, as idades são recalculadas para a data
  atual, linhas inválidas são ignoradas (e contadas) e o contador de chegada continua
  após o maior valor lido.
- **Busca por substring (opção 5).** Mostra posição, idade, prioridade e quantos estão à frente.
- **Prioridades especiais (gestante/PCD).** Ficam na camada de regras (`regras.c`),
  sem alterar o heap: a prioridade efetiva passa a ser no mínimo 60, ou seja, o cliente
  é equiparado a um idoso de 60 anos (como na Lei 10.048/2000). Passa à frente de quem
  tem 0–59 anos, mas idosos mais velhos continuam à frente dele.

## Testes

`make test` executa `tests/testes.c` (82 verificações): datas e anos bissextos, idade no
dia do aniversário, regras de prioridade, o exemplo do enunciado, estabilidade e ordem
de chamada, listagem não destrutiva, homônimos, erros, prioridade especial,
salvar/carregar e um teste de volume com 100.000 clientes que confere a ordem de saída.

## Complexidade

| Operação | Custo |
|---|---|
| Incluir | O(log n) amortizado |
| Chamar próximo | O(log n) |
| Listar | O(n log n) (sobre uma cópia) |
| Quantos à frente | O(n) |
| Busca por substring | O(n log n + n·m) |
| Salvar / carregar | O(n) / O(n log n) |
