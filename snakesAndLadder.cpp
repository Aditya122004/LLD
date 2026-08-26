#include<bits/stdc++.h>
using namespace std;
class Snake
{
private:
    int head;
    int tail;
public:
    Snake(int head,int tail)
    {
        this->head=head;
        this->tail=tail;
    }

    int getHead()
    {
        return head;
    }

    int getTail()
    {
        return tail;
    }
};
class Ladder
{
private:
    int start;
    int end;
public:
    Ladder(int start,int end)
    {
        this->start=start;
        this->end=end;
    }

    int getStart()
    {
        return start;
    }

    int getEnd()
    {
        return end;
    }
};
class Player
{
private:
    string name;
    int position;
public:
    Player(string name)
    {
        this->name=name;
        position=0;
    }
    string getName()
    {
        return name;
    }
    int getPosition()
    {
        return position;
    }
    void setPosition(int pos)
    {
        position=pos;
    }
};
class Dice
{
private:
    int faces;
public:
    Dice(int faces=6)
    {
        this->faces=faces;
    }
    int roll()
    {
        return rand()%faces+1;
    }
};
class Board
{
private:
    int size;
    unordered_map<int,int> snakes;
    unordered_map<int,int> ladders;
public:
    Board(int size)
    {
        this->size=size;
    }
    void addSnake(int head,int tail)
    {
        snakes[head]=tail;
    }
    void addLadder(int start,int end)
    {
        ladders[start]=end;
    }
    int getFinalPosition(int position)
    {
        if(snakes.count(position))
            return snakes[position];
        if(ladders.count(position))
            return ladders[position];
        return position;
    }
    int getWinningCell()
    {
        return size*size;
    }
};
class Game
{
private:
    Board board;
    Dice dice;
    queue<Player*> players;
public:
    Game(Board board,Dice dice):board(board),dice(dice){}
    void addPlayer(Player *player)
    {
        players.push(player);
    }
    void startGame(){
{
    while(true)
    {
        Player *player=players.front();
        players.pop();
        int diceValue=dice.roll();
        cout<<player->getName()
            <<" rolled "
            <<diceValue<<endl;
        int newPosition=
            player->getPosition()+diceValue;
        if(newPosition<=board.getWinningCell())
        {
            newPosition=
                board.getFinalPosition(newPosition);

            player->setPosition(newPosition);
        }
        cout<<"Position : "
            <<player->getPosition()<<endl;
        if(player->getPosition()==board.getWinningCell())
        {
            cout<<player->getName()
                <<" Wins"<<endl;
            break;
        }
        players.push(player);
    }
}
    }
};
int main()
{
    srand(time(nullptr));

    Board board(10);

    board.addSnake(99,54);
    board.addSnake(70,55);
    board.addSnake(52,42);

    board.addLadder(2,38);
    board.addLadder(7,14);
    board.addLadder(15,26);
    Dice dice;
    Game game(board,dice);

    Player p1("Alice");
    Player p2("Bob");

    game.addPlayer(&p1);
    game.addPlayer(&p2);

    game.startGame();
}