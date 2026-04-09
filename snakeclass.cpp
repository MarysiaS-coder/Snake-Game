#include "snake.h"

snake::snake()
{
    for(int i=0;i<6;i++)   //Iterates 6 times (default length of the snake) setting appropriate cells (middle of the board) to snake segmenets
    {
        snakeX.push_back(ceil(boardX/2)-i);
        snakeY.push_back(floor(boardY/2));
    }
}

int snake::getSnakeX(int seg)
{
    return snakeX[seg];
}

int snake::getSnakeY(int seg)
{
    return snakeY[seg];
}

int snake::getLength()
{
    return snakeX.size();
}

void snake::mvSnake(bool extend)
{
    switch(direction)  //Switches the current directon and moves every segment of the snake in the correct direction
    {
        case 'w':
            snakeX.insert(snakeX.begin(),snakeX[0]);
            snakeY.insert(snakeY.begin(),snakeY[0]-1);
            break;
        case 's':
            snakeX.insert(snakeX.begin(),snakeX[0]);
            snakeY.insert(snakeY.begin(),snakeY[0]+1);
            break;
        case 'a':
            snakeX.insert(snakeX.begin(),snakeX[0]-1);
            snakeY.insert(snakeY.begin(),snakeY[0]);
            break;
        case 'd':
            snakeX.insert(snakeX.begin(),snakeX[0]+1);
            snakeY.insert(snakeY.begin(),snakeY[0]);
            break;
    }
    if(extend==0)
    {
        snakeX.pop_back();
        snakeY.pop_back();
    }
}

void snake::changeDirection(char a)
{
    direction=a;
}

char snake::getDirection()
{
    return direction;
}

void snake::changeNewDirection(char a)
{
    newdirection=a;
}

char snake::getNewDirection()
{
    return newdirection;
}
