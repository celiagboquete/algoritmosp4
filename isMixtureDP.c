#include <stdlib.h>
#include "esmezcla.h"

int isMixtureDP(const int *A, int n, const int *B, int m, const int *C, int s)
{
    if (n + m != s)
        return 0;

    unsigned char *t = malloc((size_t)(n + 1) * (m + 1) * sizeof(unsigned char));
    if (t == NULL)
        return 0;

    for (int p = 0; p < (n + 1) * (m + 1); p++)
        t[p] = 0;

    t[(1 - 1) * (m + 1) + (1 - 1)] = 1;

    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= m + 1; j++) {

            t[(i - 1) * (m + 1) + (j - 1)] =
                t[(((i > 1) ? i - 1 : 1) - 1) * (m + 1) + (j - 1)]
              | t[(i - 1) * (m + 1) + (((j > 1) ? j - 1 : 1) - 1)];

            if (t[(i - 1) * (m + 1) + (j - 1)] && (i < n + 1 || j < m + 1)) {

                int k = i + j - 1;

                t[(i - 1) * (m + 1) + (j - 1)] = 0;

                if (i < n + 1)
                    t[(i - 1) * (m + 1) + (j - 1)] =
                        t[(i - 1) * (m + 1) + (j - 1)] || A[i - 1] == C[k - 1];

                if (j < m + 1)
                    t[(i - 1) * (m + 1) + (j - 1)] =
                        t[(i - 1) * (m + 1) + (j - 1)] || B[j - 1] == C[k - 1];
            }
        }
    }

    unsigned char res = t[((n + 1) - 1) * (m + 1) + ((m + 1) - 1)];
    free(t);
    return res;
}
