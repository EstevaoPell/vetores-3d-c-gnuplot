#ifndef PLANO_H
#define PLANO_H

#include <stddef.h>

typedef struct {
    size_t grau;
    double *coeficientes;
} CurvaPolinomial;

typedef struct {
    double x_min;
    double x_max;
    size_t amostras;
    size_t quantidade;
    CurvaPolinomial *curvas;
} PlanoCartesiano;

int plano_criar_curvas(PlanoCartesiano *plano, size_t quantidade);
int plano_definir_grau(PlanoCartesiano *plano, size_t indice, size_t grau);
double plano_avaliar(const CurvaPolinomial *curva, double x);
void plano_liberar(PlanoCartesiano *plano);

#endif
