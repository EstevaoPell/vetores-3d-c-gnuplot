#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "bibliotecas/gnuplot/gnuplot.h"
#include "bibliotecas/plano/plano.h"
#include "bibliotecas/vetores/vetores.h"

static void limpar_entrada(void) {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }
}

static int ler_inteiro(const char *mensagem, int *valor) {
    printf("%s", mensagem);
    if (scanf("%d", valor) != 1) {
        limpar_entrada();
        puts("Entrada invalida. Digite um numero inteiro.");
        return 0;
    }
    return 1;
}

static int ler_tamanho(const char *mensagem, size_t *valor) {
    char primeiro;
    printf("%s", mensagem);
    if (scanf(" %c", &primeiro) != 1) {
        puts("Entrada invalida. Digite um numero inteiro nao negativo.");
        return 0;
    }
    if (primeiro == '-') {
        limpar_entrada();
        puts("Entrada invalida. Digite um numero inteiro nao negativo.");
        return 0;
    }
    if (ungetc(primeiro, stdin) == EOF || scanf("%zu", valor) != 1) {
        limpar_entrada();
        puts("Entrada invalida. Digite um numero inteiro nao negativo.");
        return 0;
    }
    return 1;
}

static int ler_real(const char *mensagem, double *valor) {
    printf("%s", mensagem);
    if (scanf("%lf", valor) != 1) {
        limpar_entrada();
        puts("Entrada invalida. Digite um numero.");
        return 0;
    }
    if (!isfinite(*valor)) {
        puts("O valor precisa ser finito.");
        return 0;
    }
    return 1;
}

static int criar_graficos_polinomiais(void) {
    PlanoCartesiano plano = {0};
    size_t quantidade;

    if (!ler_tamanho("Quantas funcoes deseja desenhar? ", &quantidade) ||
        quantidade == 0) {
        puts("Informe pelo menos uma funcao.");
        return 0;
    }

    if (!plano_criar_curvas(&plano, quantidade)) {
        puts("Nao foi possivel reservar memoria para as funcoes.");
        return 0;
    }

    if (!ler_real("Valor minimo de x: ", &plano.x_min) ||
        !ler_real("Valor maximo de x: ", &plano.x_max) ||
        plano.x_min >= plano.x_max ||
        !ler_tamanho("Quantidade de amostras por funcao (minimo 2): ",
                     &plano.amostras) ||
        plano.amostras < 2) {
        puts("Intervalo ou quantidade de amostras invalida.");
        plano_liberar(&plano);
        return 0;
    }

    for (size_t i = 0; i < quantidade; ++i) {
        size_t grau;

        printf("\nFuncao %zu (polinomio):\n", i + 1);
        if (!ler_tamanho("  Grau do polinomio: ", &grau) ||
            !plano_definir_grau(&plano, i, grau)) {
            puts("Grau invalido ou memoria insuficiente.");
            plano_liberar(&plano);
            return 0;
        }

        for (size_t j = 0; j <= grau; ++j) {
            double coeficiente;
            printf("  Coeficiente de x^%zu: ", j);
            if (!ler_real("", &coeficiente)) {
                plano_liberar(&plano);
                return 0;
            }
            plano.curvas[i].coeficientes[j] = coeficiente;
        }
    }

    int sucesso = gnuplot_plotar_polinomios(&plano);
    plano_liberar(&plano);
    return sucesso;
}

static int criar_grafico_de_pontos(void) {
    size_t quantidade;

    if (!ler_tamanho("Quantos pontos deseja plotar? ", &quantidade) ||
        quantidade == 0 || quantidade > (size_t)-1 / sizeof(Ponto2D)) {
        puts("Quantidade de pontos invalida.");
        return 0;
    }

    Ponto2D *pontos = malloc(quantidade * sizeof *pontos);
    if (pontos == NULL) {
        puts("Nao foi possivel reservar memoria para os pontos.");
        return 0;
    }

    for (size_t i = 0; i < quantidade; ++i) {
        printf("\nPonto %zu:\n", i + 1);
        if (!ler_real("  x: ", &pontos[i].x) ||
            !ler_real("  y: ", &pontos[i].y)) {
            free(pontos);
            return 0;
        }
    }

    int sucesso = gnuplot_plotar_pontos_2d(pontos, quantidade);
    free(pontos);
    return sucesso;
}

static int criar_grafico_de_vetores(void) {
    Ponto3D ponto1;
    Ponto3D ponto2;

    puts("Coordenadas do primeiro vetor:");
    if (!ler_real("  x: ", &ponto1.x) ||
        !ler_real("  y: ", &ponto1.y) ||
        !ler_real("  z: ", &ponto1.z)) {
        return 0;
    }

    puts("Coordenadas do segundo vetor:");
    if (!ler_real("  x: ", &ponto2.x) ||
        !ler_real("  y: ", &ponto2.y) ||
        !ler_real("  z: ", &ponto2.z)) {
        return 0;
    }

    return gnuplot_plotar_vetores_3d(
        ponto1, ponto2, vetores_somar(ponto1, ponto2),
        vetores_subtrair(ponto1, ponto2));
}

int main(void) {
    int opcao;

    for (;;) {
        puts("\n=== Graficos e vetores ===");
        puts("1. Desenhar funcoes polinomiais no plano cartesiano");
        puts("2. Plotar pontos no plano cartesiano");
        puts("3. Visualizar operacoes com vetores 3D");
        puts("0. Sair");

        if (!ler_inteiro("Escolha uma opcao: ", &opcao)) {
            continue;
        }

        switch (opcao) {
            case 1:
                (void)criar_graficos_polinomiais();
                break;
            case 2:
                (void)criar_grafico_de_pontos();
                break;
            case 3:
                (void)criar_grafico_de_vetores();
                break;
            case 0:
                return 0;
            default:
                puts("Opcao invalida.");
                break;
        }
    }
}
