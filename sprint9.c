#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct { char nome[20]; double ganho, desvio, temp_min, temp_max; } FichaSensor;
typedef struct { int sensor, instante, valor_bruto; double temperatura; } Leitura;

FichaSensor *SENSORES = NULL;
int N = 0;
Leitura *reg = NULL;
int total = 0;

int ler_linha(FILE *f, char *s) {
    if (!fgets(s, 256, f)) return 0;
    s[strcspn(s, "\r\n")] = 0;
    return 1;
}

/* Garante espaço para mais um elemento (a capacidade duplica quando enche).
   Devolve o novo bloco, ou NULL se não houver memória (o antigo continua válido). */
void *crescer(void *v, int n, int *cap, size_t tam) {
    if (n < *cap) return v;
    int nova = *cap ? 2 * *cap : 8;
    void *p = realloc(v, (size_t)nova * tam);
    if (p) *cap = nova;
    return p;
}

int carregar_sensores(void) {
    char linha[256];
    int cap = 0;
    FILE *f = fopen("sensores.csv", "r");
    if (!f) { fprintf(stderr, "Aviso: sensores.csv não encontrado\n"); return 0; }
    if (ler_linha(f, linha) && strcmp(linha, "Nome,ganho,desvio,tMin,tMax") != 0) {
        fprintf(stderr, "Erro: cabeçalho de sensores.csv incorreto\n");
        fclose(f);
        return 0;
    }
    for (int n = 2; ler_linha(f, linha); n++) {
        FichaSensor s;
        int k = 0;
        if (sscanf(linha, "%19[^,],%lf,%lf,%lf,%lf %n", s.nome, &s.ganho,
                   &s.desvio, &s.temp_min, &s.temp_max, &k) != 5 || linha[k]) {
            fprintf(stderr, "Aviso: linha %d de sensores.csv mal formatada\n", n);
            continue;
        }
        void *p = crescer(SENSORES, N, &cap, sizeof *SENSORES);
        if (!p) {
            fprintf(stderr, "Aviso: sem memória para ler os sensores\n");
            fclose(f);
            return 0;
        }
        SENSORES = p;
        SENSORES[N++] = s;
    }
    fclose(f);
    if (N == 0) { fprintf(stderr, "Aviso: sensores.csv não tem dados\n"); return 0; }
    return 1;
}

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

int calcular(const Leitura *r, int n, int s, double *min, double *max, double *media, double *dp) {
    int k = 0;
    double soma = 0, soma2 = 0;
    for (int i = 0; i < n; i++) {
        if (r[i].sensor != s) continue;
        double t = r[i].temperatura;
        if (k == 0 || t < *min) *min = t;
        if (k == 0 || t > *max) *max = t;
        soma += t;
        soma2 += t * t;
        k++;
    }
    if (k) {
        *media = soma / k;
        *dp = sqrt(fmax(0, soma2 / k - *media * *media));
    }
    return k;
}

int cabecalho_ok(FILE *f) {
    char linha[256];
    return ler_linha(f, linha) && strcmp(linha, "sensor,instante,valor") == 0;
}

/* Lê um ficheiro de dados (já sem cabeçalho) e junta as leituras às anteriores. */
void ler_dados(FILE *f) {
    static int cap = 0;
    char linha[256];
    Leitura l;

    while (ler_linha(f, linha) && strcmp(linha, "FIM") != 0) {
        char *v = strchr(linha, ',');
        if (v) *v++ = 0;
        int i = procurar(linha), k = 0;
        if (i < 0) { puts("Sensor desconhecido"); continue; }
        if (!v || sscanf(v, "%d,%d %n", &l.instante, &l.valor_bruto, &k) != 2 || v[k]) {
            puts("Linha inválida");
            continue;
        }
        l.sensor = i;
        l.temperatura = converter(&SENSORES[i], l.valor_bruto);
        if (!validar(&SENSORES[i], l.temperatura)) { puts("Valor fora da gama"); continue; }
        void *p = crescer(reg, total, &cap, sizeof *reg);
        if (!p) {
            fprintf(stderr, "Aviso: sem memória para guardar mais leituras\n");
            return;
        }
        reg = p;
        reg[total++] = l;
        printf("[%s]: %.2f (t=%d)\n", SENSORES[i].nome, l.temperatura, l.instante);
    }
}

int sair(int codigo) {
    free(SENSORES);
    free(reg);
    return codigo;
}

int main(int argc, char *argv[]) {
    char linha[256];
    int abertos = 0;

    if (!carregar_sensores()) return sair(1);

    for (int a = 1; a < argc; a++) {
        FILE *f = fopen(argv[a], "r");
        if (!f) {
            fprintf(stderr, "Aviso: ficheiro %s não encontrado\n", argv[a]);
            continue;
        }
        abertos++;
        if (cabecalho_ok(f))
            ler_dados(f);
        else
            fprintf(stderr, "Aviso: cabeçalho de %s incorreto\n", argv[a]);
        fclose(f);
    }

    if (abertos == 0) {
        FILE *f = NULL;
        while (!f) {
            printf("Nome do ficheiro de dados: ");
            if (!ler_linha(stdin, linha)) return sair(1);
            if (!(f = fopen(linha, "r"))) puts("Ficheiro não encontrado");
        }
        if (!cabecalho_ok(f)) {
            fprintf(stderr, "Erro: cabeçalho do ficheiro de dados incorreto\n");
            fclose(f);
            return sair(1);
        }
        ler_dados(f);
        fclose(f);
    }

    puts("\nLeituras registadas (sensor instante: valor -> temperatura):");
    for (int j = 0; j < total; j++)
        printf("%s %d: %3d -> %6.2f\n", SENSORES[reg[j].sensor].nome, reg[j].instante,
               reg[j].valor_bruto, reg[j].temperatura);

    for (int i = 0; i < N; i++) {
        double min, max, media, dp;
        int k = calcular(reg, total, i, &min, &max, &media, &dp);
        if (k == 0) continue;
        printf("\nSensor %s\nNúmero de valores lidos: %d\n", SENSORES[i].nome, k);
        printf("Temperatura mínima:    %6.2f\nTemperatura máxima:    %6.2f\n", min, max);
        printf("Temperatura média:     %6.2f\nDesvio-padrão:         %6.2f\n", media, dp);
    }
    return sair(0);
}
