# Criptografia Simples em Duas Camadas (C)

Programa em C que criptografa e descriptografa uma palavra combinando a **Cifra de César** com um **deslocamento dinâmico** baseado em uma sequência numérica (PA, PG, Fibonacci ou números primos).

## Integrantes

| Nome | RA |
|------|----|
| Beatriz Fonseca Dias | 47272139 |
| Letícia Santos da Silva | 47551976 |
| Vitoria Aparecida de Assis Silva | 46625909 |

**Repositório GitHub:** https://github.com/beatrizzdias/Criptografia-em-C

**Disciplina / Professor:** Algoritmos e Pensamento Computacional / Rafael Cotrin

---

## Como usar

### Compilar e executar

```bash
gcc -Wall -Wextra -o criptografia criptografia.c
./criptografia
```

No **OnlineGDB**: cole o conteúdo de `criptografia.c` no arquivo `main.c` e clique em *Run*. O projeto deve ter apenas **uma** função `main` (se houver outros arquivos com `main`, ocorre o erro `multiple definition of 'main'`).

### Modos do programa

| Modo | O que faz |
|------|-----------|
| 1 | Criptografa a palavra e grava o resultado em arquivo |
| 2 | Descriptografa (informe a palavra cifrada, o mesmo SHIFT e a mesma sequência) |
| 3 | Compara as 4 sequências lado a lado para a mesma palavra |

### Entradas

1. **Palavra:** de 1 a 15 letras, sem acentos, espaços ou números. Maiúsculas são convertidas para minúsculas. Se for inválida, o programa pergunta de novo.
2. **SHIFT:** número inteiro (pode ser negativo).
3. **Sequência:** `1` PA, `2` PG, `3` Fibonacci, `4` Primos. Na PA e na PG o programa pede também o primeiro termo (a1) e a razão.

### Arquivos gerados (ao criptografar)

- `resultado_criptografia.txt`: palavra codificada, SHIFT, tipo da sequência e quantidade de letras.
- `log_execucao.txt`: histórico (acrescentado a cada execução) com a palavra original, a sequência usada e o cálculo letra a letra.

---

## Lógica das duas camadas

Cada letra é convertida em posição (`a = 0`, `b = 1`, ..., `z = 25`).

**Camada 1: Cifra de César.** Desloca todas as letras pelo mesmo valor `SHIFT`, com volta circular no alfabeto:

```
c1 = (posição + SHIFT) mod 26
```

**Camada 2: Sequência numérica.** Desloca a letra da posição `i` por `seq[i]`, um valor que muda a cada letra:

```
c2 = (c1 + seq[i]) mod 26
```

O deslocamento total da letra `i` é `SHIFT + seq[i]`. Para **descriptografar**, as camadas são desfeitas na ordem inversa (primeiro `seq[i]`, depois `SHIFT`), subtraindo em vez de somar.

O operador `%` do C devolve resultado negativo para números negativos, por isso foi criada a função `modulo()`, que sempre devolve um valor entre 0 e 25.

### Sequências

| Tipo | Regra | Observação |
|------|-------|-----------|
| PA | `a1 + i·r` | a1 e r informados pelo usuário |
| PG | `a1·q^i` | guardada já em mod 26 para evitar estouro de `int` |
| Fibonacci | 1, 1, 2, 3, 5, 8, ... | |
| Primos | 2, 3, 5, 7, 11, ... | `ehPrimo` testa só até a raiz quadrada |

---

## Exemplos de execução

### Exemplo 1: palavra `ola`, SHIFT 3, primos

```
Sequencia usada: 2 3 5
Palavra criptografada: tri
```

Cálculo (também gravado no log):

```
Letra 1: o + (3 + 2) = t
Letra 2: l + (3 + 3) = r
Letra 3: a + (3 + 5) = i
```

Conteúdo de `resultado_criptografia.txt`:

```
Palavra codificada: tri | SHIFT: 3 | Tipo: 4 | Letras: 3
```

### Exemplo 2: descriptografar `tri`, SHIFT 3, primos

```
Sequencia usada: 2 3 5
Palavra descriptografada: ola
```

### Exemplo 3: palavra `banana`, SHIFT 3, PA com a1 = 1 e r = 2

```
Sequencia usada: 1 3 5 7 9 11
Palavra criptografada: fgvkzo
```

---

## Análise e comparação das sequências

Para comparar, o **modo 3** criptografa a mesma palavra com as quatro sequências. Resultados reais com SHIFT = 3 (PA: a1 = 1, r = 2; PG: a1 = 1, q = 3):

### Teste A: `banana` (letras repetidas)

| Sequência | Resultado | Letras diferentes |
|-----------|-----------|:-:|
| Original | banana | 3 |
| PA | `fgvkzo` | 6 |
| PG | `fgzetm` | 6 |
| Fibonacci | `fesgvl` | 6 |
| Primos | `ggvkbq` | 5 |

Com apenas um César (SHIFT 3), `banana` viraria `edqdqd`, mantendo o padrão de repetição. Com a segunda camada, as letras repetidas viram letras diferentes, o que **esconde o padrão** que uma análise de frequência usaria.

### Teste B: `aaaaaaaaaaaaaaa` (pior caso: 15 letras iguais)

| Sequência | Resultado | Letras diferentes |
|-----------|-----------|:-:|
| PA | `egikmoqsuwyaceg` | 13 |
| PG (q = 3) | `egmegmegmegmegm` | **3** |
| Fibonacci | `eefgilqylgorcqp` | 11 |
| Primos | `fgikoquwagiosuy` | 11 |

### Teste C: casos degenerados (a sequência deixa de proteger)

| Parâmetros | Resultado de `banana` | Problema |
|-----------|-----------|----------|
| PA com r = 0 | `ferere` | Sequência constante: vira um César comum (só 3 letras diferentes) |
| PG com q = 1 | `ferere` | Mesmo caso: sequência constante |

### Discussão: qual é mais forte?

- **PA:** é a que melhor espalha as letras no Teste B (13 letras diferentes), mas é a mais previsível: o deslocamento só depende de `(SHIFT + a1) mod 26` e de `r mod 26`, ou seja, existem no máximo **26 × 26 = 676 chaves efetivas**. Isso é fácil de quebrar por força bruta. Se `r` for múltiplo de 26 (ex.: 0 ou 26), a cifra cai para um César simples.
- **PG:** em mod 26 os termos entram em **ciclo**. Com q = 3 o ciclo tem só 3 valores (`1 3 9`), e o Teste B mostra o problema: a palavra de 15 letras iguais resulta em um padrão que se repete (`egm egm egm...`), deixando só 3 letras diferentes. É a mais fraca *se a razão for mal escolhida*. A razão importa muito: calculando a ordem de `q` em mod 26, q = 7, 11, 15 e 19 têm ciclo de 12 termos (o maior possível), q = 5 e 21 têm 4, q = 3 e 9 têm 3, e q = 25 tem 2. Com q = 7 a sequência é `1 7 23 5 9 11 25 19 3 21 17 15`, bem melhor que a de q = 3.
- **Fibonacci:** não tem parâmetros, então não acrescenta chave, mas seu comportamento em mod 26 só se repete a cada **84 termos**, muito mais que o limite de 15 letras. Por isso nunca repete o deslocamento dentro de uma palavra e gerou boa variedade (11 letras diferentes no Teste B). O ponto fraco: como é sempre a mesma sequência, quem conhece o método consegue decifrar tendo só o SHIFT (26 possibilidades).
- **Primos:** também sem parâmetros e sem repetição dentro das 15 letras. Como todos os primos exceto o 2 são ímpares, os deslocamentos têm um viés de paridade, e no Teste A foi a que menos misturou letras (5 diferentes contra 6 das outras). Mesmo ponto fraco do Fibonacci: método fixo e conhecido.

### Conclusão

| Critério | PA | PG | Fibonacci | Primos |
|----------|:-:|:-:|:-:|:-:|
| Espalha bem as letras (Teste B) | ótimo | **ruim** (q = 3) | bom | bom |
| Evita padrões repetidos em 15 letras | sim (se r ≠ 0) | depende de q | sim | sim |
| Chave extra além do SHIFT | a1 e r | a1 e q | nenhuma | nenhuma |
| Risco de degenerar em César | r múltiplo de 26 | q = 1 ou ciclo curto | não | não |

Em termos práticos, **PA com razão ímpar e não múltipla de 13** (ex.: r = 7) e **PG com q = 7** foram as melhores escolhas por combinarem boa mistura de letras com parâmetros que funcionam como chave extra. Fibonacci e primos são boas em mistura, mas o método é fixo, então a segurança depende só do SHIFT.

**Limitações gerais:** como qualquer cifra de substituição baseada em deslocamentos, o método é **didático e não seguro** para uso real. O espaço de chaves é muito pequeno para os padrões de computador atuais, e o log guarda a palavra original em texto puro (por exigência do enunciado).

---

## Estrutura do código

| Função | Responsabilidade |
|--------|------------------|
| `lerInt`, `lerPalavra` | Leitura e validação das entradas (`fgets` + `strtol`) |
| `modulo` | Módulo seguro para números negativos |
| `ehPrimo` | Teste de primalidade |
| `sequenciaPA/PG/Fibonacci/Primos`, `gerarSequencia` | Geração das sequências |
| `deslocarLetra`, `aplicarCifra` | Camada 1 (César) e Camada 2 (sequência) |
| `compararSequencias`, `letrasDistintas` | Modo de comparação |
| `salvarResultado`, `salvarLog` | Gravação dos arquivos |
