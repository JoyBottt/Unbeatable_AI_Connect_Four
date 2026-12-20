# include <iostream>
# include <vector>

enum colors { Empty, Red, Yellow };

class Connect4{
    private:
        const int rows = 6;
        const int colms = 7; 
    public:
        void drawBoard(){}
        void printBoard(std::vector<std::vector<colors>>& board ){
            for(auto row : board ){
                for(colors ele : row ){
                    std::cout << ele << "";
                }
            std::cout <<"\n";
            }
        }

    };

int main(){
std::vector<std::vector<colors>> board = {{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0}};
Connect4 play1 ;
play1.printBoard(board);
}