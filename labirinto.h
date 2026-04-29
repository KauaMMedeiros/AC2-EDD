/*
 * labirinto.h - definicao do mapa, posicao e operacoes basicas
 *
 * O mapa e' representado por uma matriz unidimensional de chars de
 * tamanho maximo MAX_DIM x MAX_DIM, conforme requisito do enunciado.
 * O acesso e' feito via celula[linha * colunas + coluna].
 */
#ifndef LABIRINTO_H
#define LABIRINTO_H

#define MAX_DIM 40
#define MAX_TAM (MAX_DIM * MAX_DIM)

/* Caracteres do mapa */
#define PAREDE      '#'
#define CORREDOR    ' '
#define PERSONAGEM  'P'
#define TESOURO     'T'
#define ARMADILHA   'A'
#define SAIDA       'S'
#define CAMINHO     '.'   /* marca do caminho na solucao gravada */

typedef struct {
    int linha;
    int coluna;
} Posicao;

typedef struct {
    char    celula[MAX_TAM];   /* mapa 1D: celula[i * colunas + j] */
    int     linhas;
    int     colunas;
    Posicao inicio;            /* posicao do 'P' no arquivo */
    Posicao saida;             /* posicao do 'S' no arquivo */
} Labirinto;

/* Carrega o labirinto a partir de um arquivo .txt.
   O arquivo deve ter na primeira linha o cabecalho 'LxC' (ou 'LXC'),
   e nas linhas seguintes o mapa.
   Retorna 1 em sucesso; 0 em qualquer falha (arquivo nao encontrado,
   formato invalido, dimensoes fora do limite, ausencia de P ou S). */
int  labirinto_carregar(Labirinto *lab, const char *caminho_arquivo);

/* Retorna o caractere na posicao (l,c). Posicoes fora do mapa retornam PAREDE. */
char labirinto_get(const Labirinto *lab, int l, int c);

/* Define o caractere na posicao (l,c). Nao faz nada se fora dos limites. */
void labirinto_set(Labirinto *lab, int l, int c, char ch);

/* 1 se a celula (l,c) e' transitavel (qualquer coisa que nao seja parede e
   esteja dentro dos limites). */
int  labirinto_transitavel(const Labirinto *lab, int l, int c);

/* Imprime o mapa no console com o personagem desenhado em 'atual'.
   Se atual.linha < 0, nao desenha o personagem. */
void labirinto_exibir(const Labirinto *lab, Posicao atual);

/* Limpa a tela do console (cls no Windows, clear em sistemas unix-like). */
void labirinto_clear_screen(void);

/* Pausa a execucao por 'ms' milissegundos. */
void labirinto_delay(int ms);

#endif
