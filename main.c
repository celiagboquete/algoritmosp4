#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "esmezcla.h"

static int *create_word(int n, int alphabet_size)
{
    int *word = malloc((size_t)n * sizeof(int));
    if (word == NULL)
        return NULL;
    for (int i = 0; i < n; i++)
        word[i] = rand() % alphabet_size;
    return word;
}

static int *mix_words(const int *a, int n, const int *b, int m, int valid)
{
    int *new_word = malloc((size_t)(n + m) * sizeof(int));
    int *a_array  = malloc((size_t)n * sizeof(int));
    int *b_array  = malloc((size_t)m * sizeof(int));
    if (new_word == NULL || a_array == NULL || b_array == NULL) {
        free(new_word);
        free(a_array);
        free(b_array);
        return NULL;
    }

    for (int i = 0; i < n; i++) a_array[i] = a[i];
    for (int i = 0; i < m; i++) b_array[i] = b[i];

    if (!valid) {
        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = a_array[i]; a_array[i] = a_array[j]; a_array[j] = temp;
        }
        for (int i = m - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = b_array[i]; b_array[i] = b_array[j]; b_array[j] = temp;
        }
    }

    int a_index = 0, b_index = 0;
    for (int i = 0; i < n + m; i++) {
        int p = rand() % 2;
        if ((p && a_index < n) || b_index >= m)
            new_word[i] = a_array[a_index++];
        else
            new_word[i] = b_array[b_index++];
    }

    free(a_array);
    free(b_array);
    return new_word;
}

static int test_correctitud(void)
{
    int A[] = {'H', 'e', 'l', 'l', 'o'};
    int B[] = {'W', 'o', 'r', 'l', 'd'};
    int n = 5, m = 5;

    const char *casos[] = {
        "HelloWorld", "WorldHello", "HWorellldo", "WorHellold",
        "HWeolrllod", "dlroWolleH", "oHelloWrld", "HelloWorlds",
        "HeloWorld", "HelloWooorld", "helloWorld"
    };
    int esperado[] = {1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0};

    int fallos = 0;
    int ncasos = (int)(sizeof(casos) / sizeof(casos[0]));

    for (int c = 0; c < ncasos; c++) {
        int s = (int)strlen(casos[c]);
        int *C = malloc((size_t)s * sizeof(int));
        if (C == NULL)
            return fallos + 1;
        for (int i = 0; i < s; i++)
            C[i] = (unsigned char)casos[c][i];

        int rDP = isMixtureDP(A, n, B, m, C, s);
        int rCX = isMixtureCX(A, n, B, m, C, s);

        if (rDP == esperado[c] && rCX == esperado[c]) {
            printf("OK    %-15s esperado=%d  DP=%d  CX=%d\n",
                   casos[c], esperado[c], rDP, rCX);
        } else {
            printf("FALLO %-15s esperado=%d  DP=%d  CX=%d\n",
                   casos[c], esperado[c], rDP, rCX);
            fallos++;
        }
        free(C);
    }

    /* Casos adicionales: cadenas vacias, longitudes distintas y repetidos */
    int vacia[1] = {0};
    int rDP = isMixtureDP(vacia, 0, vacia, 0, vacia, 0);
    int rCX = isMixtureCX(vacia, 0, vacia, 0, vacia, 0);
    if (rDP == 1 && rCX == 1)
        printf("OK    %-15s esperado=1  DP=%d  CX=%d\n", "(vacias)", rDP, rCX);
    else {
        printf("FALLO %-15s esperado=1  DP=%d  CX=%d\n", "(vacias)", rDP, rCX);
        fallos++;
    }

    int A2[] = {'a', 'b'};
    int B2[] = {'c', 'd', 'e'};
    int C2[] = {'a', 'c', 'b', 'd', 'e'};
    rDP = isMixtureDP(A2, 2, B2, 3, C2, 5);
    rCX = isMixtureCX(A2, 2, B2, 3, C2, 5);
    if (rDP == 1 && rCX == 1)
        printf("OK    %-15s esperado=1  DP=%d  CX=%d\n", "acbde (n!=m)", rDP, rCX);
    else {
        printf("FALLO %-15s esperado=1  DP=%d  CX=%d\n", "acbde (n!=m)", rDP, rCX);
        fallos++;
    }

    int A3[] = {'0', '1', '0'};
    int B3[] = {'0', '0', '1'};
    int C3[] = {'0', '0', '1', '0', '0', '1'};
    rDP = isMixtureDP(A3, 3, B3, 3, C3, 6);
    rCX = isMixtureCX(A3, 3, B3, 3, C3, 6);
    if (rDP == 1 && rCX == 1)
        printf("OK    %-15s esperado=1  DP=%d  CX=%d\n", "001001 (rep)", rDP, rCX);
    else {
        printf("FALLO %-15s esperado=1  DP=%d  CX=%d\n", "001001 (rep)", rDP, rCX);
        fallos++;
    }

    return fallos;
}

/* ============================================================
 * Medición de tiempos (en microsegundos)
 * ============================================================ */

static double microseconds(void)
{
    struct timespec ts;
    if (timespec_get(&ts, TIME_UTC) != TIME_UTC)
        return 0.0;
    return (double)ts.tv_sec * 1000000.0 + (double)ts.tv_nsec / 1000.0;
}

static double medir(int (*f)(const int*, int, const int*, int, const int*, int),
                    const int *A, int n, const int *B, int m, const int *C, int s,
                    int *ok, int *k_used)
{
    const double UMBRAL = 500.0;   /* 500 us */
    volatile int res = 0;

    double t0 = microseconds();
    res = f(A, n, B, m, C, s);
    double t1 = microseconds();
    double elapsed = t1 - t0;

    if (elapsed < UMBRAL) {
        int K = 1000;
        *k_used = K;
        t0 = microseconds();
        for (int r = 0; r < K; r++)
            res = f(A, n, B, m, C, s);
        t1 = microseconds();
        *ok = res;
        return (t1 - t0) / (double)K;
    }

    *k_used = 1;
    *ok = res;
    return elapsed;
}

/* ============================================================
 * Escenarios de complejidad
 * ============================================================ */

static void imprimir_tabla(const char *titulo,
                           int (*f)(const int*, int, const int*, int, const int*, int),
                           int alphabet, const int *tamanos, int nt)
{
    printf("\n--- %s ---\n", titulo);
    printf("%-7s | %12s | %-6s | %12s | %12s | %12s\n",
           "n", "t(n) (us)", "K", "t/n^1.8", "t/n^2.0", "t/n^2.2");
    printf("--------+--------------+--------+--------------+--------------+--------------\n");

    for (int idx = 0; idx < nt; idx++) {
        int n = tamanos[idx];
        int alpha = (alphabet == 0) ? n : alphabet;

        int *A = create_word(n, alpha);
        int *B = create_word(n, alpha);
        int *C = mix_words(A, n, B, n, 1);
        if (A == NULL || B == NULL || C == NULL) {
            free(A); free(B); free(C);
            continue;
        }

        int ok = 0, k_used = 1;
        double t = medir(f, A, n, B, n, C, 2 * n, &ok, &k_used);

        double sub   = t / pow((double)n, 1.8);
        double tight = t / pow((double)n, 2.0);
        double over  = t / pow((double)n, 2.2);
        char flag = (k_used > 1) ? '*' : ' ';

        printf("%-7d | %12.2f | %5d%c | %12.6f | %12.6f | %12.6f\n",
               n, t, k_used, flag, sub, tight, over);

        if (!ok)
            printf("AVISO: resultado inesperado (0) para n=%d\n", n);

        free(A); free(B); free(C);
    }
}

static void escenario(const char *nombre, int alphabet,
                      const int *tamanos, int nt)
{
    printf("\n============================================================\n");
    printf("ESCENARIO: %s\n", nombre);
    printf("============================================================\n");

    imprimir_tabla("isMixtureDP", isMixtureDP, alphabet, tamanos, nt);
    imprimir_tabla("isMixtureCX", isMixtureCX, alphabet, tamanos, nt);
}

/* ============================================================
 * main
 * ============================================================ */

int main(void)
{
    srand(12345);

    int fallos = test_correctitud();
    if (fallos == 0)
        printf("\nTodos los tests pasan.\n");
    else
        printf("\n%d test(s) fallan.\n", fallos);

    int tamanos[] = {320, 640, 1280, 2560, 5120, 10240, 20480, 40960};
    int nt = (int)(sizeof(tamanos) / sizeof(tamanos[0]));

    escenario("2 elementos",           2,   tamanos, nt);
    escenario("256 elementos (ASCII)", 256, tamanos, nt);
    escenario("vocabulario = n",       0,   tamanos, nt);

    return fallos;
}
