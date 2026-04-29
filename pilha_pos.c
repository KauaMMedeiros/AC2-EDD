/*
 * pilha_pos.c - implementacao da pilha estatica de Posicao
 */
#include "pilha_pos.h"

void pilha_pos_criar(PilhaPos *p) {
    p->topo = -1;
}

int pilha_pos_vazia(const PilhaPos *p) {
    return p->topo == -1;
}

int pilha_pos_cheia(const PilhaPos *p) {
    return p->topo == MAX_TAM - 1;
}

int pilha_pos_inserir(PilhaPos *p, Posicao pos) {
    if (pilha_pos_cheia(p)) return 0;
    p->item[++p->topo] = pos;
    return 1;
}

int pilha_pos_remover(PilhaPos *p, Posicao *fora) {
    if (pilha_pos_vazia(p)) return 0;
    if (fora) *fora = p->item[p->topo];
    p->topo--;
    return 1;
}

int pilha_pos_topo(const PilhaPos *p, Posicao *fora) {
    if (pilha_pos_vazia(p)) return 0;
    if (fora) *fora = p->item[p->topo];
    return 1;
}

int pilha_pos_tamanho(const PilhaPos *p) {
    return p->topo + 1;
}

int pilha_pos_em(const PilhaPos *p, int indice, Posicao *fora) {
    if (indice < 0 || indice > p->topo) return 0;
    if (fora) *fora = p->item[indice];
    return 1;
}
