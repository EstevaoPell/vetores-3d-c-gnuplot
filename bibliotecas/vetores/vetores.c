#include "vetores.h"

Ponto3D vetores_somar(Ponto3D primeiro, Ponto3D segundo) {
    Ponto3D resultado = {
        primeiro.x + segundo.x,
        primeiro.y + segundo.y,
        primeiro.z + segundo.z
    };
    return resultado;
}

Ponto3D vetores_subtrair(Ponto3D primeiro, Ponto3D segundo) {
    Ponto3D resultado = {
        primeiro.x - segundo.x,
        primeiro.y - segundo.y,
        primeiro.z - segundo.z
    };
    return resultado;
}
