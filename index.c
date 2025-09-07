// Batalha Naval em C (console)
// Autor: você 😉
// Licença: MIT (use à vontade na faculdade)
// Compilação (Linux/macOS):  gcc -O2 -std=c11 src/batalha_naval.c -o batalha_naval
// Compilação (Windows - MinGW): gcc -O2 -std=c11 src\batalha_naval.c -o batalha_naval.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 10

// Representação das células nas matrizes:
// '.' = água (nunca atingida)
// 'A','B','R','S','D' = partes de navios (intactas) -> A=Porta-Aviões(5), B=Encouraçado(4), R=Cruzador(3), S=Submarino(3), D=Destroyer(2)
// '*' = acerto em navio
// 'o' = tiro na água (erro)

// No tabuleiro "inimigo_fog", o jogador enxerga:
// '.' = desconhecido, 'o' = erro, 'X' = acerto

typedef struct {
    const char *nome;
    char codigo;
    int tamanho;
} Navio;

static const Navio FROTA[] = {
    {"Porta-aviões", 'A', 5},
    {"Encouraçado",  'B', 4},
    {"Cruzador",     'R', 3},
    {"Submarino",    'S', 3},
    {"Destroyer",    'D', 2},
};
static const int QTD_NAVIOS = (int)(sizeof(FROTA)/sizeof(FROTA[0]));

static void init_tabuleiro(char board[BOARD_SIZE][BOARD_SIZE], char valor) {
    for (int r = 0; r < BOARD_SIZE; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c)
            board[r][c] = valor;
}

static void imprime_cabecalho_colunas(void) {
    printf("    ");
    for (int c = 0; c < BOARD_SIZE; ++c) {
        printf(" %c ", 'A' + c);
    }
    printf("\n");
}

static void imprime_linha_separadora(void) {
    printf("   ");
    for (int c = 0; c < BOARD_SIZE; ++c) {
        printf("---");
    }
    printf("-\n");
}

static void imprime_tabuleiro_duplo(
    const char player[BOARD_SIZE][BOARD_SIZE],
    const char inimigo_fog[BOARD_SIZE][BOARD_SIZE]
) {
    // Esquerda: sua frota (você vê seus navios). Direita: visão do inimigo (fog).
    printf("\n======== SUA FROTA =========================    ======== INIMIGO (VISÃO) =========\n");
    imprime_cabecalho_colunas();
    imprime_linha_separadora();

    for (int r = 0; r < BOARD_SIZE; ++r) {
        printf("%2d |", r+1);
        for (int c = 0; c < BOARD_SIZE; ++c) {
            char ch = player[r][c];
            // Mostra navio intacto com a letra, acerto como 'X', erro como 'o', água como '.'
            if (ch == '*') ch = 'X';
            printf(" %c", ch);
            printf(" ");
        }
        printf("|   ");

        // Tabuleiro fog do inimigo
        printf("%2d |", r+1);
        for (int c = 0; c < BOARD_SIZE; ++c) {
            char ch = inimigo_fog[r][c];
            printf(" %c ", ch);
        }
        printf("|\n");
    }
    imprime_linha_separadora();
    printf("Legenda: sua frota => letras = navios, X = acerto do inimigo, o = tiro inimigo na água\n");
    printf("         inimigo   => X = seu acerto, o = seu erro, . = desconhecido\n\n");
}

static bool posicao_valida(int r, int c) {
    return (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE);
}

static bool pode_colocar(
    char board[BOARD_SIZE][BOARD_SIZE],
    int r, int c, int tamanho, bool horizontal
) {
    if (horizontal) {
        if (c + tamanho > BOARD_SIZE) return false;
        for (int i = 0; i < tamanho; ++i)
            if (board[r][c+i] != '.') return false;
    } else {
        if (r + tamanho > BOARD_SIZE) return false;
        for (int i = 0; i < tamanho; ++i)
            if (board[r+i][c] != '.') return false;
    }
    return true;
}

static void coloca_navio_aleatorio(
    char board[BOARD_SIZE][BOARD_SIZE],
    char codigo, int tamanho
) {
    // Tenta repetidamente até achar uma posição válida (com BOARD_SIZE=10 e frota padrão, funciona bem)
    while (1) {
        bool horizontal = (rand() % 2) == 0;
        int r = rand() % BOARD_SIZE;
        int c = rand() % BOARD_SIZE;
        if (!pode_colocar(board, r, c, tamanho, horizontal)) continue;

        if (horizontal) {
            for (int i = 0; i < tamanho; ++i) board[r][c+i] = codigo;
        } else {
            for (int i = 0; i < tamanho; ++i) board[r+i][c] = codigo;
        }
        return;
    }
}

static void posiciona_frota_aleatoriamente(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < QTD_NAVIOS; ++i) {
        coloca_navio_aleatorio(board, FROTA[i].codigo, FROTA[i].tamanho);
    }
}

// Retorna 1 se parseou, 0 se inválido. Aceita formatos: "A5", "5A", "A 10", "10 B", "b7", "7,b"... etc.
static int parse_coordenada(const char *entrada, int *out_r, int *out_c) {
    char letra = '\0';
    int numero = -1;

    // Copia e normaliza (remove espaços e vírgulas; uppercase)
    char buf[64];
    int k = 0;
    for (int i = 0; entrada[i] && k < 63; ++i) {
        char ch = entrada[i];
        if (ch == ' ' || ch == ',' || ch == '\t' || ch == '\n' || ch == '\r') continue;
        buf[k++] = (char)toupper((unsigned char)ch);
    }
    buf[k] = '\0';
    if (k == 0) return 0;

    // Procura letra A..J e número 1..10
    for (int i = 0; buf[i]; ++i) {
        if (buf[i] >= 'A' && buf[i] <= 'J') {
            letra = buf[i];
            break;
        }
    }
    // Extrai dígitos
    char digits[4] = {0};
    int d = 0;
    for (int i = 0; buf[i] && d < 3; ++i) {
        if (isdigit((unsigned char)buf[i])) {
            digits[d++] = buf[i];
        }
    }
    if (letra == '\0' || d == 0) return 0;
    numero = atoi(digits);
    if (numero < 1 || numero > BOARD_SIZE) return 0;

    *out_r = numero - 1;
    *out_c = letra - 'A';
    return 1;
}

// Verifica se um navio (código) ainda possui alguma parte intacta no tabuleiro
static bool navio_ainda_existe(char board[BOARD_SIZE][BOARD_SIZE], char codigo) {
    for (int r = 0; r < BOARD_SIZE; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c)
            if (board[r][c] == codigo) return true;
    return false;
}

static const char* nome_do_navio_por_codigo(char codigo) {
    for (int i = 0; i < QTD_NAVIOS; ++i) {
        if (FROTA[i].codigo == codigo) return FROTA[i].nome;
    }
    return "Navio";
}

static int total_celulas_frota(void) {
    int soma = 0;
    for (int i = 0; i < QTD_NAVIOS; ++i) soma += FROTA[i].tamanho;
    return soma;
}

// Aplica tiro do JOGADOR no INIMIGO
// Retorna: -1 = jogada repetida, 0 = água, 1 = acerto, e escreve mensagens
static int tiro_do_jogador(
    char inimigo_board[BOARD_SIZE][BOARD_SIZE],
    char inimigo_fog[BOARD_SIZE][BOARD_SIZE],
    int r, int c, int *restantes_inimigo
) {
    if (inimigo_fog[r][c] != '.') {
        printf("Você já atirou em %c%d. Escolha outra casa.\n", 'A'+c, r+1);
        return -1;
    }
    char cel = inimigo_board[r][c];
    if (cel == '.') {
        inimigo_board[r][c] = 'o';
        inimigo_fog[r][c] = 'o';
        printf("Você atirou em %c%d: água.\n", 'A'+c, r+1);
        return 0;
    } else if (cel == 'o' || cel == '*') {
        // Em teoria não chega aqui porque checamos via fog, mas deixo à prova de falhas
        printf("Jogada repetida em %c%d.\n", 'A'+c, r+1);
        return -1;
    } else { // acertou navio
        char codigo = cel;
        inimigo_board[r][c] = '*';
        inimigo_fog[r][c] = 'X';
        (*restantes_inimigo)--;
        printf("Você acertou em %c%d!\n", 'A'+c, r+1);

        if (!navio_ainda_existe(inimigo_board, codigo)) {
            printf(">>> Você AFUNDOU o %s inimigo!\n", nome_do_navio_por_codigo(codigo));
        }
        return 1;
    }
}

// Aplica tiro do COMPUTADOR no JOGADOR
// Retorna 0=água, 1=acerto
static int tiro_do_computador(
    char player_board[BOARD_SIZE][BOARD_SIZE],
    int *restantes_player
) {
    // Estratégia simples: sorteia até achar célula nunca atingida
    int r, c;
    do {
        r = rand() % BOARD_SIZE;
        c = rand() % BOARD_SIZE;
    } while (player_board[r][c] == 'o' || player_board[r][c] == '*');

    char cel = player_board[r][c];
    if (cel == '.' ) {
        player_board[r][c] = 'o';
        printf("Inimigo atirou em %c%d: água.\n", 'A'+c, r+1);
        return 0;
    } else if (cel == 'o' || cel == '*') {
        // não deveria ocorrer (checado no laço), mas caso caia aqui, trata como água
        printf("Inimigo repetiu jogada em %c%d (ignorado).\n", 'A'+c, r+1);
        return 0;
    } else { // acertou navio do jogador
        char codigo = cel;
        player_board[r][c] = '*';
        (*restantes_player)--;
        printf("Inimigo acertou em %c%d!\n", 'A'+c, r+1);

        if (!navio_ainda_existe(player_board, codigo)) {
            printf(">>> Seu %s foi AFUNDADO!\n", nome_do_navio_por_codigo(codigo));
        }
        return 1;
    }
}

static void pausa_enter(void) {
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    // consome até \n
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int main(void) {
    // Semente aleatória
    srand((unsigned)time(NULL));

    char player[BOARD_SIZE][BOARD_SIZE];
    char inimigo[BOARD_SIZE][BOARD_SIZE];
    char inimigo_fog[BOARD_SIZE][BOARD_SIZE];

    init_tabuleiro(player, '.');
    init_tabuleiro(inimigo, '.');
    init_tabuleiro(inimigo_fog, '.');

    posiciona_frota_aleatoriamente(player);
    posiciona_frota_aleatoriamente(inimigo);

    int restantes_player = total_celulas_frota();
    int restantes_inimigo = total_celulas_frota();

    printf("=====================================\n");
    printf("         BATALHA NAVAL (C)\n");
    printf("=====================================\n");
    printf("Coordenadas: use letra A..J e número 1..10 (ex.: A5, 10C, b7, 7,b).\n");
    printf("Você joga primeiro.\n");

    // loop principal
    while (restantes_player > 0 && restantes_inimigo > 0) {
        imprime_tabuleiro_duplo(player, inimigo_fog);

        // Turno do jogador
        while (1) {
            printf("Sua jogada -> ");
            char buf[128];
            if (!fgets(buf, sizeof(buf), stdin)) return 0;
            int r, c;
            if (!parse_coordenada(buf, &r, &c)) {
                printf("Entrada inválida. Exemplos: A5, 10C, b7.\n");
                continue;
            }
            int res = tiro_do_jogador(inimigo, inimigo_fog, r, c, &restantes_inimigo);
            if (res != -1) break; // aceitou a jogada
        }

        if (restantes_inimigo == 0) break;

        // Turno do computador
        (void)tiro_do_computador(player, &restantes_player);

        if (restantes_player == 0) break;

        pausa_enter();
    }

    imprime_tabuleiro_duplo(player, inimigo_fog);

    if (restantes_inimigo == 0) {
        printf("\n==============================\n");
        printf(" PARABÉNS! Você venceu! 🏆\n");
        printf("==============================\n");
    } else {
        printf("\n==============================\n");
        printf(" Derrota! O inimigo venceu. 💥\n");
        printf("==============================\n");
    }

    // Revela completamente o tabuleiro inimigo no fim (opcional)
    printf("\nTabuleiro do inimigo (revelado):\n");
    imprime_cabecalho_colunas();
    imprime_linha_separadora();
    for (int r = 0; r < BOARD_SIZE; ++r) {
        printf("%2d |", r+1);
        for (int c = 0; c < BOARD_SIZE; ++c) {
            char ch = inimigo[r][c];
            if (ch == '*') ch = 'X';
            if (ch == 'o' || ch == '.' || isalpha((unsigned char)ch)) {
                printf(" %c ", ch);
            } else {
                printf(" %c ", ch);
            }
        }
        printf("|\n");
    }
    imprime_linha_separadora();

    return 0;
}
