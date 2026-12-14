#include <stdio.h>
#include <math.h>

#define MAX 20   

int main() {
    int x, i, n = 0;
    float temp, t[MAX], soma = 0, soma2 = 0, max, min, media;

    while (n < MAX) {
        printf("Valor do sensor (-1 termina): ");

        while (scanf("%d", &x) != 1) {
            scanf("%*s");
            printf("Introduz um inteiro: ");
        }

        if (x == -1)
            break;

        temp = 260.0 * x / 1023 - 20;

        if (temp < -10 || temp > 190)
            printf("Valor fora da gama\n");
        else {
            printf("Temperatura: %.2f\n", temp);
            t[n] = temp;
            n++;
        }
    }

    if (n == 0) {
        printf("Nao ha valores lidos\n");
        return 0;
    }

    max = t[0];
    min = t[0];

    printf("\nTemperaturas lidas:\n");
    for (i = 0; i < n; i++) {
        printf("%.2f\n", t[i]);
        soma = soma + t[i];
        if (t[i] > max) max = t[i];
        if (t[i] < min) min = t[i];
    }

    media = soma / n;

    for (i = 0; i < n; i++)
        soma2 = soma2 + (t[i] - media) * (t[i] - media);

    printf("Numero de valores: %d\n", n);
    printf("Maximo: %.2f\n", max);
    printf("Minimo: %.2f\n", min);
    printf("Media: %.2f\n", media);
    printf("Desvio-padrao: %.2f\n", sqrt(soma2 / n));

    return 0;
}
