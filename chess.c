#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE] = {
    {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};

void print_board() {
    printf("  a b c d e f g h
");
    printf(" +-----------------+
");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|%d
", 8 - i);
    }
    printf(" +-----------------+
");
    printf("  a b c d e f g h
");
}

int is_valid_pawn_move(int r1, int c1, int r2, int c2, char piece) {
    int direction = (islower(piece)) ? 1 : -1;
    int start_row = (islower(piece)) ? 1 : 6;

    if (c1 == c2 && board[r2][c2] == ' ') { // Move forward
        if (r1 + direction == r2) return 1;
        if (r1 == start_row && r1 + 2 * direction == r2 && board[r1 + direction][c1] == ' ') return 1;
    }
    if (abs(c1 - c2) == 1 && r1 + direction == r2 && board[r2][c2] != ' ') { // Capture
        return 1;
    }
    return 0;
}

int is_valid_rook_move(int r1, int c1, int r2, int c2) {
    if (r1 != r2 && c1 != c2) return 0;
    if (r1 == r2) { // Horizontal
        int step = (c2 > c1) ? 1 : -1;
        for (int c = c1 + step; c != c2; c += step) {
            if (board[r1][c] != ' ') return 0;
        }
    } else { // Vertical
        int step = (r2 > r1) ? 1 : -1;
        for (int r = r1 + step; r != r2; r += step) {
            if (board[r][c1] != ' ') return 0;
        }
    }
    return 1;
}

int is_valid_knight_move(int r1, int c1, int r2, int c2) {
    int dr = abs(r1 - r2);
    int dc = abs(c1 - c2);
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}

int is_valid_bishop_move(int r1, int c1, int r2, int c2) {
    if (abs(r1 - r2) != abs(c1 - c2)) return 0;
    int r_step = (r2 > r1) ? 1 : -1;
    int c_step = (c2 > c1) ? 1 : -1;
    int r = r1 + r_step;
    int c = c1 + c_step;
    while (r != r2) {
        if (board[r][c] != ' ') return 0;
        r += r_step;
        c += c_step;
    }
    return 1;
}

int is_valid_queen_move(int r1, int c1, int r2, int c2) {
    return is_valid_rook_move(r1, c1, r2, c2) || is_valid_bishop_move(r1, c1, r2, c2);
}

int is_valid_king_move(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) <= 1 && abs(c1 - c2) <= 1;
}

int is_valid_move(int r1, int c1, int r2, int c2, int turn) {
    char piece = board[r1][c1];
    if (piece == ' ') return 0;
    if ((turn == 0 && islower(piece)) || (turn == 1 && isupper(piece))) return 0;

    char target = board[r2][c2];
    if (target != ' ' && ((islower(piece) && islower(target)) || (isupper(piece) && isupper(target)))) return 0;

    switch (tolower(piece)) {
        case 'p': return is_valid_pawn_move(r1, c1, r2, c2, piece);
        case 'r': return is_valid_rook_move(r1, c1, r2, c2);
        case 'n': return is_valid_knight_move(r1, c1, r2, c2);
        case 'b': return is_valid_bishop_move(r1, c1, r2, c2);
        case 'q': return is_valid_queen_move(r1, c1, r2, c2);
        case 'k': return is_valid_king_move(r1, c1, r2, c2);
    }
    return 0;
}

int main() {
    int turn = 0; // 0 for white, 1 for black
    char move[5];
    int r1, c1, r2, c2;

    while (1) {
        print_board();
        printf("%s's turn. Enter move (e.g., e2e4): ", (turn == 0) ? "White" : "Black");
        scanf("%s", move);

        if (strlen(move) != 4) {
            printf("Invalid move format. Use 4 characters like e2e4.
");
            continue;
        }

        c1 = tolower(move[0]) - 'a';
        r1 = '8' - move[1];
        c2 = tolower(move[2]) - 'a';
        r2 = '8' - move[3];

        if (r1 < 0 || r1 >= BOARD_SIZE || c1 < 0 || c1 >= BOARD_SIZE ||
            r2 < 0 || r2 >= BOARD_SIZE || c2 < 0 || c2 >= BOARD_SIZE) {
            printf("Invalid coordinates.
");
            continue;
        }

        if (is_valid_move(r1, c1, r2, c2, turn)) {
            board[r2][c2] = board[r1][c1];
            board[r1][c1] = ' ';
            turn = 1 - turn;
        } else {
            printf("Invalid move.
");
        }
    }

    return 0;
}
