#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "esmezcla.h"

int *create_word(int n, const int alphabet_size) {
    int *word = malloc(n * sizeof(int));
    if (word == NULL)
        return NULL;
    for (int i = 0; i < n; i++)
        word[i] = rand() % alphabet_size;
    return word;
}

int *mix_words(const int *a, int n, const int *b, int m, int valid) {
    int *new_word = malloc((n + m) * sizeof(int));
    int *a_array = malloc(n * sizeof(int));
    int *b_array = malloc(m * sizeof(int));

    for (int i = 0; i < n; i++)
        a_array[i] = a[i];

    for (int i = 0; i < m; i++)
        b_array[i] = b[i];

    if (!valid) {
        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = a_array[i];
            a_array[i] = a_array[j];
            a_array[j] = temp;
        }

        for (int i = m - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = b_array[i];
            b_array[i] = b_array[j];
            b_array[j] = temp;
        }
    }

    int a_index = 0;
    int b_index = 0;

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

int test_correctitud() {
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
    int ncasos = sizeof(casos) / sizeof(casos[0]);

    for (int c = 0; c < ncasos; c++) {
        int s = strlen(casos[c]);
        int *C = malloc(s * sizeof(int));


        for (int i = 0; i < s; i++)
            C[i] = casos[c][i];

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

    // Casos adicionales: cadenas vacias, longitudes distintas y repetidos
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

double microseconds() {
    struct timespec ts;
    if (timespec_get(&ts, TIME_UTC) != TIME_UTC)
        return 0.0;
    return ts.tv_sec * 1000000.0 + ts.tv_nsec / 1000.0;
}

double medir(int (*f)(const int *, int, const int *, int, const int *, int),
             const int *A, int n, const int *B, int m, const int *C, int s,
             int *ok, int *k_used) {
    double t0 = microseconds();
    int res = f(A, n, B, m, C, s);
    double t1 = microseconds();
    double elapsed = t1 - t0;

    if (elapsed < 500.0) {
        int K = 1000;
        *k_used = K;
        t0 = microseconds();
        for (int r = 0; r < K; r++)
            res = f(A, n, B, m, C, s);
        t1 = microseconds();
        *ok = res;
        return (t1 - t0) / K;
    }

    *k_used = 1;
    *ok = res;
    return elapsed;
}

void imprimir_tabla_DP(int alfabeto, int tamanos[], int nt) {
    printf("\nisMixtureDP\n");
    printf("%-7s %12s %7s %12s %12s %12s\n",
           "n", "t(n) (us)", "K", "t/n^1.6", "t/n^2.0", "t/n^2.2");

    for (int i = 0; i < nt; i++) {
        int n = tamanos[i];
        int tam_alf = alfabeto;
        if (alfabeto == 0)
            tam_alf = n;

        int *A = create_word(n, tam_alf);
        int *B = create_word(n, tam_alf);
        int *C = mix_words(A, n, B, n, 1);

        int ok = 0, k = 1;
        double t = medir(isMixtureDP, A, n, B, n, C, 2 * n, &ok, &k);

        double sub = t / pow(n, 1.6);
        double aj = t / pow(n, 2.0);
        double sob = t / pow(n, 2.2);

        char marca = ' ';
        if (k > 1)
            marca = '*';

        printf("%-7d %12.2f %6d%c %12.6f %12.6f %12.6f\n",
               n, t, k, marca, sub, aj, sob);

        free(A);
        free(B);
        free(C);
    }
}

void imprimir_tabla_CX(int alfabeto, int tamanos[], int nt) {
    printf("\nisMixtureCX\n");
    printf("%-7s %12s %7s %12s %12s %12s\n",
           "n", "t(n) (us)", "K", "t/n^2.0", "t/n^2.2", "t/n^2.4");

    for (int i = 0; i < nt; i++) {
        int n = tamanos[i];
        int tam_alf = alfabeto;
        if (alfabeto == 0)
            tam_alf = n;

        int *A = create_word(n, tam_alf);
        int *B = create_word(n, tam_alf);
        int *C = mix_words(A, n, B, n, 1);

        int ok = 0, k = 1;
        double t = medir(isMixtureCX, A, n, B, n, C, 2 * n, &ok, &k);

        double sub = t / pow(n, 2.0);
        double aj = t / pow(n, 2.2);
        double sob = t / pow(n, 2.4);

        char marca = ' ';
        if (k > 1)
            marca = '*';

        printf("%-7d %12.2f %6d%c %12.6f %12.6f %12.6f\n",
               n, t, k, marca, sub, aj, sob);

        free(A);
        free(B);
        free(C);
    }
}

void escenario(const char *nombre, int alfabeto, int tamanos[], int nt) {
    printf("\nESCENARIO: %s\n", nombre);

    imprimir_tabla_DP(alfabeto, tamanos, nt);
    imprimir_tabla_CX(alfabeto, tamanos, nt);
}

void escenario(const char *nombre, int alphabet, int tamanos[], int nt) {
    printf("\n============================================================\n");
    printf("ESCENARIO: %s\n", nombre);
    printf("============================================================\n");

    imprimir_tabla("isMixtureDP", isMixtureDP, alphabet, tamanos, nt);
    imprimir_tabla("isMixtureCX", isMixtureCX, alphabet, tamanos, nt);
}

int main() {
    srand(12345);

    int fallos = test_correctitud();
    if (fallos == 0)
        printf("\nTodos los tests pasan.\n");
    else
        printf("\n%d test(s) fallan.\n", fallos);

    int tamanos[] = {320, 640, 1280, 2560, 5120, 10240, 20480, 40960};
    int nt = sizeof(tamanos) / sizeof(tamanos[0]);

    escenario("2 elementos", 2, tamanos, nt);
    escenario("256 elementos (ASCII)", 256, tamanos, nt);
    escenario("vocabulario = n", 0, tamanos, nt);

    return fallos;
}
