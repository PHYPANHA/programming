#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---------------------------------------------------------
 * ១. អនុគមន៍ជំនួយសម្រាប់សម្អាតអេក្រង់ និងសម្អាត Input Buffer
 * --------------------------------------------------------- */
void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // សម្អាតតួអក្សរដែលនៅសល់ ការពារកុំឱ្យ scanf ជាប់ Loop
    }
}

/* ---------------------------------------------------------
 * ២. ការចាប់ផ្តើមតារាង និងការបង្ហាញតារាង (2D Array)
 * --------------------------------------------------------- */
void initBoard(char board[3][3]) {
    char num = '1';
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            board[r][c] = num++;
        }
    }
}

void printBoard(const char board[3][3], int scoreX, int scoreO, int draws, int mode) {
    printf("=====================================\n");
    printf("         TIC-TAC-TOE GAME (C)        \n");
    printf("=====================================\n");
    if (mode == 1) {
        printf("  Player X: %d | Player O: %d | Draw: %d\n", scoreX, scoreO, draws);
    } else {
        printf("  Player X: %d | Computer O: %d | Draw: %d\n", scoreX, scoreO, draws);
    }
    printf("-------------------------------------\n\n");

    for (int r = 0; r < 3; r++) {
        printf("            %c | %c | %c \n", board[r][0], board[r][1], board[r][2]);
        if (r < 2) {
            printf("           ---+---+---\n");
        }
    }
    printf("\n");
}

/* ---------------------------------------------------------
 * ៣. ការពិនិត្យលក្ខខណ្ឌឈ្នះ និងស្មើ (Game Logic)
 * --------------------------------------------------------- */
char checkWinner(const char board[3][3]) {
    // ពិនិត្យជួរដេក (Rows) និងជួរឈរ (Columns)
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // ពិនិត្យអង្កត់ទ្រូងទាំង ២ (Diagonals)
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return ' '; // មិនទាន់មានអ្នកឈ្នះ
}

int isBoardFull(const char board[3][3]) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return 0; // នៅមានប្រអប់ទំនេរ
            }
        }
    }
    return 1; // ពេញអស់ហើយ (ស្មើ)
}

/* ---------------------------------------------------------
 * ៤. ការដាក់សញ្ញាចូលតារាង (បំប្លែងលេខ 1-9 ទៅជា Row និង Col)
 * --------------------------------------------------------- */
int makeMove(char board[3][3], int position, char symbol) {
    if (position < 1 || position > 9) {
        return 0;
    }

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return 0; // ប្រអប់នេះមានគេជ្រើសរើសរួចហើយ
    }

    board[row][col] = symbol;
    return 1;
}

/* ---------------------------------------------------------
 * ៥. ក្បួនដោះស្រាយសម្រាប់កុំព្យូទ័រលេងតបត (Basic AI)
 * --------------------------------------------------------- */
int getComputerMove(char board[3][3], char aiSymbol, char playerSymbol) {
    // ជំហានទី ១: រកមើលថាតើកុំព្យូទ័រអាចដាក់ ១ គ្រាប់ឈ្នះភ្លាមឬទេ
    for (int pos = 1; pos <= 9; pos++) {
        int r = (pos - 1) / 3;
        int c = (pos - 1) % 3;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            char backup = board[r][c];
            board[r][c] = aiSymbol;
            if (checkWinner(board) == aiSymbol) {
                board[r][c] = backup;
                return pos;
            }
            board[r][c] = backup;
        }
    }

    // ជំហានទី ២: រារាំងអ្នកលេង ប្រសិនបើអ្នកលេងជិតឈ្នះក្នុងជុំបន្ទាប់
    for (int pos = 1; pos <= 9; pos++) {
        int r = (pos - 1) / 3;
        int c = (pos - 1) % 3;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            char backup = board[r][c];
            board[r][c] = playerSymbol;
            if (checkWinner(board) == playerSymbol) {
                board[r][c] = backup;
                return pos;
            }
            board[r][c] = backup;
        }
    }

    // ជំហានទី ៣: ជ្រើសរើសប្រអប់កណ្តាល (លេខ 5) បើនៅទំនេរ
    if (board[1][1] != 'X' && board[1][1] != 'O') {
        return 5;
    }

    // ជំហានទី ៤: ជ្រើសរើសប្រអប់ទំនេរណាមួយដោយចៃដន្យ
    int available[9];
    int count = 0;
    for (int pos = 1; pos <= 9; pos++) {
        int r = (pos - 1) / 3;
        int c = (pos - 1) % 3;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            available[count++] = pos;
        }
    }

    if (count > 0) {
        return available[rand() % count];
    }
    return -1;
}

/* ---------------------------------------------------------
 * ៦. អនុគមន៍មេ (Main Function)
 * --------------------------------------------------------- */
int main(void) {
    srand((unsigned int)time(NULL));

    int mode = 0;
    while (mode != 1 && mode != 2) {
        clearScreen();
        printf("=====================================\n");
        printf("         TIC-TAC-TOE GAME (C)        \n");
        printf("=====================================\n");
        printf("  1. Player vs Player (2 Players)\n");
        printf("  2. Player vs Computer (AI)\n");
        printf("-------------------------------------\n");
        printf("Select mode (1 or 2): ");

        if (scanf("%d", &mode) != 1) {
            clearInputBuffer();
            mode = 0;
        } else {
            clearInputBuffer();
        }
    }

    char board[3][3];
    int scoreX = 0, scoreO = 0, draws = 0;
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        initBoard(board);
        char currentPlayer = 'X';
        char winner = ' ';

        while (winner == ' ' && !isBoardFull(board)) {
            clearScreen();
            printBoard(board, scoreX, scoreO, draws, mode);

            if (mode == 2 && currentPlayer == 'O') {
                int aiPos = getComputerMove(board, 'O', 'X');
                makeMove(board, aiPos, 'O');
            } else {
                int pos = 0;
                int valid = 0;

                while (!valid) {
                    printf("Player %c, choose a cell (1-9): ", currentPlayer);
                    if (scanf("%d", &pos) != 1) {
                        clearInputBuffer();
                        printf("Invalid input! Please enter a number between 1 and 9.\n");
                        continue;
                    }
                    clearInputBuffer();

                    if (makeMove(board, pos, currentPlayer)) {
                        valid = 1;
                    } else {
                        printf("Cell is already taken or out of range! Try again.\n");
                    }
                }
            }

            winner = checkWinner(board);
            if (winner == ' ') {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        // បូកពិន្ទុ និងបង្ហាញលទ្ធផលចុងក្រោយ
        if (winner == 'X') {
            scoreX++;
        } else if (winner == 'O') {
            scoreO++;
        } else {
            draws++;
        }

        clearScreen();
        printBoard(board, scoreX, scoreO, draws, mode);

        if (winner == 'X') {
            printf(">>> Result: Player X WINS! <<<\n");
        } else if (winner == 'O') {
            if (mode == 2) {
                printf(">>> Result: Computer (O) WINS! <<<\n");
            } else {
                printf(">>> Result: Player O WINS! <<<\n");
            }
        } else {
            printf(">>> Result: It's a DRAW! <<<\n");
        }

        printf("\nPlay again? (y/n): ");
        scanf(" %c", &playAgain);
        clearInputBuffer();
    }

    printf("\nThanks for playing!\n");
    return 0;
}