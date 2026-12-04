#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "esmezcla.h"

static int *create_word(int n, int alphabet_size)
{
    int *word = malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++)
        word[i] = rand() % alphabet_size;
    return word;
}

static int *mix_words(const int *a, int n, const int *b, int m, int valid)
{
    int *new_word = malloc((size_t)(n + m) * sizeof(int));
    int *a_array  = malloc((size_t)n * sizeof(int));
    int *b_array  = malloc((size_t)m * sizeof(int));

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
        "HeloWorld", "HelloWooorld"
    };
    int esperado[] = {1, 1, 1, 1, 1, 0, 0, 0, 0, 0};

    int fallos = 0;
    int ncasos = (int)(sizeof(casos) / sizeof(casos[0]));

    for (int c = 0; c < ncasos; c++) {
        int s = (int)strlen(casos[c]);
        int *C = malloc((size_t)s * sizeof(int));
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
    return fallos;
}

/* ============================================================
 * Medición de tiempos
 * ============================================================ */

static double now_seconds(void)
{
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static double medir(int (*f)(const int*, int, const int*, int, const int*, int),
                    const int *A, int n, const int *B, int m, const int *C, int s,
                    int *ok)
{
    const double UMBRAL = 1e-3;   /* 1 ms */
    double t0 = now_seconds();
    double t1 = t0;
    long reps = 0;
    do {
        *ok = f(A, n, B, m, C, s);
        reps++;
        t1 = now_seconds();
    } while (t1 - t0 < UMBRAL);
    return (t1 - t0) / (double)reps;
}

/* ============================================================
 * Escenarios de complejidad
 * ============================================================ */

static void escenario(const char *nombre, int alphabet,
                      const int *tamanos, int nt)
{
    printf("\n=== %s ===\n", nombre);
    printf("%8s %16s %16s %16s %16s\n",
           "n", "t_DP (s)", "t_CX (s)", "c_DP", "c_CX");

    for (int idx = 0; idx < nt; idx++) {
        int n = tamanos[idx];
        int alpha = (alphabet == 0) ? n : alphabet;

        int *A = create_word(n, alpha);
        int *B = create_word(n, alpha);
        int *C = mix_words(A, n, B, n, 1);

        int ok1, ok2;
        double tDP = medir(isMixtureDP, A, n, B, n, C, 2 * n, &ok1);
        double tCX = medir(isMixtureCX, A, n, B, n, C, 2 * n, &ok2);

        double nn = (double)n * (double)n;
        printf("%8d %16.6e %16.6e %16.6e %16.6e\n",
               n, tDP, tCX, tDP / nn, tCX / nn);

        free(A); free(B); free(C);
    }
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

    int tamanos[] = {20, 40, 80, 160, 320, 640, 1280, 2560};
    int nt = (int)(sizeof(tamanos) / sizeof(tamanos[0]));

    escenario("2 elementos",           2,   tamanos, nt);
    escenario("256 elementos (ASCII)", 256, tamanos, nt);
    escenario("vocabulario = n",       0,   tamanos, nt);

    return fallos;
}