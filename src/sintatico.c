#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Terminais (tokens). A ordem é a mesma das COLUNAS da tabela LL(1).
 * Os nomes são os mesmos que o analisador léxico escreve no arquivo. */
typedef enum {
    TOKEN_ID, TOKEN_NUM, TOKEN_TEXTO, TOKEN_ATRIB,
    TOKEN_MAIOR, TOKEN_IGUAL, TOKEN_MAIS, TOKEN_MENOS, TOKEN_MULT, TOKEN_DIV,
    TOKEN_VIRGULA, TOKEN_ABRE_PAR, TOKEN_FECHA_PAR,
    TOKEN_SE, TOKEN_ENTAO, TOKEN_SENAO, TOKEN_FIM,
    TOKEN_FACA, TOKEN_ENQUANTO, TOKEN_LEIA, TOKEN_ESCREVA,
    TOKEN_EOF,      /* $ = fim da entrada */
    TOKEN_ERRO      /* token inválido do léxico */
} TipoToken;

#define NUM_TERMINAIS 22

/* Não-terminais. Começam em 100 para nunca serem confundidos com terminais na pilha. */
typedef enum {
    NT_P = 100, NT_C, NT_CLINHA, NT_COMANDO, NT_SENAO_OPC, NT_ITEM_ESCREVA,
    NT_CONDICAO, NT_OP_REL, NT_ESTAT, NT_ESTAT_LINHA, NT_TERMO, NT_TERMO_LINHA,
    NT_FATOR
} NaoTerminal;

#define NUM_NAO_TERMINAIS 13

/* Nomes dos não-terminais para impressão do passo a passo */
char *nome_nao_terminal[NUM_NAO_TERMINAIS] = {
    "P", "C", "CLinha", "Comando", "SenaoOpc", "ItemEscreva",
    "Condicao", "OpRel", "EStat", "EStatLinha", "Termo", "TermoLinha", "Fator"
};

/* Nome de cada token como o léxico escreve no arquivo */
char *nome_token[NUM_TERMINAIS] = {
    "TOKEN_ID", "TOKEN_NUM", "TOKEN_TEXTO", "TOKEN_ATRIB",
    "TOKEN_MAIOR", "TOKEN_IGUAL", "TOKEN_MAIS", "TOKEN_MENOS", "TOKEN_MULT", "TOKEN_DIV",
    "TOKEN_VIRGULA", "TOKEN_ABRE_PAR", "TOKEN_FECHA_PAR",
    "TOKEN_SE", "TOKEN_ENTAO", "TOKEN_SENAO", "TOKEN_FIM",
    "TOKEN_FACA", "TOKEN_ENQUANTO", "TOKEN_LEIA", "TOKEN_ESCREVA",
    "TOKEN_EOF"
};

/* Descrição legível dos terminais */
char *descricao_terminal[NUM_TERMINAIS] = {
    "identificador", "número", "texto", "':='",
    "'>'", "'='", "'+'", "'-'", "'*'", "'/'",
    "','", "'('", "')'",
    "'SE'", "'ENTÃO'", "'SENÃO'", "'FIM'",
    "'FAÇA'", "'ENQUANTO'", "'LEIA'", "'ESCREVA'",
    "$"
};

/* Descrição do que era esperado para mensagens de erro */
char *descricao_esperado[NUM_NAO_TERMINAIS] = {
    "um comando",                           /* P */
    "',' ou o fim do bloco",                /* C */
    "um comando",                           /* CLinha */
    "um comando",                           /* Comando */
    "'SENÃO' ou 'FIM'",                     /* SenaoOpc */
    "um texto ou uma expressão",            /* ItemEscreva */
    "uma condição",                         /* Condicao */
    "'>' ou '='",                           /* OpRel */
    "uma expressão",                        /* EStat */
    "um operador ou o fim da expressão",    /* EStatLinha */
    "uma expressão",                        /* Termo */
    "um operador ou o fim da expressão",    /* TermoLinha */
    "identificador, número ou '('"          /* Fator */
};

/* ----------------------------------------------------------------------------
 *    PRODUÇÕES DA GRAMÁTICA (1 a 28)
 * ---------------------------------------------------------------------------- */

typedef struct {
    int tam;
    int dir[6];
} Producao;

Producao producoes[29] = {
    /* 0 não é usada */ { 0, {0} },
    /*  1 */ { 2, { NT_COMANDO, NT_C } },
    /*  2 */ { 2, { TOKEN_VIRGULA, NT_CLINHA } },
    /*  3 */ { 0, { 0 } },
    /*  4 */ { 2, { NT_COMANDO, NT_C } },
    /*  5 */ { 0, { 0 } },
    /*  6 */ { 3, { TOKEN_ID, TOKEN_ATRIB, NT_ESTAT } },
    /*  7 */ { 6, { TOKEN_SE, NT_CONDICAO, TOKEN_ENTAO, NT_P, NT_SENAO_OPC, TOKEN_FIM } },
    /*  8 */ { 4, { TOKEN_FACA, NT_P, TOKEN_ENQUANTO, NT_CONDICAO } },
    /*  9 */ { 2, { TOKEN_LEIA, TOKEN_ID } },
    /* 10 */ { 2, { TOKEN_ESCREVA, NT_ITEM_ESCREVA } },
    /* 11 */ { 2, { TOKEN_SENAO, NT_P } },
    /* 12 */ { 0, { 0 } },
    /* 13 */ { 1, { TOKEN_TEXTO } },
    /* 14 */ { 1, { NT_ESTAT } },
    /* 15 */ { 3, { NT_ESTAT, NT_OP_REL, NT_ESTAT } },
    /* 16 */ { 1, { TOKEN_MAIOR } },
    /* 17 */ { 1, { TOKEN_IGUAL } },
    /* 18 */ { 2, { NT_TERMO, NT_ESTAT_LINHA } },
    /* 19 */ { 3, { TOKEN_MAIS, NT_TERMO, NT_ESTAT_LINHA } },
    /* 20 */ { 3, { TOKEN_MENOS, NT_TERMO, NT_ESTAT_LINHA } },
    /* 21 */ { 0, { 0 } },
    /* 22 */ { 2, { NT_FATOR, NT_TERMO_LINHA } },
    /* 23 */ { 3, { TOKEN_MULT, NT_FATOR, NT_TERMO_LINHA } },
    /* 24 */ { 3, { TOKEN_DIV, NT_FATOR, NT_TERMO_LINHA } },
    /* 25 */ { 0, { 0 } },
    /* 26 */ { 1, { TOKEN_ID } },
    /* 27 */ { 1, { TOKEN_NUM } },
    /* 28 */ { 3, { TOKEN_ABRE_PAR, NT_ESTAT, TOKEN_FECHA_PAR } }
};

/* ----------------------------------------------------------------------------
 * TABELA LL(1)
 * ---------------------------------------------------------------------------- */

#define SAI -1
#define VAR -2

int tabela[NUM_NAO_TERMINAIS][NUM_TERMINAIS] = {
    /* colunas:       id   num texto   :=    >    =    +    -    *    /    ,    (    )   se entao senao fim faca enq leia escr $ */
    /* P           */ {   1, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR,   1, VAR, SAI, SAI,   1, SAI,   1,   1, SAI },
    /* C           */ { VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR,   2, VAR, VAR, VAR, VAR,   3,   3, VAR,   3, VAR, VAR,   3 },
    /* CLinha      */ {   4, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR,   4, VAR,   5,   5,   4,   5,   4,   4,   5 },
    /* Comando     */ {   6, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, SAI, VAR, VAR,   7, VAR, SAI, SAI,   8, SAI,   9,  10, SAI },
    /* SenaoOpc    */ { VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR,  11,  12, VAR, VAR, VAR, VAR, SAI },
    /* ItemEscreva */ {  14,  14,  13, VAR, VAR, VAR, VAR, VAR, VAR, VAR, SAI,  14, VAR, VAR, VAR, SAI, SAI, VAR, SAI, VAR, VAR, SAI },
    /* Condicao    */ {  15,  15, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, SAI,  15, VAR, VAR, SAI, SAI, SAI, VAR, SAI, VAR, VAR, SAI },
    /* OpRel       */ { SAI, SAI, VAR, VAR,  16,  17, VAR, VAR, VAR, VAR, VAR, SAI, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, VAR, SAI },
    /* EStat       */ {  18,  18, VAR, VAR, SAI, SAI, VAR, VAR, VAR, VAR, SAI,  18, SAI, VAR, SAI, SAI, SAI, VAR, SAI, VAR, VAR, SAI },
    /* EStatLinha  */ { VAR, VAR, VAR, VAR,  21,  21,  19,  20, VAR, VAR,  21, VAR,  21, VAR,  21,  21,  21, VAR,  21, VAR, VAR,  21 },
    /* Termo       */ {  22,  22, VAR, VAR, SAI, SAI, SAI, SAI, VAR, VAR, SAI,  22, SAI, VAR, SAI, SAI, SAI, VAR, SAI, VAR, VAR, SAI },
    /* TermoLinha  */ { VAR, VAR, VAR, VAR,  25,  25,  25,  25,  23,  24,  25, VAR,  25, VAR,  25,  25,  25, VAR,  25, VAR, VAR,  25 },
    /* Fator       */ {  26,  27, VAR, VAR, SAI, SAI, SAI, SAI, SAI, SAI, SAI,  28, SAI, VAR, SAI, SAI, SAI, VAR, SAI, VAR, VAR, SAI }
};

typedef struct {
    int tipo;
    char lexema[100];
    int linha;
} Token;

FILE *arquivo_tokens;
FILE *arquivo_saida;

#define TAM_PILHA 500
int pilha[TAM_PILHA];
int topo = -1;

int ultima_linha = 0;

#define MAX_ERROS 200
#define TAM_MSG 300
int erros = 0;
int linhas_erro[MAX_ERROS];
char descricoes_erro[MAX_ERROS][TAM_MSG];

void empilhar(int simbolo) {
    if (topo >= TAM_PILHA - 1) {
        fprintf(arquivo_saida, "ERRO FATAL: pilha cheia.\n");
        printf("ERRO FATAL: pilha cheia.\n");
        exit(1);
    }
    topo++;
    pilha[topo] = simbolo;
}

void registrar_erro(int linha, char *categoria, char *descricao) {
    if (erros < MAX_ERROS) {
        linhas_erro[erros] = linha;
        snprintf(descricoes_erro[erros], TAM_MSG, "erro %s: %s", categoria, descricao);
    }
    erros++;
}

void descrever_simbolo(int simbolo, char *destino, int tamanho) {
    if (simbolo >= 100) {
        snprintf(destino, tamanho, "%s", nome_nao_terminal[simbolo - 100]);
    } else {
        snprintf(destino, tamanho, "%s", descricao_terminal[simbolo]);
    }
}

void descrever_token(Token t, char *destino, int tamanho) {
    if (t.tipo == TOKEN_ID || t.tipo == TOKEN_NUM || t.tipo == TOKEN_TEXTO) {
        snprintf(destino, tamanho, "%s '%s'", descricao_terminal[t.tipo], t.lexema);
    } else {
        snprintf(destino, tamanho, "%s", descricao_terminal[t.tipo]);
    }
}

void erro_esperava(Token t, char *esperado) {
    char encontrado[150];
    char descricao[TAM_MSG];

    descrever_token(t, encontrado, sizeof(encontrado));
    snprintf(descricao, sizeof(descricao), "encontrado %s, esperava %s", encontrado, esperado);
    registrar_erro(t.linha, "sintático", descricao);
}

Token ler_token() {
    Token t;
    char linha[256];
    int i;

    while (fgets(linha, sizeof(linha), arquivo_tokens) != NULL) {
        char *abre = strchr(linha, '<');
        char *virgula = strchr(linha, ',');

        if (abre == NULL || virgula == NULL) {
            continue;
        }

        *virgula = '\0';
        char *nome = abre + 1;

        char *aspas1 = strchr(virgula + 1, '"');
        char *aspas2 = strrchr(virgula + 1, '"');
        t.lexema[0] = '\0';
        if (aspas1 != NULL && aspas2 != NULL && aspas2 > aspas1) {
            int tamanho = aspas2 - aspas1 - 1;
            if (tamanho > 99) {
                tamanho = 99;
            }
            strncpy(t.lexema, aspas1 + 1, tamanho);
            t.lexema[tamanho] = '\0';
        }

        t.linha = 0;
        if (aspas2 != NULL) {
            char *resto = strchr(aspas2, ',');
            if (resto != NULL) {
                t.linha = atoi(resto + 1);
            }
        }
        ultima_linha = t.linha;

        t.tipo = TOKEN_ERRO;
        for (i = 0; i < NUM_TERMINAIS; i++) {
            if (strcmp(nome, nome_token[i]) == 0) {
                t.tipo = i;
                break;
            }
        }
        return t;
    }

    t.tipo = TOKEN_EOF;
    strcpy(t.lexema, "$");
    t.linha = ultima_linha;
    return t;
}

Token proximo_token() {
    Token t = ler_token();

    while (t.tipo == TOKEN_ERRO) {
        registrar_erro(t.linha, "léxico", t.lexema);
        t = ler_token();
    }
    return t;
}

/* Imprime o passo a passo no formato direto <topo_da_pilha, entrada_atual, acao> */
void log_passo(const char *topo_str, const char *entrada_str, const char *acao_str) {
    fprintf(arquivo_saida, "<%s, %s, %s>\n", topo_str, entrada_str, acao_str);
}

void analisar() {
    int i;
    int topo_pilha;
    int acao;
    char str_topo[50];
    char str_entrada[150];
    char str_acao[100];

    empilhar(TOKEN_EOF);
    empilhar(NT_P);

    Token t = proximo_token();

    // Legenda no topo do arquivo para identificar os campos das tuplas
    fprintf(arquivo_saida, "# Formato: <topo_da_pilha, entrada_atual, ação>\n\n");

    while (topo >= 0) {
        topo_pilha = pilha[topo];

        descrever_simbolo(topo_pilha, str_topo, sizeof(str_topo));
        descrever_token(t, str_entrada, sizeof(str_entrada));

        if (topo_pilha < 100) {
            /* topo é um TERMINAL */
            if (topo_pilha == t.tipo) {
                snprintf(str_acao, sizeof(str_acao), "casa");
                log_passo(str_topo, str_entrada, str_acao);

                topo--;
                if (topo_pilha != TOKEN_EOF) {
                    t = proximo_token();
                }
            } else if (topo_pilha == TOKEN_EOF) {
                snprintf(str_acao, sizeof(str_acao), "varre");
                log_passo(str_topo, str_entrada, str_acao);

                char encontrado[150];
                char descricao[TAM_MSG];
                descrever_token(t, encontrado, sizeof(encontrado));
                snprintf(descricao, sizeof(descricao),
                         "%s inesperado após o fim do programa", encontrado);
                registrar_erro(t.linha, "sintático", descricao);
                t = proximo_token();
            } else {
                snprintf(str_acao, sizeof(str_acao), "sai");
                log_passo(str_topo, str_entrada, str_acao);

                erro_esperava(t, descricao_terminal[topo_pilha]);
                topo--;
            }
        } else {
            /* topo é um NÃO-TERMINAL: consulta a tabela */
            acao = tabela[topo_pilha - 100][t.tipo];

            if (acao > 0) {
                snprintf(str_acao, sizeof(str_acao), "%d", acao);
                log_passo(str_topo, str_entrada, str_acao);

                topo--;
                for (i = producoes[acao].tam - 1; i >= 0; i--) {
                    empilhar(producoes[acao].dir[i]);
                }
            } else {
                if (acao == SAI) {
                    snprintf(str_acao, sizeof(str_acao), "sai");
                } else {
                    snprintf(str_acao, sizeof(str_acao), "varre");
                }
                log_passo(str_topo, str_entrada, str_acao);

                erro_esperava(t, descricao_esperado[topo_pilha - 100]);
                if (acao == SAI) {
                    topo--;
                } else {
                    t = proximo_token();
                }
            }
        }
    }
    fprintf(arquivo_saida, "\n");
}

void imprimir_resultado(FILE *saida) {
    int i;
    int listados = erros;

    if (listados > MAX_ERROS) {
        listados = MAX_ERROS;
    }

    for (i = 0; i < listados; i++) {
        fprintf(saida, "linha %d: %s\n", linhas_erro[i], descricoes_erro[i]);
    }
    if (erros > MAX_ERROS) {
        fprintf(saida, "... e mais %d erro(s) não listado(s)\n", erros - MAX_ERROS);
    }

    if (erros == 0) {
        fprintf(saida, "Programa aceito: nenhum erro encontrado.\n");
    } else {
        fprintf(saida, "%d erro(s) encontrado(s). Programa rejeitado.\n", erros);
    }
}

int main() {
    arquivo_tokens = fopen("saida_tokens.txt", "r");
    if (arquivo_tokens == NULL) {
        printf("Erro ao abrir 'saida_tokens.txt'. Rode o analisador léxico antes.\n");
        return 1;
    }

    arquivo_saida = fopen("saida_sintatico.txt", "w");
    if (arquivo_saida == NULL) {
        printf("Erro ao criar 'saida_sintatico.txt'.\n");
        fclose(arquivo_tokens);
        return 1;
    }

    analisar();

    imprimir_resultado(arquivo_saida);
    imprimir_resultado(stdout);

    fclose(arquivo_tokens);
    fclose(arquivo_saida);
    return 0;
}