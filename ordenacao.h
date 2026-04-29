/*
 * ordenacao.h - algoritmo de ordenacao separado (Insertion Sort)
 *
 * Embora a mochila ja seja ordenada por construcao (insercao ordenada),
 * o enunciado lista 'Algoritmo de Ordenacao' como estrutura obrigatoria.
 * Este modulo isola um insertion sort generico sobre array de Tesouro,
 * usado na geracao do relatorio final consolidado.
 */
#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "mochila.h"

/* Insertion Sort sobre v[0..n-1], ordenando por valor crescente.
   Estavel. Complexidade O(n^2) no pior caso, O(n) no melhor. */
void insertion_sort_tesouros(Tesouro *v, int n);

#endif
