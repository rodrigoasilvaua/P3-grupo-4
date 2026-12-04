#include <stdio.h>
#include <string.h>
#include <math.h>

typedef struct { char nome[20]; double ganho, desvio, temp_min, temp_max; } FichaSensor;
typedef struct { int instante, valor_bruto; double temperatura; } Leitura;
typedef struct { Leitura leituras[100]; int total; } RegistoSensor;

const FichaSensor SENSORES[] = {
    {"TEMP1", 260, -20, -10, 190},
    {"TEMP2", 250, -15,   0, 150},
    {"TEMP3", 240, -10, -10, 100}
};
#define N ((int)(sizeof(SENSORES) / sizeof(SENSORES[0])))

int procurar(const char *nome) {
    for (int i = 0; i < N; i++)
        if (strcmp(SENSORES[i].nome, nome) == 0) return i;
    return -1;
}

double converter(const FichaSensor *s, int valor) {
    return s->ganho * valor / 1023 + s->desvio;
}

int validar(const FichaSensor *s, double t) {
    return t >= s->temp_min && t <= s->temp_max;
}

void calcular(const RegistoSensor *r, double *min, double *max, double *media, double *dp) {
    double soma = 0, soma2 = 0;
    *min = *max = r->leituras[0].temperatura;
    for (int i = 0; i < r->total; i++) {
        double t = r->leituras[i].temperatura;
        *min = fmin(*min, t);
        *max = fmax(*max, t);
        soma += t;
        soma2 += t * t;
    }
    *media = soma / r->total;
    *dp = sqrt(fmax(0, soma2 / r->total - *media * *media));
}

int main(void) {
    RegistoSensor reg[N] = {0};
    char nome[20];
    Leitura l;

    while (scanf("%19s", nome) == 1 && strcmp(nome, "FIM") != 0) {
        if (scanf("%d %d", &l.instante, &l.valor_bruto) != 2) break;
        int i = procurar(nome);
        if (i < 0) { puts("Sensor desconhecido"); continue; }
        if (l.valor_bruto < 0 || l.valor_bruto > 1023) { puts("Valor inválido"); continue; }
        l.temperatura = converter(&SENSORES[i], l.valor_bruto);
        if (!validar(&SENSORES[i], l.temperatura)) { puts("Valor fora da gama"); continue; }
        if (reg[i].total < 100) {
            reg[i].leituras[reg[i].total++] = l;
            printf("%.2f\n", l.temperatura);
        }
    }

    puts("\nLeituras registadas (sensor instante: valor -> temperatura):");
    for (int i = 0; i < N; i++)
        for (int j = 0; j < reg[i].total; j++) {
            l = reg[i].leituras[j];
            printf("%s %d: %3d -> %6.2f\n", SENSORES[i].nome, l.instante, l.valor_bruto, l.temperatura);
        }

    for (int i = 0; i < N; i++) {
        double min, max, media, dp;
        printf("\nSensor %s\nNúmero de valores lidos: %d\n", SENSORES[i].nome, reg[i].total);
        if (reg[i].total == 0) continue;
        calcular(&reg[i], &min, &max, &media, &dp);
        printf("Temperatura mínima:    %6.2f\nTemperatura máxima:    %6.2f\n", min, max);
        printf("Temperatura média:     %6.2f\nDesvio-padrão:         %6.2f\n", media, dp);
    }
    return 0;
}
