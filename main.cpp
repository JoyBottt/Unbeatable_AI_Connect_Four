#include <iostream>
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
        return false;
    }
};

int main() {
    Connect4 play1;
    play1.drawBoard();

    play1.drop(1, Yellow);
    play1.drop(1, Red);
    play1.drop(1, Yellow);
    play1.printBoard();
}