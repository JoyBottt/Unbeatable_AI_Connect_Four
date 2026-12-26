#include <iostream>
#include <limits>
#include <vector>

enum colors { Empty, Red, Yellow };

class Connect4 {
private:
    static constexpr int rows = 6;
    static constexpr int colms = 7;
    std::vector<std::vector<colors>> board;

public:
    char symbol(colors c) const {
        switch (c) {
            case Red:    return 'R';
            case Yellow: return 'Y';
            default:     return '.';
        }
    }

    void drawBoard() {
        board.assign(rows, std::vector<colors>(colms, Empty));
    }

    void showRules() {
    std::cout << "\nHOW TO PLAY\n\n"
              << "Players take turns dropping a piece into a column (1-7).\n"
              << "The piece falls to the lowest empty spot.\n"
              << "Get four in a row (horizontal, vertical or diagonal) to win.\n"
              << "If the board fills up with no winner, it's a draw.\n\n";
    }

    void printBoard() const {
        for (const auto& row : board) {
            for (colors ele : row) {
                std::cout << symbol(ele) << " ";
            }
            std::cout << "\n";
        }
    }

    bool canPlay(int col) const {
        return col >= 0 && col < colms && board[0][col] == Empty;
    }

    bool drop(int col, colors color) {
        if (!canPlay(col)) return false;
        for (int i = rows - 1; i >= 0; i--) {
            if (board[i][col] == Empty) {
                board[i][col] = color;
                return true;
            }
        }
        return false;
    }
    bool isFull(){
        for (int i = 0; i < colms; i++){
            if (board[0][i] == Empty){
                return false;
            }
        }
        return true;
    }

    void playGame() {
        drawBoard();
        colors currentPlayer = Red;

        while (true) {
            printBoard();
            int column;
            std::cout << "Player " << symbol(currentPlayer)
                      << ", choose a column (1-7): ";

            if (!(std::cin >> column)) {
                if (std::cin.eof()) return;
                std::cout << "Please enter a number from 1 to 7.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            --column;
            if (!canPlay(column)) {
                std::cout << "That column is full or invalid. Choose another.\n";
                continue;
            }

            drop(column, currentPlayer);
            if (isWin(currentPlayer)) {
                printBoard();
                std::cout << "\n\nPlayer " << symbol(currentPlayer) << " wins!\n\n";
                return;
            }
            if (isFull()) {
                printBoard();
                std::cout << "The game is a draw!\n";
                return;
            }

            currentPlayer = currentPlayer == Red ? Yellow : Red;
        }
    }

    bool isWin(colors player) const {
    const int directions[4][2] = {
        {0, 1},   // horizontal
        {1, 0},   // vertical
        {1, 1},   // diagonal down-right
        {1, -1}   // diagonal down-left
    };

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < colms; ++col) {
            if (board[row][col] != player) {
                continue;
            }

            for (const auto& direction : directions) {
                bool fourInARow = true;
                
                for (int step = 1; step < 4; ++step) {
                    int nextRow = row + direction[0] * step;
                    int nextCol = col + direction[1] * step;

                    if (nextRow < 0 || nextRow >= rows ||
                        nextCol < 0 || nextCol >= colms ||
                        board[nextRow][nextCol] != player) {
                        fourInARow = false;
                        break;
                    }
                }

                if (fourInARow) {
                    return true;
                }
            }
        }
    }

    return false;
}
};

int main() {
    int choise;
    Connect4 play;
    play.drawBoard();
    std::cout << "**************************************************\n";
    std::cout << "***************** Connect Four *******************\n";
    std::cout << "**************************************************\n\n";
    while (true){
        std::cout << "Choose From The Below Options(1-4): \n";
        std::cout << "1. Two players\n"
                  << "2. Play vs computer (In Development)\n"
                  << "3. How to play\n"
                  << "4. Quit\n\n" 
                  << "Choose : ";
        if (!(std::cin >> choise)) {
            if (std::cin.eof()) return 0;
            std::cout << "Please enter a number from 1 to 4.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        switch(choise){
            case 1: play.playGame(); break;
            case 2: std::cout << "Computer play is not available yet.\n"; break;
            case 3: play.showRules(); break;
            case 4: std::cout << "Byee!!" ; return 0;
            default: std::cout << "Please choose an option from 1 to 4.\n";
        }
    }
}


