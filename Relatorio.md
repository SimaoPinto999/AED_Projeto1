# Relatório do Primeiro Trabalho de Algoritmos e Estruturas de Dados

**Ano Letivo:** 2025/2026

**Autores:** Gonçalo Figueiredo (125990) e Simão Pinto (126099)

---

## 1. Introdução

Este relatório tem como objetivo apresentar a implementação das funções básicas do Tipo Abstrato de Dados (TAD) `imageRGB` e a análise formal da complexidade computacional da função de comparação, `ImageIsEqual`.

O módulo `imageRGB` implementa imagens de cores RGB (8 bits por canal) usando uma arquitetura otimizada composta por uma matriz 2D de índices (*pixels*) e uma Tabela de Consulta (LUT), que armazena os valores de cor (`rgb_t`).

---

## 2. Implementação das Funções Base

Nesta secção, é detalhada a lógica das principais funções do TAD.

### 2.1. O TAD `imageRGB` e a Tabela LUT

A estrutura da imagem é definida por uma matriz $M \times N$ de índices e uma LUT, onde cada índice de *pixel* aponta para um valor de cor real. A igualdade visual de duas imagens não depende da posição dos índices, mas sim da cor RGB final de cada *pixel*.

### 2.2. Funções de Rotação (`ImageRotate90CW`, `ImageRotate180CW`)

As funções de rotação garantem a criação de uma nova imagem com os *pixels* e respetivos índices remapeados.

* **Rotação 90º CW:** As dimensões são trocadas ($W \times H \to H \times W$), e o mapeamento de um pixel $(r, c)$ para a nova posição $(r', c')$ é dado por:
    $$
    r' = c \quad \text{e} \quad c' = H - 1 - r
    $$

* **Rotação 180º CW:** As dimensões são mantidas, e o mapeamento é uma inversão completa (horizontal e vertical):
    $$
    r' = H - 1 - r \quad \text{e} \quad c' = W - 1 - c
    $$

### 2.3. Lógica da função `ImageIsEqual`

A função compara imagens com base na sua representação visual. Dado que `rgb_t` é um `uint32`, a comparação é feita pela seguinte ordem:

1.  Verificação das dimensões ($W$ e $H$).
2.  Comparação direta do valor `rgb_t` obtido da LUT para cada *pixel* $(r, c)$.

---

## 3. Complexidade Computacional de `ImageIsEqual`

Esta secção apresenta a análise formal da complexidade da função `ImageIsEqual` em termos do número de comparações efetuadas. Seja $M$ a altura, $N$ a largura e $P = M \times N$ o número total de *pixels*.

### 3.1. Análise Formal

A análise da complexidade é realizada em função do número de comparações de `uint32` (cores e dimensões) efetuadas.

**Melhor Caso ($\mathcal{O}(1)$)**

O Melhor Caso ocorre quando as dimensões da imagem são diferentes, resultando numa paragem imediata.

* **Situação:** As imagens têm dimensões $W$ ou $H$ diferentes.
* **Comparações:** O algoritmo realiza apenas **2 comparações** (para $W$ e $H$) e retorna FALSO (0).

**Fórmula do Custo:**
$$
C_{melhor}(M, N) = 2 \quad
$$

**Complexidade Final:**
$$
\mathcal{O}(C_{melhor}) = \mathcal{O}(1)
$$

**Pior Caso ($\mathcal{O}(M \times N)$)**

O Pior Caso ocorre quando as imagens são **idênticas**, forçando a comparação de todos os *pixels* após a verificação das dimensões.

* **Situação:** As duas imagens são idênticas.
* **Comparações:** São realizadas 2 comparações de dimensões mais 1 comparação de cor por cada *pixel*.

**Fórmula do Custo Pior:**
$$
C_{pior}(M, N) = 2 + \sum_{i=0}^{M-1} \sum_{j=0}^{N-1} (1)
$$

**Resultado:**
$$
C_{pior}(M, N) = 2 + (M \times N)
$$

**Complexidade Final:**
$$
\mathcal{O}(C_{pior}) = \mathcal{O}(M \times N)
$$

### 3.2. Metodologia de Teste

Utilizámos o *array* global `InstrCount` do módulo `instrumentation` para registar o número exato de comparações efetuadas para os diferentes cenários. O contador é reiniciado (`InstrCount[0] = 0`) antes de cada chamada à função `ImageIsEqual`.

### 3.3. Resultados Experimentais e Análise

| Cenário | Tamanho (M x N) | Fator de Teste | N.º *Pixels* | Comparações Registadas | Confirma $\mathcal{O}$ |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 1 (Melhor Caso) | $100 \times 101$ | Dimensões Diferentes | 10100 | 2 | $\mathcal{O}(1)$ |
| 2 | $200 \times 200$ | Diferença no 1º Pixel | 40000 | 3 | $\mathcal{O}(1)$ |
| 3 (Pior Caso) | $64 \times 64$ | Imagens Idênticas | 4096 | 4096 | $\mathcal{O}(M \times N)$ |
| 4 (Outro Pior Caso) | $200 \times 150$ | Imagens Idênticas | 30000 | 30000 | $\mathcal{O}(M \times N)$ |
| 5 | $500 \times 300$ | Diferença no Último Pixel | 150000 | 150002 | $\mathcal{O}(M \times N)$ |
### 3.4 Conclusão da Análise

A implementação do método `ImageIsEqual` confirmou que a sua complexidade é **linear** ($\mathcal{O}(M \times N)$) em relação à área da imagem.

---

## 4. Funções de Segmentação

As funções de Region Filling implementam diferentes variações do algoritmo *Region Growing by Flood Filling*.

### 4.1. Estratégias de Preenchimento

A diferença entre as funções é a forma como os pixels adjacentes são processados.

| Estratégia | Função Correspondente | Estrutura de Dados | Comportamento | Padrão de Preenchimento |
| :---: | :---: | :---: | :---: | :---: |
| **Recursiva** | `ImageRegionFillingRecursive` | Pilha de Chamadas| **DFS** | Segue um caminho até ao fim antes de retroceder. |
| **Stack** | `ImageRegionFillingWithSTACK` | Stack | **DFS** | Igual ao recursivo, mas gerido no heap. |
| **Queue** | `ImageRegionFillingWithQUEUE` | Queue | **BFS** | Preenche em camadas a partir do ponto inicial. |

---

### 4.2. Riscos e Considerações na Implementação

O principal fator de comparação é a gestão do stack de chamadas:

A função `ImageRegionFillingRecursive` utiliza o **Stack de Chamadas do Sistema**. Em regiões muito grandes com milhares de pixels, o número de chamadas pode exceder o limite do stack, resultando num **Stack Overflow** e na falha do programa, enquanto que as abordagens iterativas (`ImageRegionFillingWithSTACK` e `ImageRegionFillingWithQUEUE`) utilizam estruturas de dados geridas na *heap* , que é muito maior e mais flexível.

Para aplicações que lidam com imagens de grandes dimensões ou regiões imprevisíveis, as abordagens **iterativas** são preferíveis à recursiva devido à sua maior segurança de memória.

---
