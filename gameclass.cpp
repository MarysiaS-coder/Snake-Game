#include "snake.h"
#include <math.h>
#include <algorithm>
#include <ctime>
#include <cstdlib>

game::game()
{
    board.resize(boardX,std::vector<char>(boardY,'*'));   // Sets board size to one declared by boardX and boardY variables
    for(int i=0;i<boardY;i++)                             // Iterates through the board and sets correct cells to the correct characters preparing the initial state of the board
    {
        for(int j=0;j<boardX;j++)
        {
            if(i==0||i==(boardY-1))
            {
                board[j][i]='-';
            }
            else if (j==0||j==(boardX-1))
            {
                board[j][i]='|';
            }
            else
            {
                board[j][i]=' ';
            }
        }
    }
    board[0][0]='+';
    board[0][boardY-1]='+';
    board[boardX-1][0]='+';
    board[boardX-1][boardY-1]='+';
}

void game::printBoard()
{
    system("cls");
    for(int i=0;i<boardY;i++)      //Iterates through the board printing every element in the correct order
    {
        for(int j=0;j<boardX;j++)
        {
            std::cout<<board[j][i];
        }
        std::cout<<"\n";
    }
}

void game::uptSnake(snake s)
{
    board[s.getSnakeX(0)][s.getSnakeY(0)]='x';
    for(int i=1;i<(s.getLength());i++)              //Iterates from 1 to the current length of the snake, setting appropriate cells in the board to snake segments ( 'x' - head, 'o' - body)
        {
        board[s.getSnakeX(i)][s.getSnakeY(i)]='o';
        }
    board[s.getSnakeX(s.getLength()-1)][s.getSnakeY(s.getLength()-1)]=' ';
}
bool game::checkState(char a,int x,int y,int x1,int y1)
{
    int t=1;
    switch(a)  //Switches the current direction and checks if the direction of the snake can change, if it should stay the same, or if the snake should die
    {
        case 'w':
            if((y-1)==y1) return 0;
            break;
        case 's':
            if((y+1)==y1) return 0;
            break;
        case 'a':
            if((x-1)==x1) return 0;
            break;
        case 'd':
            if((x+1)==x1) return 0;
            break;
    }
    return 1;
}

bool game::isDead(char a,int x,int y)
{
    switch(a)
    {
        case 'w':
            if(board[x][y-1]=='o'||board[x][y-1]=='|'||board[x][y-1]=='-') return 1;
            break;
        case 's':
            if(board[x][y+1]=='o'||board[x][y+1]=='|'||board[x][y+1]=='-') return 1;
            break;
        case 'a':
            if(board[x-1][y]=='o'||board[x-1][y]=='|'||board[x-1][y]=='-') return 1;
            break;
        case 'd':
            if(board[x+1][y]=='o'||board[x+1][y]=='|'||board[x+1][y]=='-') return 1;
            break;
    }
    return 0;
}

void game::lose(int score)
{
    std::cout<<"GAME OVER! Your score is "<<score;
    std::exit(0);
}


void game::genFruit()
{
    srand(time(NULL));      // Generates pseudo-random numbers using time.h library
    do
    {
        fruitX=(rand()%(boardX-2))+1;
        fruitY=(rand()%(boardY-2))+1;
    }
    while(board[fruitX][fruitY]=='o'||board[fruitX][fruitY]=='x');
}

void game::uptFruit()  // Sets appropriate cell in the matrix to the fruit character ('@')
{
    board[fruitX][fruitY]='@';
}

bool game::ateFruit(char a,int x,int y)
{
    switch(a)   //Switches the current direction and checks if the snake will it the fruit in the next state of the game
    {
        case 'w':
            if(board[x][y-1]=='@') return 1;
            break;
        case 's':
            if(board[x][y+1]=='@') return 1;
            break;
        case 'a':
            if(board[x-1][y]=='@') return 1;
        case 'd':
            if(board[x+1][y]=='@') return 1;
            break;
    }
    return 0;
}

int game::getFruitX()
{
    return fruitX;
}

int game::getFruitY()
{
    return fruitY;
}
