#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "histograma.h"

#define QUANTIDADE 100000
#define CLASSES 20
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef int (*Gerador)(void);

/* Funcao randn fornecida no codigo da aula (metodo Box-Muller). */
int randn(void) {
    static int tem_reserva = 0;
    static double reserva;
    double z;

    if (tem_reserva) {
        tem_reserva = 0;
        z = reserva;
    } else {
        double u1, u2;
        do {
            u1 = rand() / (RAND_MAX + 1.0);
        } while (u1 <= 0.0);
        u2 = rand() / (RAND_MAX + 1.0);

        double r = sqrt(-2.0 * log(u1));
        double angulo = 2.0 * M_PI * u2;
        z = r * cos(angulo);
        reserva = r * sin(angulo);
        tem_reserva = 1;
    }

    double valor = RAND_MAX / 2.0 + z * (RAND_MAX / 6.0);
    if (valor < 0.0) valor = 0.0;
    if (valor > RAND_MAX) valor = RAND_MAX;
    return (int)valor;
}

/* Reproducao do preenchimento do codigo original da aula. */
void preencherOriginal(int *vetor, int tamanho, int inicio, int quantidade,
                       Gerador gerador) {
    for (int i = 0; i < tamanho; i++)
        vetor[i] = inicio + gerador() % quantidade;
}

/* Correcao: preservar o valor completo retornado pelo gerador. */
void preencherCorrigido(int *vetor, int tamanho, Gerador gerador) {
    for (int i = 0; i < tamanho; i++)
        vetor[i] = gerador();
}

int main(void) {
    int *vetor = malloc(QUANTIDADE * sizeof(int));
    if (vetor == NULL) {
        perror("Erro ao alocar vetor");
        return EXIT_FAILURE;
    }

    srand((unsigned)time(NULL));

    puts("SAIDA ORIGINAL: randn() % 10");
    preencherOriginal(vetor, QUANTIDADE, 0, 10, randn);
    histograma(vetor, QUANTIDADE, 10, 0, 9);

    puts("\nSAIDA CORRIGIDA: randn() sem modulo");
    preencherCorrigido(vetor, QUANTIDADE, randn);
    histograma(vetor, QUANTIDADE, CLASSES, 0, RAND_MAX);

    free(vetor);
    return EXIT_SUCCESS;
}
