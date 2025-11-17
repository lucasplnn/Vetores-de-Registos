#include <stdio.h>
#include <string.h>

#define TAM 26

typedef struct {
    char nome[30];
    int numVeiculos;
    int numAcidentes;
} Estado;

void coletarDados(Estado estados[]);
void maiorMenorAcidente(Estado estados[], int *posMaior, int *posMenor);
float percentualVeiculos(Estado estados[], int indice);
float mediaAcidentes(Estado estados[]);
void estadosAcimaMedia(Estado estados[], float media);

int main() {
    Estado estados[TAM];
    int posMaior, posMenor;
    float media;

    coletarDados(estados);

    maiorMenorAcidente(estados, &posMaior, &posMenor);

    printf("\nMaior número de acidentes: %d (%s)\n",
        estados[posMaior].numAcidentes, estados[posMaior].nome);

    printf("Menor número de acidentes: %d (%s)\n",
        estados[posMenor].numAcidentes, estados[posMenor].nome);

    printf("\nPercentual de veículos envolvidos em cada estado:\n");
    for (int i = 0; i < TAM; i++) {
        printf("%s: %.2f%%\n", estados[i].nome, percentualVeiculos(estados, i));
    }

    media = mediaAcidentes(estados);
    printf("\nMédia de acidentes no país: %.2f\n", media);

    printf("\nEstados acima da média:\n");
    estadosAcimaMedia(estados, media);

    return 0;
}

void coletarDados(Estado estados[]) {
    for (int i = 0; i < TAM; i++) {
        printf("\nEstado %d\n", i+1);
        printf("Nome: ");
        scanf(" %s", estados[i].nome);

        printf("Número de veículos: ");
        scanf("%d", &estados[i].numVeiculos);

        printf("Número de acidentes: ");
        scanf("%d", &estados[i].numAcidentes);
    }
}

void maiorMenorAcidente(Estado estados[], int *posMaior, int *posMenor) {
    *posMaior = 0;
    *posMenor = 0;

    for (int i = 1; i < TAM; i++) {
        if (estados[i].numAcidentes > estados[*posMaior].numAcidentes)
            *posMaior = i;

        if (estados[i].numAcidentes < estados[*posMenor].numAcidentes)
            *posMenor = i;
    }
}

float percentualVeiculos(Estado estados[], int indice) {
    return (float)estados[indice].numAcidentes / estados[indice].numVeiculos * 100.0;
}

float mediaAcidentes(Estado estados[]) {
    int soma = 0;
    for (int i = 0; i < TAM; i++)
        soma += estados[i].numAcidentes;
    return (float)soma / TAM;
}

void estadosAcimaMedia(Estado estados[], float media) {
    for (int i = 0; i < TAM; i++) {
        if (estados[i].numAcidentes > media)
            printf("%s → %d acidentes\n", estados[i].nome, estados[i].numAcidentes);
    }
}
