#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100000
#define Q 10

int soma12(void) {
    double s = 0;
    for (int k = 0; k < 12; k++)
        s += rand() / (RAND_MAX + 1.0);
    return (int)(s / 12.0 * RAND_MAX);
}

// Box-Muller: guarda o segundo valor para a proxima chamada.
int randn(void) {
    static int tem_reserva = 0;
    static double reserva;
    double z;
    if (tem_reserva) {
        z = reserva;
        tem_reserva = 0;
    } else {
        double u1;
        do {
            u1 = rand() / (RAND_MAX + 1.0);
        } while (u1 == 0);
        double u2 = rand() / (RAND_MAX + 1.0);
        double r = sqrt(-2.0 * log(u1));
        double ang = 2.0 * acos(-1.0) * u2;
        z = r * cos(ang);
        reserva = r * sin(ang);
        tem_reserva = 1;
    }
    double v = RAND_MAX / 2.0 + z * (RAND_MAX / 6.0);
    if (v < 0) return 0;
    if (v > RAND_MAX) return RAND_MAX;
    return (int)v;
}

void preencherVetor(int *v, int n, int (*fg)(void), int original) {
    for (int k = 0; k < n; k++) {
        int x = fg();
        if (original)
            v[k] = x % Q;
        else
            v[k] = (int)(x / (RAND_MAX + 1.0) * Q);
    }
}

// Dados em [0, Q). Cada barra tem no maximo 60 asteriscos.
void histograma(const int *v, int n, int classes) {
    int cont[Q] = {0}, maior = 0;
    if (classes < 1 || classes > Q || n < 1) return;
    for (int k = 0; k < n; k++) {
        int j = v[k] * classes / Q;
        cont[j]++;
        if (cont[j] > maior) maior = cont[j];
    }
    for (int j = 0; j < classes; j++) {
        printf("[%g,%g) %5d | ", (double)j * Q / classes,
               (double)(j + 1) * Q / classes, cont[j]);
        int barra = (int)(60.0 * cont[j] / maior + 0.5);
        for (int k = 0; k < barra; k++) putchar('*');
        putchar('\n');
    }
}

int main(void) {
    static int v[N];
    srand(42);
    puts("Teste 1: rand");
    preencherVetor(v, N, rand, 0);
    histograma(v, N, Q);
    puts("Teste 2: soma12");
    preencherVetor(v, N, soma12, 0);
    histograma(v, N, Q);

    // N par esgota a reserva antes de repetir a semente.
    srand(42);
    puts("Original: randn com resto");
    preencherVetor(v, N, randn, 1);
    histograma(v, N, Q);
    srand(42);
    puts("Corrigido: randn por faixas");
    preencherVetor(v, N, randn, 0);
    histograma(v, N, Q);
    return 0;
}
