#include <stdlib.h>
#include <stdbool.h>
#include "esmezcla.h"

int isMixtureCX(const int *A, int n, const int *B, int m, const int *C, int s) {
    if (n + m != s)
        return false;

    bool **Known = malloc((n + 2) * sizeof(bool *));
    for (int i = 0; i <= n + 1; i++) {
        Known[i] = malloc((m + 2) * sizeof(bool));
        for (int j = 0; j <= m + 1; j++)
            Known[i][j] = false;
    }
    Known[1][1] = true;

    int *Trial_i = malloc((n + 1) * (m + 1) * sizeof(int));
    int *Trial_j = malloc((n + 1) * (m + 1) * sizeof(int));
    int trial_size = 0;

    Trial_i[trial_size] = 1;
    Trial_j[trial_size] = 1;
    trial_size++;

    while (trial_size > 0) {
        int i = Trial_i[trial_size - 1];
        int j = Trial_j[trial_size - 1];
        trial_size--;

        int k = i + j - 1;

        if (k > s) {
            for (int r = 0; r <= n + 1; r++)
                free(Known[r]);
            free(Known);
            free(Trial_i);
            free(Trial_j);
            return true;
        }

        if (i < n + 1 && A[i - 1] == C[k - 1] && !Known[i + 1][j]) {
            Trial_i[trial_size] = i + 1;
            Trial_j[trial_size] = j;
            trial_size++;
            Known[i + 1][j] = true;
        }

        if (j < m + 1 && B[j - 1] == C[k - 1] && !Known[i][j + 1]) {
            Trial_i[trial_size] = i;
            Trial_j[trial_size] = j + 1;
            trial_size++;
            Known[i][j + 1] = true;
        }
    }

    for (int r = 0; r <= n + 1; r++)
        free(Known[r]);
    free(Known);
    free(Trial_i);
    free(Trial_j);
    return false;
}
