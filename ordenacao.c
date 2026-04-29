/*
 * ordenacao.c - implementacao do Insertion Sort sobre array de Tesouro
 */
#include "ordenacao.h"

void insertion_sort_tesouros(Tesouro *v, int n) {
    for (int i = 1; i < n; i++) {
        Tesouro chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j].valor > chave.valor) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}
