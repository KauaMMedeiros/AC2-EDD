/*
 * busca.h - busca de caminho por backtracking iterativo
 */
#ifndef BUSCA_H
#define BUSCA_H

#include "labirinto.h"
#include "pilha_pos.h"

/* Procura um caminho de lab->inicio ate lab->saida usando backtracking
   iterativo com pilha explicita.
   Em sucesso, preenche 'caminho' com as posicoes do trajeto na ordem
   da entrada para a saida (base = inicio, topo = saida) e retorna 1.
   Retorna 0 se nao existir caminho ou se ocorrer overflow da pilha.
   A funcao NAO modifica 'lab'. */
int busca_backtracking(const Labirinto *lab, PilhaPos *caminho);

#endif
