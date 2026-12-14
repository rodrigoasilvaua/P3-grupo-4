#include <stdio.h>

int main() {
    int x;
    float temp;

    while (1) {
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
        else
            printf("Temperatura: %.2f\n", temp);
    }

    return 0;
}
