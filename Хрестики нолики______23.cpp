#include <iostream>
#include <vector>
#include <string>

void drawBoard(const std::vector<char>& board) {
    std::cout << "\n";
    for (int i = 0; i < 9; i += 3) {
        std::cout << " " << board[i] << " | " << board[i + 1] << " | " << board[i + 2] << " \n";
        if (i < 6) {
            std::cout << "---|---|---\n";
        }
    }
    std::cout << "\n";
}

bool checkWin(const std::vector<char>& board, char player) {
    const int winPatterns[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; ++i) {
        if (board[winPatterns[i][0]] == player &&
            board[winPatterns[i][1]] == player &&
            board[winPatterns[i][2]] == player) {
            return true;
        }
    }
    return false;
}

bool checkDraw(const std::vector<char>& board) {
    for (int i = 0; i < 9; ++i) {
        if (board[i] != 'X' && board[i] != 'O') {
            return false;
        }
    }
    return true;
}

void playGame() {
    std::vector<char> board = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
    char currentPlayer = 'X';
    bool gameOver = false;

    while (!gameOver) {
        drawBoard(board);
        int choice;
        std::cout << "Гравець " << currentPlayer << ", введіть номер клітинки (1-9): ";
        std::cin >> choice;

        if (choice < 1 || choice > 9 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
            std::cout << "Некоректний хід. Спробуйте ще раз.\n";
            continue;
        }

        board[choice - 1] = currentPlayer;

        if (checkWin(board, currentPlayer)) {
            drawBoard(board);
            std::cout << "Гравець " << currentPlayer << " переміг!\n";
            gameOver = true;
        }
        else if (checkDraw(board)) {
            drawBoard(board);
            std::cout << "Нічия!\n";
            gameOver = true;
        }
        else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    system("chcp 1251>null");

    char replay;
    do {
        playGame();
        std::cout << "Бажаєте зіграти ще раз? (y/n): ";
        std::cin >> replay;
    } while (replay == 'y' || replay == 'Y');

    std::cout << "Дякуємо за гру!\n";
    return 0;
}
