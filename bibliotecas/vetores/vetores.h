#ifndef VETORES_H
#define VETORES_H

typedef struct {
    double x;
    double y;
} Ponto2D;

typedef struct {
    double x;
    double y;
    double z;
} Ponto3D;

Ponto3D vetores_somar(Ponto3D primeiro, Ponto3D segundo);
Ponto3D vetores_subtrair(Ponto3D primeiro, Ponto3D segundo);

#endif
