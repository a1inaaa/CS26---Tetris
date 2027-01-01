#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int main() {
    double time = get_time();
    img.W = 400;
    img.H = 600;
    //the position on the board of the shape, from its top leftmost
    int shapeX = 0;
    int shapeY = 0;
    int game[20][10] = {0};
    int gamecol[20][10][3] = {0};
    int currentShape[4][4] = {{0,0,0,0},
                              {1,1,1,1},
                              {0,0,0,0},
                              {0,0,0,0}};
    int currentcol[3] = {0,255,0};
    bool shapeout = true;
    int shapeint = 0;
    bool isGameOver = false;
    int score = 0;
    cout << "Q: quit\n";
    while (display(img, 60)) {
        img.DrawScore(300,5, 255,0,0,score);
        
        
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if(!isGameOver)
        {
        if (is_key_pressed('D') || is_key_pressed(262)) {
            bool cantmove = false;
            int y = 0;
            while(y < 4)
            {
                int x = 0;
                while(x < 4)
                {
                    if(currentShape[y][x] == 1)
                    {
                        if(shapeX + x + 1 >= 10 || game[shapeY + y][shapeX + x + 1] == 1)
                        {
                            cantmove = true;
                        }
                    }
                    x++;
                }
                y++;
            }
            if(!cantmove)
            {
                shapeX++;
            }
        }
        if (is_key_pressed('A') || is_key_pressed(263)) {
            bool cantmove = false;
            int y = 0;
            while(y < 4)
            {
                int x = 0;
                while(x < 4)
                {
                    if(currentShape[y][x] == 1)
                    {
                        if(shapeX + x - 1 < 0 || game[shapeY + y][shapeX + x - 1] == 1)
                        {
                            cantmove = true;
                        }
                    }
                    x++;
                }
                y++;
            }
            if(!cantmove)
            {
                shapeX--;
            }
        }

        if(is_key_pressed('S') || is_key_pressed(264))
        {
            bool canGoDown = true;
            shapeY = shapeY - 1;
            while(canGoDown)
            {
            int y = 0;
            shapeY++;
            while(y < 4)
            {
                int x = 0;
                while(x < 4)
                {
                    if(currentShape[y][x] == 1)
                    {
                        if(shapeY + y + 1 >= 20 || game[shapeY + y + 1][shapeX + x] == 1)
                        {
                            canGoDown = false;
                        }
                    }
                    x++;
                }
                y++;
            }
        }
        }

        if(is_key_pressed('W') || is_key_pressed(265))
        {
            int tempShape[4][4] = {0};
            int y = 0;
            while(y < 4)
            {
                int x = 0;
                while(x < 4)
                {
                    tempShape[x][3 - y] = currentShape[y][x];
                    x++;
                }
                y++;
            }

            bool canTurn = true;
            y = 0;
            while(y < 4)
            {
            int x = 0;
            while(x < 4)
            {
                if(tempShape[y][x] == 1)
                {
                    if(shapeY + y >= 20 || shapeX + x >= 10 || shapeX + x < 0 || game[shapeY + y][shapeX + x] == 1)
                    {
                        canTurn = false;
                    }
                }
                x++;
            }
            y++;
            }
            if(canTurn)
            {
                int y = 0;
                while(y < 4)
                {
                    int x = 0;
                    while(x < 4)
                    {
                        currentShape[y][x] = tempShape[y][x];
                        x++;
                    }
                    y++;
                }
            }
        }



        int x = 0;
        while(x < 10)
        {
            if(game[0][x] == 1){isGameOver = true;}
            x++;
        }
        if(!shapeout)
        {
            score++;
            shapeint = rand() % 4;
            currentcol[0] = rand() % 256;
            currentcol[1] = rand() % 256;
            currentcol[2] = rand() % 256;
            if(shapeint == 0)
            {
                int currentShapetemp[4][4] = {{0,1,0,0},
                                              {1,1,1,0},
                                              {0,0,0,0},
                                              {0,0,0,0}};
                int y = 0;
                while(y < 4)
                {
                    int x = 0;
                    while( x < 4)
                    {
                        currentShape[y][x] = currentShapetemp[y][x];
                        x++;
                    }
                    y++;
                }
            }
            if(shapeint == 1)
            {
                int currentShapetemp[4][4] = {{0,0,0,0},
                                              {1,1,1,1},
                                              {0,0,0,0},
                                              {0,0,0,0}};
                int y = 0;
                while(y < 4)
                {
                    int x = 0;
                    while( x < 4)
                    {
                        currentShape[y][x] = currentShapetemp[y][x];
                        x++;
                    }
                    y++;
                }
            }
            if(shapeint == 2)
            {
                int currentShapetemp[4][4] = {{1,1,0,0},
                                              {1,1,0,0},
                                              {0,0,0,0},
                                              {0,0,0,0}};
                int y = 0;
                while(y < 4)
                {
                    int x = 0;
                    while( x < 4)
                    {
                        currentShape[y][x] = currentShapetemp[y][x];
                        x++;
                    }
                    y++;
                }
            }
            if(shapeint == 3)
            {
                int currentShapetemp[4][4] = {{1,1,1,0},
                                              {1,1,1,0},
                                              {0,0,0,0},
                                              {0,0,0,0}};
                int y = 0;
                while(y < 4)
                {
                    int x = 0;
                    while( x < 4)
                    {
                        currentShape[y][x] = currentShapetemp[y][x];
                        x++;
                    }
                    y++;
                }
            }
            
            shapeout = true;
        }
        bool canGoDown = true;
        int cloneY = shapeY - 1;
        int cloneX = shapeX;
        while(canGoDown)
        {
        int y = 0;
        cloneY++;
        while(y < 4)
        {
            int x = 0;
            while(x < 4)
            {
                if(currentShape[y][x] == 1)
                {
                    if(cloneY + y + 1 >= 20 || game[cloneY + y + 1][cloneX + x] == 1)
                    {
                        canGoDown = false;
                    }
                }
                x++;
            }
            y++;
        }
    }





        canGoDown = true;
        int y = 0;
        while(y < 4)
        {
            int x = 0;
            while(x < 4)
            {
                if(currentShape[y][x] == 1)
                {
                    if(shapeY + y + 1 >= 20 || game[shapeY + y + 1][shapeX + x] == 1)
                    {
                        canGoDown = false;
                    }
                }
                x++;
            }
            y++;
        }
        if(canGoDown && time + 1 < get_time())
        {
            time = get_time();
            cout << "can go down \n";
            shapeY++;
        }
        if(!canGoDown)
        {
            int y = 0;
            while(y < 4)
            {
                int x = 0;
                while(x < 4)
                    {
                        if(currentShape[y][x] == 1)
                        {
                            game[shapeY + y][shapeX + x] = 1;
                            gamecol[shapeY + y][shapeX + x][0] = currentcol[0];
                            gamecol[shapeY + y][shapeX + x][1] = currentcol[1];
                            gamecol[shapeY + y][shapeX + x][2] = currentcol[2];
                            //currentShape[y][x] = 0;
                        }
                        x++;
                    }
                y++;
            }
            shapeY = 0;
            shapeX = 4;
            shapeout = false;
        }
        bool rowDeleted = false;
        
        y = 19;

    while(y >= 0)
    {
        int x = 0;
        bool rowEmpty = true;

        while(x < 10)
        {
            if(game[y][x] == 0)
                rowEmpty = false;

            x++;
        }

        if(rowEmpty == false)
        {
            y--;
            continue;
        }

        int tempy = y;

        while(tempy > 0)
        {
            int tempx = 0;

            while(tempx < 10)
            {
                game[tempy][tempx] = game[tempy - 1][tempx];
                tempx++;
            }

            tempy--;
        }

        int tempx = 0;

        while(tempx < 10)
        {
            game[0][tempx] = 0;
            tempx++;
        }
    }



        y = 0;
        while(y < 20)
        {
                int x = 0;
                while(x < 10)
                {
                    
                    //DrawRectangle(x * 30,y * 30,30,30,BLUE);
                    int imgy = 0;
                    while(imgy < 30)
                    {
                        int imgx = 0;
                        while(imgx < 30)
                        {
                            if(game[y][x] == 1)
                            {
                                int colr = gamecol[y][x][0];
                                int colg = gamecol[y][x][1];
                                int colb = gamecol[y][x][2];
                                if(imgx == 29 || imgx == 0 || imgy == 29 || imgy == 0)
                                {
                                    colr = 100;
                                    colg = 100;
                                    colb = 100;
                                }
                                img.pic[imgy + y * 30][imgx + x * 30][0] = colr;
                                img.pic[imgy + y * 30][imgx + x * 30][1] = colg;
                                img.pic[imgy + y * 30][imgx + x * 30][2] = colb;
                            }
                            else if(game[y][x] == 0)
                            {
                                int col = 0;
                                if(imgx == 29 || imgx == 0 || imgy == 29 || imgy == 0)
                                {
                                    col = 50;
                                }
                                img.pic[imgy + y * 30][imgx + x * 30][0] = col;
                                img.pic[imgy + y * 30][imgx + x * 30][1] = col;
                                img.pic[imgy + y * 30][imgx + x * 30][2] = col;
                            }
                        imgx++;
                        }
                        imgy++;
                    }
                    x++;
                }
                y++;
        }
        // Draw current shape and the projection
        y = 0;
        while(y < 4)
        {
                int x = 0;
                while(x < 4)
                {
                    if(currentShape[y][x] == 1)
                    {
                    //DrawRectangle(shapeX + x * 30,shapeY + y * 30,30,30,BLUE);
                    int imgy = 0;
                    while(imgy < 30)
                    {
                        int imgx = 0;
                        while(imgx < 30)
                        {
                            int colr = currentcol[0];
                            int colg = currentcol[1];
                            int colb = currentcol[2];
                            if(imgx == 29 || imgx == 0 || imgy == 29 || imgy == 0)
                            {
                                img.pic[imgy + (cloneY + y) * 30][imgx + (cloneX + x) * 30][0] = colr;
                                img.pic[imgy + (cloneY + y) * 30][imgx + (cloneX + x) * 30][1] = colg;
                                img.pic[imgy + (cloneY + y) * 30][imgx + (cloneX + x) * 30][2] = colb;
                                colr = 100;
                                colg = 100;
                                colb = 100;
                            }
                            img.pic[imgy + (shapeY + y) * 30][imgx + (shapeX + x) * 30][0] = colr;
                            img.pic[imgy + (shapeY + y) * 30][imgx + (shapeX + x) * 30][1] = colg;
                            img.pic[imgy + (shapeY + y) * 30][imgx + (shapeX + x) * 30][2] = colb;
                        imgx++;
                        }
                        imgy++;
                    }
                    }
                    x++;
                }
                y++;
        }
        }
    }
    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
