#include <assert.h>
#include <math.h>

#include "../bibliotecas/plano/plano.h"
#include "../bibliotecas/vetores/vetores.h"

int main(void) {
    PlanoCartesiano plano = {0};
    assert(plano_criar_curvas(&plano, 2));
    assert(plano_definir_grau(&plano, 0, 2));
    plano.curvas[0].coeficientes[0] = 1.0;
    plano.curvas[0].coeficientes[1] = 2.0;
    plano.curvas[0].coeficientes[2] = 3.0;
    assert(fabs(plano_avaliar(&plano.curvas[0], 2.0) - 17.0) < 1e-12);

    assert(plano_definir_grau(&plano, 1, 0));
    plano.curvas[1].coeficientes[0] = -4.5;
    assert(fabs(plano_avaliar(&plano.curvas[1], 100.0) + 4.5) < 1e-12);
    plano_liberar(&plano);
    assert(plano.curvas == NULL);

    Ponto3D primeiro = {1.0, -2.0, 3.0};
    Ponto3D segundo = {4.0, 5.0, -6.0};
    Ponto3D soma = vetores_somar(primeiro, segundo);
    Ponto3D diferenca = vetores_subtrair(primeiro, segundo);
    assert(soma.x == 5.0 && soma.y == 3.0 && soma.z == -3.0);
    assert(diferenca.x == -3.0 && diferenca.y == -7.0 &&
           diferenca.z == 9.0);

    return 0;
}
