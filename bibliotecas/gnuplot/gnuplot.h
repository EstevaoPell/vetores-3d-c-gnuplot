#ifndef GNUPLOT_H
#define GNUPLOT_H

#include <stddef.h>

#include "../plano/plano.h"
#include "../vetores/vetores.h"

int gnuplot_plotar_polinomios(const PlanoCartesiano *plano);
int gnuplot_plotar_pontos_2d(const Ponto2D *pontos, size_t quantidade);
int gnuplot_plotar_vetores_3d(Ponto3D ponto1, Ponto3D ponto2,
                              Ponto3D soma, Ponto3D subtracao);

#endif
