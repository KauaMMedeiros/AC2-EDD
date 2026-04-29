/*
 * mochila.c - implementacao da lista dupla ordenada de tesouros
 */
#include "mochila.h"
#include <stdio.h>
#include <stdlib.h>

void mochila_criar(Mochila *m) {
    m->cabeca  = NULL;
    m->cauda   = NULL;
    m->tamanho = 0;
}

int mochila_vazia(const Mochila *m) {
    return m->cabeca == NULL;
}

int mochila_tamanho(const Mochila *m) {
    return m->tamanho;
}

int mochila_valor_total(const Mochila *m) {
    int soma = 0;
    NoMochila *n = m->cabeca;
    while (n != NULL) {
        soma += n->info.valor;
        n = n->prox;
    }
    return soma;
}

void mochila_inserir(Mochila *m, Tesouro t) {
    NoMochila *novo = (NoMochila *) malloc(sizeof(NoMochila));
    if (!novo) {
        fprintf(stderr, "Erro: falha ao alocar memoria para tesouro.\n");
        exit(1);
    }
    novo->info = t;
    novo->prox = NULL;
    novo->ant  = NULL;

    /* Caso 1: mochila vazia */
    if (m->cabeca == NULL) {
        m->cabeca = novo;
        m->cauda  = novo;
        m->tamanho++;
        return;
    }

    /* Caso 2: insercao no inicio (novo e' estritamente menor que o primeiro) */
    if (t.valor < m->cabeca->info.valor) {
        novo->prox     = m->cabeca;
        m->cabeca->ant = novo;
        m->cabeca      = novo;
        m->tamanho++;
        return;
    }

    /* Caso 3: percorre ate achar a posicao correta.
       Para manter ordem estavel, inserimos APOS o ultimo no com valor <= t.valor. */
    NoMochila *aux = m->cabeca;
    while (aux->prox != NULL && aux->prox->info.valor <= t.valor) {
        aux = aux->prox;
    }

    /* insere depois de aux */
    novo->prox = aux->prox;
    novo->ant  = aux;
    if (aux->prox != NULL) {
        aux->prox->ant = novo;
    } else {
        m->cauda = novo;     /* aux era a cauda; novo passa a ser */
    }
    aux->prox = novo;
    m->tamanho++;
}

int mochila_remover_inicio(Mochila *m, Tesouro *fora) {
    if (mochila_vazia(m)) return 0;

    NoMochila *rem = m->cabeca;
    if (fora) *fora = rem->info;

    m->cabeca = rem->prox;
    if (m->cabeca != NULL) {
        m->cabeca->ant = NULL;
    } else {
        m->cauda = NULL;     /* removeu o ultimo elemento */
    }
    free(rem);
    m->tamanho--;
    return 1;
}

void mochila_exibir(const Mochila *m) {
    if (mochila_vazia(m)) {
        printf("[ vazia ]");
        return;
    }
    NoMochila *n = m->cabeca;
    printf("[ ");
    while (n != NULL) {
        printf("%d", n->info.valor);
        if (n->prox != NULL) printf(" -> ");
        n = n->prox;
    }
    printf(" ]");
}

int mochila_para_array(const Mochila *m, Tesouro *destino, int tamanho_array) {
    int i = 0;
    NoMochila *n = m->cabeca;
    while (n != NULL && i < tamanho_array) {
        destino[i++] = n->info;
        n = n->prox;
    }
    return i;
}

void mochila_liberar(Mochila *m) {
    NoMochila *n = m->cabeca;
    while (n != NULL) {
        NoMochila *prox = n->prox;
        free(n);
        n = prox;
    }
    m->cabeca  = NULL;
    m->cauda   = NULL;
    m->tamanho = 0;
}
