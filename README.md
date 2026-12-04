# Graficos e vetores em C com Gnuplot

Aplicacao de terminal em C para desenhar graficos cartesianos 2D e visualizar
operacoes com vetores 3D. Os graficos sao enviados ao Gnuplot, que abre uma
janela interativa.

## Opcoes

1. **Funcoes polinomiais 2D:** escolha quantas funcoes desenhar, o intervalo de
   `x`, a quantidade de amostras e o grau e os coeficientes de cada polinomio.
   Os coeficientes sao informados em ordem crescente: primeiro o termo
   independente, depois o de `x`, `x^2` e assim por diante. Exemplo: `1 + 2x +
   3x^2` recebe os coeficientes `1`, `2`, `3`.
2. **Pontos 2D:** informe quantos pontos `(x, y)` deseja plotar.
3. **Vetores 3D:** informe dois vetores para visualizar os vetores originais,
   a soma e a subtracao.
0. **Sair.**

O numero de funcoes e pontos nao tem um limite fixo no programa: eles sao
alocados dinamicamente e, portanto, limitados pela memoria disponivel. Nenhum
programa consegue criar uma quantidade literalmente infinita.

## Dependencias

- GCC ou outro compilador C11
- Gnuplot instalado e acessivel pelo comando `gnuplot`
- Uma interface grafica suportada pelo Gnuplot para abrir as janelas

## Compilar

Na raiz do repositorio:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic pontos.c \
  bibliotecas/plano/plano.c \
  bibliotecas/vetores/vetores.c \
  bibliotecas/gnuplot/gnuplot.c \
  -o graficos
```

No Windows com GCC, o executavel gerado pode ser iniciado com `graficos.exe`.
No Linux/macOS, use `./graficos`.

## Organizacao

- `pontos.c`: menu e entrada numerica.
- `bibliotecas/plano/`: estrutura do plano e avaliacao de polinomios.
- `bibliotecas/vetores/`: tipos de pontos e operacoes vetoriais.
- `bibliotecas/gnuplot/`: geracao dos comandos e dados dos graficos.

O programa nao solicita textos ao usuario; todas as entradas sao numericas.
Ponteiros sao usados internamente para alocar quantidades variaveis de curvas e
pontos e para enviar os dados ao Gnuplot. Em C, esses usos sao necessarios para
suportar memoria dinamica e o pipe do Gnuplot.
