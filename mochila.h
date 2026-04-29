/*
 * mochila.h - lista duplamente encadeada ordenada de tesouros
 *
 * A mochila e' uma adaptacao da estrutura de lista dupla vista em sala
 * (lista.h / lista.c), com elem_t = Tesouro. Mantida sempre ordenada
 * em ordem crescente de valor, garantindo que a primeira posicao
 * seja sempre o tesouro de menor valor — exatamente o que a
 * 'Estrategia de Maximizacao' do enunciado exige.
 */
#ifndef MOCHILA_H
#define MOCHILA_H

typedef struct {
    int id;     /* ordem cronologica em que o tesouro foi coletado */
    int valor;  /* valor sorteado, no intervalo 1..100 */
} Tesouro;

typedef struct no_mochila {
    Tesouro             info;
    struct no_mochila  *prox;
    struct no_mochila  *ant;
} NoMochila;

typedef struct {
    NoMochila *cabeca;
    NoMochila *cauda;
    int        tamanho;
} Mochila;

/* Inicializa a mochila vazia. */
void mochila_criar(Mochila *m);

/* 1 se vazia, 0 caso contrario. */
int  mochila_vazia(const Mochila *m);

/* Numero de tesouros na mochila. */
int  mochila_tamanho(const Mochila *m);

/* Soma dos valores de todos os tesouros na mochila. */
int  mochila_valor_total(const Mochila *m);

/* Insere um tesouro mantendo a ordem crescente por valor.
   Tesouros com mesmo valor mantem ordem de insercao (ordenacao estavel). */
void mochila_inserir(Mochila *m, Tesouro t);

/* Remove o primeiro elemento (menor valor). Acionado ao cair em armadilha.
   Em sucesso, escreve o tesouro removido em 'fora' (se nao-NULL) e retorna 1.
   Retorna 0 se a mochila estiver vazia. */
int  mochila_remover_inicio(Mochila *m, Tesouro *fora);

/* Imprime o conteudo da mochila em uma linha (sem quebra final). */
void mochila_exibir(const Mochila *m);

/* Copia todos os tesouros para um array (sem alocar). 'tamanho_array' deve
   ser >= mochila_tamanho(m). Retorna a quantidade efetivamente copiada. */
int  mochila_para_array(const Mochila *m, Tesouro *destino, int tamanho_array);

/* Libera todos os nos da mochila e reinicia o estado. */
void mochila_liberar(Mochila *m);

#endif
