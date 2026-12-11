#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "histograma.h"

#define QUANTIDADE 100000
#define CLASSES 20

typedef int (*Gerador)(void);

/* Soma de 12 valores uniformes: aproxima uma distribuicao normal. */
int soma12(void) {
    double soma = 0.0;
    for (int k = 0; k < 12; k++)
        soma += rand() / (RAND_MAX + 1.0);
    return (int)(soma / 12.0 * RAND_MAX);
}

void preencherVetor(int *vetor, int tamanho, Gerador gerador) {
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

    puts("TESTE 1 — rand(): distribuicao uniforme");
    preencherVetor(vetor, QUANTIDADE, rand);
    histograma(vetor, QUANTIDADE, CLASSES, 0, RAND_MAX);

    puts("\nTESTE 2 — soma12(): distribuicao aproximadamente normal");
    preencherVetor(vetor, QUANTIDADE, soma12);
    histograma(vetor, QUANTIDADE, CLASSES, 0, RAND_MAX);

    free(vetor);
    return EXIT_SUCCESS;
}
