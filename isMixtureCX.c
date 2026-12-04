#include <stdlib.h>
#include "esmezcla.h"

int isMixtureCX(const int *A, int n, const int *B, int m, const int *C, int s)
{
    if (n + m != s)
        return 0;

    unsigned char *Known = malloc((size_t)(n + 1) * (m + 1) * sizeof(unsigned char));
    for (int p = 0; p < (n + 1) * (m + 1); p++)
        Known[p] = 0;
    Known[(1 - 1) * (m + 1) + (1 - 1)] = 1;

    int *Ti = malloc((size_t)(n + 1) * (m + 1) * sizeof(int));
    int *Tj = malloc((size_t)(n + 1) * (m + 1) * sizeof(int));
    int trial_size = 0;
    Ti[trial_size] = 1;
    Tj[trial_size] = 1;
    trial_size++;

    while (trial_size > 0) {

        int i = Ti[trial_size - 1];
        int j = Tj[trial_size - 1];

        trial_size--;

        int k = i + j - 1;

        /* if k > s: return True;
         * (ver nota: se traduce como "llegar al estado final") */
        if (i == n + 1 && j == m + 1)
            return 1;

        if (i < n + 1 && A[i - 1] == C[k - 1]
                && !Known[(i + 1 - 1) * (m + 1) + (j - 1)]) {

            Ti[trial_size] = i + 1;
            Tj[trial_size] = j;
            trial_size++;

            Known[(i + 1 - 1) * (m + 1) + (j - 1)] = 1;
        }

        if (j < m + 1 && B[j - 1] == C[k - 1]
                && !Known[(i - 1) * (m + 1) + (j + 1 - 1)]) {

            Ti[trial_size] = i;
            Tj[trial_size] = j + 1;
            trial_size++;

            Known[(i - 1) * (m + 1) + (j + 1 - 1)] = 1;
        }
    }


    free(Known);
    free(Ti);
    free(Tj);
    return 0;
}