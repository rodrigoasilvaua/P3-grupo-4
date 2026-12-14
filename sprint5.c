#include <stdio.h>
#include <math.h>

#define MAX 20
#define TEMP_MIN -10
#define TEMP_MAX 190

float converter(int x) {
    return 260.0 * x / 1023 - 20;
}

int temperaturaValida(float temp) {
    return temp >= TEMP_MIN && temp <= TEMP_MAX;
}

int lerSequencia(float t[]) {
    int x, n = 0;

    while (n < MAX) {
        printf("Valor do sensor (-1 termina): ");
        while (scanf("%d", &x) != 1) scanf("%*s");

        if (x == -1) break;

        if (temperaturaValida(converter(x))) {
            t[n] = converter(x);
            printf("Temperatura: %.2f\n", t[n++]);
        } else
            printf("Valor fora da gama\n");
    }
    return n;
}

float minimo(float t[], int n) {
    float m = t[0];
    for (int i = 1; i < n; i++)
        if (t[i] < m) m = t[i];
    return m;
}

float maximo(float t[], int n) {
    float m = t[0];
    for (int i = 1; i < n; i++)
        if (t[i] > m) m = t[i];
    return m;
}

float media(float t[], int n) {
    float soma = 0;
    for (int i = 0; i < n; i++) soma += t[i];
    return soma / n;
}

float desvioPadrao(float t[], int n) {
    float soma = 0;
    for (int i = 0; i < n; i++) soma += pow(t[i] - media(t, n), 2);
    return sqrt(soma / n);
}

void mostrarResultados(float t[], int n) {
    if (n == 0) return;

    for (int i = 0; i < n; i++) printf("%.2f\n", t[i]);

    printf("Numero de valores: %d\n", n);
    printf("Maximo: %.2f\n", maximo(t, n));
    printf("Minimo: %.2f\n", minimo(t, n));
    printf("Media: %.2f\n", media(t, n));
    printf("Desvio-padrao: %.2f\n", desvioPadrao(t, n));
}

int main() {
    float t[MAX];
    int n = lerSequencia(t);
    mostrarResultados(t, n);
    return 0;
}
