#define _POSIX_C_SOURCE 200809L
#include "gnuplot.h"

#include <math.h>
#include <stdio.h>

#ifdef _WIN32
#define ABRIR_PIPE(comando, modo) _popen((comando), (modo))
#define FECHAR_PIPE(pipe) _pclose(pipe)
#else
#define ABRIR_PIPE(comando, modo) popen((comando), (modo))
#define FECHAR_PIPE(pipe) pclose(pipe)
#endif

static FILE *abrir_gnuplot(void) {
    FILE *gnuplot = ABRIR_PIPE("gnuplot -persist", "w");
    if (gnuplot == NULL) {
        puts("Nao foi possivel iniciar o Gnuplot. Verifique a instalacao.");
    }
    return gnuplot;
}

static int finalizar_gnuplot(FILE *gnuplot) {
    if (fflush(gnuplot) != 0) {
        puts("Falha ao enviar os dados para o Gnuplot.");
        (void)FECHAR_PIPE(gnuplot);
        return 0;
    }
    if (FECHAR_PIPE(gnuplot) != 0) {
        puts("O Gnuplot terminou com erro. Verifique se esta instalado.");
        return 0;
    }
    return 1;
}

int gnuplot_plotar_polinomios(const PlanoCartesiano *plano) {
    if (plano == NULL || plano->curvas == NULL || plano->quantidade == 0 ||
        plano->amostras < 2 || !isfinite(plano->x_min) ||
        !isfinite(plano->x_max) || plano->x_min >= plano->x_max ||
        !isfinite(plano->x_max - plano->x_min)) {
        puts("Configuracao do grafico invalida.");
        return 0;
    }

    FILE *gnuplot = abrir_gnuplot();
    if (gnuplot == NULL) {
        return 0;
    }

    fprintf(gnuplot,
            "set title 'Funcoes polinomiais no plano cartesiano'\n"
            "set xlabel 'x'\n"
            "set ylabel 'y'\n"
            "set grid\n"
            "set xzeroaxis\n"
            "set yzeroaxis\n"
            "set xrange [%.17g:%.17g]\n"
            "set key outside\n"
            "plot ",
            plano->x_min, plano->x_max);

    for (size_t i = 0; i < plano->quantidade; ++i) {
        fprintf(gnuplot, "'-' using 1:2 with lines lw 2 title 'Funcao %zu'%s",
                i + 1, i + 1 == plano->quantidade ? "\n" : ", ");
    }

    for (size_t curva = 0; curva < plano->quantidade; ++curva) {
        for (size_t i = 0; i < plano->amostras; ++i) {
            double fracao = (double)i / (double)(plano->amostras - 1);
            double x = plano->x_min + (plano->x_max - plano->x_min) * fracao;
            double y = plano_avaliar(&plano->curvas[curva], x);
            if (!isfinite(y)) {
                fprintf(gnuplot, "NaN NaN\n");
            } else {
                fprintf(gnuplot, "%.17g %.17g\n", x, y);
            }
        }
        fputs("e\n", gnuplot);
    }

    return finalizar_gnuplot(gnuplot);
}

int gnuplot_plotar_pontos_2d(const Ponto2D *pontos, size_t quantidade) {
    if (pontos == NULL || quantidade == 0) {
        puts("Nao ha pontos para plotar.");
        return 0;
    }

    FILE *gnuplot = abrir_gnuplot();
    if (gnuplot == NULL) {
        return 0;
    }

    fputs("set title 'Pontos no plano cartesiano'\n"
          "set xlabel 'x'\n"
          "set ylabel 'y'\n"
          "set grid\n"
          "set xzeroaxis\n"
          "set yzeroaxis\n"
          "set autoscale\n"
          "plot '-' using 1:2 with points pt 7 ps 1.5 title 'Pontos'\n",
          gnuplot);
    for (size_t i = 0; i < quantidade; ++i) {
        fprintf(gnuplot, "%.17g %.17g\n", pontos[i].x, pontos[i].y);
    }
    fputs("e\n", gnuplot);

    return finalizar_gnuplot(gnuplot);
}

int gnuplot_plotar_vetores_3d(Ponto3D ponto1, Ponto3D ponto2,
                              Ponto3D soma, Ponto3D subtracao) {
    FILE *gnuplot = abrir_gnuplot();
    if (gnuplot == NULL) {
        return 0;
    }

    fputs("set title 'Operacoes com vetores 3D'\n"
          "set xlabel 'X'\n"
          "set ylabel 'Y'\n"
          "set zlabel 'Z'\n"
          "set grid\n"
          "set zeroaxis\n"
          "splot '-' using 1:2:3:4:5:6 with vectors lw 2 "
          "title 'Vetores', "
          "'-' using 1:2:3 with lines dt 2 lw 1.5 lc rgb 'gray' "
          "title 'Soma vetorial', "
          "'-' using 1:2:3 with points pt 7 ps 1.5 lc rgb 'red' "
          "notitle, "
          "'-' using 1:2:3:4 with labels offset char 1,1 notitle\n",
          gnuplot);

    fprintf(gnuplot, "0 0 0 %.17g %.17g %.17g\n", ponto1.x, ponto1.y,
            ponto1.z);
    fprintf(gnuplot, "0 0 0 %.17g %.17g %.17g\n", ponto2.x, ponto2.y,
            ponto2.z);
    fprintf(gnuplot, "0 0 0 %.17g %.17g %.17g\n", soma.x, soma.y, soma.z);
    fprintf(gnuplot, "0 0 0 %.17g %.17g %.17g\n", subtracao.x, subtracao.y,
            subtracao.z);
    fputs("e\n", gnuplot);

    fprintf(gnuplot, "%.17g %.17g %.17g\n", ponto1.x, ponto1.y, ponto1.z);
    fprintf(gnuplot, "%.17g %.17g %.17g\n", soma.x, soma.y, soma.z);
    fprintf(gnuplot, "%.17g %.17g %.17g\n", ponto2.x, ponto2.y, ponto2.z);
    fputs("e\n", gnuplot);

    fprintf(gnuplot, "%.17g %.17g %.17g\n", ponto1.x, ponto1.y, ponto1.z);
    fprintf(gnuplot, "%.17g %.17g %.17g\n", ponto2.x, ponto2.y, ponto2.z);
    fprintf(gnuplot, "%.17g %.17g %.17g\n", soma.x, soma.y, soma.z);
    fprintf(gnuplot, "%.17g %.17g %.17g\n", subtracao.x, subtracao.y,
            subtracao.z);
    fputs("e\n", gnuplot);

    fprintf(gnuplot, "%.17g %.17g %.17g \"P1\"\n", ponto1.x, ponto1.y,
            ponto1.z);
    fprintf(gnuplot, "%.17g %.17g %.17g \"P2\"\n", ponto2.x, ponto2.y,
            ponto2.z);
    fprintf(gnuplot, "%.17g %.17g %.17g \"Soma\"\n", soma.x, soma.y, soma.z);
    fprintf(gnuplot, "%.17g %.17g %.17g \"Sub\"\n", subtracao.x, subtracao.y,
            subtracao.z);
    fputs("e\n", gnuplot);

    return finalizar_gnuplot(gnuplot);
}
