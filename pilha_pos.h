/*
 * pilha_pos.h - pilha estatica de Posicao
 *
 * Adaptacao da TAD Pilha vista em sala (originalmente com elem_t = char,
 * tamanho fixo 50). Aqui o tipo de elemento e' Posicao e o tamanho maximo
 * acompanha o maior labirinto possivel (MAX_TAM = 1600), suficiente para
 * armazenar tanto a pilha do backtracking quanto o caminho final.
 */
#ifndef PILHA_POS_H
#define PILHA_POS_H

#include "labirinto.h"

typedef struct {
    Posicao item[MAX_TAM];
    int     topo;             /* -1 quando vazia */
} PilhaPos;

/* Inicializa a pilha vazia. */
void pilha_pos_criar(PilhaPos *p);

/* 1 se vazia, 0 caso contrario. */
int  pilha_pos_vazia(const PilhaPos *p);

/* 1 se cheia, 0 caso contrario. */
int  pilha_pos_cheia(const PilhaPos *p);

/* Empilha 'pos'. Retorna 1 em sucesso, 0 se a pilha estiver cheia. */
int  pilha_pos_inserir(PilhaPos *p, Posicao pos);

/* Desempilha o topo. Se 'fora' nao for NULL, escreve la o elemento removido.
   Retorna 1 em sucesso, 0 se a pilha estiver vazia. */
int  pilha_pos_remover(PilhaPos *p, Posicao *fora);

/* Le o topo sem remover. Retorna 1 em sucesso, 0 se vazia. */
int  pilha_pos_topo(const PilhaPos *p, Posicao *fora);

/* Numero de elementos atualmente na pilha. */
int  pilha_pos_tamanho(const PilhaPos *p);

/* Acesso ao i-esimo elemento contado a partir da BASE.
   indice = 0       => elemento mais antigo (base)
   indice = N - 1   => elemento mais recente (topo)
   Util para iterar sobre o caminho da entrada ate a saida.
   Retorna 1 em sucesso, 0 se 'indice' for invalido. */
int  pilha_pos_em(const PilhaPos *p, int indice, Posicao *fora);

#endif
