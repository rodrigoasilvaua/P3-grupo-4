#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 20
#define TEMP_MIN -10
#define TEMP_MAX 190
#define NUM_SENSORES 3

typedef struct {
    char nome[10];
    float ganho, desvio;
} Sensor;

typedef struct {
    int sensor, instante, valor;
    float temp;
} Leitura;

const Sensor SENSORES[NUM_SENSORES] = {
    {"TEMP1", 260, -20},
    {"TEMP2", 250, -15},
    {"TEMP3", 240, -10}
};

int procurarSensor(char nome[]) {
    for (int i = 0; i < NUM_SENSORES; i++)
        if (strcmp(nome, SENSORES[i].nome) == 0) return i;
    return -1;
}

float converter(Sensor s, int x) {
    return s.ganho * x / 1023 + s.desvio;
}

int temperaturaValida(float temp) {
    return temp >= TEMP_MIN && temp <= TEMP_MAX;
}

int lerSequencia(Leitura l[]) {
    char linha[100], nome[20], extra;
    Leitura r;
    int n = 0;

    while (n < MAX) {
        printf("Leitura (SENSOR INSTANTE VALOR ou FIM): ");
        if (fgets(linha, sizeof(linha), stdin) == NULL) break;
        linha[strcspn(linha, "\n")] = 0;

        if (strcmp(linha, "FIM") == 0) break;

        if (sscanf(linha, "%19s %d %d %c", nome, &r.instante, &r.valor, &extra) != 3) {
            printf("Linha invalida\n");
            continue;
        }

        r.sensor = procurarSensor(nome);
        if (r.sensor == -1) {
            printf("Sensor desconhecido\n");
            continue;
        }

        r.temp = converter(SENSORES[r.sensor], r.valor);
        if (temperaturaValida(r.temp)) {
            l[n++] = r;
            printf("Temperatura: %.2f\n", r.temp);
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

void mostrarLista(Leitura l[], int n) {
    for (int i = 0; i < n; i++)
        printf("%s %d %d %.2f\n", SENSORES[l[i].sensor].nome,
               l[i].instante, l[i].valor, l[i].temp);
}

void mostrarEstatisticas(Leitura l[], int n) {
    for (int s = 0; s < NUM_SENSORES; s++) {
        float t[MAX];
        int k = 0;

        for (int i = 0; i < n; i++)
            if (l[i].sensor == s) t[k++] = l[i].temp;

        if (k == 0) continue;

        printf("\n%s\n", SENSORES[s].nome);
        printf("Numero de valores: %d\n", k);
        printf("Minimo: %.2f\n", minimo(t, k));
        printf("Maximo: %.2f\n", maximo(t, k));
        printf("Media: %.2f\n", media(t, k));
        printf("Desvio-padrao: %.2f\n", desvioPadrao(t, k));
    }
}

int main() {
    Leitura l[MAX];
    int n = lerSequencia(l);
    mostrarLista(l, n);
    mostrarEstatisticas(l, n);
    return 0;
}
