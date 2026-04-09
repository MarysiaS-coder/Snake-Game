#ifndef SNAKE_H_INCLUDED
#define SNAKE_H_INCLUDED
#endif // SNAKE_H_INCLUDED
#include <iostream>
#include <vector>
#include <cmath>

const int boardX=52,boardY=52;                              //Declaration of two constant global integer variables that describe the height and width of the game board
                                                            //Clarification, the row number is referred to as X-position and the column number is referred to as Y-position consistently in the entire code

class snake
{
    public:
        snake();                                            // Constructor of the snake class

        int getSnakeX(int seg);                             // Returns the seg-th x-position of the snake;

        int getSnakeY(int seg);                             // Returns the seg-th x-position of the snake;

        int getLength();                                    // Returns the current length of the snake;

        char getDirection();                                // Returns the current direction of the snake;

        void mvSnake(bool extend);                          // Moves the snake in the correct direction, if the extend parameter is equal to zero,
                                                            // extends the snake by one position, else keeps the current length of the snake.

        void changeDirection(char a);                       // Changes the current direction of the snake to the given argument

        char getNewDirection();

        void changeNewDirection(char a);

    private:
        std::vector <int> snakeX;                           // Stores the X-postitions of snake, where the first value is the position of the "head" of the snake.

        std::vector <int> snakeY;                           // Stores the Y-postitions of snake, where the first value is the position of the "head" of the snake.

        char direction='d';                                 // Stores the current direction of the snake, where 'w' is up, 'd' is right, 'a' is left and 's' is down.

        char newdirection='d';
};

class game
{
    public:
        game();                                             // Constructor of the game class.

        void printBoard();                                  // Prints the current state of the board on the screen.

        void uptSnake(snake s);                             // Updates the snake's position, given by the snake object, on the current state of the board.

        void uptFruit();                                    // Updates the fruit's position, on the current state of the board.

        bool checkState(char a,int x,int y,int x1,int y1);  // Checks the current 'state' of the game where as state we mean the following scenarios:
                                                           // 1. Snake should keep it's direction instead of changing it to the one given by the user, then outputs 0.
                                                           // 2. Snake should change it's direction to the one given by the user, then outputs 1.
                                                           // The inputs are:
                                                           // a - current direction;
                                                           // x - x-position of the head of the snake
                                                           // y - y-position of the head of the snake
                                                           // x1 - x-position of the head-following segment of the snake
                                                           // y1 - y-position of the head-following segment of the snake

        bool ateFruit(char a, int x, int y);               // Checks if the snake ate the fruit, outputs 1 if it has and 0 if it hasn't
                                                           // The inputs are:
                                                           // a - current direction;
                                                           // x - x-position of the head of the snake
                                                           // y - y-position of the head of the snake

        bool isDead(char a,int  x, int y);                 // Checks whether the snake should die

        void genFruit();                                   // Pseudo-randomly generates the x and y position of the fruit

        int getFruitX();                                   // Returns the x-position of the fruit

        int getFruitY();                                   // Returns the y-position of the fruit

        void lose(int score);                              // Ends the game, and displays game over message with the final score.
    private:
        std::vector<std::vector<char>> board;              // Stores the current state of the board

        int fruitX,fruitY;                                 // Stores the x, and y position of the fruit
};
