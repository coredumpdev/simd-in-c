#include <immintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BEGIN() \
    struct timespec t_start, t_end; \
    clock_gettime(CLOCK_MONOTONIC, &t_start);

#define END() \
    clock_gettime(CLOCK_MONOTONIC, &t_end); \
    double elapsed = (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_nsec - t_start.tv_nsec); \
    printf("ELAPSED TIME: %f nano seconds\n", elapsed);

int main()
{
    BEGIN()
    __m256i a = _mm256_set_epi32(8, 7, 6, 5, 4, 3, 2, 1);
    __m256i b = _mm256_set_epi32(1, 2, 3, 4, 5, 6, 7, 8);
    __m256i c = _mm256_add_epi32(a, b);

    int result[8];
    _mm256_store_si256((__m256i *) result, c);
    END()

    int i = 0;
    for (i = 0; i < 8; i++)
        printf("%d ", result[i]);
    printf("\n");

    return 0;
}
