#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define TAM_BUFFER 100

typedef struct {
    char tipo[30];
    char lexema[100];
} Token;

// Estados do AFD conforme o diagrama
typedef enum {
    Q0,          // Estado inicial
    Q1,          // Palavras reservadas (maiúsculas / bytes UTF-8)
    QID1,        // Identificador: 1ª letra minúscula
    QID2,        // Identificador: 2ª letra minúscula
    QID3,        // Identificador: 3ª letra minúscula
    Q3,          // Constante numérica [0-9]+
    Q4,          // Cadeia de texto '...'
    Q5,          // Atribuição (esperando '=' após ':')
    Q6           // Comentário [...]
} Estado;

int linha_atual = 1;    // linha que está sendo lida agora
int linha_inicio = 1;   // linha onde o token atual começou

// Lê um caractere e conta a linha quando for uma quebra de linha
int ler_char(FILE *arquivo) {
    int c = fgetc(arquivo);
    if (c == '\n') {
        linha_atual++;
    }
    return c;
}

// Devolve um caractere ao arquivo, desfazendo a contagem de linha se necessário
void devolver_char(int c, FILE *arquivo) {
    if (c == '\n') {
        linha_atual--;
    }
    ungetc(c, arquivo);
}

// Acrescenta um caractere ao buffer, ignorando o excedente para não estourá-lo
void guardar_char(char *buffer, int *tamanho, int c) {
    if (*tamanho < TAM_BUFFER - 1) {
        buffer[*tamanho] = (char)c;
        (*tamanho)++;
    }
}

Token criar_token(const char *tipo, const char *lexema) {
    Token t;
    snprintf(t.tipo, sizeof(t.tipo), "%s", tipo);
    snprintf(t.lexema, sizeof(t.lexema), "%s", lexema);
    return t;
}

// Consulta a tabela de palavras reservadas
Token verificar_palavra_reservada(const char *str) {
    char mensagem[100];

    if (strcmp(str, "SE") == 0) {
        return criar_token("TOKEN_SE", str);
    }
    if (strcmp(str, "ENTÃO") == 0) {
        return criar_token("TOKEN_ENTAO", str);
    }
    if (strcmp(str, "SENÃO") == 0) {
        return criar_token("TOKEN_SENAO", str);
    }
    if (strcmp(str, "FIM") == 0) {
        return criar_token("TOKEN_FIM", str);
    }
    if (strcmp(str, "FAÇA") == 0) {
        return criar_token("TOKEN_FACA", str);
    }
    if (strcmp(str, "ENQUANTO") == 0) {
        return criar_token("TOKEN_ENQUANTO", str);
    }
    if (strcmp(str, "LEIA") == 0) {
        return criar_token("TOKEN_LEIA", str);
    }
    if (strcmp(str, "ESCREVA") == 0) {
        return criar_token("TOKEN_ESCREVA", str);
    }

    snprintf(mensagem, sizeof(mensagem), "Palavra reservada invalida '%s'", str);
    return criar_token("TOKEN_ERRO", mensagem);
}

// Reconhece o próximo token do arquivo (AFD implementado com switch-case).
// Cada chamada começa em Q0, então depois de um erro a análise continua
// normalmente na chamada seguinte.
Token proximo_token(FILE *arquivo) {
    char buffer[TAM_BUFFER];
    char mensagem[100];
    int buf_idx = 0;
    Estado estado = Q0;
    int c;

    while ((c = ler_char(arquivo)) != EOF) {

        switch (estado) {

            case Q0:
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                    break;
                }

                linha_inicio = linha_atual;

                // Letra maiúscula ou byte UTF-8 (acentos): palavra reservada
                if (isupper(c) || (unsigned char)c > 127) {
                    guardar_char(buffer, &buf_idx, c);
                    estado = Q1;
                    break;
                }
                if (islower(c)) {
                    guardar_char(buffer, &buf_idx, c);
                    estado = QID1;
                    break;
                }
                if (isdigit(c)) {
                    guardar_char(buffer, &buf_idx, c);
                    estado = Q3;
                    break;
                }
                if (c == '\'') {
                    estado = Q4;
                    break;
                }
                if (c == ':') {
                    estado = Q5;
                    break;
                }
                if (c == '[') {
                    estado = Q6;
                    break;
                }

                // Símbolos de um único caractere
                if (c == '>') {
                    return criar_token("TOKEN_MAIOR", ">");
                }
                if (c == '=') {
                    return criar_token("TOKEN_IGUAL", "=");
                }
                if (c == '+') {
                    return criar_token("TOKEN_MAIS", "+");
                }
                if (c == '-') {
                    return criar_token("TOKEN_MENOS", "-");
                }
                if (c == '*') {
                    return criar_token("TOKEN_MULT", "*");
                }
                if (c == '/') {
                    return criar_token("TOKEN_DIV", "/");
                }
                if (c == ',') {
                    return criar_token("TOKEN_VIRGULA", ",");
                }
                if (c == '(') {
                    return criar_token("TOKEN_ABRE_PAR", "(");
                }
                if (c == ')') {
                    return criar_token("TOKEN_FECHA_PAR", ")");
                }

                // Caractere fora do alfabeto
                snprintf(mensagem, sizeof(mensagem), "Caractere invalido '%c'", c);
                return criar_token("TOKEN_ERRO", mensagem);

            case Q1:
                if (isupper(c) || (unsigned char)c > 127) {
                    guardar_char(buffer, &buf_idx, c);
                } else {
                    devolver_char(c, arquivo);
                    buffer[buf_idx] = '\0';
                    return verificar_palavra_reservada(buffer);
                }
                break;

            case QID1:
                if (islower(c)) {
                    guardar_char(buffer, &buf_idx, c);
                    estado = QID2;
                } else {
                    devolver_char(c, arquivo);
                    buffer[buf_idx] = '\0';
                    return criar_token("TOKEN_ID", buffer);
                }
                break;

            case QID2:
                if (islower(c)) {
                    guardar_char(buffer, &buf_idx, c);
                    estado = QID3;
                } else {
                    devolver_char(c, arquivo);
                    buffer[buf_idx] = '\0';
                    return criar_token("TOKEN_ID", buffer);
                }
                break;

            case QID3:
                if (islower(c)) {
                    // 4ª letra: erro. Consome o resto do identificador para que
                    // as letras restantes não virem outro token.
                    guardar_char(buffer, &buf_idx, c);
                    while ((c = ler_char(arquivo)) != EOF && islower(c)) {
                        guardar_char(buffer, &buf_idx, c);
                    }
                    if (c != EOF) {
                        devolver_char(c, arquivo);
                    }
                    buffer[buf_idx] = '\0';
                    snprintf(mensagem, sizeof(mensagem),
                             "ID '%.50s' excede o limite de 3 letras", buffer);
                    return criar_token("TOKEN_ERRO", mensagem);
                } else {
                    devolver_char(c, arquivo);
                    buffer[buf_idx] = '\0';
                    return criar_token("TOKEN_ID", buffer);
                }
                break;

            case Q3:
                if (isdigit(c)) {
                    guardar_char(buffer, &buf_idx, c);
                } else {
                    devolver_char(c, arquivo);
                    buffer[buf_idx] = '\0';
                    return criar_token("TOKEN_NUM", buffer);
                }
                break;

            case Q4:
                if (c == '\'') {
                    buffer[buf_idx] = '\0';
                    return criar_token("TOKEN_TEXTO", buffer);
                } else if (c == '\n') {
                    // Devolve a quebra de linha para a contagem de linhas continuar correta
                    devolver_char(c, arquivo);
                    return criar_token("TOKEN_ERRO",
                                       "Cadeia de texto nao fechada (quebra de linha)");
                } else {
                    guardar_char(buffer, &buf_idx, c);
                }
                break;

            case Q5:
                if (c == '=') {
                    return criar_token("TOKEN_ATRIB", ":=");
                }
                devolver_char(c, arquivo);
                return criar_token("TOKEN_ERRO", "Sintaxe invalida: esperado '=' apos ':'");

            case Q6:
                if (c == ']') {
                    estado = Q0;
                }
                break;
        }
    }

    // Chegou ao fim do arquivo no meio de um token: fecha o que estava pendente
    if (estado == Q1) {
        buffer[buf_idx] = '\0';
        return verificar_palavra_reservada(buffer);
    }
    if (estado == QID1 || estado == QID2 || estado == QID3) {
        buffer[buf_idx] = '\0';
        return criar_token("TOKEN_ID", buffer);
    }
    if (estado == Q3) {
        buffer[buf_idx] = '\0';
        return criar_token("TOKEN_NUM", buffer);
    }
    if (estado == Q4) {
        return criar_token("TOKEN_ERRO", "Cadeia de texto nao fechada");
    }
    if (estado == Q5) {
        return criar_token("TOKEN_ERRO", "Sintaxe invalida: esperado '=' apos ':'");
    }
    if (estado == Q6) {
        return criar_token("TOKEN_ERRO", "Comentario nao fechado");
    }

    linha_inicio = linha_atual;
    return criar_token("TOKEN_EOF", "$");
}

int main(int argc, char *argv[]) {
    char *caminho_entrada = "entrada.txt";
    char *caminho_saida = "saida_tokens.txt";
    int erros = 0;
    Token t;

    if (argc > 1) {
        caminho_entrada = argv[1];
    }

    FILE *arq_in = fopen(caminho_entrada, "r");
    if (!arq_in) {
        printf("Erro ao abrir arquivo de entrada: %s\n", caminho_entrada);
        return 1;
    }

    FILE *arq_out = fopen(caminho_saida, "w");
    if (!arq_out) {
        printf("Erro ao criar arquivo de saida: %s\n", caminho_saida);
        fclose(arq_in);
        return 1;
    }

    // Os erros também vão para o arquivo de tokens, pois o sintático os lê de lá
    do {
        t = proximo_token(arq_in);
        fprintf(arq_out, "<%s, \"%s\", %d>\n", t.tipo, t.lexema, linha_inicio);

        if (strcmp(t.tipo, "TOKEN_ERRO") == 0) {
            printf("linha %d: erro lexico: %s\n", linha_inicio, t.lexema);
            erros++;
        }
    } while (strcmp(t.tipo, "TOKEN_EOF") != 0);

    fclose(arq_in);
    fclose(arq_out);

    if (erros == 0) {
        printf("Analise lexica concluida sem erros.\n");
    } else {
        printf("Analise lexica concluida com %d erro(s).\n", erros);
    }
    printf("Tokens gravados em: %s\n", caminho_saida);
    return 0;
}