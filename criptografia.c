/*
 * ============================================================
 *  CRIPTOGRAFIA SIMPLES EM DUAS CAMADAS (linguagem C)
 * ------------------------------------------------------------
 *  Integrantes:
 *    - Beatriz Fonseca Dias - RA: 47272139
 *    - Letícia Santos da Silva - RA: 47551976
 *    - Vitoria Aparecida de Assis Silva - RA: 46625909
 *  GitHub: https://github.com/beatrizzdias/Criptografia-em-C
 * ------------------------------------------------------------
 *  Como funciona:
 *    Camada 1 - Cifra de Cesar: desloca cada letra em SHIFT
 *               posicoes (fixo), com volta circular (mod 26).
 *    Camada 2 - Sequencia numerica: desloca de novo a letra da
 *               posicao i em seq[i] (PA, PG, Fibonacci ou primos).
 *    Deslocamento total da letra i = SHIFT + seq[i].
 *  Modos: 1 criptografar | 2 descriptografar | 3 comparar sequencias
 *  Veja o README.md para exemplos e a analise de seguranca.
 * ============================================================
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>

#define MAX_LETRAS 15
#define ALFABETO   26

/* ---------- Utilitarios ---------- */

/* Verifica primalidade testando apenas ate a raiz quadrada de n. */
static int ehPrimo(int n) {
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (int i = 3; (long long)i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

/* Modulo que sempre devolve valor entre 0 e m-1 (mesmo para negativos). */
static int modulo(long long valor, int m) {
    long long r = valor % m;
    return (int)(r < 0 ? r + m : r);
}

/* Le uma linha e converte para inteiro, repetindo ate a entrada ser valida. */
static int lerInt(const char *mensagem) {
    char linha[64];
    char *fim;
    for (;;) {
        printf("%s", mensagem);
        if (fgets(linha, sizeof linha, stdin) == NULL) {
            fprintf(stderr, "\nEntrada encerrada.\n");
            exit(1);
        }
        errno = 0;
        long v = strtol(linha, &fim, 10);
        if (fim != linha && (*fim == '\n' || *fim == '\0') &&
            errno == 0 && v >= -1000000 && v <= 1000000) {
            return (int)v;
        }
        printf("Valor invalido, tente novamente.\n");
    }
}

/* Le a palavra, valida (so letras a-z) e converte para minusculas. */
static int lerPalavra(char *palavra) {
    char linha[64];
    for (;;) {
        printf("Digite a palavra (ate %d letras, sem acento): ", MAX_LETRAS);
        if (fgets(linha, sizeof linha, stdin) == NULL) {
            fprintf(stderr, "\nEntrada encerrada.\n");
            exit(1);
        }
        linha[strcspn(linha, "\r\n")] = '\0';
        int tam = (int)strlen(linha);

        int ok = (tam >= 1 && tam <= MAX_LETRAS);
        for (int i = 0; ok && i < tam; i++) {
            linha[i] = (char)tolower((unsigned char)linha[i]);
            if (linha[i] < 'a' || linha[i] > 'z') ok = 0;
        }
        if (ok) {
            strcpy(palavra, linha);
            return tam;
        }
        printf("Erro: use de 1 a %d letras, sem acento, espacos ou numeros!\n",
               MAX_LETRAS);
    }
}

/* ---------- Sequencias ---------- */

static void sequenciaPA(long long *seq, int tam, int a1, int r) {
    for (int i = 0; i < tam; i++) seq[i] = (long long)a1 + (long long)i * r;
}

/* Na PG os termos crescem muito rapido, entao sao guardados ja em mod 26. */
static void sequenciaPG(long long *seq, int tam, int a1, int q) {
    seq[0] = modulo(a1, ALFABETO);
    for (int i = 1; i < tam; i++) {
        seq[i] = modulo(seq[i - 1] * modulo(q, ALFABETO), ALFABETO);
    }
}

static void sequenciaFibonacci(long long *seq, int tam) {
    for (int i = 0; i < tam; i++) {
        seq[i] = (i < 2) ? 1 : seq[i - 1] + seq[i - 2];
    }
}

static void sequenciaPrimos(long long *seq, int tam) {
    int cont = 0, num = 2;
    while (cont < tam) {
        if (ehPrimo(num)) seq[cont++] = num;
        num++;
    }
}

/* Gera a sequencia escolhida. 'p1' e 'p2' so valem para PA (a1, r) e PG (a1, q). */
static void gerarSequencia(int tipo, long long *seq, int tam, int p1, int p2) {
    switch (tipo) {
        case 1: sequenciaPA(seq, tam, p1, p2);  break;
        case 2: sequenciaPG(seq, tam, p1, p2);  break;
        case 3: sequenciaFibonacci(seq, tam);   break;
        case 4: sequenciaPrimos(seq, tam);      break;
    }
}

/* ---------- Cifra ---------- */

/* Desloca uma letra (a-z) em 'desloc' posicoes, com volta circular.
 * sentido = +1 criptografa, -1 descriptografa. */
static char deslocarLetra(char letra, long long desloc, int sentido) {
    int pos = (letra - 'a') + sentido * modulo(desloc, ALFABETO);
    return (char)(modulo(pos, ALFABETO) + 'a');
}

/* Aplica as duas camadas em cada letra.
 * Criptografar:    Camada 1 (Cesar, SHIFT)  ->  Camada 2 (seq[i]).
 * Descriptografar: desfaz a Camada 2  ->  desfaz a Camada 1. */
static void aplicarCifra(const char *entrada, char *saida, int tam,
                         int shift, const long long *seq, int sentido) {
    for (int i = 0; i < tam; i++) {
        char c = entrada[i];
        if (sentido == 1) {
            c = deslocarLetra(c, shift, 1);   /* Camada 1: Cesar */
            c = deslocarLetra(c, seq[i], 1);  /* Camada 2: sequencia */
        } else {
            c = deslocarLetra(c, seq[i], -1); /* desfaz Camada 2 */
            c = deslocarLetra(c, shift, -1);  /* desfaz Camada 1 */
        }
        saida[i] = c;
    }
    saida[tam] = '\0';
}

/* Conta quantas letras diferentes aparecem no texto. */
static int letrasDistintas(const char *texto) {
    int visto[ALFABETO] = {0}, total = 0;
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!visto[texto[i] - 'a']) {
            visto[texto[i] - 'a'] = 1;
            total++;
        }
    }
    return total;
}

/* ---------- Arquivos ---------- */

static int salvarResultado(const char *cifrada, int shift, int tipo, int tam) {
    FILE *arq = fopen("resultado_criptografia.txt", "w");
    if (arq == NULL) return 0;
    fprintf(arq, "Palavra codificada: %s | SHIFT: %d | Tipo: %d | Letras: %d\n",
            cifrada, shift, tipo, tam);
    fclose(arq);
    return 1;
}

static void salvarLog(const char *palavra, const char *cifrada, int shift,
                      int tipo, int tam, const long long *seq) {
    FILE *log = fopen("log_execucao.txt", "a");
    if (log == NULL) {
        printf("Aviso: nao foi possivel gravar o log.\n");
        return;
    }
    fprintf(log, "Palavra original: %s\n", palavra);
    fprintf(log, "SHIFT: %d | Tipo: %d\n", shift, tipo);
    fprintf(log, "Sequencia: ");
    for (int i = 0; i < tam; i++) fprintf(log, "%lld ", seq[i]);
    fprintf(log, "\n");
    for (int i = 0; i < tam; i++) {
        fprintf(log, "Letra %d: %c + (%d + %lld) = %c\n",
                i + 1, palavra[i], shift, seq[i], cifrada[i]);
    }
    fprintf(log, "Resultado: %s\n-------------------------\n", cifrada);
    fclose(log);
}

/* ---------- Comparacao entre sequencias ---------- */

/* Criptografa a mesma palavra com as 4 sequencias e mostra lado a lado,
 * junto com a quantidade de letras diferentes (quanto mais, melhor
 * a mistura de letras, ou seja, mais dificil a analise de frequencia). */
static void compararSequencias(const char *palavra, int tam, int shift) {
    static const char *nomes[] = {"", "PA", "PG", "Fibonacci", "Primos"};
    char resultado[MAX_LETRAS + 1];
    long long seq[MAX_LETRAS];

    int a1 = lerInt("PA e PG - primeiro termo (a1): ");
    int r  = lerInt("PA - razao (r): ");
    int q  = lerInt("PG - razao (q): ");

    printf("\nPalavra original: %s | SHIFT: %d\n", palavra, shift);
    printf("%-10s | %-12s | %-5s | Sequencia\n", "Tipo", "Cifrada", "Dist.");
    for (int tipo = 1; tipo <= 4; tipo++) {
        gerarSequencia(tipo, seq, tam, a1, tipo == 1 ? r : q);
        aplicarCifra(palavra, resultado, tam, shift, seq, 1);
        printf("%-10s | %-12s | %-5d | ", nomes[tipo], resultado,
               letrasDistintas(resultado));
        for (int i = 0; i < tam; i++) printf("%lld ", seq[i]);
        printf("\n");
    }
    printf("Dist. = letras diferentes no resultado (palavra original: %d).\n",
           letrasDistintas(palavra));
}

/* ---------- Programa principal ---------- */

int main(void) {
    char palavra[MAX_LETRAS + 1];
    char resultado[MAX_LETRAS + 1];
    long long seq[MAX_LETRAS];

    printf("=== CRIPTOGRAFIA SIMPLES ===\n");
    printf("1 - Criptografar\n2 - Descriptografar\n3 - Comparar sequencias\n");
    int modo;
    do {
        modo = lerInt("Modo: ");
    } while (modo < 1 || modo > 3);

    int tam = lerPalavra(palavra);
    int shift = lerInt("Digite o valor do SHIFT: ");

    if (modo == 3) {
        compararSequencias(palavra, tam, shift);
        return 0;
    }

    printf("\nEscolha a sequencia:\n");
    printf("1 - PA (Progressao Aritmetica)\n");
    printf("2 - PG (Progressao Geometrica)\n");
    printf("3 - Fibonacci\n");
    printf("4 - Numeros Primos\n");
    int tipo;
    do {
        tipo = lerInt("Opcao: ");
        if (tipo < 1 || tipo > 4) printf("Opcao invalida!\n");
    } while (tipo < 1 || tipo > 4);

    int p1 = 0, p2 = 0;
    if (tipo == 1 || tipo == 2) {
        p1 = lerInt("Digite o primeiro termo (a1): ");
        p2 = lerInt(tipo == 1 ? "Digite a razao (r): " : "Digite a razao (q): ");
    }
    gerarSequencia(tipo, seq, tam, p1, p2);

    aplicarCifra(palavra, resultado, tam, shift, seq, modo == 1 ? 1 : -1);

    printf("\nSequencia usada: ");
    for (int i = 0; i < tam; i++) printf("%lld ", seq[i]);
    printf("\nPalavra %s: %s\n",
           modo == 1 ? "criptografada" : "descriptografada", resultado);

    /* Arquivos so sao gravados ao criptografar, como no programa original. */
    if (modo == 1) {
        if (!salvarResultado(resultado, shift, tipo, tam)) {
            printf("Erro ao criar o arquivo!\n");
            return 1;
        }
        salvarLog(palavra, resultado, shift, tipo, tam, seq);
        printf("Resultado salvo em resultado_criptografia.txt e log_execucao.txt\n");
    }
    return 0;
}
