#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>

extern void dist_asm(int n, float* x1, float* x2, float* y1, float* y2, float* z);

void dist_c(int n, float* x1, float* x2, float* y1, float* y2, float* z) {
    for (int i = 0; i < n; i++) {
        float x_values = x2[i] - x1[i];
        float y_values = y2[i] - y1[i];
        float r = sqrtf(x_values * x_values + y_values * y_values);
        z[i] = r;
    }
}
   
int main() {
    int n = 1 << 29;
    float* x1 = (float*)malloc(n * sizeof(float));
    float* x2 = (float*)malloc(n * sizeof(float));
    float* y1 = (float*)malloc(n * sizeof(float));
    float* y2 = (float*)malloc(n * sizeof(float));
    float* z_c = (float*)malloc(n * sizeof(float));
    float* z_asm = (float*)malloc(n * sizeof(float));

    for (int i = 0; i < n; i++) {
        x1[i] = (float)rand() / RAND_MAX;
        x2[i] = (float)rand() / RAND_MAX;
        y1[i] = (float)rand() / RAND_MAX;
        y2[i] = (float)rand() / RAND_MAX;
    }

    
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);

    double total_c = 0;
    for (int run = 0; run < 30; run++) {
        QueryPerformanceCounter(&start);
        dist_c(n, x1, x2, y1, y2, z_c);
        QueryPerformanceCounter(&end);
        double ms = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
        total_c += ms;
    }
    printf("C avg time: %f ms\n", total_c / 30);

    double total_asm = 0;
    for (int run = 0; run < 30; run++) {
        QueryPerformanceCounter(&start);
        dist_asm(n, x1, x2, y1, y2, z_asm);
        QueryPerformanceCounter(&end);
        double ms = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
        total_asm += ms;
    }
    printf("asm avg time: %f ms\n\n", total_asm / 30);


    printf("  i |      C   |   x86-64\n");
    for (int i = 0; i < 10; i++) {
        printf("%3d | %f | %f\n", i, z_c[i], z_asm[i]);
    }

    int errors = 0;
    for (int i = 0; i < n; i++) {
        if (z_c[i] != z_asm[i]) {
            errors += 1;
        }
    }

    if (errors == 0) {
        printf("\nx86-64 output is correct\n");
    }
    else {
        printf("\nerrors found = %d\n", errors);
    }

    free(x1);
    free(x2);
    free(y1);
    free(y2);
    free(z_c);
    free(z_asm);
    return 0;
}