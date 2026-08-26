#include<bits/stdc++.h>
using namespace std;
enum class Symbol
{
    EMPTY,
    X,
    O
};
class Cell
{
private:
    Symbol symbol;
public:
    Cell()
    {
        symbol = Symbol::EMPTY;
    }

    bool isEmpty()
    {
        return symbol == Symbol::EMPTY;
    }

    void setSymbol(Symbol s)
    {
        symbol = s;
    }

    Symbol getSymbol()
    {
        return symbol;
    }
};
class Player
{
private:
    string name;
    Symbol symbol;

public:
    Player(string name, Symbol symbol)
    {
        this->name = name;
        this->symbol = symbol;
    }

    string getName()
    {
        return name;
    }

    Symbol getSymbol()
    {
        return symbol;
    }
};
class Board
{
private:
    int size;
    vector<vector<Cell>> grid;

public:
    Board(int n)
    {
        size = n;
        grid.resize(size, vector<Cell>(size));
    }

    bool placeMove(int row, int col, Symbol symbol)
    {
        if (!grid[row][col].isEmpty())
            return false;

        grid[row][col].setSymbol(symbol);
        return true;
    }

    bool isFull()
    {
        for (auto &row : grid)
        {
            for (auto &cell : row)
            {
                if (cell.isEmpty())
                    return false;
            }
        }
        return true;
    }

    void printBoard(){
        for(auto &row:grid){
            for(auto &cell:row){
                Symbol s=cell.getSymbol();
                if(s==Symbol::EMPTY)cout<<". ";
                else if(s==Symbol::X)cout<<"X ";
                else cout<<"Y ";
            }
            cout<<endl;
        }
    }

    bool isWinner(Symbol symbol){
        for(int i=0;i<size;i++){
            bool win=true;
            for(int j=0;j<size;j++){
                if(grid[i][j].getSymbol()!=symbol){
                    win=false;
                    break;
                }
            }
            if(win) return true;
        }
        for(int j=0;j<size;j++)
        {
            bool win=true;
            for(int i=0;i<size;i++)
            {
                if(grid[i][j].getSymbol()!=symbol)
                {
                    win=false;
                    break;
                }
            }
            if(win) return true;
        }
        bool win=true;
        for(int i=0;i<size;i++)
        {
            if(grid[i][i].getSymbol()!=symbol)
            {
                win=false;
                break;
            }
        }
        if(win)return true;
        win=true;
        for(int i=0;i<size;i++)
        {
            if(grid[i][size-i-1].getSymbol()!=symbol)
            {
                win=false;
                break;
            }
        }
        return win;
    }
};
class Game
{
private:
    Board board;
    Player player1;
    Player player2;
    int currentPlayer;

public:
    Game(int n)
        : board(n),
          player1("Alice", Symbol::X),
          player2("Bob", Symbol::O)
    {
        currentPlayer = 0;
    }

    void start(){
        while(true)
    {
        Player &player =(currentPlayer==0)?player1:player2;
        int row,col;
        cout<<"Enter row and Col:";
        cin>>row>>col;
        if(!board.placeMove(row,col,
                player.getSymbol()))
        {
            cout<<"Invalid Move\n";
            continue;
        }
        if(board.isWinner(player.getSymbol()))
        {
            cout<<player.getName()<<" Wins"<<endl;
            break;
        }
        if(board.isFull())
        {
            cout<<"Draw";
            break;
        }
        switchTurn();
    }
        board.printBoard();
    }

    void switchTurn()
    {
        currentPlayer ^= 1;
    }
};
int main(){
    int boardSize;

    cout << "Enter board size: ";
    cin >> boardSize;

    Game game(boardSize);

    game.start();

    return 0;
}