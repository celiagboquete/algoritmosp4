#include <stdlib.h>
#include <stdbool.h>
#include "esmezcla.h"

int max(int a, int b) {
    if (a > b)
        return a;
    return b;
}

int isMixtureDP(const int *A, int n, const int *B, int m, const int *C, int s) {
    if (n + m != s)
        return false;

    bool **t = malloc((n + 2) * sizeof(bool *));
    for (int i = 0; i <= n + 1; i++) {
        t[i] = malloc((m + 2) * sizeof(bool));
        for (int j = 0; j <= m + 1; j++)
            t[i][j] = false;
    }

    t[1][1] = true;

    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= m + 1; j++) {
            t[i][j] = t[max(1, i - 1)][j] || t[i][max(1, j - 1)];

            if (t[i][j] && (i < n + 1 || j < m + 1)) {
                int k = i + j - 1;
                t[i][j] = false;

                if (i < n + 1)
                    t[i][j] = t[i][j] || (A[i - 1] == C[k - 1]);

                if (j < m + 1)
                    t[i][j] = t[i][j] || (B[j - 1] == C[k - 1]);
            }
        }
    }

    int res = t[n + 1][m + 1];

    for (int i = 0; i <= n + 1; i++)
        free(t[i]);
    free(t);

    return res;
}
