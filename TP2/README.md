# TP2 — Fila de Prioridades com Heap de Máxima em C

Implementação de uma fila virtual para restaurante utilizando **Heap Binário de Máxima** construído do zero em C (C99), garantindo $O(\log n)$ para inserção e remoção e estabilidade por ordem de chegada.

- **Disciplina:** Algoritmos e Estruturas de Dados (AED2)
- **Instituição:** Universidade do Estado do Amazonas (UEA) — Escola Superior de Tecnologia (EST)
- **Curso:** Sistemas de Informação
- **Professor:** Márcio Palheta Piedade, D.Sc.

---

## Sumário

1. [Funcionalidades e Extensões Bônus](#funcionalidades-e-extensões-bônus)
2. [Estrutura do Projeto](#estrutura-do-projeto)
3. [Como Compilar e Executar](#como-compilar-e-executar)
4. [Formato de Entrada e Uso](#formato-de-entrada-e-uso)
5. [Decisões de Projeto](#decisões-de-projeto)
6. [Análise de Complexidade](#análise-de-complexidade)
7. [Exemplo de Execução](#exemplo-de-execução)
8. [Verificação de Memória (Valgrind)](#verificação-de-memória-valgrind)

---

## Funcionalidades e Extensões Bônus

### Requisitos Obrigatórios

- **Incluir cliente na fila:** recebe nome completo (com espaços e acentos UTF-8) e data de nascimento (`AAAA-MM-DD`), calcula a idade em anos completos na data de referência e insere no heap de máxima.
- **Chamar próximo cliente:** remove o cliente do topo do heap e exibe nome, idade, prioridade, posição anterior (1) e número de chegada.
- **Listar fila por ordem de prioridade:** exibe todos os clientes do maior para o menor sem alterar ou destruir a estrutura original do heap.
- **Consultar quantos estão à frente:** informa quantas pessoas têm prioridade estritamente maior que o cliente pesquisado (em caso de homônimos, considera o primeiro encontrado na fila).
- **Sair com liberação de memória:** libera todas as strings alocadas dinamicamente e o vetor interno do heap antes de encerrar.

### Extensões Bônus Implementadas

- **Prioridades especiais (Gestante/PCD):** implementada em camada de regra isolada (`regras.h` / `regras.c`).
- **Busca por substring do nome:** localiza todos os clientes cujo nome contenha o termo informado (ignorando maiúsculas, minúsculas e acentos latinos em UTF-8), exibindo posição na fila e quantos estão à frente.
- **Persistência em arquivo texto:** permite salvar a fila atual em disco e carregá-la posteriormente, recalculando idades conforme a data de referência e ignorando linhas malformadas ou duplicadas.

---

## Estrutura do Projeto

O código foi modularizado separando a estrutura de dados pura, as regras de negócio, o tratamento de datas/texto e a interface de linha de comando:

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Interface CLI (menu interativo, leitura segura de entradas e formatação de saída). |
| `fila_prioridades.h` / `.c` | TAD da fila virtual: coordena o heap, contador de chegada, listagem não destrutiva, consultas e persistência. |
| `heap_max.h` / `.c` | Implementação pura do Heap Binário de Máxima sobre vetor dinâmico (`malloc`/`realloc`/`free`). |
| `cliente.h` / `.c` | Definição da `struct Cliente`, comparador lexicográfico `tem_maior_prioridade` e liberação de nome. |
| `regras.h` / `.c` | Camada isolada de cálculo de `prioridadeIdade` e `prioridade_efetiva` (extensão gestante/PCD). |
| `data.h` / `.c` | Validação estrita de datas (`AAAA-MM-DD`), anos bissextos, cálculo de idade e leitura da data do sistema. |
| `texto.h` / `.c` | Leitura dinâmica de linhas de tamanho arbitrário, remoção de espaços nas pontas e comparação *case-insensitive* com suporte a UTF-8. |

---

## Como Compilar e Executar

### Linux / macOS (GCC ou Clang)

```bash
gcc -std=c99 -Wall -Wextra -Wpedantic -O2 \
    main.c cliente.c data.c regras.c texto.c heap_max.c fila_prioridades.c \
    -o fila
```

### Windows (MinGW-w64)

```powershell
gcc -std=c99 -Wall -Wextra -Wpedantic -O2 `
    main.c cliente.c data.c regras.c texto.c heap_max.c fila_prioridades.c `
    -o fila.exe
```

### Execução

O programa aceita a data de referência de duas formas:

1. **Passando a data como argumento** (ideal para testes e correções padronizadas):

   ```bash
   ./fila 2025-10-28
   ```

2. **Modo interativo** (pergunta uma única vez no início; pressionar ENTER usa a data atual do sistema):

   ```bash
   ./fila
   ```

---

## Formato de Entrada e Uso

### Menu Principal

```text
1) Incluir cliente
2) Chamar próximo (remover de maior prioridade)
3) Listar fila por prioridade
4) Quantos estão à frente de <nome>
5) Buscar cliente por parte do nome
6) Salvar fila em arquivo
7) Carregar fila de arquivo
0) Sair
```

### Regras de Entrada

- **Nomes:** aceitam espaços e caracteres acentuados em UTF-8. Espaços extras no início e no fim são removidos automaticamente; nomes vazios são rejeitados.
- **Datas:** aceitam estritamente o formato `AAAA-MM-DD` (10 caracteres). Datas inexistentes (ex.: `2023-02-29`, `2024-04-31`, `2024-13-01`) e datas de nascimento posteriores à data atual são rejeitadas.
- **Prioridade especial:** aceita `s`/`sim`, `n`/`nao`/`não` ou ENTER (padrão: não).

### Formato do Arquivo de Persistência (`fila.txt`)

Cada cliente é salvo em uma linha separada por ponto e vírgula (`;`), com o nome por último para permitir qualquer caractere no nome (inclusive `;`):

```text
# TP2 fila de prioridades v1
ordem_chegada;AAAA-MM-DD;especial(0/1);nome
```

Exemplo:

```text
# TP2 fila de prioridades v1
0;1950-03-12;0;Maria Silva
1;1992-07-01;0;João Souza
```

Ao carregar um arquivo:

- Linhas em branco e comentários iniciados por `#` são ignorados.
- Linhas com formato inválido, data futura ou `ordem_chegada` duplicada são descartadas e contabilizadas.
- Em caso de erro de leitura ou falta de memória, a fila atual em memória é preservada intacta.

---

## Decisões de Projeto

### 1. Chave Composta e Estabilidade

Cada cliente possui a chave composta `(prioridade, -ordem_chegada)` avaliada lexicograficamente em `tem_maior_prioridade`:

- **Regra base (`prioridadeIdade`):**
  - $0 \le \text{idade} \le 59 \implies \text{prioridade} = 59$ (todos equivalentes).
  - $\text{idade} \ge 60 \implies \text{prioridade} = \text{idade}$ (quanto mais velho, maior a prioridade).
- **Regra especial (extensão gestante/PCD):** clientes com `especial = 1` têm prioridade mínima elevada para 60, equiparando-se a idosos de 60 anos (critério inspirado na Lei 10.048/2000). Assim, passam à frente de clientes de 0 a 59 anos, enquanto idosos com mais de 60 anos mantêm preferência por idade.
- **Desempate (estabilidade):** em caso de mesma prioridade efetiva, vence quem possui menor `ordem_chegada` (contador monotônico $0, 1, 2, \dots$). Como `ordem_chegada` é única para cada cliente, existe uma ordem total estrita no heap.

### 2. Heap Binário de Máxima em Vetor Dinâmico

- Implementado em base 0: $\text{pai}(i) = \lfloor (i - 1)/2 \rfloor$, $\text{esq}(i) = 2i + 1$, $\text{dir}(i) = 2i + 2$.
- A capacidade inicia em 8 elementos e dobra a cada realocação, garantindo custo amortizado $O(1)$ de expansão e verificação contra *overflow* de `size_t`.

### 3. Listagem Não Destrutiva

- Para listar a fila em ordem decrescente sem destruir o heap original, `fila_listar` faz uma cópia rasa do vetor do heap (`heap_copiar`) e extrai repetidamente o máximo da cópia.
- Os ponteiros `nome` continuam pertencendo exclusivamente à fila principal, evitando alocações desnecessárias e facilitando a liberação de memória.

### 4. Consulta "Quantos à Frente" em $O(n)$

Em vez de copiar e ordenar o heap ($O(n \log n)$), `fila_quantos_a_frente` faz duas varreduras lineares sobre o vetor do heap:

1. Localiza o cliente com o nome informado que possui a maior prioridade (resolvendo homônimos pelo primeiro da fila).
2. Conta quantos elementos no heap satisfazem `tem_maior_prioridade(elemento, escolhido)`.

### 5. Suporte a UTF-8 sem Dependência de Locale

A função `tolower()` padrão do C não trata acentos UTF-8 (como `João` vs `JOÃO`). O módulo `texto.c` normaliza caracteres ASCII e o bloco Latin-1 em UTF-8 (`0xC3 0x80..0x9E`) diretamente em bytes, garantindo consistência entre Linux, macOS e Windows.

---

## Análise de Complexidade

Considere $n$ o número de clientes atualmente na fila:

| Operação | Complexidade de Tempo | Complexidade de Espaço Auxiliar |
|---|---|---|
| Inserir cliente (`fila_incluir`) | $O(\log n)$ amortizado | $O(1)$ |
| Chamar próximo (`fila_chamar_proximo`) | $O(\log n)$ | $O(1)$ |
| Consultar topo (`heap_topo`) | $O(1)$ | $O(1)$ |
| Listar fila ordenada (`fila_listar`) | $O(n \log n)$ | $O(n)$ |
| Quantos estão à frente (`fila_quantos_a_frente`) | $O(n)$ | $O(1)$ |
| Buscar por substring (`fila_buscar_substring`) | $O(n \log n)$ (listagem) + $O(n \cdot m)$ | $O(n)$ |
| Salvar em arquivo (`fila_salvar`) | $O(n)$ | $O(1)$ |

> Onde $m$ é o tamanho médio dos nomes na busca por substring.

---

## Exemplo de Execução

```text
$ ./fila 2025-10-28
Data atual considerada: 2025-10-28

> 1
Nome: Maria Silva
Nascimento (AAAA-MM-DD): 1950-03-12
Gestante ou PCD? (s/N): n
[OK] Maria Silva (75 anos) incluído(a) com prioridadeIdade=75 | chegada nº 0

> 1
Nome: João Souza
Nascimento (AAAA-MM-DD): 1992-07-01
Gestante ou PCD? (s/N): n
[OK] João Souza (33 anos) incluído(a) com prioridadeIdade=59 | chegada nº 1

> 3
Fila em 2025-10-28 (2 pessoa(s)):
1) Maria Silva | nasc. 1950-03-12 | 75 anos | prio 75
2) João Souza | nasc. 1992-07-01 | 33 anos | prio 59

> 4
Nome: João Souza
Pessoas à frente: 1 (posição 2 na fila)

> 2
Chamado: Maria Silva, 75 anos (prio 75) | posição anterior na fila: 1 | chegada nº 0
Restam 1 pessoa(s) na fila.
```

---

## Verificação de Memória (Valgrind)

Para compilar com símbolos de depuração e confirmar ausência de vazamentos de memória:

```bash
gcc -std=c99 -Wall -Wextra -Wpedantic -g \
    main.c cliente.c data.c regras.c texto.c heap_max.c fila_prioridades.c \
    -o fila

valgrind --leak-check=full --show-leak-kinds=all ./fila 2025-10-28
```

Ao encerrar pela opção `0`, o relatório do Valgrind deve indicar `All heap blocks were freed -- no leaks are possible` e `0 errors`.
