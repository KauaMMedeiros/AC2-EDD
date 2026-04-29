/*
 * main.c - O Labirinto de Dados
 *
 * Fluxo:
 *   1. Carrega o labirinto a partir de um arquivo .txt
 *   2. Executa o backtracking (busca silenciosa) ate achar a saida
 *   3. Percorre o caminho encontrado com delay de 100ms,
 *      coletando tesouros (sorteio 1..100) e processando armadilhas
 *   4. Imprime resumo, gera relatorio ordenado (insertion sort)
 *      e grava 'solucao.txt' com o caminho marcado por '.'
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "labirinto.h"
#include "pilha_pos.h"
#include "mochila.h"
#include "ordenacao.h"
#include "busca.h"

#define DELAY_MS         100
#define DELAY_INICIAL_MS 800
#define ARQUIVO_SAIDA    "solucao.txt"

static int gerar_valor_tesouro(void) {
    return (rand() % 100) + 1;   /* 1..100 conforme enunciado */
}

static void exibir_quadro(const Labirinto *lab, Posicao atual,
                          const Mochila *m, int passo, int total_passos) {
    labirinto_clear_screen();
    printf("=== O Labirinto de Dados ===\n");
    printf("Passo %d / %d\n\n", passo, total_passos);
    labirinto_exibir(lab, atual);
    printf("\nMochila (%d itens, total = %d moedas): ",
           mochila_tamanho(m), mochila_valor_total(m));
    mochila_exibir(m);
    printf("\n");
}

/* Grava o mapa original com o caminho marcado em '.' (preserva 'S' e marca
   o ponto inicial como 'P'). */
static int gravar_solucao(const Labirinto *lab_original, const PilhaPos *caminho,
                          const char *nome_arquivo) {
    Labirinto saida = *lab_original;   /* copia por valor (struct contem array embutido) */

    int n = pilha_pos_tamanho(caminho);
    for (int i = 0; i < n; i++) {
        Posicao p;
        pilha_pos_em(caminho, i, &p);
        char c = labirinto_get(&saida, p.linha, p.coluna);
        if (c == SAIDA) continue;     /* mantem o 'S' */
        labirinto_set(&saida, p.linha, p.coluna, CAMINHO);
    }
    /* marca explicitamente a posicao inicial */
    labirinto_set(&saida,
                  lab_original->inicio.linha,
                  lab_original->inicio.coluna,
                  PERSONAGEM);

    FILE *f = fopen(nome_arquivo, "w");
    if (!f) {
        fprintf(stderr, "Erro: nao foi possivel criar '%s'.\n", nome_arquivo);
        return 0;
    }
    fprintf(f, "%dx%d\n", saida.linhas, saida.colunas);
    for (int i = 0; i < saida.linhas; i++) {
        for (int j = 0; j < saida.colunas; j++) {
            fputc(saida.celula[i * saida.colunas + j], f);
        }
        fputc('\n', f);
    }
    fclose(f);
    return 1;
}

int main(int argc, char *argv[]) {
    char nome_entrada[256];

    if (argc >= 2) {
        strncpy(nome_entrada, argv[1], sizeof(nome_entrada) - 1);
        nome_entrada[sizeof(nome_entrada) - 1] = '\0';
    } else {
        printf("Informe o caminho do arquivo do labirinto: ");
        if (!fgets(nome_entrada, sizeof(nome_entrada), stdin)) {
            return 1;
        }
        size_t l = strlen(nome_entrada);
        while (l > 0 && (nome_entrada[l-1] == '\n' || nome_entrada[l-1] == '\r')) {
            nome_entrada[--l] = '\0';
        }
    }

    Labirinto lab;
    if (!labirinto_carregar(&lab, nome_entrada)) {
        return 1;
    }

    /* Snapshot do mapa antes de a execucao 'consumir' tesouros e armadilhas.
       Sera usado para gerar o arquivo de solucao com o caminho marcado. */
    Labirinto lab_original = lab;

    srand((unsigned) time(NULL));

    PilhaPos caminho;
    printf("Buscando caminho ate a saida...\n");
    if (!busca_backtracking(&lab, &caminho)) {
        fprintf(stderr, "Nao existe caminho da entrada ate a saida.\n");
        return 1;
    }

    int total_passos = pilha_pos_tamanho(&caminho);
    printf("Caminho encontrado com %d passos. Iniciando travessia...\n", total_passos);
    labirinto_delay(DELAY_INICIAL_MS);

    /* === Execucao visual da travessia === */
    Mochila mochila;
    mochila_criar(&mochila);

    int armadilhas_acionadas = 0;
    int tesouros_coletados   = 0;
    int proximo_id_tesouro   = 1;

    for (int i = 0; i < total_passos; i++) {
        Posicao p;
        pilha_pos_em(&caminho, i, &p);

        char c = labirinto_get(&lab, p.linha, p.coluna);

        if (c == TESOURO) {
            Tesouro t;
            t.id    = proximo_id_tesouro++;
            t.valor = gerar_valor_tesouro();
            mochila_inserir(&mochila, t);
            tesouros_coletados++;
            labirinto_set(&lab, p.linha, p.coluna, CORREDOR);
            exibir_quadro(&lab, p, &mochila, i + 1, total_passos);
            printf(">> Tesouro coletado! Valor: %d moedas (id #%d)\n", t.valor, t.id);
        }
        else if (c == ARMADILHA) {
            Tesouro perdido;
            int removeu = mochila_remover_inicio(&mochila, &perdido);
            armadilhas_acionadas++;
            labirinto_set(&lab, p.linha, p.coluna, CORREDOR);
            exibir_quadro(&lab, p, &mochila, i + 1, total_passos);
            if (removeu) {
                printf(">> Armadilha! Tesouro perdido: %d moedas (id #%d)\n",
                       perdido.valor, perdido.id);
            } else {
                printf(">> Armadilha! Mochila vazia: nada a perder.\n");
            }
        }
        else {
            exibir_quadro(&lab, p, &mochila, i + 1, total_passos);
        }

        labirinto_delay(DELAY_MS);
    }

    /* === Resumo final === */
    printf("\n=== Saida alcancada! ===\n");
    printf("Passos totais         : %d\n", total_passos);
    printf("Tesouros coletados    : %d\n", tesouros_coletados);
    printf("Armadilhas acionadas  : %d\n", armadilhas_acionadas);
    printf("Itens restantes       : %d\n", mochila_tamanho(&mochila));
    printf("Valor total acumulado : %d moedas\n", mochila_valor_total(&mochila));
    printf("Conteudo final da mochila: ");
    mochila_exibir(&mochila);
    printf("\n");

    /* === Algoritmo de Ordenacao (Insertion Sort) ===
       Demonstracao explicita do algoritmo separado da estrutura de dados:
       copia os tesouros sobreviventes para um array e reordena por valor. */
    int n_final = mochila_tamanho(&mochila);
    if (n_final > 0) {
        Tesouro arr[MAX_TAM];
        int copiados = mochila_para_array(&mochila, arr, MAX_TAM);
        insertion_sort_tesouros(arr, copiados);
        printf("\nRelatorio ordenado (Insertion Sort, valor crescente):\n");
        for (int i = 0; i < copiados; i++) {
            printf("  #%-3d  valor = %3d moedas\n", arr[i].id, arr[i].valor);
        }
    }

    /* === Gravacao da solucao === */
    if (gravar_solucao(&lab_original, &caminho, ARQUIVO_SAIDA)) {
        printf("\nSolucao gravada em '%s' (caminho marcado com '.').\n", ARQUIVO_SAIDA);
    }

    mochila_liberar(&mochila);
    return 0;
}
