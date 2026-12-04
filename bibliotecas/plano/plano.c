#include "plano.h"

#include <stdint.h>
#include <stdlib.h>

int plano_criar_curvas(PlanoCartesiano *plano, size_t quantidade) {
    if (plano == NULL || quantidade == 0 ||
        quantidade > SIZE_MAX / sizeof *plano->curvas) {
        return 0;
    }

    plano->curvas = calloc(quantidade, sizeof *plano->curvas);
    if (plano->curvas == NULL) {
        plano->quantidade = 0;
        return 0;
    }

    plano->quantidade = quantidade;
    return 1;
}

int plano_definir_grau(PlanoCartesiano *plano, size_t indice, size_t grau) {
    if (plano == NULL || plano->curvas == NULL ||
        indice >= plano->quantidade || grau == SIZE_MAX ||
        grau + 1 > SIZE_MAX / sizeof *plano->curvas[indice].coeficientes) {
        return 0;
    }

    double *coeficientes =
        calloc(grau + 1, sizeof *plano->curvas[indice].coeficientes);
    if (coeficientes == NULL) {
        return 0;
    }

    free(plano->curvas[indice].coeficientes);
    plano->curvas[indice].coeficientes = coeficientes;
    plano->curvas[indice].grau = grau;
    return 1;
}

double plano_avaliar(const CurvaPolinomial *curva, double x) {
    double resultado = 0.0;
    for (size_t i = curva->grau + 1; i > 0; --i) {
        resultado = resultado * x + curva->coeficientes[i - 1];
    }
    return resultado;
}

void plano_liberar(PlanoCartesiano *plano) {
    if (plano == NULL) {
        return;
    }

    for (size_t i = 0; i < plano->quantidade; ++i) {
        free(plano->curvas[i].coeficientes);
    }
    free(plano->curvas);
    plano->curvas = NULL;
    plano->quantidade = 0;
}
