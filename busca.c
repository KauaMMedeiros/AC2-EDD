/*
 * busca.c - backtracking iterativo com pilha explicita
 *
 * A pilha 'caminho' guarda as posicoes do trajeto atual da entrada ate a
 * celula sob analise. Para cada celula no topo, o algoritmo tenta a
 * proxima direcao ainda nao testada (cima, direita, baixo, esquerda).
 * Quando todas as direcoes ja foram tentadas, faz POP (backtrack).
 *
 * - 'visitado' marca permanentemente celulas ja exploradas, evitando
 *   ciclos. Em backtracking puro de busca de caminho em grafo nao
 *   ponderado, uma celula que entrou em beco morto nao precisa ser
 *   reexplorada por outro ramo.
 * - 'prox_dir' guarda, para cada celula da pilha, qual e' a proxima
 *   direcao a testar (0..4). Quando chega em 4, da pop.
 *
 * Observacao: como a pilha guarda apenas Posicao (mesma TAD usada para
 * registrar o caminho final), o estado de 'proxima direcao por celula'
 * fica num array paralelo indexado pela posicao no mapa.
 */
#include "busca.h"
#include <string.h>

/* Direcoes: 0 = cima, 1 = direita, 2 = baixo, 3 = esquerda */
static const int DL[4] = { -1,  0,  1,  0 };
static const int DC[4] = {  0,  1,  0, -1 };

int busca_backtracking(const Labirinto *lab, PilhaPos *caminho) {
    static int visitado[MAX_TAM];
    static int prox_dir[MAX_TAM];

    int total = lab->linhas * lab->colunas;
    memset(visitado, 0, sizeof(int) * total);
    memset(prox_dir, 0, sizeof(int) * total);

    pilha_pos_criar(caminho);

    Posicao ini = lab->inicio;
    visitado[ini.linha * lab->colunas + ini.coluna] = 1;
    if (!pilha_pos_inserir(caminho, ini)) return 0;

    while (!pilha_pos_vazia(caminho)) {
        Posicao topo;
        pilha_pos_topo(caminho, &topo);

        /* chegou na saida: caminho completo na pilha */
        if (topo.linha == lab->saida.linha && topo.coluna == lab->saida.coluna) {
            return 1;
        }

        int idx_topo = topo.linha * lab->colunas + topo.coluna;
        int avancou  = 0;

        while (prox_dir[idx_topo] < 4) {
            int d  = prox_dir[idx_topo]++;
            int nl = topo.linha  + DL[d];
            int nc = topo.coluna + DC[d];

            if (nl < 0 || nl >= lab->linhas || nc < 0 || nc >= lab->colunas) continue;
            if (!labirinto_transitavel(lab, nl, nc))                          continue;

            int idx_n = nl * lab->colunas + nc;
            if (visitado[idx_n]) continue;

            /* avancar para o vizinho */
            visitado[idx_n] = 1;
            prox_dir[idx_n] = 0;
            Posicao novo;
            novo.linha  = nl;
            novo.coluna = nc;
            if (!pilha_pos_inserir(caminho, novo)) return 0; /* overflow: falha */
            avancou = 1;
            break;
        }

        if (!avancou) {
            /* nenhuma direcao viavel a partir do topo: desempilha (backtrack) */
            Posicao descartada;
            pilha_pos_remover(caminho, &descartada);
        }
    }

    return 0; /* exauriu o espaco de busca sem achar saida */
}
