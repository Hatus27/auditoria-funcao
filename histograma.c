#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "histograma.h"

#define LARGURA_MAXIMA 60

void histograma(const int *vetor, int tamanho, int classes,
                int minimo, int maximo) {
    if (vetor == NULL || tamanho <= 0 || classes <= 0 || maximo < minimo) {
        fprintf(stderr, "Parametros invalidos para o histograma.\n");
        return;
    }

    int *frequencias = calloc((size_t)classes, sizeof(int));
    if (frequencias == NULL) {
        perror("Erro ao alocar frequencias");
        return;
    }

    double largura_classe = ((double)maximo - (double)minimo + 1.0) / classes;
    int maior_frequencia = 0;

    for (int i = 0; i < tamanho; i++) {
        int classe = (int)(((double)vetor[i] - minimo) / largura_classe);
        if (classe < 0) classe = 0;
        if (classe >= classes) classe = classes - 1;
        frequencias[classe]++;
        if (frequencias[classe] > maior_frequencia)
            maior_frequencia = frequencias[classe];
    }

    printf("Faixa dos valores                 Frequencia | Histograma\n");
    for (int i = 0; i < classes; i++) {
        double inicio = minimo + i * largura_classe;
        double fim = minimo + (i + 1) * largura_classe;
        int barras = 0;
        if (maior_frequencia > 0)
            barras = (int)lround((double)frequencias[i] * LARGURA_MAXIMA /
                                 maior_frequencia);

        printf("[%10.0f, %10.0f) %10d | ", inicio, fim, frequencias[i]);
        for (int j = 0; j < barras; j++) putchar('*');
        putchar('\n');
    }

    free(frequencias);
}
