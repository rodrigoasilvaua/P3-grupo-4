#include <stdio.h>
#include <string.h>

int main() {
    /* Dados dos 3 sensores de temperatura (a tabela do enunciado) */
    char ids_sensores[3][10] = {"TEMP1", "TEMP2", "TEMP3"};
    float ganhos[3]  = {260, 250, 240};
    float desvios[3] = {-20, -15, -10};

    /* Leituras de temperatura guardadas */
    char ids_t[100][10];
    float vals_t[100];
    int qtd_t = 0;

    /* Leituras de bateria guardadas */
    char ids_b[100][10];
    float vals_b[100];
    int qtd_b = 0;

    char id[50];
    int valor;
    int pos;

    /* Lê o id; se for "fim", pára */
    scanf("%s", id);
    while (strcmp(id, "fim") != 0) {
        scanf("%d", &valor);

        /* Procura o id na lista de sensores de temperatura */
        pos = -1;
        for (int i = 0; i < 3; i++) {
            if (strcmp(id, ids_sensores[i]) == 0) {
                pos = i;
            }
        }

        if (pos == -1 && id[0] != 'b') {
            printf("tipo inválido\n");
        } else if (valor < 0 || valor > 1023) {
            printf("valor fora da gama\n");
        } else if (pos != -1) {
            /* Sensor de temperatura */
            float temp = ganhos[pos] * valor / 1023 + desvios[pos];
            if (temp >= -10 && temp <= 190) {
                strcpy(ids_t[qtd_t], id);
                vals_t[qtd_t] = temp;
                qtd_t++;
            } else {
                printf("valor fora da gama\n");
            }
        } else {
            /* Sensor de bateria */
            float bat = 100.0 * valor / 1023;
            strcpy(ids_b[qtd_b], id);
            vals_b[qtd_b] = bat;
            qtd_b++;
        }

        scanf("%s", id);
    }

    /* ---------- Resultados da temperatura ---------- */
    if (qtd_t > 0) {
        printf("\nInformação dos sensores de temperatura:\n");
        float minimo = vals_t[0];
        float maximo = vals_t[0];
        float soma = 0;
        for (int i = 0; i < qtd_t; i++) {
            printf("%s -> %.2f\n", ids_t[i], vals_t[i]);
            if (vals_t[i] < minimo) minimo = vals_t[i];
            if (vals_t[i] > maximo) maximo = vals_t[i];
            soma = soma + vals_t[i];
        }
        float media = soma / qtd_t;

        float soma_quad = 0;
        for (int i = 0; i < qtd_t; i++) {
            soma_quad = soma_quad + (vals_t[i] - media) * (vals_t[i] - media);
        }
        float variancia = soma_quad / qtd_t;

        /* Raiz quadrada: repete a conta 50 vezes e aproxima-se do resultado */
        float desvio = variancia;
        if (variancia > 0) {
            for (int i = 0; i < 50; i++) {
                desvio = (desvio + variancia / desvio) / 2;
            }
        } else {
            desvio = 0;
        }

        printf("\nNúmero de valores lidos: %d\n", qtd_t);
        printf("Temperatura mínima: %.2f\n", minimo);
        printf("Temperatura máxima: %.2f\n", maximo);
        printf("Temperatura média: %.2f\n", media);
        printf("Desvio-padrão: %.2f\n", desvio);
    }

    /* ---------- Resultados da bateria ---------- */
    if (qtd_b > 0) {
        printf("\nInformação dos sensores de bateria:\n");
        float minimo = vals_b[0];
        float maximo = vals_b[0];
        float soma = 0;
        for (int i = 0; i < qtd_b; i++) {
            printf("%s -> %.2f\n", ids_b[i], vals_b[i]);
            if (vals_b[i] < minimo) minimo = vals_b[i];
            if (vals_b[i] > maximo) maximo = vals_b[i];
            soma = soma + vals_b[i];
        }
        float media = soma / qtd_b;

        float soma_quad = 0;
        for (int i = 0; i < qtd_b; i++) {
            soma_quad = soma_quad + (vals_b[i] - media) * (vals_b[i] - media);
        }
        float variancia = soma_quad / qtd_b;

        float desvio = variancia;
        if (variancia > 0) {
            for (int i = 0; i < 50; i++) {
                desvio = (desvio + variancia / desvio) / 2;
            }
        } else {
            desvio = 0;
        }

        printf("\nNúmero de valores lidos: %d\n", qtd_b);
        printf("Bateria mínima: %.2f\n", minimo);
        printf("Bateria máxima: %.2f\n", maximo);
        printf("Bateria média: %.2f\n", media);
        printf("Desvio-padrão: %.2f\n", desvio);
    }

    return 0;
}
