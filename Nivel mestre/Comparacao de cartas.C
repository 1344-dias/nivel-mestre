#include <stdio.h>
#include <string.h>

// Define a estrutura da carta
typedef struct {
    char estado[50];
    char cidade[50];
    int codigo;
    int populacao;
    float area;
    float pib;
    float densidade;
    float pib_per_capita;
} Carta;

// Função para calcular densidade e PIB per capita
void calcularValores(Carta cartas[], int tamanho) {
    for(int i = 0; i < tamanho; i++){
        cartas[i].densidade = cartas[i].populacao / cartas[i].area;
        cartas[i].pib_per_capita = cartas[i].pib / cartas[i].populacao;
    }
}

// Função para comparar cartas com base no atributo escolhido
int comparar(Carta cartas[], int tamanho, int atributo) {
    int vencedor = 0;
    float valorMax;

    if(atributo == 1) valorMax = cartas[0].populacao;
    else if(atributo == 2) valorMax = cartas[0].area;
    else if(atributo == 3) valorMax = cartas[0].densidade;
    else if(atributo == 4) valorMax = cartas[0].pib;
    else if(atributo == 5) valorMax = cartas[0].pib_per_capita;

    for(int i = 1; i < tamanho; i++){
        float valorAtual;
        if(atributo == 1) valorAtual = cartas[i].populacao;
        else if(atributo == 2) valorAtual = cartas[i].area;
        else if(atributo == 3) valorAtual = cartas[i].densidade;
        else if(atributo == 4) valorAtual = cartas[i].pib;
        else if(atributo == 5) valorAtual = cartas[i].pib_per_capita;

        if(valorAtual > valorMax){
            valorMax = valorAtual;
            vencedor = i;
        }
    }
    return vencedor;
}

int main() {
    // Array de cartas
    Carta cartas[5] = {
        {"Sao Paulo", "Sao Paulo", 101, 46000000, 248000.0, 2500000000.0, 0, 0},
        {"Minas Gerais", "Belo Horizonte", 102, 21000000, 586500.0, 1500000000.0, 0, 0},
        {"Rio de Janeiro", "Rio de Janeiro", 103, 17500000, 43700.0, 1200000000.0, 0, 0},
        {"Bahia", "Salvador", 104, 15000000, 564700.0, 800000000.0, 0, 0},
        {"Parana", "Curitiba", 105, 11400000, 199300.0, 900000000.0, 0, 0}
    };

    int atributoEscolhido;
    char jogarNovamente = 's';

    // Loop do jogo
    while(jogarNovamente == 's' || jogarNovamente == 'S') {

        calcularValores(cartas, 5);

        printf("\n=== Super Trunfo - Nível Mestre ===\n");
        printf("Cartas disponíveis:\n");
        for(int i = 0; i < 5; i++){
            printf("%d - %s (%s)\n", i+1, cartas[i].estado, cartas[i].cidade);
        }

        printf("\nEscolha o atributo para comparar:\n");
        printf("1 - População\n2 - Área\n3 - Densidade\n4 - PIB\n5 - PIB per capita\n");
        scanf("%d", &atributoEscolhido);

        int vencedor = comparar(cartas, 5, atributoEscolhido);

        printf("\nO vencedor é %s (%s)!\n", cartas[vencedor].estado, cartas[vencedor].cidade);
        printf("Detalhes da carta vencedora:\n");
        printf("Código: %d\n", cartas[vencedor].codigo);
        printf("População: %d\n", cartas[vencedor].populacao);
        printf("Área: %.2f\n", cartas[vencedor].area);
        printf("Densidade: %.2f\n", cartas[vencedor].densidade);
        printf("PIB: %.2f\n", cartas[vencedor].pib);
        printf("PIB per capita: %.2f\n", cartas[vencedor].pib_per_capita);

        printf("\nDeseja jogar novamente? (s/n): ");
        scanf(" %c", &jogarNovamente);
    }

    return 0;
}