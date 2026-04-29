/*
 * labirinto.c - carga, manipulacao e exibicao do mapa
 */
#ifndef _WIN32
    #define _XOPEN_SOURCE 500   /* habilita usleep() em sistemas POSIX */
#endif

#include "labirinto.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

/* Tenta extrair as dimensoes 'LxC' (ou 'LXC') do cabecalho.
   Aceita espacos antes/depois dos numeros e do separador. */
static int parse_dimensoes(const char *linha, int *L, int *C) {
    int l, c;
    char x;
    if (sscanf(linha, "%d %c %d", &l, &x, &c) == 3) {
        if (x == 'x' || x == 'X') {
            *L = l;
            *C = c;
            return 1;
        }
    }
    return 0;
}

int labirinto_carregar(Labirinto *lab, const char *caminho_arquivo) {
    FILE *f = fopen(caminho_arquivo, "r");
    if (!f) {
        fprintf(stderr, "Erro: nao foi possivel abrir o arquivo '%s'.\n", caminho_arquivo);
        return 0;
    }

    char linha[256];

    /* le cabecalho 'LxC' */
    if (!fgets(linha, sizeof(linha), f)) {
        fprintf(stderr, "Erro: arquivo vazio.\n");
        fclose(f);
        return 0;
    }

    int L, C;
    if (!parse_dimensoes(linha, &L, &C)) {
        fprintf(stderr, "Erro: cabecalho invalido. Esperado formato 'LxC'.\n");
        fclose(f);
        return 0;
    }

    if (L <= 0 || C <= 0 || L > MAX_DIM || C > MAX_DIM) {
        fprintf(stderr, "Erro: dimensoes %dx%d fora do limite (maximo %dx%d).\n",
                L, C, MAX_DIM, MAX_DIM);
        fclose(f);
        return 0;
    }

    lab->linhas  = L;
    lab->colunas = C;
    lab->inicio.linha  = -1;
    lab->inicio.coluna = -1;
    lab->saida.linha   = -1;
    lab->saida.coluna  = -1;

    /* preenche com corredor por padrao (linhas curtas serao completadas) */
    for (int i = 0; i < L * C; i++) lab->celula[i] = CORREDOR;

    for (int i = 0; i < L; i++) {
        if (!fgets(linha, sizeof(linha), f)) {
            fprintf(stderr, "Erro: arquivo terminou antes de ler todas as %d linhas.\n", L);
            fclose(f);
            return 0;
        }

        /* remove \r e \n no fim da linha */
        size_t len = strlen(linha);
        while (len > 0 && (linha[len-1] == '\n' || linha[len-1] == '\r')) {
            linha[--len] = '\0';
        }

        for (int j = 0; j < C; j++) {
            char ch = (j < (int) len) ? linha[j] : CORREDOR;

            switch (ch) {
                case PAREDE:
                case CORREDOR:
                case TESOURO:
                case ARMADILHA:
                    lab->celula[i * C + j] = ch;
                    break;

                case PERSONAGEM:
                    if (lab->inicio.linha != -1) {
                        fprintf(stderr, "Erro: existe mais de um 'P' no mapa.\n");
                        fclose(f);
                        return 0;
                    }
                    /* P vira corredor no mapa; a posicao inicial e' guardada a parte */
                    lab->celula[i * C + j] = CORREDOR;
                    lab->inicio.linha  = i;
                    lab->inicio.coluna = j;
                    break;

                case SAIDA:
                    if (lab->saida.linha != -1) {
                        fprintf(stderr, "Erro: existe mais de uma 'S' no mapa.\n");
                        fclose(f);
                        return 0;
                    }
                    lab->celula[i * C + j] = SAIDA;
                    lab->saida.linha  = i;
                    lab->saida.coluna = j;
                    break;

                default:
                    /* caracteres desconhecidos sao tratados como corredor */
                    lab->celula[i * C + j] = CORREDOR;
            }
        }
    }
    fclose(f);

    if (lab->inicio.linha == -1) {
        fprintf(stderr, "Erro: o mapa nao possui ponto de inicio 'P'.\n");
        return 0;
    }
    if (lab->saida.linha == -1) {
        fprintf(stderr, "Erro: o mapa nao possui saida 'S'.\n");
        return 0;
    }
    return 1;
}

char labirinto_get(const Labirinto *lab, int l, int c) {
    if (l < 0 || l >= lab->linhas || c < 0 || c >= lab->colunas) {
        return PAREDE;
    }
    return lab->celula[l * lab->colunas + c];
}

void labirinto_set(Labirinto *lab, int l, int c, char ch) {
    if (l < 0 || l >= lab->linhas || c < 0 || c >= lab->colunas) {
        return;
    }
    lab->celula[l * lab->colunas + c] = ch;
}

int labirinto_transitavel(const Labirinto *lab, int l, int c) {
    return labirinto_get(lab, l, c) != PAREDE;
}

void labirinto_exibir(const Labirinto *lab, Posicao atual) {
    for (int i = 0; i < lab->linhas; i++) {
        for (int j = 0; j < lab->colunas; j++) {
            if (atual.linha == i && atual.coluna == j) {
                putchar(PERSONAGEM);
            } else {
                putchar(lab->celula[i * lab->colunas + j]);
            }
        }
        putchar('\n');
    }
}

void labirinto_clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void labirinto_delay(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}
