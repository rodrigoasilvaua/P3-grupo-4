#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX_LEITURAS      100     
#define SENSOR_MIN        0      
#define SENSOR_MAX        1023
#define TEMP_MIN          -10     
#define TEMP_MAX          190
#define TEMP_AMPLITUDE    260.0f 
#define TEMP_DESLOCAMENTO 20
#define BAT_MIN           0
#define BAT_MAX           100
#define BAT_AMPLITUDE     100.0f


float converter_sensor_para_temperatura(int valor_sensor) {
    return TEMP_AMPLITUDE * valor_sensor / SENSOR_MAX - TEMP_DESLOCAMENTO;
}

float converter_sensor_para_bateria(int valor_sensor) {
    return BAT_AMPLITUDE * valor_sensor / SENSOR_MAX; 
}

int sensor_esta_na_gama(int valor_sensor) {
    return valor_sensor >= SENSOR_MIN && valor_sensor <= SENSOR_MAX;
}

int temperatura_e_valida(float temperatura) {
    return temperatura >= TEMP_MIN && temperatura <= TEMP_MAX;
}

int bateria_e_valida(float bateria) {
    return bateria >= BAT_MIN && bateria <= BAT_MAX;
}


float calcular_minimo(const float valores[], int quantidade) {
    float minimo = valores[0];
    for (int i = 1; i < quantidade; i++) {
        if (valores[i] < minimo) minimo = valores[i];
    }
    return minimo;
}

float calcular_maximo(const float valores[], int quantidade) {
    float maximo = valores[0];
    for (int i = 1; i < quantidade; i++) {
        if (valores[i] > maximo) maximo = valores[i];
    }
    return maximo;
}

float calcular_media(const float valores[], int quantidade) {
    float soma = 0;
    for (int i = 0; i < quantidade; i++) {
        soma += valores[i];
    }
    return soma / quantidade;
}

float calcular_desvio_padrao(const float valores[], int quantidade, float media) {
    float soma_quadrados = 0;
    for (int i = 0; i < quantidade; i++) {
        soma_quadrados += (valores[i] - media) * (valores[i] - media);
    }
    return sqrtf(soma_quadrados / quantidade);
}


void apresentar_resultados(const char* titulo_minusculo, const char* titulo_maiusculo, const char ids[][10], const float valores[], int quantidade) {
    if (quantidade == 0) return;

    printf("\nInformação dos sensores de %s:\n", titulo_minusculo);
    for (int i = 0; i < quantidade; i++) {
        printf("%s -> %.2f\n", ids[i], valores[i]);
    }

    float media = calcular_media(valores, quantidade);
    printf("\nNúmero de valores lidos: %d\n", quantidade);
    printf("%s mínima: %.2f\n", titulo_maiusculo, calcular_minimo(valores, quantidade));
    printf("%s máxima: %.2f\n", titulo_maiusculo, calcular_maximo(valores, quantidade));
    printf("%s média: %.2f\n", titulo_maiusculo, media);
    printf("Desvio-padrão: %.2f\n", calcular_desvio_padrao(valores, quantidade, media));
}


int main() {
    char linha[100];
    
    char ids_t[MAX_LEITURAS][10];
    float vals_t[MAX_LEITURAS];
    int qtd_t = 0;

    char ids_b[MAX_LEITURAS][10];
    float vals_b[MAX_LEITURAS];
    int qtd_b = 0;


    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        linha[strcspn(linha, "\n")] = 0; 

        if (strcmp(linha, "fim") == 0) {
            break;
        }

        char id_str[50], extra[50];
        int valor;
        
        int lidos = sscanf(linha, "%s %d %s", id_str, &valor, extra);
        
        if (lidos != 2) {
            printf("linha ignorada\n");
            continue;
        }

        if (strlen(id_str) < 2) {
            printf("linha ignorada\n");
            continue;
        }

        char tipo = id_str[0];

        if (tipo != 't' && tipo != 'b') {
            printf("tipo inválido\n");
            continue;
        }

        if (!sensor_esta_na_gama(valor)) {
            printf("valor fora da gama\n");
            continue;
        }

        if (tipo == 't') {
            float temp = converter_sensor_para_temperatura(valor);
            if (temperatura_e_valida(temp)) {
                if (qtd_t < MAX_LEITURAS) {
                    strcpy(ids_t[qtd_t], id_str);
                    vals_t[qtd_t] = temp;
                    qtd_t++;
                }
            } else {
                printf("valor fora da gama\n");
            }
        } else if (tipo == 'b') {
            float bat = converter_sensor_para_bateria(valor);
            if (bateria_e_valida(bat)) {
                if (qtd_b < MAX_LEITURAS) {
                    strcpy(ids_b[qtd_b], id_str);
                    vals_b[qtd_b] = bat;
                    qtd_b++;
                }
            } else {
                printf("valor fora da gama\n");
            }
        }
    }

    apresentar_resultados("temperatura", "Temperatura", ids_t, vals_t, qtd_t);
    apresentar_resultados("bateria", "Bateria", ids_b, vals_b, qtd_b);

    return 0;
}