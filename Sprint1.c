#include <stdio.h>

int main() {
    int x;
    float temp;

    printf("Valor do sensor (0 a 1023): ");
    scanf("%d", &x);

    temp = 260.0 * x / 1023 - 20;

    printf("Temperatura: %.2f\n", temp);

    return 0;
}
