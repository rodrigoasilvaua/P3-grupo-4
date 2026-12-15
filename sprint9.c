#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct { char nome[20]; double ganho, desvio, tmin, tmax; } Sensor;
typedef struct { int s, instante, valor; double temp; } Leitura;

void tirarEnter(char *linha) { linha[strcspn(linha, "\r\n")] = 0; }

int carregarSensores(Sensor **resultado) {
    FILE *f = fopen("sensores.csv", "r");
    Sensor *s = NULL, *p, x;
    char linha[100], c;
    int n = 0;

    if (!f || !fgets(linha, 100, f)) {
        fprintf(stderr, "Aviso: sensores.csv não existe ou não tem dados\n");
        if (f) fclose(f);
        return 0;
    }
    tirarEnter(linha);
    if (strcmp(linha, "Nome,ganho,desvio,tMin,tMax") != 0) {
        fprintf(stderr, "Erro: cabeçalho inválido em sensores.csv\n");
        fclose(f);
        return 0;
    }
    while (fgets(linha, 100, f)) {
        tirarEnter(linha);
        if (sscanf(linha, "%19[^,],%lf,%lf,%lf,%lf %c", x.nome, &x.ganho, &x.desvio, &x.tmin, &x.tmax, &c) != 5) {
            fprintf(stderr, "Aviso: linha mal formatada em sensores.csv: %s\n", linha);
            continue;
        }
        if (!(p = realloc(s, (n + 1) * sizeof(Sensor)))) {
            fprintf(stderr, "Aviso: sem memória para guardar mais sensores\n");
            free(s);
            fclose(f);
            return 0;
        }
        s = p;
        s[n++] = x;
    }
    fclose(f);
    if (n == 0) fprintf(stderr, "Aviso: sensores.csv não tem dados\n");
    *resultado = s;
    return n;
}

int procurar(Sensor s[], int n, char *nome) {
    for (int i = 0; i < n; i++)
        if (strcmp(s[i].nome, nome) == 0) return i;
    return -1;
}

double converter(Sensor *s, int valor) { return s->ganho * valor / 1023 + s->desvio; }

int validar(Sensor *s, double t) { return t >= s->tmin && t <= s->tmax; }

FILE *pedirFicheiro(void) {
    char nome[200];
    FILE *f;
    while (printf("Nome do ficheiro de dados: ") && fgets(nome, 200, stdin)) {
        tirarEnter(nome);
        if ((f = fopen(nome, "r"))) return f;
        puts("Ficheiro não encontrado");
    }
    return NULL;
}

int cabecalhoValido(FILE *f) {
    char linha[100] = "";
    if (fgets(linha, 100, f)) tirarEnter(linha);
    if (strcmp(linha, "sensor,instante,valor") == 0) return 1;
    fprintf(stderr, "Erro: cabeçalho inválido no ficheiro de dados\n");
    return 0;
}

int lerLeituras(FILE *f, Sensor s[], int n, Leitura **resultado) {
    Leitura *l = NULL, *p, r;
    char linha[100], nome[20], c;
    int total = 0, capacidade = 0, k;

    while (fgets(linha, 100, f)) {
        tirarEnter(linha);
        if (strcmp(linha, "FIM") == 0) break;

        k = sscanf(linha, "%19[^,],%d,%d %c", nome, &r.instante, &r.valor, &c);
        if (k < 1) { puts("Linha inválida"); continue; }
        if ((r.s = procurar(s, n, nome)) < 0) { puts("Sensor desconhecido"); continue; }
        if (k != 3) { puts("Linha inválida"); continue; }

        r.temp = converter(&s[r.s], r.valor);
        if (!validar(&s[r.s], r.temp)) { puts("Valor fora da gama"); continue; }

        if (total == capacidade) {
            if (!(p = realloc(l, (capacidade ? capacidade * 2 : 4) * sizeof(Leitura)))) {
                fprintf(stderr, "Aviso: sem memória para guardar mais leituras\n");
                break;
            }
            l = p;
            capacidade = capacidade ? capacidade * 2 : 4;
        }
        l[total++] = r;
        printf("[%s]: %.2f (t=%d)\n", s[r.s].nome, r.temp, r.instante);
    }
    *resultado = l;
    return total;
}

void relatorio(Sensor s[], int n, Leitura l[], int total) {
    puts("\nLeituras registadas (sensor instante: valor -> temperatura):");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < total; j++)
            if (l[j].s == i)
                printf("%s %d: %3d -> %6.2f\n", s[i].nome, l[j].instante, l[j].valor, l[j].temp);

    for (int i = 0; i < n; i++) {
        double min = INFINITY, max = -INFINITY, soma = 0, soma2 = 0, media;
        int k = 0;
        for (int j = 0; j < total; j++)
            if (l[j].s == i) {
                min = fmin(min, l[j].temp);
                max = fmax(max, l[j].temp);
                soma += l[j].temp;
                soma2 += l[j].temp * l[j].temp;
                k++;
            }
        if (k == 0) continue;
        media = soma / k;
        printf("\nSensor %s\nNúmero de valores lidos: %d\n", s[i].nome, k);
        printf("Temperatura mínima:    %6.2f\nTemperatura máxima:    %6.2f\n", min, max);
        printf("Temperatura média:     %6.2f\nDesvio-padrão:         %6.2f\n",
               media, sqrt(fmax(0, soma2 / k - media * media)));
    }
}

int main(int argc, char *argv[]) {
    Sensor *s = NULL;
    Leitura *l = NULL;
    FILE *f = NULL;
    int n = carregarSensores(&s), total, erro = 1;

    if (n == 0) { free(s); return 1; }

    if (argc > 1) f = fopen(argv[1], "r");   
    if (!f) f = pedirFicheiro();

    if (f && cabecalhoValido(f)) {
        total = lerLeituras(f, s, n, &l);
        relatorio(s, n, l, total);
        erro = 0;
    }
    if (f) fclose(f);
    free(l);
    free(s);
    return erro;
}
