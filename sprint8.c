#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORES 10
#define MAX_LEITURAS 20

typedef struct { char nome[20]; double ganho, desvio, temp_min, temp_max; } FichaSensor;
typedef struct { int instante, valor_bruto; double temperatura; } Leitura;
typedef struct { Leitura leituras[MAX_LEITURAS]; int total; } RegistoSensor;

void tirarEnter(char *linha) {
    linha[strcspn(linha, "\r\n")] = 0;
}

int carregarSensores(FichaSensor s[]) {
    FILE *f = fopen("sensores.csv", "r");
    char linha[100], c;
    int n = 0;

    if (!f || !fgets(linha, sizeof(linha), f)) {
        fprintf(stderr, "Aviso: sensores.csv não existe ou não tem dados\n");
        exit(1);
    }
    tirarEnter(linha);
    if (strcmp(linha, "Nome,ganho,desvio,tMin,tMax") != 0) {
        fprintf(stderr, "Erro: cabeçalho inválido em sensores.csv\n");
        exit(1);
    }
    while (n < MAX_SENSORES && fgets(linha, sizeof(linha), f)) {
        tirarEnter(linha);
        if (sscanf(linha, "%19[^,],%lf,%lf,%lf,%lf %c", s[n].nome, &s[n].ganho,
                   &s[n].desvio, &s[n].temp_min, &s[n].temp_max, &c) == 5)
            n++;
        else
            fprintf(stderr, "Aviso: linha mal formatada em sensores.csv: %s\n", linha);
    }
    fclose(f);
    if (n == 0) {
        fprintf(stderr, "Aviso: sensores.csv não tem dados\n");
        exit(1);
    }
    return n;
}

int procurar(const FichaSensor s[], int n, const char *nome) {
    for (int i = 0; i < n; i++)
        if (strcmp(s[i].nome, nome) == 0) return i;
    return -1;
}

double converter(const FichaSensor *s, int valor) {
    return s->ganho * valor / 1023 + s->desvio;
}

int validar(const FichaSensor *s, double t) {
    return t >= s->temp_min && t <= s->temp_max;
}

FILE *pedirFicheiro(void) {
    char nome[200];
    FILE *f;

    while (1) {
        printf("Nome do ficheiro de dados: ");
        if (!fgets(nome, sizeof(nome), stdin)) exit(1);
        tirarEnter(nome);
        if ((f = fopen(nome, "r")) != NULL) return f;
        puts("Ficheiro não encontrado");
    }
}

void verificarCabecalho(FILE *f) {
    char linha[100] = "";

    if (fgets(linha, sizeof(linha), f)) tirarEnter(linha);
    if (strcmp(linha, "sensor,instante,valor") != 0) {
        fprintf(stderr, "Erro: cabeçalho inválido no ficheiro de dados\n");
        exit(1);
    }
}

void lerLeituras(FILE *f, const FichaSensor s[], int n, RegistoSensor reg[]) {
    char linha[100], nome[20], c;
    int contadas = 0;
    Leitura l;

    while (contadas < MAX_LEITURAS && fgets(linha, sizeof(linha), f)) {
        tirarEnter(linha);
        if (strcmp(linha, "FIM") == 0) break;

        if (sscanf(linha, "%19[^,]", nome) != 1) { puts("Linha inválida"); continue; }

        int i = procurar(s, n, nome);
        if (i < 0) { puts("Sensor desconhecido"); continue; }

        if (sscanf(linha, "%*[^,],%d,%d %c", &l.instante, &l.valor_bruto, &c) != 2) {
            puts("Linha inválida");
            continue;
        }

        contadas++;   /* válidas e fora da gama contam para o limite */
        l.temperatura = converter(&s[i], l.valor_bruto);
        if (!validar(&s[i], l.temperatura)) { puts("Valor fora da gama"); continue; }

        reg[i].leituras[reg[i].total++] = l;
        printf("[%s]: %.2f (t=%d)\n", s[i].nome, l.temperatura, l.instante);
    }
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

void relatorio(const FichaSensor s[], int n, const RegistoSensor reg[]) {
    puts("\nLeituras registadas (sensor instante: valor -> temperatura):");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < reg[i].total; j++) {
            Leitura l = reg[i].leituras[j];
            printf("%s %d: %3d -> %6.2f\n", s[i].nome, l.instante, l.valor_bruto, l.temperatura);
        }

    for (int i = 0; i < n; i++) {
        double min, max, media, dp;
        if (reg[i].total == 0) continue;
        calcular(&reg[i], &min, &max, &media, &dp);
        printf("\nSensor %s\nNúmero de valores lidos: %d\n", s[i].nome, reg[i].total);
        printf("Temperatura mínima:    %6.2f\nTemperatura máxima:    %6.2f\n", min, max);
        printf("Temperatura média:     %6.2f\nDesvio-padrão:         %6.2f\n", media, dp);
    }
}

int main(int argc, char *argv[]) {
    FichaSensor sensores[MAX_SENSORES];
    RegistoSensor reg[MAX_SENSORES] = {0};
    int n = carregarSensores(sensores);

    FILE *f = NULL;
    if (argc > 1) f = fopen(argv[1], "r");   /* argumentos a mais são ignorados */
    if (!f) f = pedirFicheiro();
    verificarCabecalho(f);
    lerLeituras(f, sensores, n, reg);
    fclose(f);
    relatorio(sensores, n, reg);
    return 0;
}